#include "gow1/engine/level_file.h"
#include "gow1/engine/frame_registry.h"

#include <cstdio>
#include <cstring>

#include "gow1/core/ps2clock.h"
#include "gow1/engine/object.h"
#include "gow1/engine/record_types.h"
#include "gow1/engine/level_set.h"
#include "gow1/mem/heap.h"
#include "sdk/mspace.h"
#include "gow1/vfs/vfs.h"

extern "C" {
extern gowc::be<gowc::u32> g_006d03e4;
extern gowc::be<gowc::u32> g_006d03e8;
extern gowc::bep<gowc::mem::Pool> g_006d0978;
}

namespace gowc::engine {

LevelStacks g_level_stacks;   // @gow1 006d0c40

// @gow1 001cf368
LevelHeap* level_heap_create(s32 size, const char* name) {
    mem::Heap* prev;
    u32 bytes;
    World* w = reinterpret_cast<World*>(world_class());
    LevelHeap* lh;
    if (std::strcmp(name, "WAD_R_Hero") == 0) {
        prev = mem::heap_current();
        bytes = 0x1f5000;
    } else {
        prev = mem::heap_current();
        bytes = u32(size + 3) & ~3u;
        if (size == -1) {
            lh = static_cast<LevelHeap*>(mem::pool_alloc(w->pool));
            lh->memory = nullptr;
            lh->heap = mem::heap_current();
            goto made;
        }
    }
    {
        mem::Heap* from = g_types.heap;
        mem::heap_push(from);
        lh = static_cast<LevelHeap*>(mem::pool_alloc(w->pool));
        const u32 largest = mem::heap_largest_free(nullptr, 8);
        if (largest <= bytes) bytes = largest;
        lh->memory = static_cast<u8*>(u32(g_types.ready) ? mem::heap_alloc_top(from, bytes, 8)
                                                         : mem::heap_alloc(from, bytes, 8));
        mem::heap_pop();
        lh->heap = mem::heap_create(lh->memory, bytes, name, 0x40);
    }
made:
    {
        auto* snd = static_cast<u8*>(mem::alloc(8));
        *reinterpret_cast<be<u32>*>(snd + 4) = 0;
        lh->sounds = snd;
        if (!g_006d0978.get()) g_006d0978 = vfs::pool_for(0x14);
        auto* r = static_cast<u8*>(mem::pool_alloc(g_006d0978));
        auto word = [r](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(r + off); };
        word(0x10) = 0;
        word(0x04) = 0;
        word(0x0c) = 0;
        word(0x08) = addr_of(r + 8);
        word(0x00) = addr_of(r);
        lh->registry = r;
        w->_dc = addr_of(mem::node_pool_create(0x80, 0x80));
    }
    mem::heap_set_current(prev);
    return lh;
}

// @gow1 001cd9c0
void level_start_record(void* rec, void* payload) {
    g_types.hold = 1;
    const u8* b = static_cast<const u8*>(payload);
    const u32 size = u32(b[0]) | u32(b[1]) << 8 | u32(b[2]) << 16 | u32(b[3]) << 24;
    LevelHeap* lh = level_heap_create(s32(size), static_cast<const char*>(rec) + 8);
    auto& st = g_level_stacks;
    st.heap_top = s32(st.heap_top) + 1;
    st.heaps[s32(st.heap_top)] = lh;
    mem::heap_push(lh->heap);
    sound_context_push(addr_of(lh->sounds.get()));
    st.frame_top = s32(st.frame_top) + 1;
    st.frames[s32(st.frame_top)] = addr_of(lh->registry.get());
}

// @gow1 001cf2c0
void level_heap_leave() {
    auto& st = g_level_stacks;
    const s32 top = st.heap_top;
    st.heap_top = top - 1;
    LevelHeap* lh = st.heaps[top];
    mem::heap_pop();
    sound_context_pop();
    st.frame_top = s32(st.frame_top) - 1;
    mem::pool_free(reinterpret_cast<World*>(world_class())->pool, lh);
}

// @gow1 001c49ec
void level_vfs_record(void* record, void* payload) {
    auto* r = static_cast<RecordHeader*>(record);
    if (u16(r->flags) & kRecordOwnBuffer) r->flags = u16(u16(r->flags) | kRecordHeld);
    auto* data = static_cast<u8*>(payload);
    const u8* tag = u32(*reinterpret_cast<be<u32>*>(data)) == 0x98badcfeu ? data + 8 : data;
    if (*tag != 0x80) return;
    vfs::Cursor cursor{};
    vfs::cursor_set_dir(&cursor, vfs::g_vfs.root);
    vfs::cursor_set_root(&cursor, vfs::g_vfs.root);
    media::MemStream s;
    media::file_construct(&s);
    vfs::g_vfs_loading = 1;
    s.vt = &media::g_memstream_vt;
    s.remaining = s32(u32(r->size));
    s.cursor = data;
    if (vfs::load(&s, &cursor, r->name, 0) < 0) {
        const u32 size = r->size;
        auto* copy = static_cast<u8*>(mem::alloc(size + 5));
        *reinterpret_cast<be<u32>*>(copy) = size;
        std::memcpy(copy + 4, data, size);
        copy[4 + size] = 0;
        frame_register(current_frame(), r->name, addr_of(copy));
    }
    vfs::g_vfs_loading = 0;
    media::file_close(&s);
    s.vt = &media::g_memstream_vt;
    media::file_destruct(&s);
}

// @gow1 001cde04 @gow2-open 002b9b3c
void level_done_record(void*, void*) {
    g_types.hold = 0;
    level_heap_leave();
}

namespace {

ObjClass* world() { return g_006cffd0[27]; }

ObjClass* world_level(ObjClass* w) { return w ? ptr<ObjClass>(w->vt->slot_48(w)) : nullptr; }

void level_push(ObjClass* level) {
    ObjClass* m = obj_class_of(&level->hdr);
    m->vt->slot_40(m, &level->hdr);
}

u32 swap32(u32 v) { return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24); }
u16 swap16(u16 v) { return u16((v >> 8) | (v << 8)); }

// @gow1 001cd534
void record_swap_payload(const RecordHeader* rec, void* payload) {
    const u32 type = rec->type;
    if (type == 0x1e || type == 0x50 || type == 0x309) {
        auto* w = static_cast<u32*>(payload);
        *w = swap32(*w);
    }
}

// @gow1 001cd6b0
s32 record_dispatch(LevelFile*, RecordHeader* rec, void* payload) {
    if (RecordLoader* load = record_type_find(rec->type)) load(rec, payload);
    return s32((u32(rec->size) + 0xf) & ~0xfu) + 0x20;
}

// @gow1 001cd738
s32 record_dispatch_bare(LevelFile* l, RecordHeader* rec) {
    return record_dispatch(l, rec, reinterpret_cast<u8*>(rec) + 0x20);
}

// @gow1 001cd748
void level_file_feed(LevelFile* l) {
    const bool idle = media::file_poll_read(&l->file);
    if (s32(g_types.pending) != 0) {
        if (!idle) return;
        ring_commit(g_types.scratch, g_types.pending);
        l->file_left = s32(l->file_left) - s32(g_types.pending);
        g_types.pending = 0;
    }
    RingBuffer* sb = g_types.scratch;
    const s32 left = l->file_left;
    s32 room = s32(sb->size) - s32(sb->count);
    const s32 to_end = s32(sb->size) - s32(sb->write);
    if (room > to_end) room = to_end;
    s32 n = left < room ? left : room;
    if (left > 0x3fff) {
        n = n / 0x4000 * 0x4000;
    } else if (room <= 0x3fff) {
        return;
    }
    if (n > 0x20000) n = 0x20000;
    if (n <= 0) return;
    g_types.pending = n;
    media::file_read(&l->file, sb->data.get() + s32(sb->write), u32(n));
}

void read_header(RingBuffer* sb, RecordHeader* rec) {
    ring_read(sb, 0x20, rec);
    auto* raw = reinterpret_cast<u8*>(rec);
    u16 type, flags;
    u32 size;
    std::memcpy(&type, raw, 2);
    std::memcpy(&flags, raw + 2, 2);
    std::memcpy(&size, raw + 4, 4);
    type = swap16(type);
    flags = swap16(flags);
    size = swap32(size);
    std::memcpy(raw, &type, 2);
    std::memcpy(raw + 2, &flags, 2);
    std::memcpy(raw + 4, &size, 4);
}

}

