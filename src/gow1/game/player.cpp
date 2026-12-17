#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

#include "gowc/arena.h"
#include "sdk/cxxrt.h"
#include "gow1/engine/touch_slots.h"
#include "gow1/core/behavior_types.h"
#include "gow1/engine/c13_part.h"
#include "gow1/particle/particle_writer.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/coll_query.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/foe/ai_brain.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/foe/actor_util.h"
#include "gow1/game/actor.h"
#include "gow1/game/c4_handle.h"
#include "engine/game/watched_xform.h"
#include "engine/game/hero_water_fx.h"
#include "gow1/game/player.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/creature_group_link.h"
#include "gow1/game/level_system.h"
#include "gow1/game/lightning.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/world_level.h"
#include "gow1/magic/lightning.h"
#include "gow1/magic/medusa_head.h"
#include "gow1/magic/thunderbolt.h"
#include "gow1/game/game_object.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/script_handlers.h"
#include "gow1/render/material.h"
#include "gow1/engine/object.h"
#include "gow1/game/player_aim_b.h"
#include "gow1/magic/berserk_blade.h"
#include "gow1/game/berserk_blade.h"
#include "gow1/magic/raise_dead.h"
#include "gow1/orb/effect_handle.h"
#include "gow1/orb/health_orb.h"
#include "gow1/mem/heap.h"
#include "gow1/rope/creature.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/listener.h"
#include "gow1/foe/fight_grid.h"
#include "gow1/harness/harness_gow1.h"

extern "C" { extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b63c; }
namespace gowc::game { void player_ctl_destruct(PlayerCtl* p); }
namespace gowc::game { void player_ctl_destroy(PlayerCtl* p); }
namespace gowc::game { struct PlayerBrain; void player_brain_destruct(PlayerBrain* b); }
namespace gowc::game { struct PlayerBrain; void player_brain_destroy(PlayerBrain* b); }
namespace gowc::game { struct PlayerCtl; void trophy_stat_raised(PlayerCtl* p, u32 stat, u32 count, u32 b, u32 new_level); void trophy_stat_topped(PlayerCtl* p, u32 stat, u32 count, u32 b); }   // 0xfe614
namespace gowc::game { void brain_base_destroy(gowc::bep<const void>* s); }   // 0x36055c
namespace gowc::game { void brain_base_destruct(gowc::bep<const void>* s); }   // 0x36058c
extern "C" {
}
namespace gowc::game {
void prompt_queue_show(s32 id, f32 time, u32 flag, u32 arg);            // 0xa286c
void prompt_queue_held(s32 id, u32 arg, s32 hint_a, s32 hint_b);        // 0xa27c8
f32 player_health_full(PlayerCtl* p);                                   // 0x72118
}
namespace gowc::engine { struct HfsmState; struct Hfsm; struct HfsmMsg; }
namespace gowc::game { engine::HfsmState* player_s1ec_handle(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg); }   // 0x36865c
namespace gowc::game { engine::HfsmState* player_idle_handle(engine::HfsmState* self, engine::Hfsm* h, engine::HfsmMsg* msg); }   // 0x3683d0
namespace gowc::game { void player_rage_release(PlayerCtl* p); void player_rage_attach(PlayerCtl* p); }   // 0x76f10
namespace gowc::game { void hero_bubbles_frame(f32 step, u32 arg, engine::C13Part* part); }
extern "C" {
extern gowc::be<gowc::u32> g_00563984;
extern gowc::u8 g_00505050[];
extern gowc::u8 g_00539c04[];
extern gowc::u8 g_00539bec[0x4c];
extern gowc::u8 g_0053aaa4[0x294];
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::u8 g_00505120[];
extern gowc::u8 g_0052bbc0[0x2c];                          // +0x28

void game_flow_death();
extern gowc::be<gowc::s32> g_0053b080;
extern gowc::be<gowc::u32> g_0053b084;
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053afa0;
extern gowc::u8 g_006d0754[];
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::be<gowc::u32> g_cam_follow_flags;
extern gowc::be<gowc::u32> g_00539c60;
extern gowc::be<gowc::u32> g_00539c3c;
extern gowc::be<gowc::u32> g_00539c40;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b180;
}

gowc::be<gowc::u32> g_player_obj;   // @gow1 0053ad38
gowc::u8 g_player_block_630[8];    // @gow1 0053ad40
gowc::u8 g_player_block_658[8];    // @gow1 0053ad68
gowc::u8 g_player_placed;   // @gow1 0053ae10

namespace gowc::engine { struct C4Obj; }
namespace gowc::foe {
void scr_ares_sky_first_run(engine::C4Obj* o);   // 0x3605f4
}
namespace gowc::engine {
struct C26Obj;
void c26_obj_play(C26Obj* o, u32 sound);                       // 0x1af2f0
void c26_obj_stop_sound(C26Obj* o, const ObjDef* sound);       // 0x1aea30
void c26_obj_stop(C26Obj* o);                                  // 0x1b04a0
void c26_obj_play_named(C26Obj* o, const char* name);          // 0x1af494
}

namespace gowc::render {
void mat4_mul(engine::Mat4* out, const engine::Mat4* a, const engine::Mat4* b);   // 0x1cbe10
}

namespace gowc::magic {
void rock_statue_break();   // 0xfc1ec
}

namespace gowc::rope {
struct RopeJointSet;
void rope_joint_set_construct(RopeJointSet* s, void* owner);   // 0x7c454
void* creature_alloc();                                         // 0x81618
void creature_set_scale(f32 sc, f32 shadow, Creature* s, u32 flags2);   // 0x83ff8
void creature_apply_template(Creature* s);                               // 0x83cc0
}
extern "C" gowc::be<gowc::u32> g_0053b124;

namespace gowc::engine {
HfsmState* hfsm_state_handle_none(HfsmState*, Hfsm*, HfsmMsg*);
void hfsm_state_exit_none(HfsmState*, HfsmState*, Hfsm*, HfsmMsg*);
}

namespace gowc::game {
u32 script_instance_died(engine::Instance* in);   // 0x203b8

// @gow1 00074774
void player_combat_move(PlayerCtl* p, s32 move, s32 stop) {
    auto* combat = engine::vcall<CombatCtl*>(p->creature.get(), 12);
    if (stop != 0) combat_ctl_stop(combat);
    combat_ctl_set_move(reinterpret_cast<CombatCtl*>(combat), s16(move));
}

void hero_handle_run(engine::C4Obj* o);   // 0x352454

using engine::Hfsm;
using engine::HfsmMsg;
using engine::HfsmState;

struct PlayerStatsTweaks;
extern PlayerStatsTweaks g_player_stats_tweaks;   // 0x53a710
bep<engine::ObjHdr> g_player_handle;            // @gow1 0053ae04

void player_brain_after(PlayerBrain* b, rope::Creature* c);   // 0xd65fc
f32 player_damage_scale(PlayerCtl* p);                         // 0x750a4
namespace {
using VFn = void (*)();
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
u8* stats() { return reinterpret_cast<u8*>(&g_player_stats_tweaks); }
u8* sv(u32 off) { return player_block_at(off); }

extern const VFn k_watched_xform_vt[];

// @gow1 000d909c @gow2-open 003a6b14 @gow2-open 000f15cc
void watched_xform_destroy(WatchedXform* w) {
    *reinterpret_cast<bep<const void>*>(w) = k_watched_xform_vt;
    watched_xform_unregister(w);
    foe::grid_free(w);
}

const VFn k_watched_xform_vt[] = {reinterpret_cast<VFn>(watched_xform_dtor),
                                  reinterpret_cast<VFn>(watched_xform_destroy)};   // @gow1 004d2ae0
const VFn k_brain_base_vt[] = {reinterpret_cast<void (*)()>(gowc::game::brain_base_destruct), reinterpret_cast<void (*)()>(gowc::game::brain_base_destroy), gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called,
                               gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, reinterpret_cast<VFn>(foe::scr_ares_sky_first_run)};   // @gow1 004d2aa8 @gow2-twin 005122c8
void player_brain_attach(PlayerBrain* b, rope::Creature* c);
void player_brain_bind(PlayerBrain* b, rope::Creature* c);
const VFn k_brain_vt[] = {reinterpret_cast<void (*)()>(gowc::game::player_brain_destruct), reinterpret_cast<void (*)()>(gowc::game::player_brain_destroy), reinterpret_cast<VFn>(player_brain_bind), reinterpret_cast<VFn>(player_brain_after),
                          reinterpret_cast<VFn>(player_brain_attach), reinterpret_cast<VFn>(foe::player_brain_frame)};   // @gow1 004d2a88
const VFn k_player_ctl_vt[] = {reinterpret_cast<VFn>(gowc::game::player_ctl_destruct), reinterpret_cast<void (*)()>(gowc::game::player_ctl_destroy), reinterpret_cast<VFn>(player_damage_scale),
                               reinterpret_cast<VFn>(engine::listener_slot_3), reinterpret_cast<VFn>(engine::listener_slot_4),
                               reinterpret_cast<VFn>(engine::listener_slot_5), reinterpret_cast<VFn>(engine::listener_slot_6)};   // @gow1 004d1f38

struct BrainPools {
    bep<mem::Pool> ai;
    bep<mem::Pool> player;
};
}

BrainPools g_brain_pools;   // @gow1 00560a30
extern const void* const g_player_brain_vt;
extern const void* const g_player_brain_base_vt;
extern const void* const g_watched_xform_vt;
extern const void* const g_player_ctl_vt;
const void* const g_player_brain_vt = k_brain_vt;
const void* const g_player_brain_base_vt = k_brain_base_vt;
const void* const g_watched_xform_vt = k_watched_xform_vt;
const void* const g_player_ctl_vt = k_player_ctl_vt;

u8* level_perm_or_innermost();   // 0x36de8

// @gow1 000d4cf8
void ai_brain_pool_destroy() {
    mem::pool_destroy(g_brain_pools.ai.get());
    g_brain_pools.ai = nullptr;
}

// @gow1 000d4d34
void player_brain_pool_destroy() {
    mem::pool_destroy(g_brain_pools.player.get());
    g_brain_pools.player = nullptr;
}

// @gow1 000d4d70
void ai_brain_pool_create() {
    if (g_brain_pools.ai) return;
    u8* level = level_perm_or_innermost();
    g_brain_pools.ai = mem::pool_create(at<bep<mem::Heap>>(level, 0x74).get(), 0x30, 0x20, 8, 0x10);
}

// @gow1 000d4eb0
u8* ai_brain_alloc(u32) {
    if (!g_brain_pools.ai) ai_brain_pool_create();
    return static_cast<u8*>(mem::pool_alloc(g_brain_pools.ai.get()));
}

void brain_base_construct(PlayerBrain* b);   // 0xd4880

namespace {
struct AiBrainView {
    u8 _00[0x18];
    be<f32> time;          // 0x18
    be<u32> flags;         // 0x1c
    bep<void> fx;          // 0x20
    be<f32> fx_time;       // 0x24
    be<f32> fx_arg;        // 0x28
    be<u32> _2c;
};
static_assert(sizeof(AiBrainView) == 0x30);

// @gow1 003605a8 @gow2-twin 003a73f4 @gow2-twin 003a75dc @gow2-twin 003ad7cc @gow2-twin 003b41f4 @gow2-twin 004122ac
void ai_brain_dtor(PlayerBrain* b) { b->vt = k_brain_base_vt; }
// @gow1 00360598 @gow2-open 003a75b8 @gow2-open 003a77c4 @gow2-open 003ad8a8 @gow2-open 003b40bc
// @gow1-inline 000d4e50
void ai_brain_destroy(PlayerBrain* b) {
    b->vt = k_brain_base_vt;
    mem::pool_free(g_brain_pools.ai.get(), b);
}
// @gow1 00360558 @gow2-twin 003a8250 @gow2-twin 003a6b5c
void ai_brain_slot_2(PlayerBrain*, rope::Creature*) {}
// @gow1 000d49b8
void ai_brain_slot_3(PlayerBrain*) {}
// @gow1 000d50dc
void ai_brain_attach(PlayerBrain* pb, rope::Creature* c) {
    auto* b = reinterpret_cast<AiBrainView*>(pb);
    const u8* holder = *reinterpret_cast<const bep<u8>*>(reinterpret_cast<const u8*>(c) + 0x2fc);
    b->fx = nullptr;
    b->time = 0.0f;
    const u8* t = *reinterpret_cast<const bep<u8>*>(holder + 8);
    if (t[0x254] != 0) {
        b->fx = engine::find_named(reinterpret_cast<const char*>(t + 0x254));
        t = *reinterpret_cast<const bep<u8>*>(holder + 8);
    }
    std::memcpy(&b->fx_time, t + 0x24c, 4);
    std::memcpy(&b->fx_arg, (*reinterpret_cast<const bep<u8>*>(holder + 8)).get() + 0x250, 4);
}
}

const VFn k_ai_brain_vt[] = {reinterpret_cast<VFn>(ai_brain_dtor), reinterpret_cast<VFn>(ai_brain_destroy),
                             reinterpret_cast<VFn>(ai_brain_slot_2), reinterpret_cast<VFn>(ai_brain_slot_3),
                             reinterpret_cast<VFn>(ai_brain_attach), reinterpret_cast<VFn>(foe::ai_brain_frame)};   // @gow1 004d2a68

// @gow1 000d497c @gow1 000d4940
void ai_brain_construct(u8* brain) {
    auto* b = reinterpret_cast<PlayerBrain*>(brain);
    brain_base_construct(b);
    b->vt = k_ai_brain_vt;
    reinterpret_cast<AiBrainView*>(brain)->fx = nullptr;
}

// @gow1 000d4de0
void player_brain_pool_create() {
    if (g_brain_pools.player) return;
    u8* level = level_perm_or_innermost();
    g_brain_pools.player = mem::pool_create(at<bep<mem::Heap>>(level, 0x74).get(), 0x40, 1, 0, 0x10);
}

// @gow1 000d4f20
PlayerBrain* player_brain_alloc(u32) {
    if (!g_brain_pools.player) player_brain_pool_create();
    return static_cast<PlayerBrain*>(mem::pool_alloc(g_brain_pools.player.get()));
}

// @gow1 000d4e80
void player_brain_free(void* b) { mem::pool_free(g_brain_pools.player.get(), b); }

// @gow1 000d4880 @gow1 000d489c
void brain_base_construct(PlayerBrain* b) {
    b->_1c = 0;
    b->vt = k_brain_base_vt;
    for (auto& v : b->_08) v = 0;
}

// @gow1 000d48b8 @gow1 000d48fc
void player_brain_construct(PlayerBrain* b) {
    brain_base_construct(b);
    b->node = nullptr;
    b->vt = k_brain_vt;
    b->bubbles = nullptr;
    b->ripples = nullptr;
}

namespace {
engine::Instance* spawn_named_fx(const char* name) {
    engine::Instance* in = nullptr;
    if (auto* def = static_cast<const engine::ObjDef*>(engine::find_named(name))) {
        engine::ObjClass* c = g_006cffd0[engine::obj_class(def->id)].get();
        in = static_cast<engine::Instance*>(static_cast<engine::ObjHdr*>(c->vt->create(c, def)));
        engine::ObjClass* ic = engine::obj_class_of(in);
        ic->vt->activate(ic, in);
    }
    in->local.m[12] = 0.0f;
    in->local.m[13] = 0.0f;
    in->local.m[14] = 0.0f;
    in->local.m[15] = 1.0f;
    engine::node_touch(in);
    return in;
}
engine::Obj* first_emitter(engine::Instance* in) {
    void* link = in->children[engine::child_slot(19)].get();
    return link ? engine::obj_from_link(link) : nullptr;
}
const engine::C13PartFrameFn g_bubbles_frame = {reinterpret_cast<void (*)(gowc::f32 step, gowc::u32 arg, gowc::engine::C13Part* part)>(gowc::game::hero_bubbles_frame)};
const char* const k_bubble_joints[] = {"lMetatarsal", "rMetatarsal", "pelvis", "lwrist", "rwrist", "neck",
                                       nullptr};   // @gow1 0052cf28
}

// @gow1 000d7310 @gow1 000d6dc4
void hero_bubbles_construct(HeroBubbles* b, rope::Creature* c) {
    b->creature = c;
    b->fx = spawn_named_fx("gobubpart");
    engine::Obj* e = first_emitter(b->fx.get());
    b->emitter = e;
    at<bep<const engine::C13PartFrameFn>>(e, 0x180) = &g_bubbles_frame;
    at<bep<void>>(e, 0x184) = b;
    b->_28 = 0;
    b->_20 = 0.0f;
    engine::Model* m = c->instance->model.get();
    for (u32 i = 0; k_bubble_joints[i]; i++) b->joints[i] = engine::model_find_joint(m, engine::name_hash(k_bubble_joints[i], 0));
}

// @gow1 000d6fc8 @gow1 000d716c
void hero_ripples_construct(HeroRipples* r, rope::Creature* c) {
    r->creature = c;
    r->fx = spawn_named_fx("goRipples");
    r->emitter = first_emitter(r->fx.get());
    r->_10 = 0;
    r->pelvis = engine::model_find_joint(c->instance->model.get(), engine::name_hash("Pelvis", 0));
}

namespace {

void obj_set_active(engine::ObjHdr* h, bool on) {
    engine::ObjClass* c = engine::obj_class_of(h);
    if (on) c->vt->activate(c, h);
    else c->vt->deactivate(c, h);
}
bool obj_active(const engine::ObjHdr* h) { return u16(h->state) & engine::kObjStateActive; }

// @gow1 000d523c @gow2-twin 000df094
void hero_bubbles_fill(HeroBubbles* b) {
    engine::hero_bubbles_fill_part(reinterpret_cast<engine::C13Part*>(b->emitter.get()));
}

// @gow1 000d53cc @gow2-open 000df3b4
void hero_bubbles_update(HeroBubbles* b) {
    auto* fx = reinterpret_cast<engine::ObjHdr*>(b->fx.get());
    if (f32(b->_20) >= 1.0f || s32(b->_28) > 0) {
        if (!obj_active(fx)) {
            hero_bubbles_fill(b);
            obj_set_active(reinterpret_cast<engine::ObjHdr*>(b->fx.get()), true);
        }
    } else if (obj_active(fx)) {
        engine::c13_part_release(b->emitter.get());
        obj_set_active(reinterpret_cast<engine::ObjHdr*>(b->fx.get()), false);
    }
    b->_28 = 0;
}

// @gow1 000d564c @gow2-open 000df578
void hero_ripples_update(HeroRipples* r) {
    auto* fx = reinterpret_cast<engine::ObjHdr*>(r->fx.get());
    if (at<be<u32>>(r->emitter.get(), 0x160) != 0u) {
        if (!obj_active(fx)) obj_set_active(fx, true);
    } else if (obj_active(fx)) {
        engine::c13_part_release(r->emitter.get());
        obj_set_active(reinterpret_cast<engine::ObjHdr*>(r->fx.get()), false);
    }
}

// @gow1 000d63a0 @gow2-twin 000e02d0
void hero_ripples_emit(f32 rate, HeroRipples* r, engine::Vec4 pos) {
    engine::hero_ripples_emit_part(rate, &at<be<f32>>(r, 0x10), reinterpret_cast<engine::C13Part*>(r->emitter.get()), pos);
}

// @gow1 00052334
u8* hero_cam_level_88() {
    u8* cam = ptr<u8>(u32(g_hero_cam));
    const s32 i = s32(at<be<s32>>(cam, 0x708));
    u8* def = ptr<u8>(u32(at<be<u32>>(cam + i * 0x164, 0x1b8)));
    engine::ObjClass* c1 = g_006cffd0[1].get();
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(at<be<u32>>(def, 0x18)))));
    return ptr<u8>(u32(at<be<u32>>(lvl, 0x88)));
}

