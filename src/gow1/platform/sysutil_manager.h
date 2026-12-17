#pragma once
#include "gowc/types.h"

namespace gowc::platform {

struct SysutilBase;
struct SysutilBaseVt {
    void (*dtor)(SysutilBase* self);      // 0x00
    void (*destroy)(SysutilBase* self);   // 0x04
};

struct SysutilBase {
    bep<const SysutilBaseVt> vt;   // 0x00
    u8 exit_requested;             // 0x04
    u8 _05;                        // 0x05
    u8 pads_intercepted;           // 0x06
    u8 _07;                        // 0x07
    u8 _08;                        // 0x08
    be<u32> _0c, _10;              // 0x0c
    u8 _14, _15;                   // 0x14
};

struct SysutilManager : SysutilBase {
    be<u32> _18, _1c;              // 0x18
    bep<void> np_pool;             // 0x20
    be<u32> _24;
    be<u32> container;             // 0x28
    be<u32> container_used;        // 0x2c
};
GOWC_SIZE(SysutilManager, 0x30);

extern bep<SysutilBase> g_sysutil;          // 0x5626c8
extern be<u64> g_last_system_event;         // 0x52ae08

void sysutil_base_construct(SysutilBase* s);      // 0x10292c
void sysutil_poll(SysutilBase* s);                // 0x102c7c
void sysutil_manager_construct(SysutilManager* s);   // 0x1033f0
void* sysutil_container_alloc(SysutilManager* s, u32 size);   // 0x102b88
void sysutil_container_free(SysutilManager* s, void* p);      // 0x102c0c

}