// @gow1 001ce0a0 @gow1 001cd8d4
void level_file_construct(LevelFile* l) {
    media::file_construct(&l->file);
    for (char& c : l->rec.name) c = 0;
    l->rec.type = 0xffff;
    l->rec.flags = 0xffff;
    l->rec.size = 0;
    l->flags = 0x10000210;
    l->state = 0;
    l->big = nullptr;
    l->big_cursor = nullptr;
    l->big_left = 0;
    l->file_left = 0;
    l->file_size = 0;
    l->level = nullptr;
    l->last_level = nullptr;
}

// @gow1 001ce714
bool level_file_start(LevelFile* l, const char* name, u32 flags) {
    std::strcpy(g_types.level_name, name);
    l->big_cursor = nullptr;
    l->big = nullptr;
    l->level = nullptr;
    l->last_level = nullptr;
    ObjClass* w = world();
    g_types.pending = 0;
    g_types.hold = 0;
    g_types.material_loaded = 0;
    if (w) l->level = ptr<ObjClass>(w->vt->slot_48(w));
    if (l->level) level_push(l->level);
    RingBuffer* sb = g_types.scratch;
    sb->write = 0;
    sb->count = 0;
    sb->read = 0;
    l->state = 1;
    l->flags = flags;
    const bool opened = media::file_open_asset(&l->file, name, flags);
    if (!(flags & media::kFileSync)) return true;
    if (!opened) {
        l->file_size = 0;
    } else {
        l->file_size = s32(l->file.size);
        if (s32(l->file_size) != 0) {
            l->file_left = s32(l->file_size);
            while (level_file_pump(l)) sound_banks_service();
            return true;
        }
    }
    media::file_close(&l->file);
    return false;
}