void body_play_named(rope::Creature* c, const char* name) {
    engine::c26_obj_play_named(reinterpret_cast<engine::C26Obj*>(c->body.get()), name);
}

f32 len3(f32 x, f32 y, f32 z) { return std::sqrt(std::fma(z, z, std::fma(x, x, y * y))); }

const char* port_inst_name(engine::Instance* in) {
    if (!in) return "-";
    const u32 def = u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(in) + 0x1c));
    return def ? ptr<const char>(def + 0xc) : "-";
}

struct PortTrigBox { const char* name; s32 part; u32 n; f32 lo[3], hi[3]; };
PortTrigBox g_port_trig[64];
u32 g_port_trig_n = 0;
f32 g_port_trig_at[3];
s32 port_trig_report() {
    auto* in = static_cast<engine::Instance*>(engine::g_coll_hit.instance.get());
    const char* nm = port_inst_name(in);
    const s32 part = s16(u16(u32(engine::g_coll_hit.part)));
    u32 i = 0;
    while (i < g_port_trig_n && (g_port_trig[i].name != nm || g_port_trig[i].part != part)) ++i;
    if (i == g_port_trig_n) {
        if (i == 64) return engine::kCollContinue;
        g_port_trig[i] = {nm, part, 0, {g_port_trig_at[0], g_port_trig_at[1], g_port_trig_at[2]},
                          {g_port_trig_at[0], g_port_trig_at[1], g_port_trig_at[2]}};
        ++g_port_trig_n;
    }
    PortTrigBox& b = g_port_trig[i];
    ++b.n;
    for (int k = 0; k < 3; ++k) {
        b.lo[k] = std::fmin(b.lo[k], g_port_trig_at[k]);
        b.hi[k] = std::fmax(b.hi[k], g_port_trig_at[k]);
    }
    return engine::kCollContinue;
}

}

