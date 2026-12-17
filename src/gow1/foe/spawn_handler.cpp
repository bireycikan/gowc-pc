#include "gow1/foe/spawn_handler.h"

#include <cstdlib>

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/script_vm.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/script_entities.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_00535134;
}

namespace gowc::game {
struct LevelScriptObj;
void handler_on_run(LevelScriptObj* o);
}

namespace gowc::foe {

using game::LevelScriptObj;
using game::ScriptParam;

namespace {

u32 param(LevelScriptObj* h, u32 i, u32 kind) {
    ScriptParam& p = reinterpret_cast<ScriptParam*>(h + 1)[i];
    if (s32(p.code) != -1) {
        game::g_script_variables.eval_obj = reinterpret_cast<game::ScriptObj*>(h);
        p.value = engine::script_eval(&h->code, u32(h->code) + u32(s32(p.code)), kind);
    }
    return u32(p.value);
}

be<s32>& spawn_count(LevelScriptObj* h) { return *reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(h) + 0xf8); }

void params_rest(LevelScriptObj* h, be<u16>* params) {
    params[3] = u16(param(h, 7, engine::kScriptInt));   // 0xe0
    params[1] = u16(param(h, 5, engine::kScriptInt));   // 0xd0
    params[2] = u16(param(h, 6, engine::kScriptInt));   // 0xd8
    params[4] = u16(param(h, 8, engine::kScriptInt));   // 0xe8
    params[5] = 0xffff;
    const char* patrol = ptr<const char>(param(h, 9, engine::kScriptString));   // 0xf0
    if (patrol && sdk::strnicmp(patrol, "patrol", 6) == 0)
        params[5] = u16(std::strtoul(patrol + 6, nullptr, 10));
    params[6] = 0xffff;
    reinterpret_cast<u8*>(&params[7])[0] = 1;
}

}

// @gow1 0001ab00
LevelScriptObj* spawn_handler_find(const char* name, engine::ObjClass* level) {
    game::VisitedRecord* r = game::visited_record_of(level);
    const u16 count = r->handler_count;
    if (count == 0) return nullptr;
    bep<LevelScriptObj>* hs = r->handlers.get();
    for (u32 i = 0; i != count; ++i) {
        LevelScriptObj* h = hs[i].get();
        if (h && sdk::stricmp(h->name.get(), name) == 0) return h;
    }
    return nullptr;
}

// @gow1 0001dfe8
void spawn_handler_params(LevelScriptObj* h, be<u16>* params) {
    const s16 entry = s16(param(h, 4, engine::kScriptInt));   // 0xc8
    params[0] = u16(entry);
    if (entry <= 0) return;
    params_rest(h, params);
}

// @gow1 000255fc
engine::Instance* spawn_handler_spawn(LevelScriptObj* h, be<u16>* params, const engine::Mat4* at) {
    be<u16> own[8];
    if (!params) {
        const s32 limit = s32(param(h, 0, engine::kScriptInt));   // 0xa8
        const s32 made = spawn_count(h);
        if (limit != 0 && made >= limit) return nullptr;
        spawn_count(h) = made + 1;
        const s16 entry = s16(param(h, 4, engine::kScriptInt));
        own[0] = u16(entry);
        if (entry <= 0) return nullptr;
        params_rest(h, own);
        params = own;
    }
    game::handler_on_run(h);
    const u16 id = h->id;
    game::SavedSpawn rec;
    saved_spawn_construct(&rec, id, at, params, u16(game::script_listener_id(reinterpret_cast<game::ScriptObj*>(h))));
    engine::Instance* in = game::saved_spawn_respawn(&rec, h, nullptr, nullptr);
    rec.vt = &game::g_saved_spawn_vt;
    rec.vt = &game::g_saved_obj_vt;
    return in;
}

// @gow1 0015aa74
s32 instance_available_named(const char* name) {
    auto* def = static_cast<const engine::ObjDef*>(engine::find_named(name));
    if (!def) return 0;
    return engine::instance_cache_available(def);
}

// @gow1 00021500
s32 spawn_handler_ready(LevelScriptObj* h) {
    const s32 limit = s32(param(h, 0, engine::kScriptInt));
    if (!(s32(spawn_count(h)) < limit)) return 0;
    const s32 entry = s32(param(h, 4, engine::kScriptInt));
    auto* t = reinterpret_cast<u8*>(vfs::template_instance(g_00535134.get(), entry, true));
    if (!t) return 0;
    const u32 rec = *reinterpret_cast<be<u32>*>(t + 0x14);
    if (!rec) return 0;
    return instance_available_named(ptr<const char>(u32(*ptr<be<u32>>(rec + 8))));
}

// @gow1 0001e25c
s32 spawn_handler_count_reached(LevelScriptObj* h) {
    const s32 want = s32(param(h, 1, engine::kScriptInt));   // 0xb0
    if (want == -1) return 0;
    return want <= s32(*reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(h) + 0xfc)) ? 1 : 0;
}

}