// @gow1 001cdfb8
void level_file_abort(LevelFile* l) {
    g_006d03e4 = 0x10;
    g_006d03e8 = 0;
    media::file_close(&l->file);
    if (l->level) {
        ObjClass* w = world();
        w->vt->slot_44(w);
    }
    if (l->last_level) {
        ObjClass* w = world();
        w->vt->slot_44(w);
    }
    l->last_level = nullptr;
    l->big_cursor = nullptr;
    l->big = nullptr;
    l->level = nullptr;
    g_types.material_loaded = 0;
    g_types.pending = 0;
    g_types.hold = 0;
}

// @gow1 001ce18c
bool level_file_pump(LevelFile* l) {
    if (u32(g_types.stop)) return true;
    if (l->level) {
        ObjClass* w = world();
        w->vt->slot_44(w);
    }
    ObjClass* cur = world_level(world());
    const u64 deadline = ps2clock::cycles() + 0x781ec;
    RecordHeader* rec = &l->rec;
    bool done = false;
    bool starved = false;
    for (;;) {
        const u32 state = l->state;
        bool step = false;
        if (state == 1 || state == 2) {
            bool reading = state == 2;
            if (state == 1 && media::file_poll_open(&l->file)) {
                const s32 size = l->file.size;
                l->file_left = size;
                l->state = 2;
                l->file_size = size;
                reading = true;
            }
            if (reading) {
                step = true;
                level_file_feed(l);
                if (l->big) {
                    mem::free(l->big);
                    l->big = nullptr;
                }
                RingBuffer* sb = g_types.scratch;
                if (s32(sb->count) <= 0x1f) {
                    starved = true;
                } else {
                    read_header(sb, rec);
                    const s32 padded = s32((u32(rec->size) + 0xf) & ~0xfu);
                    if (u32(rec->type) == 0x18 || padded == 0) {
                        record_dispatch_bare(l, rec);
                    } else if (s32(sb->count) >= padded && s32(sb->read) + padded <= s32(sb->size)) {
                        u8* p = ring_take(sb, padded);
                        record_swap_payload(rec, p);
                        record_dispatch(l, rec, p);
                    } else {
                        l->big_left = padded;
                        u8* b;
                        if (rec->name[0] == '~')
                            b = static_cast<u8*>(mem::heap_alloc(mem::g_heaps.bp.get(), u32(padded) & ~0xfu, 0x80));
                        else
                            b = static_cast<u8*>(mem::heap_alloc_top(mem::heap_current(), u32(padded) & ~0xfu, 0x40));
                        if (rec->name[0] == '~' && mem::bp_watch_on()) {
                            sdk::MspaceStats st;
                            sdk::mspace_stats(mem::g_bp_mspace, &st);
                            std::fprintf(stderr, "bpheap: gather '%.24s' %d at %08x: used %u free %u largest %u\n", rec->name,
                                         padded, addr_of(b), st.used_bytes, st.free_bytes, st.largest_free);
                            if (!b) mem::bp_watch_dump("gather buffer did not fit");
                        }
                        l->big = b;
                        l->big_cursor = b;
                        rec->flags = u16(u16(rec->flags) | kRecordOwnBuffer);
                        l->state = 3;
                    }
                    ObjClass* now = world_level(world());
                    if (cur != now) {
                        cur = now;
                        l->last_level = now;
                    }
                }
            }
        } else if (state == 3) {
            step = true;
            level_file_feed(l);
            RingBuffer* sb = g_types.scratch;
            s32 n = sb->count;
            if (n == 0) {
                starved = true;
            } else {
                if (n > s32(l->big_left)) n = l->big_left;
                ring_read(sb, n, l->big_cursor.get());
                l->big_cursor = l->big_cursor.get() + n;
                l->big_left = s32(l->big_left) - n;
                if (s32(l->big_left) == 0) {
                    record_swap_payload(rec, l->big.get());
                    record_dispatch(l, rec, l->big.get());
                    const u32 rf = rec->flags;
                    if ((rf & kRecordOwnBuffer) && !(rf & kRecordKeep)) {
                        if (!u32(g_types.stop)) {
                            mem::free(l->big);
                            l->big = nullptr;
                        }
                    } else {
                        l->big = nullptr;
                    }
                    l->state = 2;
                }
            }
        }
        if (step) {
            done = s32(l->file_left) <= 0 && s32(g_types.scratch->count) == 0 && u32(l->state) != 3 &&
                   !u32(g_types.stop);
        }
        if (u32(g_types.hold)) continue;
        if (deadline > ps2clock::cycles() && !starved && !u32(g_types.stop)) continue;
        break;
    }
    if (done) {
        if (l->big) {
            mem::free(l->big);
            l->big = nullptr;
        }
        media::file_close(&l->file);
        l->state = 0;
        return false;
    }
    if (l->level) level_push(l->level);
    return true;
}

}