// @gow1 000d65fc
static u32 g_warp_landing_skip = 0;
void player_brain_after(PlayerBrain* b, rope::Creature* c) {
    const u32 st = c->state;
    const u32 fl = c->flags;
    // PC: GOWC_HEROLOG / hero_log, GOWC_GOD / god, GOWC_MAGIC / magic
    const int hero_log_cfg = harness::g_var_hero_log.get();
    const bool hero_log = hero_log_cfg > 0;
    static u32 hero_log_n = 0;
    const u32 hero_log_every = hero_log ? u32(hero_log_cfg) : 30u;
    static const s32 kill_at = [] { const char* e = std::getenv("GOWC_KILLHERO"); return e ? std::atoi(e) : -1; }();
    static u32 brain_n = 0;
    if (kill_at >= 0 && brain_n++ == u32(kill_at)) {
        *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(c) + 0x164) = 0.0f;
        std::fprintf(stderr, "killhero: health 0 at brain frame %d\n", kill_at);
    }
    if (harness::g_var_god.get() && f32(*reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(c) + 0x164)) < 30.0f &&
        f32(*reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(c) + 0x164)) > 0.0f)
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), f32(c->_168));
    if (harness::g_var_magic.get()) {
        auto& m = *reinterpret_cast<be<f32>*>(g_0053aaa4 + 0x5c);
        const f32 top = *reinterpret_cast<const be<f32>*>(stats() + 0x14 + 4 * u32(g_0053aaa4[0x77]));
        if (f32(m) < top * 0.5f) m = top;
    }
    static u32 warp_n = 0;
    static f32 glide[6];
    static s32 glide_n = 0, glide_i = 0;
    static f32 glide_at[3];
    // PC: apply queued hero_warp / hero_glide requests on the same safe path
    auto apply_warp = [&](f32 x, f32 y, f32 z) {
        auto* a = reinterpret_cast<u8*>(c);
        engine::Mat4 place;
        std::memcpy(&place, a + 0x48, sizeof place);
        place.m[12] = x;
        place.m[13] = y;
        place.m[14] = z;
        std::memcpy(a + 8, &place, sizeof place);
        engine::vcall<void>(a, 5, &place);
        c->vel = engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        if (st & 0x380) rope::creature_stand(c, 2);
        g_warp_landing_skip = 3;
    };
    {
        // PC: cancel an in-progress glide when a level transition begins
        static u32 motion_cancel_seen = 0;
        if (const u32 gen = harness::gow1_motion_cancel_gen(); gen != motion_cancel_seen) {
            motion_cancel_seen = gen;
            glide_n = glide_i = 0;
        }
        f32 gl_pts[6];
        int gl_frames = 0;
        if (harness::gow1_take_glide(gl_pts, gl_frames)) {
            for (int k = 0; k < 6; ++k) glide[k] = gl_pts[k];
            glide_n = s32(gl_frames);
            glide_i = 0;
        }
    }
    if (f32 wx = 0.0f, wy = 0.0f, wz = 0.0f; harness::gow1_take_warp(wx, wy, wz)) {
        glide_n = glide_i = 0;
        apply_warp(wx, wy, wz);
    }
    if (glide_i > 0 && glide_i < glide_n) {
        const engine::Mat4& gl = c->instance->local;
        if (len3(f32(gl.m[12]) - glide_at[0], f32(gl.m[13]) - glide_at[1], f32(gl.m[14]) - glide_at[2]) > 150.0f) {
            std::fprintf(stderr, "warp: glide stopped, the hero was moved to %.1f %.1f %.1f\n", f32(gl.m[12]),
                         f32(gl.m[13]), f32(gl.m[14]));
            glide_n = glide_i = 0;
        }
    }
    if (glide_i < glide_n) {
        ++glide_i;
        const f32 t = f32(glide_i) / f32(glide_n);
        auto* a = reinterpret_cast<u8*>(c);
        engine::Mat4 place;
        std::memcpy(&place, a + 0x48, sizeof place);
        place.m[12] = glide[0] + (glide[3] - glide[0]) * t;
        place.m[13] = glide[1] + (glide[4] - glide[1]) * t;
        place.m[14] = glide[2] + (glide[5] - glide[2]) * t;
        std::memcpy(a + 8, &place, sizeof place);
        engine::vcall<void>(a, 5, &place);
        c->vel = engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        for (int k = 0; k < 3; ++k) glide_at[k] = place.m[12 + k];
        if (glide_i > 1) g_script_entity_lists.skip_follow = 0;
        if (glide_i == glide_n) std::fprintf(stderr, "warp: glide done at %.1f %.1f %.1f\n", glide[3], glide[4], glide[5]);
        g_warp_landing_skip = 3;
    }
    static u32 matlog_inst = 0, matlog_left = 0;
    if (matlog_left && matlog_inst) {
        --matlog_left;
        auto* in = ptr<engine::Instance>(matlog_inst);
        void* link = in->children[engine::child_slot(15)].get();
        const u8* model = link ? reinterpret_cast<const u8*>(engine::obj_from_link(link)) : nullptr;
        const u8* list = model ? reinterpret_cast<const bep<u8>*>(model + 0xd0)->get() : nullptr;
        const s32 count = list ? s32(*reinterpret_cast<const be<s32>*>(list + 4)) : 0;
        const auto* items = count > 0 ? reinterpret_cast<const bep<u8>*>(reinterpret_cast<const bep<u8>*>(list + 8)->get()) : nullptr;
        char line[512];
        s32 w = std::snprintf(line, sizeof line, "matlog %u:", matlog_left);
        for (s32 i = 0; i < count && i < 32 && w < 480; ++i) {
            auto* m = reinterpret_cast<render::Material*>(items[i].get());
            const render::MaterialLayer* ly = m && s16(m->layer_count) > 0 ? m->layers[0].get() : nullptr;
            w += std::snprintf(line + w, sizeof line - w, " %.2f", ly ? f32(ly->color[0]) : -1.0f);
        }
        std::fprintf(stderr, "%s\n", line);
    }
    if (static const char* warp = std::getenv("GOWC_WARP"); warp && (warp_n++ % 60) == 0) {
        static char last[128] = {};
        char buf[128] = {};
        if (FILE* f = std::fopen(warp, "rb")) {
            std::fread(buf, 1, sizeof buf - 1, f);
            std::fclose(f);
            float x, y, z;
            float m0, m1, n0, n1, stp, top;
            if (s32 oe = 0; std::strcmp(buf, last) != 0 && std::sscanf(buf, "orbs %d %f %f %f", &oe, &x, &y, &z) == 4) {
                std::strcpy(last, buf);
                const bool red = oe >= 1000;
                const bool stay = oe >= 2000;
                if (red) oe -= stay ? 2000 : 1000;
                vfs::TweakTemplate* tt = g_0053b63c.get();
                vfs::TemplateInstance* em = nullptr;
                s32 key = -1;
                for (s32 k = 0, seen = 0; tt && k < 1000 && !em; ++k)
                    if (vfs::TemplateInstance* in = vfs::template_instance(tt, u16(k), false); in && seen++ == oe) em = in, key = k;
                const engine::Mat4& hl = c->instance->local;
                const engine::Vec4 at{f32(hl.m[12]) + x, f32(hl.m[13]) + y, f32(hl.m[14]) + z, 1.0f};
                const engine::Vec4 me{hl.m[12], hl.m[13], hl.m[14], 1.0f};
                auto* oet = reinterpret_cast<orb::OrbEmitterTemplate*>(em);
                static orb::OrbEmitterTemplate red_em;
                if (em && red) {
                    std::memcpy(&red_em, em, sizeof red_em);
                    for (orb::OrbChance* ch : {red_em.normal, red_em.low_health, red_em.low_magic}) {
                        ch[0].prob = 0.0f, ch[1].prob = 0.0f;
                        ch[2].prob = 1.0f, ch[2].min = 10, ch[2].max = 10;
                    }
                    red_em.emitter_joint[0] = 0, red_em.target_joint[0] = 0;
                    oet = &red_em;
                }
                if (em) orb::orb_emitter_spawn(oet, c->instance.get(), at, red && !stay ? me : at, 0);
                std::fprintf(stderr, "orbs: %d%s -> entry %d %s at %.1f %.1f %.1f (types %d %d %d, radius %.2f %.2f)\n", oe,
                             red ? " red" : "", key, em ? "spawned" : "missing", f32(at.x), f32(at.y), f32(at.z),
                             em ? s32(oet->templates[0]) : 0, em ? s32(oet->templates[1]) : 0,
                             em ? s32(oet->templates[2]) : 0, em ? f32(oet->emitter_radius) : 0.0f,
                             em ? f32(oet->target_radius) : 0.0f);
            } else if (s32 gs = 0, gn = 0; std::strcmp(buf, last) != 0 && std::sscanf(buf, "give %d %d", &gs, &gn) == 2) {
                std::strcpy(last, buf);
                auto* pc = ptr<PlayerCtl>(u32(g_player_obj));
                if (pc) player_item_add(pc, u32(gs), gn, 0);
                std::fprintf(stderr, "give: stat %d +%d -> level %u\n", gs, gn, pc ? player_item_level(pc, u32(gs)) : 0u);
            } else if (std::strcmp(buf, last) != 0 && std::strncmp(buf, "sheets", 6) == 0) {
                std::strcpy(last, buf);
                const u32 dl = u32(g_00563984);
                const u32 n = u32(*ptr<be<u32>>(dl + 0x1050));
                std::fprintf(stderr, "sheets: %u\n", n);
                for (u32 i = 0; i < n + 1 && i < 16; ++i) {
                    const u32 e = u32(*ptr<be<u32>>(dl + 0x83c + 4 * i));
                    std::fprintf(stderr, "sheets %u: %08x", i, e);
                    if (e) std::fprintf(stderr, " shape %08x of %08x", u32(*ptr<be<u32>>(e + 0x48)), u32(*ptr<be<u32>>(e + 0x4c)));
                    std::fprintf(stderr, "\n");
                }
            } else if (std::strcmp(buf, last) != 0 && std::strncmp(buf, "bpdump", 6) == 0) {
                std::strcpy(last, buf);
                mem::bp_watch_dump("warp file");
            } else if (u32 map_mask = 0x02000002u; std::strcmp(buf, last) != 0 &&
                std::sscanf(buf, "map %f %f %f %f %f %f %x", &m0, &m1, &n0, &n1, &stp, &top, &map_mask) >= 6 && stp > 0.0f) {
                std::strcpy(last, buf);
                for (float mz = n0; mz <= n1; mz += stp) {
                    std::fprintf(stderr, "floormap z %.0f:", mz);
                    for (float mx = m0; mx <= m1; mx += stp) {
                        engine::CollQuery& q = engine::g_coll_query;
                        q._00 = 0xff94e00cu;
                        q.mask = map_mask;
                        q.report = nullptr;
                        q.flags = 2;
                        for (int i = 0; i < 6; ++i) q._10[i] = 0;
                        q._10[1] = addr_of(c->instance.get());
                        const s32 hit = engine::level_hit_segment(
                            ptr<engine::ObjClass>(u32(g_00563984)), engine::Vec4{mx, top, mz, 1.0f},
                            engine::Vec4{mx, top - 600.0f, mz, 1.0f});
                        if (hit) std::fprintf(stderr, " %.0f", f32(engine::g_coll_hit.point.y));
                        else std::fprintf(stderr, " -");
                    }
                    std::fprintf(stderr, "\n");
                }
            } else if (std::strcmp(buf, last) != 0 && std::strncmp(buf, "where ", 6) == 0) {
                std::strcpy(last, buf);
                char names[128];
                std::strcpy(names, buf + 6);
                engine::ObjClass* c1 = g_006cffd0[1].get();
                const u32 n_in = engine::instance_set_count(c1);
                u32 shown = 0;
                for (char* n = std::strtok(names, " \r\n"); n; n = std::strtok(nullptr, " \r\n")) {
                    for (u32 i = 0; i < n_in && shown < 40; ++i) {
                        engine::Instance* in = engine::instance_set_nth(c1, i); if (!in) continue;
                        const char* nm = port_inst_name(in);
                        if (!std::strstr(nm, n)) continue;
                        ++shown;
                        std::fprintf(stderr, "where %s: %s inst %08x hdr %08x iflags %08x kflags %08x at %.1f %.1f %.1f world %.1f %.1f %.1f\n",
                                     n, nm, addr_of(in), u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(in) + 4)),
                                     u32(in->flags), u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(in) + 0xec)),
                                     f32(in->local.m[12]), f32(in->local.m[13]), f32(in->local.m[14]),
                                     f32(in->world.m[12]), f32(in->world.m[13]), f32(in->world.m[14]));
                        if (engine::Model* md = in->model.get()) {
                            if (u64(md->stamp) != u64(engine::g_xform_stamp)) engine::model_update(md, engine::g_xform_stamp);
                            const u32 wj = u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(md) + 0x8c));
                            const u32 nj = u16(md->num_joints);
                            std::fprintf(stderr, "where   model %08x flags %x joints %u anim %08x stamp %llu vis %08x",
                                         addr_of(md), u32(u16(md->flags)), nj, u32(md->anim.addr),
                                         (unsigned long long)u64(md->stamp), u32(md->joint_visible[0]));
                            for (u32 jn = 0; wj && jn < nj && jn < 16; ++jn) {
                                const be<f32>* jm = ptr<be<f32>>(wj + jn * 0x40);
                                std::fprintf(stderr, " j%u %.0f %.0f %.0f x %.2f %.2f %.2f", jn, f32(jm[12]), f32(jm[13]),
                                             f32(jm[14]), f32(jm[0]), f32(jm[1]), f32(jm[2]));
                            }
                            std::fprintf(stderr, "\n");
                        }
                    }
                }
                std::fprintf(stderr, "where: %u instances, %u shown\n", n_in, shown);
            } else if (u32 aa = 0; std::strcmp(buf, last) != 0 && std::sscanf(buf, "anim %x", &aa) == 1 && aa) {
                std::strcpy(last, buf);
                auto w = [](u32 a) { return u32(*ptr<be<u32>>(a)); };
                auto f = [](u32 a) { return f32(*ptr<be<f32>>(a)); };
                std::fprintf(stderr, "animdump %08x state %04x w34 %08x speed %f w2c %08x\n", aa, w(aa + 4) & 0xffff,
                             w(aa + 0x34), f(aa + 0x3c), w(aa + 0x2c));
                for (u32 n = w(aa + 0x20), k = 0; n && n != aa + 0x20 && k < 8; n = w(n), ++k) {
                    const u32 ch = n - 4;
                    std::fprintf(stderr, "animdump  ch %08x model %08x\n", ch, w(ch + 0x80));
                    for (u32 tn = w(ch + 0x18), q = 0; tn && tn != ch + 0x18 && q < 8; tn = w(tn), ++q) {
                        const u32 t = tn - 4;
                        std::fprintf(stderr, "animdump   track %08x flags %08x\n", t, w(t + 0x14));
                        for (u32 en = w(t + 0xc), r = 0; en && en != t + 0xc && r < 8; en = w(en), ++r) {
                            const u32 e = en - 4, d = w(e + 0x3c);
                            std::fprintf(stderr, "animdump    eval %08x t %f dir %f last %f w %f %f rate %f %f w2c %f fl %08x %08x data %08x len %f step %f blend %f\n",
                                         e, f(e + 0xc), f(e + 0x10), f(e + 0x14), f(e + 0x1c), f(e + 0x20), f(e + 0x24),
                                         f(e + 0x28), f(e + 0x2c), w(e + 0x30), w(e + 0x34), d, d ? f(d + 0x1c) : 0.0f,
                                         d ? f(d + 0x70) : 0.0f, d ? f(d + 4) : 0.0f);
                        }
                    }
                }
            } else if (std::strcmp(buf, last) != 0 &&
                       std::sscanf(buf, "probe %f %f %f", &m0, &n0, &top) == 3) {
                std::strcpy(last, buf);
                engine::CollQuery& q = engine::g_coll_query;
                q._00 = 0xff94e00cu;
                q.mask = 0x02000002u;
                q.report = nullptr;
                q.flags = 2;
                for (int i = 0; i < 6; ++i) q._10[i] = 0;
                q._10[1] = addr_of(c->instance.get());
                const s32 hit = engine::level_hit_segment(ptr<engine::ObjClass>(u32(g_00563984)),
                                                          engine::Vec4{m0, top, n0, 1.0f}, engine::Vec4{m0, top - 600.0f, n0, 1.0f});
                if (!hit) {
                    std::fprintf(stderr, "probe %.0f %.0f: none\n", m0, n0);
                } else {
                    auto* hin = static_cast<engine::Instance*>(engine::g_coll_hit.instance.get());
                    std::fprintf(stderr, "probe %.0f %.0f: y %.1f inst %08x %s group %u material %08x joint %u\n", m0, n0,
                                 f32(engine::g_coll_hit.point.y), addr_of(hin), hin ? port_inst_name(hin) : "-",
                                 u32(engine::g_coll_hit.group), u32(engine::g_coll_hit.material), u32(u16(engine::g_coll_hit.joint)));
                }
            } else if (float t0, t1, t2, t3, t4, t5, t6, t7; std::strcmp(buf, last) != 0 &&
                       std::sscanf(buf, "trig %f %f %f %f %f %f %f %f", &t0, &t1, &t2, &t3, &t4, &t5, &t6, &t7) == 8 &&
                       t4 > 0.0f && t7 > 0.0f) {
                std::strcpy(last, buf);
                auto& lw = *reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_00563984)) + 0x1054);
                const u32 lw_old = lw;
                lw = u32(*reinterpret_cast<const be<u32>*>(ptr<u8>(u32(g_00563984)) + 0x1044));
                g_port_trig_n = 0;
                u32 pts = 0;
                for (float ty = t5; ty <= t6 && pts < 200000; ty += t7)
                    for (float tz = t2; tz <= t3 && pts < 200000; tz += t4)
                        for (float tx = t0; tx <= t1 && pts < 200000; tx += t4) {
                            engine::CollQuery& q = engine::g_coll_query;
                            for (int i = 0; i < 6; ++i) q._10[i] = 0;
                            q._00 = 0xff9ce00fu;
                            q.report = port_trig_report;
                            q.mask = 0;
                            q.flags = 0;
                            g_port_trig_at[0] = tx; g_port_trig_at[1] = ty; g_port_trig_at[2] = tz;
                            engine::level_hit_point(ptr<engine::ObjClass>(u32(g_00563984)),
                                                    engine::Vec4{tx, ty, tz, 1.0f});
                            ++pts;
                        }
                lw = lw_old;
                for (u32 i = 0; i < g_port_trig_n; ++i) {
                    const PortTrigBox& b = g_port_trig[i];
                    std::fprintf(stderr, "trig %s/%d n %u x %.0f..%.0f y %.0f..%.0f z %.0f..%.0f\n", b.name, b.part,
                                 b.n, b.lo[0], b.hi[0], b.lo[1], b.hi[1], b.lo[2], b.hi[2]);
                }
                std::fprintf(stderr, "trig: %u points, %u shapes\n", pts, g_port_trig_n);
            } else if (float g0, g1, g2, g3, g4, g5, g6; std::strcmp(buf, last) != 0 &&
                       std::sscanf(buf, "rings %f %f %f %f %f %f %f", &g0, &g1, &g2, &g3, &g4, &g5, &g6) == 7) {
                std::strcpy(last, buf);
                static u32 rings_n = 0;
                const s32 rn = s32(g4), rm = s32(g5);
                for (s32 k = 0; k < rm && k < 128; ++k) {
                    const f32 ry = g1 + g6 * f32(k);
                    std::fprintf(stderr, "rings %u frame %u y %.0f:", rings_n, hero_log_n, ry);
                    for (s32 si = 0; si < rn && si < 360; ++si) {
                        const f32 ang = 6.2831853f * f32(si) / f32(rn);
                        engine::CollQuery& q = engine::g_coll_query;
                        q._00 = 0xff94e00cu;
                        q.mask = 0x02000002u;
                        q.report = nullptr;
                        q.flags = 2;
                        for (int i = 0; i < 6; ++i) q._10[i] = 0;
                        q._10[1] = addr_of(c->instance.get());
                        if (!engine::level_hit_segment(ptr<engine::ObjClass>(u32(g_00563984)),
                                                       engine::Vec4{g0 + g3 * std::cos(ang), ry, g2 + g3 * std::sin(ang), 1.0f},
                                                       engine::Vec4{g0, ry, g2, 1.0f}))
                            continue;
                        const u32 mt = u32(engine::g_coll_hit.material);
                        if (mt && (u32(*ptr<be<u32>>(mt + u32(g_00539c3c))) & 0x01000000u))
                            std::fprintf(stderr, " %.0f", f32(si) * 360.0f / f32(rn));
                    }
                    std::fprintf(stderr, "\n");
                }
                ++rings_n;
            } else if (float s0, s1, s2, s3, s4, s5, sdx = 0, sdy = 0, sdz = 0, sn = 1; std::strcmp(buf, last) != 0 &&
                       std::sscanf(buf, "seg %f %f %f %f %f %f %f %f %f %f", &s0, &s1, &s2, &s3, &s4, &s5, &sdx, &sdy, &sdz, &sn) >= 6) {
                std::strcpy(last, buf);
                const bool ring = s4 == -1.0f && s5 >= 1.0f && sn == 1.0f;
                const f32 rcx = s0, rcy = s1, rcz = s2, rr = s3;
                const s32 rn = ring ? s32(s5) : 0;
                if (ring) sn = f32(rn);
                for (s32 si = 0; si < s32(sn) && si < 64; ++si, s0 += sdx, s1 += sdy, s2 += sdz, s3 += sdx, s4 += sdy, s5 += sdz) {
                    if (ring) {
                        const f32 ang = 6.2831853f * f32(si) / f32(rn);
                        s0 = rcx + rr * std::cos(ang);
                        s1 = rcy;
                        s2 = rcz + rr * std::sin(ang);
                        s3 = rcx;
                        s4 = rcy;
                        s5 = rcz;
                    }
                    engine::CollQuery& q = engine::g_coll_query;
                    q._00 = 0xff94e00cu;
                    q.mask = 0x02000002u;
                    q.report = nullptr;
                    q.flags = 2;
                    for (int i = 0; i < 6; ++i) q._10[i] = 0;
                    q._10[1] = addr_of(c->instance.get());
                    const s32 hit = engine::level_hit_segment(ptr<engine::ObjClass>(u32(g_00563984)),
                                                              engine::Vec4{s0, s1, s2, 1.0f}, engine::Vec4{s3, s4, s5, 1.0f});
                    if (!hit) {
                        std::fprintf(stderr, "seg %.0f %.0f %.0f -> %.0f %.0f %.0f: none\n", s0, s1, s2, s3, s4, s5);
                    } else {
                        const engine::CollHit& h = engine::g_coll_hit;
                        auto* hin = static_cast<engine::Instance*>(h.instance.get());
                        const u32 mt = u32(h.material);
                        const u32 bf0 = mt ? u32(*ptr<be<u32>>(mt + u32(g_00539c3c))) : 0u;
                        const u32 bf1 = mt ? u32(*ptr<be<u32>>(mt + u32(g_00539c40))) : 0u;
                        std::fprintf(stderr, "seg %.0f %.0f %.0f -> %.0f %.0f %.0f: at %.1f %.1f %.1f n %.2f %.2f %.2f inst %08x %s iflags %08x group %u material %08x bf0 %08x bf1 %08x%s joint %u part %08x\n",
                                     s0, s1, s2, s3, s4, s5, f32(h.point.x), f32(h.point.y), f32(h.point.z), f32(h.normal.x),
                                     f32(h.normal.y), f32(h.normal.z), addr_of(hin), hin ? port_inst_name(hin) : "-",
                                     hin ? u32(hin->flags) : 0u, u32(h.group), u32(h.material), bf0, bf1,
                                     (bf0 & 0x18) ? " CLIMB" : "", u32(u16(h.joint)), u32(h.part));
                    }
                }
            } else if (float gl[7]; std::strcmp(buf, last) != 0 &&
                       std::sscanf(buf, "glide %f %f %f %f %f %f %f", &gl[0], &gl[1], &gl[2], &gl[3], &gl[4], &gl[5],
                                   &gl[6]) == 7 && gl[6] >= 1.0f) {
                std::strcpy(last, buf);
                for (int k = 0; k < 6; ++k) glide[k] = gl[k];
                glide_n = s32(gl[6]);
                glide_i = 0;
                std::fprintf(stderr, "warp: glide from %.1f %.1f %.1f to %.1f %.1f %.1f in %d frames\n", gl[0], gl[1], gl[2],
                             gl[3], gl[4], gl[5], glide_n);
            } else if (char vn[32] = {}; std::strcmp(buf, last) != 0 && std::strncmp(buf, "gdump", 5) == 0) {
                std::strcpy(last, buf);
                for (u32 i = 0; i < 0x80; ++i) {
                    GlobalVar& g = g_script_variables.globals[i];
                    if (g.name[0]) std::fprintf(stderr, "gdump %u %.16s = %d (type %u)\n", i, g.name, s32(u32(g.value)), u32(g.type));
                }
            } else if (s32 vv = 0; std::strcmp(buf, last) != 0 && std::sscanf(buf, "gset %31s %d", vn, &vv) == 2) {
                std::strcpy(last, buf);
                bool found = false;
                for (u32 i = 0; i < 0x80; ++i) {
                    GlobalVar& g = g_script_variables.globals[i];
                    if (g.name[0] && std::strncmp(g.name, vn, 0x10) == 0) {
                        g.value = u32(vv);
                        found = true;
                    }
                }
                std::fprintf(stderr, "gset %s = %d: %s\n", vn, vv, found ? "set" : "no such GlobalData");
            } else if (std::strcmp(buf, last) != 0 && std::strncmp(buf, "mats ", 5) == 0) {
                std::strcpy(last, buf);
                u32 ia = 0, frames = 0;
                std::sscanf(buf + 5, "%x %u", &ia, &frames);
                matlog_inst = ia, matlog_left = frames;
                auto* in = ptr<engine::Instance>(ia);
                void* link = in ? in->children[engine::child_slot(15)].get() : nullptr;
                const u8* model = link ? reinterpret_cast<const u8*>(engine::obj_from_link(link)) : nullptr;
                const u8* list = model ? reinterpret_cast<const bep<u8>*>(model + 0xd0)->get() : nullptr;
                const s32 count = list ? s32(*reinterpret_cast<const be<s32>*>(list + 4)) : 0;
                const auto* items = count > 0 ? reinterpret_cast<const bep<u8>*>(reinterpret_cast<const bep<u8>*>(list + 8)->get()) : nullptr;
                for (s32 i = 0; i < count && i < 64; ++i) {
                    auto* m = reinterpret_cast<render::Material*>(items[i].get());
                    if (!m) continue;
                    const render::LayerParams* lp = s16(m->layer_count) > 0 && m->layers[0] ? m->layers[0]->params.get() : nullptr;
                    auto* an = reinterpret_cast<engine::Obj*>(m->linked.get());
                    std::fprintf(stderr, "mats %d: col %.2f %.2f %.2f %.2f a %.2f | gpu %.2f %.2f %.2f a %.2f | anim %08x t %.2f\n", i,
                                 f32(m->color[0]), f32(m->color[1]), f32(m->color[2]), f32(m->color[3]), f32(m->alpha),
                                 lp ? f32(lp->color[0]) : -1.0f, lp ? f32(lp->color[1]) : -1.0f, lp ? f32(lp->color[2]) : -1.0f,
                                 lp ? f32(lp->alpha) : -1.0f, addr_of(an), an ? engine::anim_player_time(an) : 0.0f);
                    for (s32 k = 0; k < s16(m->layer_count) && k < 4; ++k) {
                        const render::MaterialLayer* ly = m->layers[k].get();
                        if (!ly) continue;
                        std::fprintf(stderr, "mats %d.%d: lcol %.2f %.2f %.2f %.2f la %.2f 2c %.2f 30 %.2f tex %08x flags %08x\n", i, k,
                                     f32(ly->color[0]), f32(ly->color[1]), f32(ly->color[2]), f32(ly->color[3]), f32(ly->alpha),
                                     f32(ly->_2c), f32(ly->_30), u32(ly->texture), u32(u64(ly->flags)));
                    }
                }
            } else if (char fn[64] = {}; std::strcmp(buf, last) != 0 && std::sscanf(buf, "fire %63s", fn) == 1) {
                std::strcpy(last, buf);
                u32 hits = 0;
                for (VisitedRecord& r : g_visited_records) {
                    if (!r.handlers) continue;
                    for (u32 i = 0; i < u32(u16(r.handler_count)); ++i) {
                        LevelScriptObj* h = r.handlers.get()[i].get();
                        if (!h || !h->name || std::strcmp(h->name.get(), fn) != 0) continue;
                        trigger_fire(h, nullptr);
                        ++hits;
                    }
                }
                std::fprintf(stderr, "fire %s: %u\n", fn, hits);
            } else if (u32 ls = 0; std::strcmp(buf, last) != 0 && std::sscanf(buf, "lset %u %d", &ls, &vv) == 2 && ls < 0x500) {
                std::strcpy(last, buf);
                g_script_variables.levels[ls].value = u32(vv);
                std::fprintf(stderr, "lset LD slot %u = %d\n", ls, vv);
            } else if (std::strcmp(buf, last) != 0 && std::sscanf(buf, "%f %f %f", &x, &y, &z) == 3) {
                std::strcpy(last, buf);
                apply_warp(x, y, z);
                std::fprintf(stderr, "warp: hero to %.1f %.1f %.1f\n", x, y, z);
            }
        }
    }
    if (hero_log && (hero_log_n++ % hero_log_every) == 0) {
        const engine::Mat4& l = c->instance->local;
        std::fprintf(stderr, "herolog %u: state %08x flags %08x timer %.2f pos %.1f %.1f %.1f vel %.2f %.2f %.2f water %.1f hp %.1f flow %d\n",
                     hero_log_n - 1, st, fl, f32(c->timer), f32(l.m[12]), f32(l.m[13]), f32(l.m[14]),
                     f32(c->vel.x), f32(c->vel.y), f32(c->vel.z), f32(*reinterpret_cast<const be<f32>*>(&c->_21c)),
                     f32(*reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(c) + 0x164)), s32(g_0053b080));
        const be<f32>* sm = reinterpret_cast<const be<f32>*>(c->stance.get() + 0x48);
        const be<f32>* ac = reinterpret_cast<const be<f32>*>(c->anim_ctl.get());
        const u8* stc = c->stance.get();
        const u32 ev = u32(*reinterpret_cast<const be<u32>*>(stc + 0xc4));
        const u32 nev = u16(*reinterpret_cast<const be<u16>*>(stc + 0xd4));
        std::fprintf(stderr, "herolog-cmd: flags2 %08x cmd %08x lean %.2f %.2f %.2f ride %08x j %d wall %08x\n",
                     u32(c->flags2), u32(c->_2f8), f32(c->_248.x), f32(c->_248.y), f32(c->_248.z), u32(c->_238),
                     s32(c->_23c), u32(c->_230));
        std::fprintf(stderr, "herolog-root: sm %g %g %g %g  ac10 %g %g %g %g clip %08x evs %u ev %08x vt %08x fl %08x clip %08x\n",
                     f32(sm[12]), f32(sm[13]), f32(sm[14]), f32(sm[15]), f32(ac[4]), f32(ac[5]), f32(ac[6]), f32(ac[7]),
                     u32(*reinterpret_cast<const be<u32>*>(c->anim_ctl.get() + 0x4c)), nev, ev,
                     ev ? u32(*ptr<be<u32>>(ev)) : 0u, ev ? u32(*ptr<be<u32>>(ev + 0x30)) : 0u,
                     ev ? u32(*ptr<be<u32>>(ev + 0x3c)) : 0u);
    }
    if (g_warp_landing_skip != 0) {
        --g_warp_landing_skip;
        if (u32(c->_220) == 0) at<be<u64>>(b, 8) = u64(at<be<u64>>(b, 8)) & ~u64(0xc);
    }
    const u64 prev_st = at<be<u64>>(b, 8);
    const u64 prev_fl = at<be<u64>>(b, 0x10);
    if (prev_st & 0xc) {
        if (st & 3) {
            const s32 ref = *ptr<be<s32>>(u32(c->_220) + u32(g_00539c60));
            auto* entry = reinterpret_cast<u8*>(vfs::template_instance(g_0053b180.get(), u16(ref), true));
            const engine::Mat4& l = c->instance->local;
            const engine::Vec4 pos{l.m[12], l.m[13], l.m[14], l.m[15]};
            foe::creature_land_fx(entry, c, ptr<engine::ObjClass>(u32(c->_22c)), pos, c->_1fc);
        }
        if ((u64(at<be<u64>>(b, 8)) & 0xc) && (st & 0x20)) foe::creature_material_sound(c, 0, 6);
    }
    if ((st & 0x400) && !(prev_st & 0x400)) foe::creature_named_sound(c);
    if (fl & 0x20000) {
        if (!(prev_fl & 0x20000)) body_play_named(c, "SND_KICKCHARGEVO_LP");
    } else if (prev_fl & 0x20000) {
        if (auto* s = static_cast<const engine::ObjDef*>(engine::find_named("SND_KICKCHARGEVO_LP")))
            engine::c26_obj_stop_sound(reinterpret_cast<engine::C26Obj*>(c->body.get()), s);
    }
    if ((fl & 8) && !(prev_fl & 8)) {
        engine::Mat4 off{};
        off.m[0] = 1.0f;
        off.m[5] = 1.0f;
        off.m[10] = 1.0f;
        off.m[13] = 8.0f;
        off.m[14] = -8.0f;
        off.m[15] = 1.0f;
        engine::Mat4 m;
        render::mat4_mul(&m, &off, &c->instance->local);
        orb::AnimEffectHandle* h = orb::anim_effect_handle_alloc();
        orb::anim_effect_construct_named(h, "godoublejump", m, nullptr, -1);
        body_play_named(c, "SND_HERO_JUMPVOC");
    }
    if ((st & 4) && !(prev_st & 4))
        body_play_named(c, (prev_st & 0x380) ? "SND_JUMPOUTWATER" : "SND_HERO_JUMPVOC");
    auto* node = reinterpret_cast<engine::C26Obj*>(b->node.get());
    const bool sounding = s8(at<u8>(node, 0xce)) > 0;
    if (!(u32(g_cam_follow_flags) & 0x8000)) {
        if (sounding) engine::c26_obj_stop(node);
    } else if (!sounding) {
        auto* h = reinterpret_cast<engine::ObjHdr*>(hero_cam_level_88() + 4);
        engine::ObjClass* hc = engine::obj_class_of(h);
        hc->vt->slot_40(hc, h);
        engine::c26_obj_play_named(reinterpret_cast<engine::C26Obj*>(b->node.get()), "SND_SWIM_UW_LOOP");
        engine::c26_obj_play_named(reinterpret_cast<engine::C26Obj*>(b->node.get()), "SND_UNDERWATAMB_LP");
        engine::ObjClass* c27 = g_006cffd0[27].get();
        c27->vt->slot_44(c27);
    }
    if ((prev_st & 0x200) && !(st & 0x200)) body_play_named(c, "SND_HERO_BREATH_NORM");
    const bool ledge = fl & 0x400000;
    if (ledge && !(prev_fl & 0x400000) && (st & 0x4c)) foe::player_brain_land(b, c);

    if (HeroBubbles* bub = b->bubbles.get()) {
        if (st & 0x380) {
            const f32 speed = len3(c->vel.x, c->vel.y, c->vel.z);
            bub->_20 = std::fma(std::fma(speed * 0.5f, 0.0625f, 0.5f) * 60.0f, f32(g_0052b750), f32(bub->_20));
            if ((fl & 0x80000) && (prev_fl & 0x40000)) b->bubbles->_20 = f32(b->bubbles->_20) + 100.0f;
            bub = b->bubbles.get();
        }
        hero_bubbles_update(bub);
    }
    if (HeroRipples* rip = b->ripples.get()) {
        if (ledge || (st & 0x380)) {
            const f32 dt = g_0052b750;
            f32 surface = *reinterpret_cast<const be<f32>*>(&c->_21c);
            f32 since = 0.0f, left = 0.5f;
            if (st & 0x300) {
                since = f32(at<be<f32>>(rip, 0x18)) + dt;
                surface = at<be<f32>>(rip, 0x14);
                left = 0.5f - since;
            }
            at<be<f32>>(rip, 0x14) = surface;
            at<be<f32>>(b->ripples.get(), 0x18) = since;
            f32 speed = len3(c->vel.x, c->vel.y, c->vel.z);
            if (auto* o = engine::vcall<u8*>(c, 11)) {
                const f32 s2 = len3(at<be<f32>>(o, 0x78), at<be<f32>>(o, 0x7c), at<be<f32>>(o, 0x80)) / f32(g_0052b750);
                if (!(s2 < speed)) speed = s2;
            }
            engine::Model* model = c->instance->model.get();
            const s32 pelvis = b->ripples->pelvis;
            if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
            const engine::Mat4& jm = model->world_joints.get()[pelvis];
            const f32 k = left < 0.0f ? 0.0f : left * 60.0f;
            hero_ripples_emit(std::fma(speed, 0.003125f, 0.05f) * k * f32(g_0052b750), b->ripples.get(),
                              engine::Vec4{jm.m[12], surface, jm.m[14], jm.m[15]});
        }
        hero_ripples_update(b->ripples.get());
    }
    at<be<u64>>(b, 8) = u64(st);
    at<be<u64>>(b, 0x10) = u64(fl);
}

