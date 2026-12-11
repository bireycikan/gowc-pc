#pragma once
#include "gowc/types.h"

namespace gowc::ps3 {

constexpr s32 CELL_SPURS_CORE_ERROR_INVAL = s32(0x80410702), CELL_SPURS_CORE_ERROR_STAT = s32(0x8041070F),
              CELL_SPURS_CORE_ERROR_NULL_POINTER = s32(0x80410711);
constexpr s32 CELL_SPURS_TASK_ERROR_AGAIN = s32(0x80410901), CELL_SPURS_TASK_ERROR_INVAL = s32(0x80410902),
              CELL_SPURS_TASK_ERROR_NOMEM = s32(0x80410904), CELL_SPURS_TASK_ERROR_SRCH = s32(0x80410905),
              CELL_SPURS_TASK_ERROR_NOEXEC = s32(0x80410906), CELL_SPURS_TASK_ERROR_PERM = s32(0x80410909),
              CELL_SPURS_TASK_ERROR_BUSY = s32(0x8041090A), CELL_SPURS_TASK_ERROR_STAT = s32(0x8041090F),
              CELL_SPURS_TASK_ERROR_ALIGN = s32(0x80410910), CELL_SPURS_TASK_ERROR_NULL_POINTER = s32(0x80410911),
              CELL_SPURS_TASK_ERROR_SHUTDOWN = s32(0x80410920);
constexpr s32 CELL_SYNC_ERROR_AGAIN = s32(0x80410101), CELL_SYNC_ERROR_INVAL = s32(0x80410102),
              CELL_SYNC_ERROR_STAT = s32(0x8041010F), CELL_SYNC_ERROR_NULL_POINTER = s32(0x80410111);

enum : u32 {
    CELL_SPURS_EVENT_FLAG_CLEAR_AUTO = 0, CELL_SPURS_EVENT_FLAG_CLEAR_MANUAL = 1,
    CELL_SPURS_EVENT_FLAG_SPU2SPU = 0, CELL_SPURS_EVENT_FLAG_SPU2PPU = 1, CELL_SPURS_EVENT_FLAG_PPU2SPU = 2,
    CELL_SPURS_EVENT_FLAG_ANY2ANY = 3,
    CELL_SPURS_EVENT_FLAG_OR = 0, CELL_SPURS_EVENT_FLAG_AND = 1,
    CELL_SYNC_QUEUE_SPU2SPU = 0, CELL_SYNC_QUEUE_SPU2PPU = 1, CELL_SYNC_QUEUE_PPU2SPU = 2,
    CELL_SYNC_QUEUE_ANY2ANY = 3,
};

struct alignas(128) CellSpurs { u8 opaque[4096]; };
struct alignas(8) CellSpursAttribute { u8 opaque[512]; };
struct alignas(128) CellSpursTaskset { u8 opaque[6400]; };
struct alignas(8) CellSpursTasksetAttribute { u8 opaque[512]; };
struct alignas(128) CellSpursEventFlag { u8 opaque[128]; };
struct alignas(128) CellSyncLFQueue { u8 opaque[128]; };
using CellSpursLFQueue = CellSyncLFQueue;
struct alignas(16) CellSpursTaskArgument { be<u32> u32v[4]; };
struct alignas(16) CellSpursTaskLsPattern { be<u32> u32v[4]; };
GOWC_SIZE(CellSpurs, 4096);
GOWC_SIZE(CellSpursTaskset, 6400);
GOWC_SIZE(CellSpursEventFlag, 128);
GOWC_SIZE(CellSyncLFQueue, 128);
GOWC_SIZE(CellSpursTaskArgument, 16);

struct SpuTask;
struct SpuProgram {
    const char* name;
    u32 ps3_image;
    void (*task_main)(const CellSpursTaskArgument& arg);
};
extern const SpuProgram spu_renderer;
extern const SpuProgram spu_edge_zlib_inflate;

extern "C" {

s32 _cellSpursAttributeInitialize(CellSpursAttribute* attr, u32 revision, u32 sdk_version, u32 n_spus,
                                  s32 spu_priority, s32 ppu_priority, bool exit_if_no_work);
s32 cellSpursAttributeSetNamePrefix(CellSpursAttribute* attr, const char* prefix, u32 size);
s32 cellSpursAttributeEnableSpuPrintfIfAvailable(CellSpursAttribute* attr);
s32 cellSpursAttributeSetSpuThreadGroupType(CellSpursAttribute* attr, s32 type);
s32 cellSpursInitializeWithAttribute(CellSpurs* spurs, const CellSpursAttribute* attr);
s32 cellSpursFinalize(CellSpurs* spurs);

s32 _cellSpursTasksetAttributeInitialize(CellSpursTasksetAttribute* attr, u32 revision, u32 sdk_version,
                                         u64 args, const u8* priority, u32 max_contention);
s32 cellSpursTasksetAttributeSetName(CellSpursTasksetAttribute* attr, const char* name);
s32 cellSpursTasksetAttributeSetTasksetSize(CellSpursTasksetAttribute* attr, u32 size);
s32 cellSpursCreateTasksetWithAttribute(CellSpurs* spurs, CellSpursTaskset* taskset,
                                        const CellSpursTasksetAttribute* attr);
s32 cellSpursShutdownTaskset(CellSpursTaskset* taskset);
s32 cellSpursJoinTaskset(CellSpursTaskset* taskset);
s32 cellSpursCreateTask(CellSpursTaskset* taskset, be<u32>* id, const SpuProgram* elf, const void* context_save,
                        u32 context_size, const CellSpursTaskLsPattern* ls_pattern,
                        const CellSpursTaskArgument* argument);

s32 _cellSpursEventFlagInitialize(CellSpurs* spurs, CellSpursTaskset* taskset, CellSpursEventFlag* flag,
                                  u32 clear_mode, u32 direction);
s32 cellSpursEventFlagAttachLv2EventQueue(CellSpursEventFlag* flag);
s32 cellSpursEventFlagDetachLv2EventQueue(CellSpursEventFlag* flag);
s32 cellSpursEventFlagSet(CellSpursEventFlag* flag, u16 bits);
s32 cellSpursEventFlagClear(CellSpursEventFlag* flag, u16 bits);
s32 cellSpursEventFlagWait(CellSpursEventFlag* flag, be<u16>* mask, u32 mode);
s32 cellSpursEventFlagTryWait(CellSpursEventFlag* flag, be<u16>* mask, u32 mode);

s32 _cellSpursLFQueueInitialize(CellSpursTaskset* taskset, CellSpursLFQueue* queue, void* buffer, u32 size,
                                u32 depth, u32 direction);
s32 cellSpursLFQueueAttachLv2EventQueue(CellSpursLFQueue* queue);
s32 cellSpursLFQueueDetachLv2EventQueue(CellSpursLFQueue* queue);
s32 _cellSpursLFQueuePushBody(CellSpursLFQueue* queue, const void* entry, u32 is_blocking);
s32 _cellSpursLFQueuePopBody(CellSpursLFQueue* queue, void* entry, u32 is_blocking);
s32 cellSyncLFQueueSize(CellSyncLFQueue* queue, be<u32>* size);

struct CellSpursWorkloadInfo {
    be<u64> data;              // 0x00
    u8 priority[8];            // 0x08
    be<u32> policy_module;     // 0x10
    be<u32> policy_size;       // 0x14
    be<u32> name_class;        // 0x18
    be<u32> name_instance;     // 0x1c
    u8 contention;             // 0x20
    u8 min_contention;         // 0x21
    u8 max_contention;         // 0x22
    u8 ready_count;            // 0x23
    u8 _24[4];
};
GOWC_SIZE(CellSpursWorkloadInfo, 0x28);
s32 cellSpursSetPriorities(CellSpurs* spurs, u32 wid, const u8* priorities);
s32 cellSpursGetWorkloadInfo(CellSpurs* spurs, u32 wid, CellSpursWorkloadInfo* info);
s32 cellSpursReadyCountStore(CellSpurs* spurs, u32 wid, u32 value);

constexpr s32 CELL_SPURS_POLICY_MODULE_ERROR_BUSY = s32(0x8041080A);
struct alignas(8) CellSpursWorkloadAttribute { u8 skip[512]; };
struct CellSpursInfo {
    be<s32> nSpus;                       // 0x00
    be<s32> spuThreadGroupPriority;      // 0x04
    be<s32> ppuThreadPriority;           // 0x08
    u8 exitIfNoWork;                     // 0x0c
    u8 spurs2;                           // 0x0d
    u8 _0e[2];
    be<u32> traceBuffer;                 // 0x10
    u8 _14[4];
    be<u64> traceBufferSize;             // 0x18
    be<u32> traceMode;                   // 0x20
    be<u32> spuThreadGroup;              // 0x24
    be<u32> spuThreads[8];               // 0x28
    be<u64> spursHandlerThread0;         // 0x48
    be<u64> spursHandlerThread1;         // 0x50
    char namePrefix[16];                 // 0x58
    be<u32> namePrefixLength;            // 0x68
    be<u32> deadlineMissCounter;         // 0x6c
    be<u32> deadlineMeetCounter;         // 0x70
    u8 _74[280 - 0x74];
};
GOWC_SIZE(CellSpursInfo, 280);
struct CellSpursExceptionInfo {
    be<u32> spu_thread;   // 0x00
    be<u32> spu_npc;      // 0x04
    be<u32> cause;        // 0x08
    u8 _0c[4];
    be<u64> option;       // 0x10
};
GOWC_SIZE(CellSpursExceptionInfo, 0x18);
using CellSpursExceptionEventHandler = void (*)(CellSpurs* spurs, const CellSpursExceptionInfo* info, u32 id,
                                                void* arg);
s32 cellSpursGetInfo(CellSpurs* spurs, CellSpursInfo* info);
s32 _cellSpursWorkloadAttributeInitialize(CellSpursWorkloadAttribute* attr, u32 revision, u32 sdk_version,
                                          u32 policy_module, u32 size, u64 data, const u8* priority,
                                          u32 min_contention, u32 max_contention);
s32 cellSpursWorkloadAttributeSetName(CellSpursWorkloadAttribute* attr, const char* name_class,
                                      const char* name_instance);
s32 cellSpursAddWorkloadWithAttribute(CellSpurs* spurs, be<u32>* wid, const CellSpursWorkloadAttribute* attr);
s32 cellSpursRequestIdleSpu(CellSpurs* spurs, u32 wid, u32 count);
s32 cellSpursSetExceptionEventHandler(CellSpurs* spurs, u32 wid, CellSpursExceptionEventHandler handler,
                                      void* arg);
s32 cellSpursShutdownWorkload(CellSpurs* spurs, u32 wid);
s32 cellSpursWaitForWorkloadShutdown(CellSpurs* spurs, u32 wid);
s32 cellSpursRemoveWorkload(CellSpurs* spurs, u32 wid);

s32 spu_printf_initialize(s32 prio, void (*handler)(u32 arg));

}

namespace spurs_task {
u32 task_id();
CellSpursTaskset* taskset();
const CellSpursTaskArgument& argument();
[[noreturn]] void exit(s32 code);
bool shutdown_requested();
void yield();
s32 lfqueue_pop(CellSpursLFQueue* queue, void* entry, bool blocking);
s32 lfqueue_push(CellSpursLFQueue* queue, const void* entry, bool blocking);
}

}
