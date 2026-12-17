#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/game/script_entities.h"
#include "gow2/game/level_system2.h"
#include "sdk/libc.h"

#include <cstdio>
#include <cstdlib>

extern "C" {
extern gowc::be<gowc::u32> g_00572178;
extern gowc::be<gowc::u32> g_005752c0;
extern gowc::be<gowc::u32> g_00575190;
extern gowc::be<gowc::u32> g_00575194;
extern gowc::u8 g_00543398[0xa4];        // +0x50
extern gowc::u8 g_0057524c[0x5c];
}

namespace gowc::game {

const char* handler_level_name2(u32 obj);                         // 0x1f850
void player_place_at2(u32 obj, const char* volume);               // 0x297b0
void script_movie_cancel2();                                      // 0x18030
s32 level_slot_find2(const char* name);                           // 0x40d44
s32 level_load_pair2(const char* a, const char* b, s32 arg);      // 0x3f684
void level_slot_switch2(s32 slot);                                // 0x41b54

namespace {
be<s32>& slot_to_enter() { return *reinterpret_cast<be<s32>*>(g_00543398 + 0x50); }
LevelSlot2* slot(s32 i) { return level_system2().levels[i].get(); }
u32 param_eval(u32 o, u32 off) {
    auto& code = *ptr<be<s32>>(o + off);
    if (s32(code) != -1) {
        g_00572178 = o;
        auto* block = ptr<be<u32>>(o + 0x60);
        *ptr<be<u32>>(o + off + 4) = engine::script_eval(block, u32(*block) + u32(s32(code)), engine::kScriptString);
    }
    return u32(*ptr<be<u32>>(o + off + 4));
}
}

// @gow2 0001f8e8
// @lib gow2 00373190 stricmp
void level_load_next2(const char* lv) {
    const char* here = nullptr;
    if (const u32 o = u32(g_00572178)) {
        here = handler_level_name2(o);
        if (sdk::stricmp(lv, here) == 0) return;
    } else {
        LevelSlot2* s = slot(0);
        engine::ObjClass* l = s->level.get();
        if (!l || !(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(l) + 8)) & 4)) {
            s = slot(1);
            l = s->level.get();
            if (l && !(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(l) + 8)) & 4)) l = nullptr;
        }
        if (l && (u32(s->flags) & kSlot2Loading)) here = s->name;
    }
    script_movie_cancel2();
    slot_to_enter() = 1 - level_slot_find2(here);
    g_00575190 = 0u;
    g_005752c0 = 0u;
    const s32 loaded = level_load_pair2(lv, here, 1);
    if (std::getenv("GOWC_LVLLOG"))   // PC: test aid
        std::fprintf(stderr, "lvlfn 4: level %s here %s enter slot %d load %d\n", lv, here ? here : "-",
                     s32(slot_to_enter()), loaded);
    if (loaded == 0) return;
    if (u32(slot(level_slot_find2(lv))->flags) & kSlot2Started) g_005752c0 = 1u;
}

// @gow2 0001fb60
u32 handler_find2(const char* name, const char* level) {
    ListHead* list = reinterpret_cast<ListHead*>(g_0057524c + 0x28);
    for (ListHead* n = list->next.get(); n != list; n = n->next.get()) {
        const u32 o = *ptr<be<u32>>(addr_of(n) + 8);
        if (level && sdk::stricmp(handler_level_name2(o), level) != 0) continue;
        if (!name || sdk::stricmp(ptr<const char>(*ptr<be<u32>>(o + 0x58)), name) == 0) return o;
    }
    return 0;
}

// @gow2 00025ecc
u32 level_entry_find2(const char* from, const char* to) {
    u32 start = 0;
    ListHead* list = reinterpret_cast<ListHead*>(g_0057524c + 0x28);
    for (ListHead* n = list->next.get(); n != list; n = n->next.get()) {
        const u32 o = *ptr<be<u32>>(addr_of(n) + 8);
        if (sdk::stricmp(handler_level_name2(o), to) != 0) continue;
        const u16 kind = *ptr<be<u16>>(o + 0x4c);
        if (kind == 1) {
            if (!start) start = o;
        } else if (kind == 2) {
            const u32 name = param_eval(o, 0xa0);
            if (name && sdk::stricmp(from, ptr<const char>(name)) == 0) return o;
        }
    }
    return start;
}

// @gow2 0002c224
void level_swap_request_run2() {
    const s32 to_slot = slot_to_enter();
    if (std::getenv("GOWC_LVLLOG"))   // PC: test aid
        std::fprintf(stderr, "level swap request: slot %d active %u enter %u flags %x %x\n", to_slot,
                     u32(g_005752c0), u32(g_00575190), u32(slot(0)->flags), u32(slot(1)->flags));
    if (to_slot >= 0 && u32(g_005752c0) != 0 && u32(g_00575190) != 0) {
        LevelSlot2* from = (u32(slot(1 - to_slot)->flags) & kSlot2Loading) ? slot(1 - to_slot) : nullptr;
        LevelSlot2* to = (u32(slot(to_slot)->flags) & kSlot2Loading) ? slot(to_slot) : nullptr;
        if (from && to) {
            level_slot_switch2(to_slot);
            const u32 o = level_entry_find2(from->name, to->name);
            if (std::getenv("GOWC_LVLLOG"))   // PC: test aid
                std::fprintf(stderr, "level swap: %s -> %s entry %s\n", from->name, to->name,
                             o ? ptr<LevelScriptObj>(o)->name.get() : "-");
            if (o) player_place_at2(o, ptr<const char>(param_eval(o, 0xa8)));
            g_00575190 = 0u;
            slot_to_enter() = -1;
            g_005752c0 = 0u;
        }
    }
    g_00575194 = 0u;
}

}