namespace {
// @gow1 000d7514
void player_brain_bind(PlayerBrain* b, rope::Creature* c) {
    if (!b->bubbles) {
        auto* o = static_cast<HeroBubbles*>(mem::alloc(sizeof(HeroBubbles)));
        hero_bubbles_construct(o, c);
        b->bubbles = o;
    }
    if (!b->ripples) {
        auto* o = static_cast<HeroRipples*>(mem::alloc(sizeof(HeroRipples)));
        hero_ripples_construct(o, c);
        b->ripples = o;
    }
    if (b->node) return;
    engine::C26Def d;
    engine::c26_def_init_empty(&d);
    engine::ObjClass* nc = g_006cffd0[engine::obj_class(d.id)].get();
    auto* n = static_cast<engine::Obj*>(static_cast<engine::ObjHdr*>(nc->vt->create(nc, &d)));
    engine::ObjClass* c2 = engine::obj_class_of(n);
    c2->vt->activate(c2, n);
    b->node = n;
}

// @gow1 000d4f90 @gow1-inline 000d4fac
void player_brain_attach(PlayerBrain* b, rope::Creature* c) {
    b->_18 = 0;
    b->_28 = at<be<f32>>(c->tmpl->dir_block.get(), 0x24c);
    b->_2c = at<be<f32>>(c->tmpl->dir_block.get(), 0x250);
}
}

