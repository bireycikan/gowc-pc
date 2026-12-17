#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/game/level_system.h"
#include "gow1/game/script_entities.h"
#include "sdk/libc.h"

namespace gowc::game {

extern be<s32> g_pandora_00505028;   // 0x505028

const char* handler_level_name(LevelScriptObj* o);                // 0x1f7ec
void player_place_at(LevelScriptObj* o, const char* volume);      // 0x282a8
void level_deactivate(engine::ObjClass* level);                   // 0x35384

namespace {
constexpr u16 kHandlerStart = 1;
constexpr u16 kHandlerEntry = 2;
ScriptParam& handler_param(LevelScriptObj* o, int i) { return reinterpret_cast<ScriptParam*>(o + 1)[i]; }
u32 handler_param_eval(LevelScriptObj* o, int i) {
    ScriptParam& p = handler_param(o, i);
    if (s32(p.code) != -1) {
        g_script_variables.eval_obj = reinterpret_cast<ScriptObj*>(o);
        p.value = engine::script_eval(&o->code, u32(o->code) + u32(s32(p.code)), engine::kScriptString);
    }
    return u32(p.value);
}
}

// @gow1 000243d4
LevelScriptObj* level_entry_find(const char* from, const char* to) {
    LevelScriptObj* start = nullptr;
    ListHead& list = g_script_entity_lists.list_539518;
    for (ListHead* n = list.next.get(); n != &list; n = n->next.get()) {
        auto* o = static_cast<LevelScriptObj*>(reinterpret_cast<ValueNode*>(n)->value.get());
        if (sdk::stricmp(handler_level_name(o), to) != 0) continue;
        const u16 kind = o->rec_4c;
        if (kind == kHandlerStart) {
            if (!start) start = o;
        } else if (kind == kHandlerEntry) {
            const u32 name = handler_param_eval(o, 0);
            if (name && sdk::stricmp(from, ptr<const char>(name)) == 0) return o;
        }
    }
    return start;
}

// @gow1 00037bb4
void level_slots_swap(s32 slot) {
    LevelSystem& ls = g_level_system;
    const s32 other = 1 - slot;
    LevelSlot* from = ls.levels[other].get();
    LevelSlot* to = ls.levels[slot].get();
    bool athn06c = false;
    if (sdk::stricmp(from->name, "athn07") == 0) athn06c = sdk::stricmp(to->name, "athn06c") == 0;
    engine::ObjClass* old_level = from->level.get();
    bool left = false;
    if (u16(old_level->hdr.state) & engine::kObjStateActive) {
        level_slot_leave(other);
        level_deactivate(old_level);
        left = true;
    }
    engine::ObjClass* level = ls.levels[slot]->level.get();
    if (!(u16(level->hdr.state) & engine::kObjStateActive)) {
        level_activate(level);
        if (athn06c && (u16(level->hdr.state) & 0x10)) {
            level->hdr.state = u16(u16(level->hdr.state) & ~0x10u);
            static_cast<engine::ClassRegistry*>(g_006cffd0[0].get())->resume_requested = 1;
        }
    } else if (!left) {
        return;
    }
    level_slot_enter(slot);
}

// @gow1 000290fc
void level_swap_request_run() {
    const s32 slot = g_pandora_00505028;
    ScriptEntityLists& l = g_script_entity_lists;
    if (slot >= 0 && u32(l._d8) != 0 && u32(l._dc) != 0) {
        LevelSystem& ls = g_level_system;
        LevelSlot* from = (u32(ls.levels[1 - slot]->flags) & 1) ? ls.levels[1 - slot].get() : nullptr;
        LevelSlot* to = (u32(ls.levels[slot]->flags) & 1) ? ls.levels[slot].get() : nullptr;
        if (from && to) {
            level_slots_swap(slot);
            if (LevelScriptObj* o = level_entry_find(from->name, to->name)) {
                const u32 volume = handler_param_eval(o, 1);
                player_place_at(o, ptr<const char>(volume));
            }
            l._dc = 0;
            g_pandora_00505028 = -1;
            l._d8 = 0;
        }
    }
    g_script_variables.script_call_request = 0;
}

}
