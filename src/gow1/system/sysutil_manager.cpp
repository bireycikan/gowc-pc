#include "gow1/system/sysutil_manager.h"

#include <initializer_list>

#include "gow1/core/log.h"
#include "gow1/mem/heap.h"
#include "sdk/libc/libc.h"
#include "sdk/ps3_api.h"

namespace gowc::platform {

bep<SysutilBase> g_sysutil;     // @gow1 005626c8 @gow2 006b8720
be<u64> g_last_system_event;    // @gow1 0052ae08 @gow2 0056b288

// @gow1 00102b3c @gow2 001939dc
static void sysutil_base_dtor(SysutilBase* s);
// @gow1 00102b0c @gow2 001939ac
static void sysutil_base_destroy(SysutilBase* s) {
    sysutil_base_dtor(s);
    mem::free_checked(s);
}
static const SysutilBaseVt g_sysutil_base_vt = {sysutil_base_dtor, sysutil_base_destroy};   // @gow1 004d39b0 @gow2 005133a0
static void sysutil_base_dtor(SysutilBase* s) { s->vt = &g_sysutil_base_vt; }
// @gow1 00102b48 @gow2 001939e8
static void sysutil_base_dtor2(SysutilBase* s) { s->vt = &g_sysutil_base_vt; }

// @gow1 0010292c @gow2 001937cc @gow1 00102970 @gow2 00193810
void sysutil_base_construct(SysutilBase* s) {
    s->vt = &g_sysutil_base_vt;
    s->_08 = 0;
    g_sysutil = s;
    s->_14 = 0;
    s->_15 = 1;
    s->exit_requested = 0;
    s->_05 = 1;
    s->pads_intercepted = 0;
    s->_07 = 1;
    s->_0c = 0;
    s->_10 = 0;
}

// @gow1 00102c7c @gow2 0019494c
void sysutil_poll(SysutilBase*) {
    cellSysutilCheckCallback();
    CellPadInfo2 info;
    if (cellPadGetInfo2(&info) != 0) {
        core::game_log("Error : cellPadGetPadInfo - PS3Main.cpp\n");
        return;
    }
    g_sysutil->pads_intercepted = (u32(info.system_info) & 1) ? 1 : 0;
}

// @gow1 00102d0c @gow2 001949dc
static void system_event(u64 status, u64, void*) {
    core::game_log("system notification: %d\n", s32(status));
    if (status == 0x121 || status == 0x122) {
        g_last_system_event = status;
    } else if (status == 0x101) {
        g_last_system_event = status;
        g_sysutil->exit_requested = 1;
    }
}

// @gow1 00102dc0 @gow2 00194a90
static void load_modules() {
    for (u16 id : {u16(0x11), u16(0xe), u16(0xa), u16(0x10), u16(0x17), u16(9), u16(0x16), u16(0xf035), u16(0x24)})
        cellSysmoduleLoadModule(id);
}

static void sysutil_manager_shutdown(SysutilManager* s) {
    sys_memory_container_destroy(s->container);
    sceNpTerm();
    sdk::free(s->np_pool.get());
    sysutil_base_dtor2(s);
}
// @gow1 00103220 @gow2 00194ef0 @gow1 0010332c @gow2 00194ffc
static void sysutil_manager_dtor(SysutilBase* s);
// @gow1 00103388 @gow2 00195058
static void sysutil_manager_destroy(SysutilBase* s);
static const SysutilBaseVt g_sysutil_manager_vt = {sysutil_manager_dtor, sysutil_manager_destroy};   // @gow1 004d39c0 @gow2 005133b0
static void sysutil_manager_dtor(SysutilBase* s) {
    s->vt = &g_sysutil_manager_vt;
    sysutil_manager_shutdown(static_cast<SysutilManager*>(s));
}
static void sysutil_manager_destroy(SysutilBase* s) {
    sysutil_manager_dtor(s);
    mem::free_checked(s);
}

// @gow1 001033f0 @gow2 001950c0 @gow1 0010327c @gow2 00194f4c
void sysutil_manager_construct(SysutilManager* s) {
    sysutil_base_construct(s);
    s->vt = &g_sysutil_manager_vt;
    s->container = 0xffffffffu;
    s->container_used = 0;
    s->_18 = 0;
    s->_1c = 0;
    s->np_pool = nullptr;
    cellSysutilRegisterCallback(0, system_event, nullptr);
    load_modules();
    s->np_pool = sdk::malloc(0x20000);
    sceNpInit(0x20000, s->np_pool.get());
    sys_memory_container_create(&s->container, 0x100000);
}

// @gow1 00102b88 @gow2 00194858
void* sysutil_container_alloc(SysutilManager* s, u32 size) {
    if (u32(s->container_used) != 0) return nullptr;
    be<u32> addr;
    if (sys_memory_allocate_from_container((size + 0xfffff) & 0xfff00000u, s->container, 0x400, &addr) != 0)
        return nullptr;
    s->container_used = u32(s->container_used) + 1;
    return ptr<void>(addr);
}

// @gow1 00102c0c @gow2 001948dc
void sysutil_container_free(SysutilManager* s, void* p) {
    s->container_used = u32(s->container_used) - 1;
    sys_memory_free(addr_of(p));
}

// @gow1 001029b4 @gow2 00193854
void os_set_language(SysutilBase* s, u32 lang) {
    s->_0c = lang;
    s->_08 = 1;
}
// @gow1 001029c4 @gow2 00193864 @gow2 00491bb0 @gow2 004ad3f0
u32 os_word_10(SysutilBase* s) { return s->_10; }

// @gow1 001029cc @gow2 0019386c
const char* language_name(u32 lang) {
    switch (lang) {
    case 1: return "JAPANESE";
    case 2: return "FRENCH";
    case 3: return "GERMAN";
    case 4: return "ITALIAN";
    case 5: return "PORTUGUESE";
    case 6: return "SPANISH";
    case 7: return "DUTCH";
    default: return "ENGLISH";
    }
}

// @gow1 00102a54 @gow2 001938f4
const char* region_name(s32 region) {
    if (region == 1) return "JAPAN";
    if (region == 2) return "EUROPE";
    if (region == 0) return "USA";
    return "US";
}

// @gow1 00102a9c @gow2 0019393c
u8 os_byte_07(SysutilBase* s) { return s->_07; }
// @gow1 00102aa4 @gow2 00193944
void os_set_byte_07(SysutilBase* s, u8 v) { s->_07 = v; }
// @gow1 00102aac @gow2 0019394c
void os_set_release_mode(SysutilBase* s) {
    s->_15 = 0;
    s->_14 = 1;
}
// @gow1 00102ac0 @gow2 00193960
void os_set_develop_mode(SysutilBase* s) {
    if (s->_14) {
        core::game_log("CBaseOsContext: can't switch to develop mode if running in release mode!\n");
        return;
    }
    s->_15 = 1;
}

// @gow1 00102b58 @gow2 00194828
u32 container_lend(SysutilManager* s) {
    const u32 id = s->container;
    s->container_used = u32(s->container_used) + 1;
    return id;
}
// @gow1 00102b70 @gow2 00194840
void container_return(SysutilManager* s) { s->container_used = u32(s->container_used) - 1; }
// @gow1 00102b80 @gow2 00194850
u32 container_size(SysutilManager*) { return 0x100000; }

// @gow1 0010306c @gow2 00194d3c
void np_restart(SysutilManager* s) {
    sceNpTerm();
    sceNpInit(0x20000, s->np_pool.get());
}

// @gow1 001030ac @gow2 00194d7c
u32 os_language(SysutilBase* s) {
    if (s->_08) return s->_0c;
    s->_08 = 1;
    be<s32> v = 0;
    if (cellSysutilGetSystemParamInt(0x111, &v) != 0) {
        s->_0c = 0;
        return s->_0c;
    }
    u32 lang = 0;
    switch (s32(v)) {
    case 0: lang = 1; break;
    case 2: lang = 2; break;
    case 4: lang = 3; break;
    case 5: lang = 4; break;
    case 7: lang = 5; break;
    case 3: lang = 6; break;
    case 6: lang = 7; break;
    default: lang = 0; break;
    }
    s->_0c = lang;
    return s->_0c;
}

// @gow1 001031bc @gow2 00194e8c
bool enter_is_circle() {
    be<s32> v = 0;
    if (cellSysutilGetSystemParamInt(0x112, &v) != 0) return false;
    return s32(v) != 1;
}

}