// @gow1 000751b0 @gow1 00073f54
void player_ctl_construct(PlayerCtl* p) {
    p->vt = k_player_ctl_vt;
    p->creature = nullptr;
    p->_0c = 0;
    p->joints = nullptr;
    watched_xform_construct(&p->xform);
    g_player_obj = addr_of(p);
}

struct CreatureStance;
void stance_reset(CreatureStance* s);   // 0xbcc90

// @gow1 00075374
void player_level_gone(engine::ObjClass* level) {
    PlayerCtl* p = ptr<PlayerCtl>(u32(g_player_obj));
    if (!p) return;
    rope::Creature* c = p->creature.get();
    if (c) {
        const u32 lv = addr_of(level);
        if (u32(c->_22c) == lv) {
            c->_220 = 0;
            c->_22c = 0;
            c->_1fc.w = 0.0f;
            c->_1fc.x = 0.0f;
            c->_1fc.y = 0.0f;
            c->_1fc.z = 0.0f;
            c->_23c = 0;
            c->_238 = 0;
        }
        if (u32(c->_230) == lv) {
            c->_230 = 0;
            c->_224 = 0;
            c->_20c.w = 0.0f;
            c->_20c.x = 0.0f;
            c->_20c.y = 0.0f;
            c->_20c.z = 0.0f;
        }
        if (u32(c->_234) == lv) {
            c->_21c = u32(*reinterpret_cast<const be<u32>*>(g_0052bbc0 + 0x28));
            c->_234 = 0;
            c->_228 = 0;
        }
        if (u8* rope = engine::vcall<u8*>(c, 6)) {
            engine::ObjClass* c1 = g_006cffd0[1];
            auto* in = ptr<engine::ObjHdr>(u32(*reinterpret_cast<const be<u32>*>(rope + 4)));
            auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, in));
            if (u32(*reinterpret_cast<const be<u32>*>(lvl + 0x88)) == lv) rope::creature_rope_let_go(c, 0);
        }
        u8* st = engine::vcall<u8*>(c, 11);
        if (u32 a = *reinterpret_cast<const be<u32>*>(st + 0xc4)) {
            mem::Heap* h = mem::heap_of(u32(*reinterpret_cast<const be<u32>*>(ptr<u8>(a) + 0x3c)));
            if (u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(level) + 0x74)) == addr_of(h)) {
                combat_ctl_stop(engine::vcall<CombatCtl*>(c, 12));
                stance_reset(engine::vcall<CreatureStance*>(c, 11));
            }
        }
    }
    magic::rock_statue_break();
}

struct CamTarget;
void cam_targets_clear();                                  // 0x5e00c
CamTarget* cam_target_create(void* instance, s32 joint);   // 0x5dee8

bep<CamTarget> g_player_cam_target;   // @gow1 0053ad3c

// @gow1 00077018
void player_camera_init(PlayerCtl*, engine::Instance* in) {
    cam_targets_clear();
    u8* t = reinterpret_cast<u8*>(cam_target_create(in, -4));
    g_player_cam_target = reinterpret_cast<CamTarget*>(t);
    auto* off = reinterpret_cast<be<f32>*>(t + 0xc);
    off[1] = 24.0f;
    off[3] = 0.0f;
    off[0] = 0.0f;
    off[2] = 0.0f;
    *reinterpret_cast<be<f32>*>(t + 0x40) = 16.0f;
    *reinterpret_cast<be<f32>*>(t + 0x44) = 1.0f;
    *reinterpret_cast<be<f32>*>(t + 0x3c) = 1.6f;
}

void level_perm_wad_prefill(u8* level);   // 0x373d0
void blood_spots_clear();        // 0xbf788
void prompts_reset();            // 0xa2f64
void script_counters_reset();    // 0x15a60
void trophy_watch_reset();       // 0xfe370

namespace {

template <class T> T& st(u32 off) {
    if (off >= 0x394) return *reinterpret_cast<T*>(g_0053aaa4 + (off - 0x394));
    return *reinterpret_cast<T*>(stats() + off);
}
be<u32>& gw(u32 off) { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + off); }

void game_var_set(u32 off, u32 v) {
    if (u32(gw(off)) == v) return;
    gw(off) = v;
    gw(off + 0x200) = 2u;
    game_prompts_redraw(g_game_statics.game.get());
}

}

// @gow1 0003999c
s32 game_var0() { return reinterpret_cast<be<s32>*>(g_00539bec)[0]; }

// @gow1 0007b75c
void player_note_placed(u32) { g_player_placed = 1; }

// @gow1 0007b76c
void player_control_tween(u8* js, f32 blend, const engine::Mat4* turn) {
    auto frames = [] { return s32(1.0f / f32(g_0052b750)); };
    if (!turn) {
        if (!(f32(*reinterpret_cast<be<f32>*>(g_00505120)) >= blend)) return;
        *reinterpret_cast<be<s32>*>(js + 0x100) = frames();
        return;
    }
    *reinterpret_cast<be<s32>*>(js + 0x100) = frames();
    auto* m = reinterpret_cast<engine::Mat4*>(js + 0x60);
    engine::Mat4 r;
    render::mat4_mul(&r, m, turn);
    *m = r;
}

// @gow1 00039a5c @gow2-open 0004475c
void controls_lock_set(s32 which, s32 on) {
    auto* v = reinterpret_cast<be<s32>*>(g_00539bec);
    v[0] = 0;
    v[1 + which] = on;
    if (s32(v[2]) != 0 || s32(v[1]) != 0) {
        v[0] = 1;
        return;
    }
    cam_controls_hold(2);
}

// @gow1 00072168
void player_rage_add(PlayerCtl* p, f32 v) {
    const u32 flags = p->_0c;
    if (flags & 2) return;
    if (u32(st<be<u32>>(0x88 + 0x48 * u32(st<u8>(0x411)))) == 0) return;
    const f32 old = st<be<f32>>(0x3f4);
    f32 m = old + v;
    if (m <= 0.0f) m = 0.0f;
    else if (m >= 100.0f) m = 100.0f;
    const f32 ready = st<be<f32>>(0x2c4);
    if (old < ready && m >= ready) p->_0c = flags | 0x40u;
    st<be<f32>>(0x3f4) = m;
}

void rage_counters_clear();

// @gow1 00077c6c
void player_rage_set(PlayerCtl* p, u32 on) {
    rope::Creature* c = p->creature;
    if (on) {
        if (!(u32(p->_0c) & 2)) {
            player_rage_attach(p);
            u8* node = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x18c)));
            if (void* s = engine::find_named(reinterpret_cast<const char*>(stats() + 0x2cc)))
                engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(node), addr_of(s));
            const u32 at = 0x74 + 0x48 * u32(st<u8>(0x411));
            engine::Vec4 tint;
            tint.x = f32(st<be<f32>>(at));
            tint.y = f32(st<be<f32>>(at + 4));
            tint.z = f32(st<be<f32>>(at + 8));
            tint.w = f32(st<be<f32>>(at + 0xc));
            foe::instance_tint_models(c->instance.get(),tint);
            u8* aura = engine::vcall<u8*>(c, 13);
            if (u32 e = *reinterpret_cast<be<u32>*>(aura + 0xc)) foe::blades_look_god(ptr<u8>(e));
            if (u32 e = *reinterpret_cast<be<u32>*>(aura + 0x40)) foe::blades_look_god(ptr<u8>(e));
            *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(p) + 0x50) = 40.0f;
        }
        p->_0c = u32(p->_0c) | 2u;
        return;
    }
    if (u32(p->_0c) & 2) {
        player_rage_release(p);
        u8* node = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x18c)));
        if (void* s = engine::find_named(reinterpret_cast<const char*>(stats() + 0x2cc)))
            engine::c26_obj_stop_sound(reinterpret_cast<engine::C26Obj*>(node), static_cast<const engine::ObjDef*>(s));
        engine::Vec4 white;
        white.x = 1.0f;
        white.y = 1.0f;
        white.z = 1.0f;
        white.w = 1.0f;
        foe::instance_tint_models(c->instance.get(),white);
        u8* aura = engine::vcall<u8*>(c, 13);
        if (u32 e = *reinterpret_cast<be<u32>*>(aura + 0xc)) foe::blades_look_chaos(ptr<u8>(e));
        if (u32 e = *reinterpret_cast<be<u32>*>(aura + 0x40)) foe::blades_look_chaos(ptr<u8>(e));
    }
    p->_0c = u32(p->_0c) & ~2u;
}

