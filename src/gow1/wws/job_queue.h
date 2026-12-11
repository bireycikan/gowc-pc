#pragma once
#include "gowc/types.h"

namespace gowc::ps3 {
struct CellSpurs;
struct CellSpursExceptionInfo;
}

namespace gowc::wws {

struct ListLock {
    be<u16> head, tail;
    be<u16> owner[6];       // 0x04..0x0e
};
GOWC_SIZE(ListLock, 16);

struct alignas(128) SharedBlock {
    be<u32> policy_module;  // 0x00
    be<u32> policy_size;    // 0x04
    be<u32> state;          // 0x08
    be<u32> count;          // 0x0c
    be<u32> list_word[4];   // 0x10
    be<u32> list_last[4];   // 0x20
    be<u32> list_buffer[4]; // 0x30
    ListLock lock[4];       // 0x40
};
GOWC_SIZE(SharedBlock, 0x80);

struct JobQueue;
struct JobBuffer {
    be<u32> base;           // 0x00
    be<u32> entries;        // 0x04
    be<u32> read;           // 0x08
    bep<JobQueue> queue;    // 0x0c
    be<s32> list;           // 0x10
};
GOWC_SIZE(JobBuffer, 0x14);

struct JobQueue {
    bep<SharedBlock> shared;   // 0x00
    bep<ps3::CellSpurs> spurs; // 0x04
    be<u32> workload;          // 0x08
    be<s32> max_contention;    // 0x0c
    char name[16];             // 0x10
    JobBuffer buffer;          // 0x20
};

struct ConcurrentBuffer {
    be<u32> base;           // 0x00
    be<u32> entries;        // 0x04
    bep<JobQueue> queue;    // 0x08
    be<s32> list;           // 0x0c
};
GOWC_SIZE(ConcurrentBuffer, 0x10);

struct ListMarker {
    be<u16> index;          // 0x00
    u8 _02[2];
    bep<JobQueue> queue;    // 0x04
};
GOWC_SIZE(ListMarker, 8);

struct JobBinary {
    bep<be<u32>> header;    // 0x00
    be<u32> size;           // 0x04
};
GOWC_SIZE(JobBinary, 8);

inline u64 header_id(const be<u32>* h) {
    const u64 hi = (u64(u32(h[0]) & 0x1fffe00) << 7) | ((u32(h[1]) >> 9) & 0xffff);
    const u64 lo = (u64(u32(h[2]) & 0x1fffe00) << 7) | ((u32(h[3]) >> 9) & 0xffff);
    return hi << 32 | lo;
}

inline u32 ila_opcode(u32 insn) { return insn & 0xfe0001ff; }

inline bool is_module_guid(const be<u32>* h) {
    for (u32 i = 0; i < 4; ++i)
        if (ila_opcode(h[i]) != (0x42000002u | i << 7)) return false;
    return true;
}

struct TextLine {
    char text[0x100];   // 0x000
    bep<char> cursor;   // 0x100
};

struct AuditManager;

void line_put(TextLine* l, char c);
void line_spaces(TextLine* l, u32 n);
void line_print(TextLine* l);
u32 line_printf(TextLine* l, const char* fmt, ...);

void queue_construct(JobQueue* q, SharedBlock* shared, const char* name);
void queue_init_with_buffer(JobQueue* q, SharedBlock* shared, u32 bytes, const char* name);
void buffer_construct(JobBuffer* b, void* base, u32 bytes);
void buffer_clear(JobBuffer* b);
void attach_buffer(JobQueue* q, u32 list, JobBuffer* b);
void reset_lock(JobQueue* q, u32 list);
u16 list_raise_head(JobQueue* q, u32 list, u32 n);
u32 list_end(JobQueue* q, u32 list);
u16 list_completed(JobQueue* q, u32 list);
bool list_reached(JobQueue* q, u32 list, u32 index);
void list_skip_pending(JobQueue* q, u32 list);
bool list_done(JobQueue* q, u32 list);
void list_wait_done(JobQueue* q, u32 list);
bool queue_idle(JobQueue* q);
void queue_wait_idle(JobQueue* q);
void cbuffer_bind(ConcurrentBuffer* b, JobQueue* q, s32 list);
void cbuffer_detach(ConcurrentBuffer* b);
void buffer_detach(JobBuffer* b);
u32 buffer_push_end(JobBuffer* b);
void cbuffer_construct(ConcurrentBuffer* b, u32 base, u32 bytes);
void cbuffer_clear(ConcurrentBuffer* b);
void wws_printf(const char* fmt, ...);
bool binary_name_for_id(u64 id, char* out, u32 n);
void exception_handler(ps3::CellSpurs* spurs, const ps3::CellSpursExceptionInfo* info, u32 id,
                       void* arg);
u32 audit_buffer_address(const AuditManager* m);
void job_list_disassemble(JobQueue* q, u32 flags);
void job_list_wait(JobQueue* q);
u32 job_list_reserve(JobQueue* q, u32 n);
void cqueue_init_with_buffer(JobQueue* q, SharedBlock* shared, u32 bytes, const char* name);
void audit_register_queue(AuditManager* m, JobQueue* q);

}
