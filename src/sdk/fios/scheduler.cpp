#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

#include "gowc/arena.h"
#include "platform/time.h"
#include "sdk/fios/fios_internal.h"

namespace gowc::fios {

namespace {

constexpr u32 kValidOpflags = 0x38ff;
constexpr u32 kOpflagInline = 0x80;
constexpr u32 kStateDelete = 0x100, kStateCancel = 0x200;
enum : u32 { kOpStat = 8, kOpOpen = 9, kOpRead = 10, kOpClose = 13 };
enum : u32 { kActPlain = 1, kActOpen = 7, kActClose = 8 };
enum : u32 { kPcQueued = 1, kPcRunning = 2, kPcInCallback = 4, kPcBusy = 8 };
constexpr s64 kReadStep = 1 << 20;

constexpr u32 kAllocScheduler = 0x10100103, kAllocFilehandle = 0x10300003, kAllocOp = 0x10400303;
constexpr u32 kSchedulerSize = 0x248, kOpSize = 0xe0, kFilehandleSize = 0x58;

}

struct SchedImpl {
    std::mutex lock;
    std::condition_variable wake;
    std::mutex exec;
    std::vector<op*> queue;
    op* free_ops = nullptr;
    filehandle* free_fhs = nullptr;
    std::vector<std::pair<void*, u32>> blocks;
    std::thread worker;
    bool stop = false;
};

struct scheduler {                   // 0x248
    be<u32> _00;                     // 0x00
    be<u32> magic;                   // 0x04
    bep<allocator> alloc;            // 0x08
    bep<media> m;                    // 0x0c
    SchedImpl* impl;                 // 0x10
};
static_assert(sizeof(scheduler) <= kSchedulerSize);

namespace {

std::mutex g_wait_lock;
std::condition_variable g_wait_cv;
std::atomic<u32> g_serial;
scheduler* g_default;                // 0x7fda44

bool sched_valid(const scheduler* s) { return s && u32(s->magic) == kMagicFios && s->impl; }
bool op_valid(const op* o) {
    return o && u32(o->magic[0]) == kMagicFios && u32(o->magic[1]) == kMagicObj;
}
bool fh_valid(const filehandle* fh) {
    return fh && u32(fh->magic[0]) == kMagicFios && u32(fh->magic[1]) == kMagicFh;
}

bool is_done(const op* o) {
    bool d = u32(o->done) != 0;
    std::atomic_thread_fence(std::memory_order_acquire);
    return d;
}
s32 reported_err(const op* o) { return s32(o->err_override) ? s32(o->err_override) : s32(o->err); }

bool store_path(char* dst, const char* src) {
    char tmp[0x100];
    if (!canonical_path(src, tmp)) return false;
    size_t n = std::strlen(tmp) + 1;
    if (n > path_buffer_size()) return false;
    std::memcpy(dst, tmp, n);
    return true;
}

op* op_alloc(scheduler* s, const opattr_t* attr) {
    if (!sched_valid(s) || s->impl->stop) return nullptr;
    if (attr && (u32(attr->opflags) & ~kValidOpflags))
        debug_print("Invalid fios::opattr_t.opflags: 0x%08X     Valid mask: 0x%08X\n", u32(attr->opflags),
                    kValidOpflags);
    SchedImpl& im = *s->impl;
    op* o;
    {
        std::lock_guard lk(im.lock);
        o = im.free_ops;
        if (o) {
            im.free_ops = o->next;
        } else {
            o = static_cast<op*>(alloc_with(s->alloc, kOpSize + path_buffer_size(), kAllocOp));
            if (!o) return nullptr;
            im.blocks.emplace_back(o, kAllocOp);
        }
    }
    std::memset(static_cast<void*>(o), 0, kOpSize);
    if (attr) o->attr = *attr;
    o->magic[0] = kMagicFios;
    o->magic[1] = kMagicObj;
    o->sched = s;
    o->serial = ++g_serial;
    o->path = reinterpret_cast<char*>(o) + kOpSize;
    o->path.get()[0] = 0;
    return o;
}

void free_op(SchedImpl& im, op* o) {
    o->magic[1] = 0;
    o->next = im.free_ops;
    im.free_ops = o;
}

filehandle* fh_alloc(scheduler* s, const char* path, u32 flags) {
    SchedImpl& im = *s->impl;
    std::lock_guard lk(im.lock);
    filehandle* fh = im.free_fhs;
    if (fh) {
        im.free_fhs = fh->next;
    } else {
        fh = static_cast<filehandle*>(alloc_with(s->alloc, kFilehandleSize + path_buffer_size(), kAllocFilehandle));
        if (!fh) return nullptr;
        im.blocks.emplace_back(fh, kAllocFilehandle);
    }
    std::memset(static_cast<void*>(fh), 0, kFilehandleSize);
    fh->path = reinterpret_cast<char*>(fh) + kFilehandleSize;
    if (!store_path(fh->path, path)) {
        debug_print("Filehandle path too long or invalid: '%s'\n", path);
        fh->next = im.free_fhs;
        im.free_fhs = fh;
        return nullptr;
    }
    fh->magic[0] = kMagicFios;
    fh->magic[1] = kMagicFh;
    fh->sched = s;
    fh->media_fd = -1;
    fh->flags = flags;
    return fh;
}

void release_fh(SchedImpl& im, filehandle* fh) {
    fh->magic[1] = 0;
    fh->opened = 0;
    fh->next = im.free_fhs;
    im.free_fhs = fh;
}

void finish_actions(SchedImpl& im, op* o) {
    s32 err = o->err;
    filehandle* fh = o->fh;
    if (u32(o->pc_flags) & kPcBusy) {
        fh->busy--;
        o->pc_flags &= ~kPcBusy;
    }
    switch (u32(o->action)) {
    case kActOpen:
        if (err != kErrOk) {
            if (fh) release_fh(im, fh);
            if (o->result) *static_cast<bep<filehandle>*>(o->result) = nullptr;
        } else {
            fh->opened = 1;
            o->fulfilled = s64(o->requested);
        }
        break;
    case kActClose:
        if (err == kErrOk) {
            fh->media_fd = -1;
            fh->archive = 0;
            fh->entry = 0;
            release_fh(im, fh);
        }
        break;
    case kActPlain:
        if (err == kErrOk) o->fulfilled = s64(o->requested);
        break;
    default:
        break;
    }
}

void complete(SchedImpl& im, op* o, std::unique_lock<std::mutex>& lk) {
    finish_actions(im, o);
    o->pc_flags &= ~(kPcQueued | kPcRunning);
    callback_proc* cb = o->attr.callback.get();
    void* ctx = o->attr.callback_context.get();
    if (cb) o->pc_flags |= kPcInCallback;
    {
        std::lock_guard w(g_wait_lock);
        std::atomic_thread_fence(std::memory_order_release);
        o->done = 1;
    }
    g_wait_cv.notify_all();
    if (!cb) {
        if (u32(o->state) & kStateDelete) free_op(im, o);
        return;
    }
    lk.unlock();
    cb(ctx, o, kOpEventComplete, nullptr);
    lk.lock();
    o->pc_flags &= ~kPcInCallback;
    if (u32(o->state) & kStateDelete) free_op(im, o);
}

bool run_step(scheduler* s, op* o) {
    SchedImpl& im = *s->impl;
    if (u32(o->state) & kStateCancel) {
        o->err = kErrCancelled;
        return true;
    }
    MediaRequest r;
    filehandle* fh = o->fh;
    switch (u32(o->type)) {
    case kOpRead: {
        s64 remaining = o->remaining;
        if (remaining <= 0) return true;
        s64 step = std::min(remaining, kReadStep);
        r.kind = kMediaRead;
        r.fd = fh->media_fd;
        r.archive = fh->archive;
        r.entry = fh->entry;
        r.buf = o->cursor;
        r.offset = o->pos;
        r.size = step;
        {
            std::lock_guard ex(im.exec);
            media_execute(s->m, &r);
        }
        o->cursor += r.transferred;
        o->pos = s64(o->pos) + r.transferred;
        o->remaining = remaining - r.transferred;
        o->fulfilled = s64(o->fulfilled) + r.transferred;
        if (r.err != kErrOk) {
            o->err = r.err;
            return true;
        }
        if (r.transferred < step) {
            o->err = kErrEof;
            return true;
        }
        return s64(o->remaining) == 0;
    }
    case kOpOpen:
        r.kind = kMediaOpen;
        r.path = o->path;
        r.flags = u16(o->mode);
        {
            std::lock_guard ex(im.exec);
            media_execute(s->m, &r);
        }
        o->err = r.err;
        if (r.err == kErrOk) {
            fh->media_fd = r.fd;
            fh->archive = r.archive;
            fh->entry = r.entry;
            fh->size = r.file_size;
            fh->pos = 0;
        }
        return true;
    case kOpClose:
        r.kind = kMediaClose;
        r.fd = fh->media_fd;
        r.archive = fh->archive;
        r.entry = fh->entry;
        {
            std::lock_guard ex(im.exec);
            media_execute(s->m, &r);
        }
        o->err = r.err;
        return true;
    case kOpStat: {
        r.kind = kMediaStat;
        r.path = o->path;
        {
            std::lock_guard ex(im.exec);
            media_execute(s->m, &r);
        }
        s32 err = r.err;
        o->mode = r.is_dir ? 1 : 0;
        u32 kind = o->action;
        switch (kind) {
        case kStatFileSize:
            *static_cast<be<s64>*>(o->result) = (err == kErrOk && !r.is_dir) ? r.file_size : 0;
            o->fulfilled = 8;
            break;
        case kStatFileExists:
        case kStatDirExists:
        case kStatItemExists: {
            bool exists = err == kErrOk;
            if (kind == kStatFileExists) exists = exists && !r.is_dir;
            if (kind == kStatDirExists) exists = exists && r.is_dir;
            *static_cast<u8*>(o->result) = exists ? 1 : 0;
            if (err == kErrNotFound) err = kErrOk;
            o->fulfilled = 1;
            break;
        }
        case 2:
            err = kErrEof;
            break;
        default:
            if (err == kErrOk) *static_cast<be<s64>*>(o->result) = r.file_size;
            break;
        }
        o->err = err;
        return true;
    }
    default:
        o->err = kErrBadParam;
        return true;
    }
}

bool runs_before(const op* a, const op* b) {
    s64 da = a->attr.deadline, db = b->attr.deadline;
    if ((da == 0) != (db == 0)) return da == 0;
    if (da != db) return da < db;
    if (a->attr.priority != b->attr.priority) return a->attr.priority > b->attr.priority;
    return s32(u32(a->serial) - u32(b->serial)) < 0;
}

op* pick(SchedImpl& im) {
    op* best = nullptr;
    for (op* o : im.queue) {
        if (u32(o->state) & kStateCancel) return o;
        bool blocked = false;
        if (filehandle* fh = o->fh) {
            for (op* q : im.queue) {
                if (q != o && q->fh.get() == fh && s32(u32(q->serial) - u32(o->serial)) < 0) {
                    blocked = true;
                    break;
                }
            }
        }
        if (!blocked && (!best || runs_before(o, best))) best = o;
    }
    return best;
}

void worker_main(scheduler* s) {
    SchedImpl& im = *s->impl;
    std::unique_lock lk(im.lock);
    for (;;) {
        op* o = pick(im);
        if (!o) {
            if (im.stop) return;
            im.wake.wait(lk);
            continue;
        }
        o->pc_flags |= kPcRunning;
        lk.unlock();
        bool finished = run_step(s, o);
        lk.lock();
        o->pc_flags &= ~kPcRunning;
        if (finished) {
            im.queue.erase(std::find(im.queue.begin(), im.queue.end(), o));
            complete(im, o, lk);
        }
    }
}

op* submit(scheduler* s, op* o, const char* path, bool now = false) {
    SchedImpl& im = *s->impl;
    if (u32(o->attr.opflags) & ~kValidOpflags) {
        o->err = kErrBadParam;
    } else if (s32(o->err) == kErrOk && path && !store_path(o->path, path)) {
        debug_print("Op path too long or invalid: '%s'\n", path);
        o->err = kErrNotFound;
    }
    if (s32(o->err) != kErrOk || now) {
        o->action = kActPlain;
        std::unique_lock lk(im.lock);
        complete(im, o, lk);
        return o;
    }
    if (u32(o->attr.opflags) & kOpflagInline) {
        while (!run_step(s, o)) {
        }
        std::unique_lock lk(im.lock);
        complete(im, o, lk);
        return o;
    }
    {
        std::lock_guard lk(im.lock);
        o->pc_flags |= kPcQueued;
        im.queue.push_back(o);
    }
    im.wake.notify_one();
    return o;
}

}

// @lib gow1 0024d7d0 fios @lib gow2 003081a0 fios
scheduler* scheduler_create_for_media(media* m, const scheduler_attr_t* attr) {
    if (!initialized()) {
        debug_print("Must call FIOSInit before fios::scheduler::createSchedulerForMedia!\n");
        return nullptr;
    }
    if (!media_valid(m) || m->sched) return nullptr;
    allocator* a = (attr && attr->alloc) ? attr->alloc.get() : params().alloc.get();
    auto* s = static_cast<scheduler*>(alloc_with(a, kSchedulerSize, kAllocScheduler));
    if (!s) return nullptr;
    std::memset(static_cast<void*>(s), 0, kSchedulerSize);
    s->magic = kMagicFios;
    s->alloc = a;
    s->m = m;
    s->impl = new SchedImpl;
    m->sched = s;
    s->impl->worker = std::thread(worker_main, s);
    return s;
}

// @lib gow1 002537e0 fios @lib gow2 0030e1b0 fios
void scheduler_destroy(scheduler* s) {
    if (!sched_valid(s)) return;
    if (g_default == s) g_default = nullptr;
    SchedImpl* im = s->impl;
    {
        std::lock_guard lk(im->lock);
        im->stop = true;
        for (op* o : im->queue) o->state |= kStateCancel;
    }
    im->wake.notify_one();
    if (im->worker.joinable()) im->worker.join();
    if (media* m = s->m) m->sched = nullptr;
    allocator* a = s->alloc;
    for (auto [p, flags] : im->blocks) free_with(a, p, flags);
    delete im;
    s->impl = nullptr;
    s->magic = 0;
    free_with(a, s, kAllocScheduler);
}

// @lib gow1 0024caf0 fios @lib gow2 003074c0 fios
void scheduler_set_default(scheduler* s) {
    if (sched_valid(s)) g_default = s;
}

// @lib gow1 002524e0 fios @lib gow2 0030ceb0 fios
op* scheduler_open_file(scheduler* s, const opattr_t* attr, const char* path, u32 flags, bep<filehandle>* pfh) {
    if (pfh) *pfh = nullptr;
    op* o = op_alloc(s, attr);
    if (!o) return nullptr;
    o->type = kOpOpen;
    bool flags_ok = ((flags & 0x1c) == 0 || (flags & kO_WRONLY)) &&
                    ((flags & 0x300) == 0 ||
                     ((flags & 0xfffffc7e) == 0 && (flags & 0x300) != 0x300 &&
                      ((flags & 0x100) == 0 || (attr && attr->license))));
    if (!pfh) {
        o->err = kErrBadParam;
    } else if (!path || !path[0]) {
        o->err = kErrNotFound;
    } else if (!flags_ok) {
        o->err = kErrBadParam;
    } else if (filehandle* fh = fh_alloc(s, path, flags)) {
        *pfh = fh;
        o->fh = fh;
        o->requested = 4;
        o->result = pfh;
        o->mode = u16(flags);
        o->action = kActOpen;
    } else {
        o->err = kErrNoMem;
    }
    return submit(s, o, path);
}

// @lib gow1 00252014 fios @lib gow2 0030c9e4 fios
op* scheduler_close_file(scheduler* s, const opattr_t* attr, filehandle* fh) {
    op* o = op_alloc(s, attr);
    if (!o) return nullptr;
    o->type = kOpClose;
    if (!fh_valid(fh) || fh->sched.get() != s) {
        o->err = kErrBadHandle;
    } else if (!u32(fh->opened)) {
        {
            std::lock_guard lk(s->impl->lock);
            release_fh(*s->impl, fh);
        }
        return submit(s, o, nullptr, true);
    } else {
        o->fh = fh;
        o->action = kActClose;
    }
    return submit(s, o, nullptr);
}

// @lib gow1 00254b68 fios @lib gow2 0030f538 fios
op* scheduler_read_file(scheduler* s, const opattr_t* attr, filehandle* fh, void* buf, s64 size, s64 offset) {
    op* o = op_alloc(s, attr);
    if (!o) return nullptr;
    o->type = kOpRead;
    o->result = buf;
    o->cursor = static_cast<u8*>(buf);
    o->remaining = size;
    o->requested = size;
    o->pos = offset;
    o->offset = offset;
    if (!fh_valid(fh) || fh->sched.get() != s) {
        o->err = kErrBadHandle;
    } else if (!(u32(fh->flags) & kO_RDONLY)) {
        o->err = kErrAccess;
    } else if (offset < -1) {
        o->err = kErrBadOffset;
    } else if (size < 0 || (attr && (u32(attr->opflags) & 0x3000))) {
        o->err = kErrBadParam;
    } else {
        std::lock_guard lk(s->impl->lock);
        if (offset == -1) {
            offset = fh->pos;
            o->pos = offset;
            o->offset = offset;
            fh->pos = std::min(offset + size, s64(fh->size));
        }
        fh->busy++;
        o->pc_flags |= kPcBusy;
        o->fh = fh;
        o->action = kActPlain;
    }
    return submit(s, o, nullptr);
}

// @lib gow1 002513ac fios @lib gow2 0030bd7c fios
op* scheduler_stat_op(scheduler* s, const opattr_t* attr, const char* path, void* result, u32 kind) {
    op* o = op_alloc(s, attr);
    if (!o) return nullptr;
    o->type = kOpStat;
    o->requested = kind == kStatFull ? 0x58 : kind == kStatFileSize ? 8 : 1;
    o->result = result;
    o->action = kind;
    u32 media_flags = attr ? u32(attr->opflags) & 0x3000 : 0;
    if (!path || !path[0] || !result)
        o->err = kErrBadParam;
    else if (media_flags && (media_flags == 0x3000 || !attr->license))
        o->err = kErrBadParam;
    return submit(s, o, path);
}

// @lib gow1 0024cb44 fios @lib gow2 00307514 fios
s32 scheduler_seek_file_sync(scheduler* s, const opattr_t*, filehandle* fh, s64 offset, u8 whence,
                             be<s64>* result) {
    if (!fh_valid(fh) || fh->sched.get() != s) return kErrBadHandle;
    std::lock_guard lk(s->impl->lock);
    s32 err = whence <= kSEEK_END ? kErrOk : kErrBadParam;
    s64 pos = offset;
    if (whence == kSEEK_CUR) pos += s64(fh->pos);
    else if (whence == kSEEK_END) pos += s64(fh->size);
    if (pos < 0 || pos > s64(fh->size)) err = kErrBadOffset;
    else if (err == kErrOk) fh->pos = pos;
    if (result) *result = s64(fh->pos);
    return err;
}

// @lib gow1 0024fdc0 fios @lib gow2 0030a790 fios
void scheduler_delete_op(scheduler* s, op* o) {
    if (!sched_valid(s) || !op_valid(o)) return;
    SchedImpl& im = *s->impl;
    std::lock_guard lk(im.lock);
    o->state |= kStateDelete | kStateCancel;
    if (u32(o->done) && !(u32(o->pc_flags) & kPcInCallback)) free_op(im, o);
    else im.wake.notify_one();
}

// @lib gow1 0024b578 fios @lib gow2 00305f48 fios
s32 op_wait_multiple(u32 count, bep<op>* ops, s64 deadline) {
    if (!ops) return kErrNoMem;
    if (count == 1) {
        op* o = ops[0];
        if (!o) return kErrNoMem;
        if (is_done(o)) return reported_err(o);
    }
    auto all_done = [&] {
        for (u32 i = 0; i < count; i++) {
            op* o = ops[i];
            if (!o || !u32(o->done)) return false;
        }
        return true;
    };
    {
        std::unique_lock lk(g_wait_lock);
        while (!all_done()) {
            if (deadline == 0) {
                g_wait_cv.wait(lk);
                continue;
            }
            u64 now = platform::timebase();
            if (s64(now) >= deadline) return kErrTimeout;
            u64 us = (u64(deadline) - now) * 1000000 / platform::timebase_freq();
            g_wait_cv.wait_for(lk, std::chrono::microseconds(us + 1));
        }
    }
    std::atomic_thread_fence(std::memory_order_acquire);
    s32 err = kErrOk;
    for (u32 i = 0; i < count; i++) {
        if (s32 e = reported_err(ops[i])) err = e;
    }
    return err;
}

// @lib gow1 0024b744 fios @lib gow2 00306114 fios
s32 op_sync_wait(op* o, be<s64>* bytes) {
    if (!o) return kErrNoMem;
    bep<op> one = o;
    s32 err = op_wait_multiple(1, &one, 0);
    if (bytes) *bytes = s64(o->fulfilled);
    o->path.get()[0] = 0;
    scheduler_delete_op(o->sched, o);
    return err;
}

}