// @gow1 00071aa0
u32 player_death_offer(u32 player) {
    (void)player;
    if (u32(u16(u16(*reinterpret_cast<const be<u16>*>(g_00505050)) - 1)) > 1) return 0;
    const u32 period = st<be<u32>>(0x40);
    const u32 deaths = st<be<u32>>(0x3dc);
    const u32 rest = period != 0 ? deaths % period : deaths;
    return rest == 0 ? 1 : 0;
}

// @gow1 000716b0
u32 player_item_level(PlayerCtl*, u32 item) {
    if (item - 3 > 4) return 0;
    return st<u8>(0x409 + item);
}

// @gow1 000750a4
f32 player_damage_scale(PlayerCtl* p) {
    const u32 flags = p->_0c;
    const s32 diff = s16(*reinterpret_cast<const be<u16>*>(g_00505050));
    const s32 costume = s32(*reinterpret_cast<const be<s32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + 0x1c4));
    const f32 hit = *reinterpret_cast<const be<f32>*>(g_00539c04 + diff * 12);
    f32 scale = hit * f32(at<be<f32>>(sv(0x204 + u32(costume * 0x20)), 0));
    const u32 level = *sv(0x411);
    if (flags & 2) scale = scale * f32(at<be<f32>>(sv(0x94 + level * 0x48), 0));
    if (flags & 0x20) {
        const u32 stage = player_item_level(ptr<PlayerCtl>(u32(at<be<u32>>(sv(0x628), 0))), 7);
        return scale * f32(g_berserk_blade_stages[stage].scale);
    }
    if (!(flags & 8)) scale = scale * f32(at<be<f32>>(sv(0x84 + level * 0x48), 0));
    return scale;
}

// @gow1 0007174c
bool player_magic_level_up(PlayerCtl* p) {
    const u8 lv = st<u8>(0x40b);
    if (lv > 4) return false;
    st<u8>(0x40b) = u8(lv + 1);
    gw(0x58) = u32(u8(lv + 1));
    at<be<u32>>(p, 0x1b0) = 1u;
    return true;
}

// @gow1 0007346c
void player_item_add(PlayerCtl* p, u32 stat, s32 count, s32 b) {
    if (count == 0) return;
    auto bits = [] { return u32(st<be<u16>>(0x416)); };
    s32 held = 0;
    u32 arg = 0;
    s32 hint_a = 0;
    s32 hint_b = 0;
    bool eyes = false;
    if (u32(player_stat_get(p, stat)) < player_stat_max(p, stat)) {
        const u32 old = bits();
        const u32 now = u16(old | (1u << (stat - 1)));
        st<be<u16>>(0x416) = u16(now);
        game::trophy_stat_raised(p, stat, u32(count), u32(b), now != old ? 1 : 0);
        switch (stat) {
        case 3: case 4: case 5: case 6:
            if (st<u8>(0x40b) == 0) {
                st<u8>(0x40b) = 1;
                gw(0x58) = 1u;
                at<be<u32>>(p, 0x1b0) = 1u;
            }
            if (bits() != old) st<u8>(0x412) = u8(stat);
            break;
        case 9: {
            auto& fl = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p->creature.get()) + 0x2c4);
            fl = (u32(fl) & 0xffdfffdfu) | 0x200020u;
            break;
        }
        case 10: {
            const u32 per = st<be<u32>>(0x44);
            const u8 before = st<u8>(0x413);
            st<u8>(0x413) = u8(count + before);
            u32 now10 = u8(count + before);
            const u32 top = u8(player_stat_max(p, 10));
            if (now10 >= top) now10 = top;
            const s32 old_steps = s32(u32(before) / per);
            const u32 steps = now10 / per;
            st<u8>(0x413) = u8(now10);
            if (old_steps != s32(steps)) {
                const s32 lv = s32(steps + st<u8>(0x40a)) - old_steps;
                if (lv <= 4) {
                    st<u8>(0x40a) = u8(lv);
                    rope::Creature* c = p->creature.get();
                    c->_168 = player_health_full(p);
                    actor_set_164(reinterpret_cast<engine::Actor*>(c), f32(c->_168));
                    gw(0x54) = u32(st<u8>(0x40a));
                    arg = 1;
                    hint_a = s32(f32(c->_168));
                    at<be<u32>>(p, 0x1b0) = 1u;
                }
            }
            gw(0x60) = u32(st<u8>(0x413));
            held = 3;
            break;
        }
        case 11: {
            const u32 per = st<be<u32>>(0x44);
            const u8 before = st<u8>(0x414);
            st<u8>(0x414) = u8(count + before);
            u32 now11 = u8(count + before);
            const u32 top = u8(player_stat_max(p, 11));
            if (now11 >= top) now11 = top;
            const s32 old_steps = s32(u32(before) / per);
            const u32 steps = now11 / per;
            st<u8>(0x414) = u8(now11);
            if (old_steps != s32(steps)) {
                const s32 lv = s32(steps + st<u8>(0x40b)) - old_steps;
                if (lv <= 5) {
                    st<u8>(0x40b) = u8(lv);
                    arg = 2;
                    st<be<f32>>(0x3f0) = f32(st<be<f32>>(0x14 + 4 * u32(u8(lv))));
                    gw(0x58) = u32(u8(lv));
                    hint_b = s32(f32(st<be<f32>>(0x14 + 4 * u32(st<u8>(0x40b)))));
                    at<be<u32>>(p, 0x1b0) = 1u;
                }
            }
            gw(0x64) = u32(st<u8>(0x414));
            held = 4;
            break;
        }
        case 14:
            eyes = true;
            break;
        default:
            break;
        }
    } else {
        if (stat != 14) return;
        const u32 old = bits();
        const u32 now = u16(old | 0x2000);
        st<be<u16>>(0x416) = u16(now);
        game::trophy_stat_raised(p, 14, u32(count), u32(b), now != old ? 1 : 0);
        eyes = true;
    }
    if (eyes) {
        const u8 v = u8(count + st<u8>(0x415));
        st<u8>(0x415) = v;
        if (u32(v) <= player_stat_max(p, 14)) held = 8;
    }
    gw(0x60) = u32(st<u8>(0x413));
    gw(0x64) = u32(st<u8>(0x414));
    gw(0x68) = u32(st<u8>(0x415));
    gw(0x70) = (bits() >> 2) & 1;
    gw(0x74) = (bits() >> 3) & 1;
    gw(0x78) = (bits() >> 4) & 1;
    gw(0x7c) = (bits() >> 5) & 1;
    gw(0x80) = (bits() >> 6) & 1;
    gw(0x6c) = (bits() >> 8) & 1;
    if (held != 0) {
        if (b != 0 && held == 8) {
            char name[48];
            std::sprintf(name, "MAT_FLASHMAT%d", b);
            u32 mat = 0;
            if (u8* d = static_cast<u8*>(engine::find_named(name)))
                mat = u32(*ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(d + 0x64)) + 0x38));
            prompt_queue_show(b, 0.0f, mat, arg);
        } else {
            prompt_queue_held(held, arg, hint_a, hint_b);
        }
    }
    game::trophy_stat_topped(p, stat, u32(count), u32(b));
}

// @gow1 00071790
bool player_all_upgraded(PlayerCtl*) {
    if (st<u8>(0x411) <= 3) return false;
    for (u32 o = 0x40c; o <= 0x410; ++o)
        if (st<u8>(o) <= 1) return false;
    return true;
}

// @gow1 0007afe8
void player_find_armour(PlayerCtl* p) {
    static const char* const kArmour[8] = {"goBreastPlate", "goHelmet",         "goShoulderGuardR", "goBracerR",
                                           "goGrieveR",     "goShoulderGuardL", "goBracerL",        "goGrieveL"};
    auto* w = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x24);   // 0x24
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x48) = 0u;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x44) = 0u;
    for (int i = 0; i < 8; ++i) w[i] = addr_of(engine::instance_from_name(kArmour[i]));
    for (int i = 0; i < 8; ++i) {
        auto* in = ptr<engine::Instance>(u32(w[i]));
        if (!in) continue;
        const u32 link =
            *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0xb8 + 4 * u32(g_00698648[15]));
        if (link && link != 0x14) {
            u8* part = ptr<u8>(link - 0x14);
            auto& c0 = *reinterpret_cast<be<u64>*>(part + 0xc0);
            auto& c8 = *reinterpret_cast<be<u64>*>(part + 0xc8);
            c0 = u64(c0) | 0x2000000000000000ull;
            c8 = u64(c8) & ~0x2000000000000000ull;
            engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(part), 0x40);
        }
        engine::ObjClass* c = engine::obj_class_of(in);
        c->vt->deactivate(c, in);
    }
    static const char* const kJoints[8] = {"vertebrae4", "head",     "rHumerus", "rRadius",
                                           "rTibia",     "lHumerus", "lRadius",  "lTibia"};
    engine::Model* m = p->creature->instance->model.get();
    auto* j = reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(p) + 0x14);   // 0x14
    for (int i = 0; i < 8; ++i) j[i] = u16(engine::model_find_joint(m, engine::name_hash(kJoints[i], 0)));
}

// @gow1 00072118
f32 player_health_full(PlayerCtl* p) {
    if (u32(p->_0c) & 8) return f32(p->creature->_168);
    return f32(st<be<f32>>(u32(st<u8>(0x40a)) * 4));
}

// @gow1 000782ec
void player_reset(PlayerCtl* p) {
    rope::Creature* c = p->creature;
    struct {
        be<u16> type;
        u8 _pad[2];
        be<u32> a, b, c, d;
    } msg{};
    msg.type = 0x3f7;
    engine::message_post(g_006cffd0[21].get(), ptr<void>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 4))),
                         &msg);
    magic::berserk_blade_enable(0);
    magic::rock_statue_break();
    engine::vcall<void>(c, 3, 1u);
    engine::actor_wake(c);
    orb::handles_release_level(g_level_system.hero_level.get());   // 0x539ba8
    blood_spots_clear();
    player_rage_set(p, 0);
    magic::raise_dead_end();
    rage_counters_clear();
    prompts_reset();
    script_counters_reset();
    u8* b = reinterpret_cast<u8*>(p);
    auto w = [&](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(b + off); };
    w(0x4c) = 0u;
    p->_0c = u32(p->_0c) & 0x18u;
    for (u32 o = 0x50; o <= 0x60; o += 4) w(o) = 0u;
    w(0x6c) = 0u;
    w(0x10) = 0u;
    w(0x64) = 0u;
    w(0x68) = 0u;
    w(0x8c) = 0u;
    *reinterpret_cast<be<f32>*>(b + 0x90) = f32(*reinterpret_cast<be<f32>*>(g_0052bbc0 + 0x28));
    w(0x1b0) = 0u;
    w(0x94) = 0u;
    Game* g = g_game_statics.game.get();
    w(0x1b8) = 1u;
    if (!g || u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + 0x157c)) != 0)
        *reinterpret_cast<be<f32>*>(b + 0x1b4) = f32(st<be<f32>>(0x3c));
    else
        w(0x1b4) = 0u;
    w(0x1c0) = 0u;
    w(0x1bc) = 0u;
    trophy_watch_reset();
}

// @gow1 000789ec
void player_stats_reset(PlayerCtl* p) {
    player_reset(p);
    rope::Creature* c = p->creature;
    st<be<u32>>(0x3d8) = 0u;
    engine::actor_set_164(c, f32(c->_168));
    st<be<f32>>(0x3ec) = f32(c->_164);
    st<be<u32>>(0x3f8) = 0u;
    st<u8>(0x415) = 0;
    st<be<u32>>(0x3f0) = 0u;
    for (u32 o = 0x40a; o <= 0x414; ++o) st<u8>(o) = 0;
    st<be<f32>>(0x3f4) = 100.0f;
    st<be<u16>>(0x416) = 0;
    for (u32 o = 0x3fc; o <= 0x408; o += 2) st<be<u16>>(o) = 0;
    c->_168 = player_health_full(p);
    engine::Instance* t = p->target;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x10c) = 0u;
    if (u32(t->state) & 4) {
        engine::ObjClass* tc = engine::obj_class_of(t);
        tc->vt->deactivate(tc, t);
    }
}

// @gow1 000714ac
void player_hud_sync(PlayerCtl*) {
    for (u32 i = 0; i < 6; ++i) gw(0x1d4 + 4 * i) = u32(st<be<u16>>(0x3fe + 2 * i));
    gw(0x54) = u32(st<u8>(0x40a));
    gw(0x58) = u32(st<u8>(0x40b));
    for (u32 i = 0; i < 6; ++i) gw(0x1ec + 4 * i) = u32(st<u8>(0x40c + i));
}

// @gow1 00078b1c
void player_stats_start(PlayerCtl* p) {
    st<u8>(0x3e8) = 0;
    st<be<u32>>(0x3e0) = 0u;
    st<be<u32>>(0x3dc) = 0u;
    st<be<u32>>(0x3e4) = 0u;
    st<u8>(0x3eb) = 0;
    st<u8>(0x3ea) = 0;
    st<u8>(0x3e9) = 0;
    player_stats_reset(p);
    gw(0x14) = 0xffffffffu;
    gw(0x18) = 0xffffffffu;
    gw(0x1d0) = 0xffffffffu;
    game_var_set(0x14, u32(s32(f32(st<be<f32>>(0x3ec)))));
    game_var_set(0x18, u32(s32(f32(st<be<f32>>(0x3f0)))));
    const u32 v = u32(st<be<u16>>(0x3fc));
    if (u32(gw(0x1d0)) != v) {
        gw(0x1d0) = v;
        gw(0x21c) = 2u;
        game_prompts_redraw(g_game_statics.game.get());
    }
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x1b8) = 1u;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x1b0) = 1u;
    player_hud_sync(p);
}

// @gow1 0007b2c8
void player_bind(PlayerCtl* p, engine::Obj* owner) {
    auto* in = ptr<engine::Instance>(u32(at<be<u32>>(owner, 0x18)));
    at<be<u32>>(in, 0xec) = u32(at<be<u32>>(in, 0xec)) | 1;

    auto* js = static_cast<rope::RopeJointSet*>(mem::heap_alloc(mem::heap_current(), 0x108, 0x10));
    rope::rope_joint_set_construct(js, g_006d0754);
    p->joints = js;
    orb::model_bone_weights(in->model.get(), &p->bones);

    vfs::TemplateInstance* t = vfs::template_instance(g_0053afa0.get(), u16(s32(at<be<s32>>(stats(), 0x48))), true);
    PlayerBrain* brain = player_brain_alloc(0x38);
    player_brain_construct(brain);
    auto* c = static_cast<rope::Creature*>(rope::creature_alloc());
    rope::creature_construct(c, owner, t, reinterpret_cast<u8*>(brain), 1);
    p->creature = c;
    if (c) c->listener = p;
    at<bep<void>>(engine::vcall<void*>(c, 15), 8) = &p->xform;
    const f32 health = at<be<f32>>(stats(), 0);
    c->_168 = health;
    engine::actor_set_164(c, health);
    rope::creature_set_scale(1.0f, 10.0f, c, 0x57cf53);
    c->_244 = 0x500000;
    c->body2 = engine::actor_make_body(in, nullptr);

    C4HandleDef hd;
    c4_handle_def_init(&hd, 0x3e7, 0, 0, 0, reinterpret_cast<void*>(hero_handle_run), nullptr, nullptr, 0, 0);
    engine::ObjClass* c4 = g_006cffd0[4].get();
    auto* h = static_cast<engine::ObjHdr*>(c4->vt->create(c4, reinterpret_cast<const engine::ObjDef*>(&hd)));
    if (hd.buf) mem::free_checked(hd.buf.get());
    g_player_handle = h;
    engine::instance_add_child(in, reinterpret_cast<engine::Obj*>(h));
    engine::ObjClass* hc = engine::obj_class_of(g_player_handle.get());
    hc->vt->activate(hc, g_player_handle.get());

    player_camera_init(p, in);
    engine::Instance* target = engine::instance_from_name("goTargetLK");
    p->target = target;
    engine::ObjClass* tc = engine::obj_class_of(target);
    tc->vt->deactivate(tc, target);
    p->target_off = 1;

    engine::C26Def nd;
    engine::c26_def_init(&nd, 8.0f, 30.0f, 0);
    engine::ObjClass* nc = g_006cffd0[engine::obj_class(nd.id)].get();
    auto* node = static_cast<engine::Node*>(nc->vt->create(nc, &nd));
    p->body = node;
    engine::c26_obj_set_flags(node, 0x400);
    node->joint = s16(-1);
    engine::node_touch(node);
    engine::ObjClass* bc = engine::obj_class_of(p->body.get());
    bc->vt->activate(bc, p->body.get());

    p->_7c = 0;
    p->_78 = 0;
    player_find_armour(p);
    player_stats_start(p);
    engine::Model* m = in->model.get();
    p->head_joint = u16(engine::model_find_joint(m, engine::name_hash("head", 0)));
    p->_72 = at<be<u16>>(c->tmpl->dir_block.get(), 0x270);
    engine::instance_wake_parts(in);
}

// @gow1 0007a3a4
void player_frame(PlayerCtl* p, u32 arg) {
    u8* cam = ptr<u8>(u32(at<be<u32>>(g_player_handle.get(), 0x4c)));
    if (!cam) return;
    if (s32(g_0053b080) == 0xb) {
        if (u32(at<be<u32>>(p, 0x10)) == 0) at<be<f32>>(sv(0x3e0), 0) = f32(at<be<f32>>(sv(0x3e0), 0)) + f32(g_0052b74c);
    } else if (u32(g_0053b084) == 0 && s32(g_0053b080) != 0xe) {
        return;
    }
    player_levels_refresh(p);
    rope::Creature* c = p->creature;
    player_grid_place(p);
    u8* js = static_cast<u8*>(p->joints.get());
    engine::Vec4 up;
    reinterpret_cast<engine::Vec4* (*)(engine::Vec4*, rope::Creature*)>(
        reinterpret_cast<const engine::ActorFn*>(c->vt.get())[4])(&up, c);
    const u8* in = reinterpret_cast<const u8*>(c->instance.get());
    at<engine::Vec4>(js, 0xa0) = up;
    at<engine::Vec4>(js, 0xb0) = *reinterpret_cast<const engine::Vec4*>(in + 0x50);
    engine::vcall<void>(js, 2);
    js = static_cast<u8*>(p->joints.get());
    const f32 fw = at<be<f32>>(js, 0xcc);
    const f32 fz = at<be<f32>>(js, 0xc8), fy = at<be<f32>>(js, 0xc4), fx = at<be<f32>>(js, 0xc0);
    f32 mx, my, mz, mw;
    if (fw > 0.0f) {
        mx = at<be<f32>>(js, 0xd0);
        mw = at<be<f32>>(js, 0xdc);
        mz = at<be<f32>>(js, 0xd8);
        my = at<be<f32>>(js, 0xd4);
    } else {
        mx = -f32(c->xf.m[8]);
        my = -f32(c->xf.m[9]);
        mz = -f32(c->xf.m[10]);
        mw = 0.0f;
    }
    {
        const bool hero_log = harness::g_var_hero_log.get() > 0;
        static u32 n = 0;
        if (hero_log && (n++ % 30) == 0) {
            const u8* pad = ptr<u8>(u32(at<be<u32>>(js, 4)));
            std::fprintf(stderr,
                         "herolog-pad %u: lx %02x ly %02x str %.2f stick %.2f %.2f w %.2f move %.2f %.2f %.2f w %.2f "
                         "bits %08x ctl10 %u var0 %u st %08x\n",
                         n - 1, pad[0x20], pad[0x21], f32(at<be<f32>>(const_cast<u8*>(pad), 0x44)), fx, fy, fw, mx, my,
                         mz, mw, u32(at<be<u32>>(js, 0x14)), u32(at<be<u32>>(p, 0x10)), u32(game_var0()),
                         u32(c->state));
        }
    }
    player_magic_select(p);
    player_hint_10(p);
    player_targets(p);
    player_commands(p);
    auto* in_move = engine::vcall<be<f32>*>(c, 10);
    if (game_var0() == 0 && u32(at<be<u32>>(p, 0x10)) == 0) {
        in_move[0] = mx;
        in_move[1] = my;
        in_move[2] = mz;
        in_move[3] = mw;
        in_move[4] = fx;
        in_move[5] = fy;
        in_move[6] = fz;
        in_move[7] = fw;
    }
    if (!(u32(c->state) & 0x10000000u) && u32(at<be<u32>>(p, 0x10)) == 0)
        engine::vcall<u32>(c, 2, u32(arg == 0 ? 1 : 4));
    if (s32(g_0053b080) == 0xb && game_var0() == 0 && u32(at<be<u32>>(p, 0x10)) == 0) {
        const f32 rate = at<be<f32>>(sv(0x3f8), 0);
        const f32 step = g_0052b750;
        const f32 speed = engine::vcall<f32>(c, 25);
        const f32 fill = rate * (step * (std::fmaf(speed, 0.25f, 0.75f) * f32(c->_158)));
        if (fill != 0.0f) {
            f32 v = fill + f32(at<be<f32>>(sv(0x3f0), 0));
            const f32 top = at<be<f32>>(sv(0x14 + 4 * u32(*sv(0x40b))), 0);
            if (v <= 0.0f) v = 0.0f;
            if (!(v < top)) v = top;
            at<be<f32>>(sv(0x3f0), 0) = v;
        }
        if (!(f32(c->_164) >= 1.0f)) {
            const f32 t = at<be<f32>>(p, 0x4c);
            if (f32(at<be<f32>>(sv(0x34), 0)) < t || (u32(c->state) & 0x08000000u)) {
                at<be<f32>>(p, 0x4c) = 0.0f;
                at<be<u32>>(sv(0x3dc), 0) = u32(at<be<u32>>(sv(0x3dc), 0)) + 1;
                game_flow_death();
                if (u32(c->state) & 0x08000000u) {
                    combat_ctl_reset(engine::vcall<CombatCtl*>(c, 12));
                    stance_reset(engine::vcall<CreatureStance*>(c, 11));
                    at<be<u32>>(p, 0x10) = 1u;
                }
            } else if (t >= 0.0f) {
                at<be<f32>>(p, 0x4c) = t + f32(g_0052b74c);
            }
        }
    }
    if (u32(c->state) & 0x200) {
        at<be<u32>>(cam, 0x860) = 1u;
    } else if (u32(c->state) & 0x40) {
        at<be<u32>>(cam, 0x860) = 2u;
    }
    player_stick_shake(p);
    player_hit_counter(p);
    player_berserk_blade(p);
    player_low_health(p);
    player_hud(p);
    player_rage_frame(p);
    player_context_prompt(p);
    if (rope::Creature* c2 = p->creature.get()) {
        if (engine::vcall<void*>(c2, 15)) {
            auto* g = static_cast<u8*>(engine::vcall<void*>(p->creature.get(), 15));
            if (u32 o = at<be<u32>>(g, 0xc); o != 0 && ptr<u8>(o)[0x1a0] == 0)
                group_link_reset(reinterpret_cast<GroupLink*>(g));
        }
    }
}

namespace {
PlayerCtl* ctl_of(Hfsm* h) { return &static_cast<Player*>(h->behaviour.get())->ctl; }

// @gow1 00368234
HfsmState* player_root_handle(HfsmState*, Hfsm* h, HfsmMsg* msg) {
    if (u32(msg->type) == 0x41e) ctl_of(h)->_88 = u32(msg->a);
    return nullptr;
}

// @gow1 00368108
void player_move_exit(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    auto* s = static_cast<PlayerMoveState*>(self);
    PlayerCtl* p = ctl_of(h);
    if (s32(s->_0c) != -1) {
        s->_0c = -1;
        p->creature->_158 = 1.0f;
        auto* anim = ptr<u8>(u32(at<be<u32>>(p->creature->instance->model.get(), 0x88)));
        at<be<f32>>(anim, 0x3c) = 1.0f;
    }
    if (self != next) {
        HfsmState* parent = s->parent.get();
        parent->vt->exit(parent, next, h, msg);
    }
}

HfsmState* player_move_die(PlayerMoveState* s, PlayerCtl* p) {
    rope::Creature* c = p->creature;
    engine::Instance* in = c->instance.get();
    engine::actor_set_164(c, 0.0f);
    engine::instance_deactivate_class(in, 0x11);
    group_link_set(static_cast<GroupLink*>(engine::vcall<void*>(c, 15)), nullptr);
    script_instance_died(in);
    return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(s->parent.get()) + 0x30);
}

// @gow1 003688d4
HfsmState* player_move_handle(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    auto* s = static_cast<PlayerMoveState*>(self);
    PlayerCtl* p = ctl_of(h);
    HfsmState* parent = s->parent.get();
    switch (u32(msg->type)) {
    case 0x64:
        s->_04 = u32(s->_04) + 1;
        player_frame(p, 0);
        return nullptr;
    case 0x74:
        if (s32(s->_0c) == s32(u32(msg->a))) {
            s->_0c = -1;
            p->creature->_158 = 1.0f;
        } else {
            u8* g = static_cast<u8*>(engine::vcall<void*>(p->creature.get(), 15));
            g[0x1a] = u8(g[0x1a] & ~3u);
        }
        return nullptr;
    case 0x414:
        if (s32(s->_0c) == -1) {
            const s32 r = engine::hfsm_timer_start(h, s32(u32(msg->a)));
            s->_0c = r;
            if (r != -1) p->creature->_158 = 0.01f;
        }
        return nullptr;
    case 0x407: {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        rope::Creature* c = p->creature;
        u8* combat = static_cast<u8*>(engine::vcall<void*>(c, 12));
        const u32 move = *reinterpret_cast<be<u16>*>(ptr<u8>(u32(g_player_obj)) + 0x72);
        if (u32(*reinterpret_cast<be<u32>*>(combat + 0x4c)) != 0) {
            if (s32(*reinterpret_cast<be<s32>*>(combat + 0x58)) != s32(move)) {
                combat_ctl_stop(reinterpret_cast<CombatCtl*>(combat));
                combat_ctl_set_move(reinterpret_cast<CombatCtl*>(combat), s16(move));
            }
        } else {
            combat_ctl_set_move(reinterpret_cast<CombatCtl*>(combat), s16(move));
        }
        auto* v = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0xd8);
        for (int i = 0; i < 4; ++i) v[i] = 0u;
        *reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(parent) + 0x28) =
            engine::hfsm_timer_start(h, s32(u32(st<be<u16>>(0x390))));
        u8* g = static_cast<u8*>(engine::vcall<void*>(c, 15));
        g[0x1a] = u8(g[0x1a] | 2u);
        return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(parent) + 0x24);
    }
    case 0x3fb:
        player_combat_move(p, s32(u32(msg->a)), s32(u32(msg->b)));
        return nullptr;
    case 0x3f9:
        at<be<u32>>(p, 0x10) = 1u;
        return nullptr;
    case 0x3fa:
    case 0x3f7:
        at<be<u32>>(p, 0x10) = 0u;
        return nullptr;
    case 0x3f0:
    case 0x405: {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        return player_move_die(s, p);
    }
    case 0x40a: {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        player_combat_move(p, s32(u32(msg->a)), s32(u32(msg->b)));
        return player_move_die(s, p);
    }
    default:
        return parent->vt->handle(parent, h, msg);
    }
}

// @gow1 003681a4
void player_idle_exit(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    if (next == self) return;
    HfsmState* parent = static_cast<PlayerIdleState*>(self)->parent.get();
    parent->vt->exit(parent, next, h, msg);
}

// @gow1 00368300
void player_s1ec_exit(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    auto* o = static_cast<u8*>(engine::vcall<void*>(ctl_of(h)->creature.get(), 15));
    o[0x1a] = u8(o[0x1a] & ~3u);
    if (next == self) return;
    HfsmState* parent = static_cast<PlayerState1ec*>(self)->parent.get();
    parent->vt->exit(parent, next, h, msg);
}

// @gow1 00368258
void player_s1f8_exit(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    engine::instance_activate_class(ctl_of(h)->creature->instance.get(), 0x11);
    if (next == self) return;
    HfsmState* parent = static_cast<engine::HfsmChildState*>(self)->parent.get();
    parent->vt->exit(parent, next, h, msg);
}

Player* player_of_root(HfsmState* root) { return reinterpret_cast<Player*>(reinterpret_cast<u8*>(root) - 0x1c8); }

// @gow1 00368434
HfsmState* player_s1f8_handle(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    PlayerCtl* p = ctl_of(h);
    const u32 type = msg->type;
    if (type == 0x64) {
        player_frame(p, 0);
        return nullptr;
    }
    HfsmState* parent = static_cast<engine::HfsmChildState*>(self)->parent.get();
    if (type != 0x3f7) return parent->vt->handle(parent, h, msg);
    HfsmState* cur = h->state.get();
    cur->vt->exit(cur, self, h, msg);
    Player* pl = player_of_root(parent);
    pl->move._0c = -1;
    pl->move._08 = -1;
    pl->move._04 = 0;
    pl->idle._04 = 0;
    engine::actor_wake(p->creature.get());
    return &pl->idle;
}

const engine::HfsmStateVt k_player_root_vt = {player_root_handle, engine::hfsm_state_exit_none};   // @gow1 004d3260
const engine::HfsmStateVt k_player_move_vt = {player_move_handle, player_move_exit};                      // @gow1 004d3270
const engine::HfsmStateVt k_player_idle_vt = {player_idle_handle, player_idle_exit};               // @gow1 004d3280
const engine::HfsmStateVt k_player_s1ec_vt = {player_s1ec_handle, player_s1ec_exit};                      // @gow1 004d3290
const engine::HfsmStateVt k_player_s1f8_vt = {player_s1f8_handle, player_s1f8_exit};               // @gow1 004d32a0

// @gow1 00368568
void player_destruct(engine::Behaviour* b) {
    auto* pl = static_cast<Player*>(b);
    gowc::game::player_ctl_destruct(&pl->ctl);
    engine::behaviour_destruct(b);
}

// @gow1 003685fc
void player_destroy(engine::Behaviour* b) {
    player_destruct(b);
    mem::free(b);
}

// @gow1 000e0494
HfsmState* player_enter(engine::Behaviour* b, Hfsm* h, HfsmMsg*) {
    auto* pl = static_cast<Player*>(b);
    player_bind(&pl->ctl, &h->obj);
    auto* in = ptr<u8>(u32(at<be<u32>>(&h->obj, 0x18)));
    at<be<u32>>(in, 0xec) = u32(at<be<u32>>(in, 0xec)) | 1;
    pl->idle._04 = 0;
    pl->move._0c = -1;
    pl->move._04 = 0;
    pl->move._08 = -1;
    engine::actor_wake(pl->ctl.creature.get());
    return &pl->idle;
}

const engine::BehaviourVt k_player_vt = {player_destruct, player_destroy, player_enter};   // @gow1 004d3228
}

// @gow1 000e03d0
void* player_create(behavior::BehaviorType*) {
    auto* pl = static_cast<Player*>(mem::heap_alloc(mem::heap_current(), sizeof(Player), 0x10));
    pl->vt = &k_player_vt;
    player_ctl_construct(&pl->ctl);
    pl->root.vt = &k_player_root_vt;
    pl->move.vt = &k_player_move_vt;
    pl->move.parent = &pl->root;
    pl->idle.parent = &pl->move;
    pl->idle.vt = &k_player_idle_vt;
    pl->s1ec.vt = &k_player_s1ec_vt;
    pl->s1ec.parent = &pl->root;
    pl->s1f8.parent = &pl->root;
    pl->s1f8.vt = &k_player_s1f8_vt;
    return pl;
}

namespace {

u8* item_wad_level(const char* name) {
    auto* world = static_cast<engine::World*>(static_cast<engine::ClassSet*>(static_cast<void*>(g_006cffd0[27].get())));
    const engine::Bank& bank = world->banks.get()[u32(world->bank)];
    engine::ObjHdr* h = bank.items.get()[u32(world->base_slot)].get();
    auto* base = h ? reinterpret_cast<engine::LevelClass*>(reinterpret_cast<u8*>(h) - 4) : nullptr;
    return reinterpret_cast<u8*>(engine::level_class_find(base, name));
}

void item_slot_frame(s32 slot, s32 number, be<u32>& kept, void (*keep)(u32), const char* wad) {
    ItemSlot* it = g_level_system.items[slot].get();
    if ((u32(it->flags) & 2) && s32(s16(u16(it->number))) == number) {
        if (u32(it->flags) & 4) return;
        keep(0);
        g_level_system.items[slot]->flags = u32(g_level_system.items[slot]->flags) | 4;
        level_perm_wad_prefill(item_wad_level(wad));
        return;
    }
    if (u32(kept) == 0) keep(1);
    else level_item_load(slot, number);
}

}

// @gow1 0007a958
void player_items_frame(PlayerCtl* p) {
    u8* ps = g_0053aaa4 + 0x78;
    ps[0] = u8(u32(gw(0x1ec)));
    ps[1] = u8(u32(gw(0x1f0)));
    ps[2] = u8(u32(gw(0x1f4)));
    ps[3] = u8(u32(gw(0x1f8)));
    ps[4] = u8(u32(gw(0x1fc)));
    ps[5] = u8(u32(gw(0x200)));
    const s32 blades = s32(u32(gw(0x200)) & 0xff);
    auto* actor = reinterpret_cast<engine::Actor*>(p->creature.get());
    auto* aura = reinterpret_cast<CreatureAura* (*)(engine::Actor*)>(actor->vt.get()[13])(actor);
    ItemSlot* w = g_level_system.items[0].get();
    const u32 wflags = w->flags;
    if ((wflags & 2) && s32(s16(u16(w->number))) == blades) {
        if (!(wflags & 4)) {
            auto& af = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(aura) + 0x74);
            af = u32(af) & ~1u;
            g_level_system.items[0]->flags = u32(g_level_system.items[0]->flags) | 4;
            level_perm_wad_prefill(item_wad_level("WAD_R_Wpn"));
        }
    } else if (aura_put_away(aura)) {
        aura_release(aura);
        level_item_load(0, blades);
    } else {
        aura_put_away_all(aura);
    }
    item_slot_frame(1, s32(player_item_level(p, 5)), magic::g_thunderbolt_kept, magic::thunderbolt_keep, "WAD_R_Thblt");
    item_slot_frame(2, s32(player_item_level(p, 6)), magic::g_raise_dead_kept, magic::raise_dead_keep, "WAD_R_Rdead");
    item_slot_frame(3, s32(player_item_level(p, 4)), magic::g_medusa_head_kept, magic::medusa_head_keep, "WAD_R_Medhd");
    item_slot_frame(4, s32(player_item_level(p, 3)), g_sub_track_ranges.cancel, magic::lightning_set_cancel, "WAD_R_Lghtn");
    item_slot_frame(5, s32(player_item_level(p, 7)), magic::g_berserk_blade_kept, magic::berserk_blade_keep, "WAD_R_Brsrk");
}

// @gow1 00079e54
void player_state_snapshot(u8* dst) {
    u8* actor = ptr<u8>(u32(*ptr<be<u32>>(u32(g_player_obj) + 4)));
    *reinterpret_cast<be<u32>*>(g_0053aaa4 + 0x48) = 0u;
    u8 s[0x90];
    std::memcpy(s, g_0053aaa4, 0x90);   // @lib gow1 0031c028
    be<f32> health, magic, orbs;
    orb::orbs_pending_points(&health, &magic, &orbs);
    auto f = [](u8* p, u32 off) -> be<f32>& { return *reinterpret_cast<be<f32>*>(p + off); };
    f(s, 0x58) = f32(f(actor, 0x164));
    f32 h = f32(f(s, 0x58)) + f32(health);
    const f32 hmax = f(actor, 0x168);
    if (!(h < hmax)) h = hmax;
    f32 m = f32(f(s, 0x5c)) + f32(magic);
    const f32 mmax = st<be<f32>>(0x14 + 4 * u32(g_0053aaa4[0x77]));
    f(s, 0x58) = h;
    if (!(m < mmax)) m = mmax;
    f(s, 0x5c) = m;
    auto& red = *reinterpret_cast<be<u16>*>(s + 0x68);
    const s32 sum = s32(u16(red)) + s32(f32(orbs));
    red = u16(sum > 59999 ? 60000 : sum);
    std::memcpy(s, actor + 8, 0x40);
    *reinterpret_cast<be<u32>*>(s + 0x40) = u32(*reinterpret_cast<const be<u32>*>(actor + 0x160)) & 0xffff3bffu;
    std::memcpy(dst, s, 0x90);   // @lib gow1 0031c5ec
}

// @gow1 00079310
void player_state_restore(const u8* src) {
    auto* p = ptr<PlayerCtl>(u32(g_player_obj));
    const u32 deaths = st<be<u32>>(0x3dc);
    const u32 keep_50 = st<be<u32>>(0x3e4);
    rope::Creature* c = p->creature;
    player_stats_reset(p);
    std::memcpy(g_0053aaa4, src, 0x90);   // @lib gow1 0031c5ec
    if (u32(g_0053b124) != 0) {
        st<be<u32>>(0x3dc) = 0u;
    } else {
        st<be<u32>>(0x3dc) = deaths;
        st<be<u32>>(0x3e4) = keep_50;
    }
    u8* cb = reinterpret_cast<u8*>(c);
    std::memcpy(cb + 8, g_0053aaa4, 0x40);
    engine::vcall<void>(c, 5, g_0053aaa4);
    *reinterpret_cast<be<u32>*>(cb + 0x160) = 0u;
    *reinterpret_cast<be<u32>*>(cb + 0x160) = u32(st<be<u32>>(0x3d4));
    c->_168 = player_health_full(p);
    be<u32>& f2c4 = *reinterpret_cast<be<u32>*>(cb + 0x2c4);
    if (u16(st<be<u16>>(0x416)) & 0x100)
        f2c4 = (u32(f2c4) & 0xffdfffdfu) | 0x200020u;
    else
        f2c4 = u32(f2c4) & 0xffdfffdfu;
    const f32 saved = st<be<f32>>(0x3ec);
    f32 h;
    if (u32(g_0053b124) != 0) {
        h = saved <= 2.0f ? 2.0f : saved;
    } else {
        h = saved <= 25.0f ? 25.0f : saved;
        const u32 n = st<be<u32>>(0x3dc);
        if (n > 3) {
            const f32 more = std::fmaf(f32(u32(n - 3)), 10.0f, h);
            const f32 max = c->_168;
            h = more >= max ? max : more;
            if (!(saved >= 75.0f) && !(h < 75.0f)) h = 75.0f;
        }
    }
    st<be<f32>>(0x3ec) = h;
    engine::actor_set_164(c, h);
    rope::creature_apply_template(c);
    gw(0x14) = 0xffffffffu;
    gw(0x18) = 0xffffffffu;
    gw(0x1d0) = 0xffffffffu;
    Game* g = g_game_statics.game.get();
    const s32 hp = s32(f32(st<be<f32>>(0x3ec)));
    if (s32(u32(gw(0x14))) != hp) {
        gw(0x14) = u32(hp);
        gw(0x214) = 2u;
        game_prompts_redraw(g);
    }
    const s32 mp = s32(f32(st<be<f32>>(0x3f0)));
    if (s32(u32(gw(0x18))) != mp) {
        gw(0x18) = u32(mp);
        gw(0x218) = 2u;
        game_prompts_redraw(g);
    }
    const u32 orbs = u16(st<be<u16>>(0x3fc));
    if (u32(gw(0x1d0)) != orbs) {
        gw(0x1d0) = orbs;
        gw(0x21c) = 2u;
        game_prompts_redraw(g);
    }
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + 0x1b0) = 1u;
    player_hud_sync(p);
}

}

extern "C" gowc::u8 g_0053ad48[0x1c];

namespace gowc::game {

struct PlayerStatsState;
extern PlayerStatsState g_player_stats_state;   // 0x53ad70

u8* player_block_at(u32 off) {
    if (off < 0x394) return reinterpret_cast<u8*>(&g_player_stats_tweaks) + off;
    if (off < 0x628) return g_0053aaa4 + (off - 0x394);
    if (off < 0x62c) return reinterpret_cast<u8*>(&g_player_obj) + (off - 0x628);
    if (off < 0x630) return reinterpret_cast<u8*>(&g_player_cam_target) + (off - 0x62c);
    if (off < 0x638) return g_player_block_630 + (off - 0x630);
    if (off < 0x654) return g_0053ad48 + (off - 0x638);
    if (off >= 0x658 && off < 0x660) return g_player_block_658 + (off - 0x658);
    if (off >= 0x6f4 && off < 0x6f8) return reinterpret_cast<u8*>(&g_player_handle) + (off - 0x6f4);
    if (off >= 0x660 && off < 0x700) return reinterpret_cast<u8*>(&g_player_stats_state) + (off - 0x660);
    gowc::fatal("player block offset 0x%x has no global here", off);
}

}
