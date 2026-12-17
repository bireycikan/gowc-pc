#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>

#include "gow2/engine/pc_frames2.h"   // PC: per-frame shares at an unlocked frame rate
#include "platform/harness/harness.h"
#include "gow1/core/behavior_types.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/listener.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/util_rng.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/model.h"
#include "gow1/foe/fight_grid.h"
#include "engine/game/watched_xform.h"
#include "gow1/render/video.h"
#include "gow1/core/trig.h"
#include "gow2/engine/coll2.h"
#include "sdk/libc.h"
#include "gow2/engine/dyna_desc.h"
#include "gow1/game/actor.h"
#include "gow2/game/c4_handle2.h"
#include "sdk/cxxrt.h"
#include "gow1/rope/rope.h"

extern "C" {
extern gowc::u8 g_0058cc30[];
extern gowc::u8 g_00576868[0x28c];

extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_00576b08[0x160];
extern gowc::be<gowc::u32> g_0057664c[2];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::be<gowc::u32> g_00576838;
extern gowc::be<gowc::f32> g_00570580;
extern gowc::be<gowc::u32> g_00570584;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_005753e0;
extern gowc::u8 g_005753e4[];
extern "C++" { namespace gowc::game { void enemy1_meter_show2(gowc::u8* ai); } }   // 0x452f8
extern "C++" { namespace gowc::game { gowc::s32 script_entity_index2(gowc::u32 instance); } }   // 0x21200

extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u16> g_005434a0;
}

namespace gowc::mem { Heap* heap_of(u32 addr); }   // 0x2624fc

namespace gowc::game { void reactive_obj_move_stop2(u8* o, u32 set); }   // 0x989d8
namespace gowc::engine { struct C4Obj; }
namespace gowc::game { void scr_seek_rider2(engine::C4Obj* co); void scr_seek_mount2(engine::C4Obj* co); }   // 0x130ca0
namespace gowc::engine {
void* find_named_hash2(u32 hash, u8* level);               // 0x232f44
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);                     // 0xf8248
extern const BehaviourVt k_behaviour_base_vt2;             // 0x5122c8
struct Actor;
void actor_set_164(Actor* a, f32 v);                       // 0x62228
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
s32 hfsm2_timer_start(Hfsm* h, u32 ms);                    // 0x22ce8c
void hfsm2_timer_stop(Hfsm* h, s32 i);                     // 0x22db48
void anim_player_update2(Obj* anim);                       // 0x20e67c
f32 obj_time_rate2(ObjHdr* o, s32 group);                  // 0x24be88
bool node_update_world(WorldNode* n, u64 stamp);           // 0x24b408
extern be<u64> g_xform_stamp;                              // 0x56b8b0
void enemy1_exit_none(HfsmState*, HfsmState*, Hfsm*, HfsmMsg*);
}

namespace gowc::foe {
struct PatrolSite;
struct EnemyAi;
void enemy_path_find(f32 width, PatrolSite* s, u16 from, u16 to, be<u16>* out);
u16 enemy_path_next(f32 width, PatrolSite* s, u16 from, u16 to);
void enemy_ai_steer(EnemyAi* a, engine::Vec4 move, engine::Vec4 look, engine::Vec4 face);
void enemy1_exit_none(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);
void enemy1_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);
void enemy1_data_child_exit(engine::HfsmState*, engine::HfsmState*, engine::Hfsm*, engine::HfsmMsg*);
}

namespace gowc::game {
u32 hfsm_used_up2(engine::Hfsm* h);   // 0x20b6c
void creature_release_extra2(u8* c);   // 0x9ba40
u8* level_perm_or_innermost2();                            // 0x40cbc
s32 enemy_ai_block2(u8* a, u32 attacker, u32 data, s32 move, u32 mask);   // 0x4773c
f32 enemy_ai_damage_rate2(u8* a, s32);                     // 0x467a4
s32 sphere_in_view2(engine::Vec4 s);                       // 0x8a670
void creature_set_state_byte2(u8* c, u32 v);               // 0x9c27c
void game_prompts_redraw2(u32 g);                          // 0x31bc0
void hit_volumes_clear2(u8* hv);                           // 0xe56a0
void* std_effects_alloc2(u8* level);                       // 0xde344
void std_effects_construct2(u8* e);                        // 0xdddb0
void* creature_alloc2(u8* level);                          // 0x9b938
void creature_construct2(u8* c, engine::Obj* owner, u8* tmpl, void* brain, u32 player);   // 0x9f120
void creature_movement_setup2(f32 scale, f32 shadow, u8* c, u32 flags);   // 0x9ce74
void creature_movement_init2(u8* c);                       // 0x9ca60
void actor_wake_tree2(u8* a);                              // 0x65eac
void actor_tree_deactivate_10_2(u8* a);                    // 0x66144
void actor_sleep_tree2(u8* a);                             // 0x65c4c
void actor_set_alpha2(f32 alpha, u8* a);                   // 0x65964
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag);   // 0x62934
u32 hit_volumes_has_tag2(u8* hv, const char* name);        // 0xe44dc
void move_events2(u8* m);                                  // 0xea0ec
u8* actor_effects_start2(f32 a, f32 b, f32 c, u8* actor, s32 which);   // 0x62ae8
void stat_add2(u32 which, s32 n);                          // 0xce150
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c
void enemy_ai_gone2(u8* a);                                // 0x46580
void actor_hit_volume_unmark2(u8* a);                      // 0x63688
u32 script_instance_end2(engine::Instance* in);            // 0x20e44
u32 body_find_named2(u8* body, u32 hash);                  // 0xe3bcc
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);  // 0xec2e0
f32 stance_frame2(u8* s, f32 seek, f32 b, f32 c, f32 d, f32 e, f32 ff, f32 g, f32 h, s32 on);   // 0xcedd0
void hit_volumes_frame2(u8* hv);                           // 0xef69c
void group_link_set2(u8* l, u8* g);                        // 0xe194c
bool group_link_fits2(u8* l, u32 n);                       // 0xe1768
u8* screen_obj2();                                         // 0x11f528
void actor_tree_activate_10_2(u8* a);                      // 0x664dc
void creature_release2(u8* c, u32 wake);                   // 0x9e9c8
void stat_add2(u32 which, s32 n);                          // 0xce150
void script_entities_in_sphere2(engine::Vec4 sphere, void (*fn)(u8* instance, void* arg), void* arg);   // 0x1bba8
void actor_hit_volume_mark2(u8* a);                        // 0x636bc
u8* hv_target2(u8* hv);                                    // 0xe35a0
u8* difficulty_row2();
u8* ai_pick2(u8* blk, u8* c, u8* obj);                     // 0x12bb4
u8* ai_choose2(f32 dist, u8* blk, u8* leaf, u8* c, u8* obj, u32, u16 room_a, u16 room_b);   // 0x13af4
f32 hv_take_hit2(f32 dmg, u8* hv, u32 r4, u32 attacker, s32 move, s32 cls, u32 want, engine::Vec4 push, u32 team,
                 u32 flags);                               // 0xeeeac

// @gow2 00046444
void enemy_ai_take_damage2(u8* a, s32 damage) {
    u8* c = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(a + 4)));
    u8* hv = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(c + 0x1c0)));
    hv_take_hit2(f32(s64(damage)), hv, u32(damage), 0, -1, -1, 0, engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f}, 0, 0xf);
}
}

namespace gowc::engine {
void enemy_ai_stand2(u8* a);   // 0x46b20
s32 enemy_ai_can_fight2(u8* a, u8* foe);                   // 0x45130
s32 enemy_ai_can_reach2(u8* a, u8* foe);                   // 0x4806c
void enemy_ai_target_look2(u8* a, u8* foe, s32 mode);      // 0x50874
void enemy_ai_look_grid2(u8* a, u8* foe, s32 mode);        // 0x50d04
void enemy_ai_look_around2(u8* a);                         // 0x4b18c
Vec4* creature_point2(Vec4* out, u8* c);                   // 0x4c23c
void enemy_ai_seek_site_step2(u8* a);                      // 0x4f33c
void enemy_ai_seek_target_step2(u8* a);                    // 0x4ec7c
s32 enemy_ai_hit_wait_done2(u8* a);                       // 0x450a8
void enemy_ai_seen2(u8* a, u32 h);                         // 0x457a0
void enemy_ai_head_to2(u8* a, Vec4 p, const Mat4* m);      // 0x45308
}

namespace gowc::engine {
void enemy_ai_patrol_from2(u8* a, s32 num);   // 0x4b6ec
void enemy_ai_chase_on2(u8* a);   // 0x46674
namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
be<u16>& h16(void* base, u32 off) { return at<be<u16>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel(u8* at_) {
    const u32 o = *reinterpret_cast<be<u32>*>(at_);
    return o ? ptr<u8>(addr_of(at_) + o) : nullptr;
}
using VFn = void (*)();
template <class R = void, class... A>
R vc(void* o, u32 slot, A... a) {
    auto* vt = ptr<const VFn>(u32(w(o, 0)));
    return reinterpret_cast<R (*)(void*, A...)>(vt[slot])(o, a...);
}
u8* world_current_level() {
    ObjClass* wc = obj_class_by_index(0x16);
    return p8(wc->vt->slot_48(wc));
}
u8* data_of(Hfsm* h) { return reinterpret_cast<u8*>(push_pull_data(h)); }
u8* owner_of(Hfsm* h) { return reinterpret_cast<u8*>(h->obj.owner.get()); }
void post(u8* instance, u16 type) {
    u8 m[0x14] = {};
    at<be<u16>>(m, 0) = type;
    message_post2(class_by_type(0x13), instance, m);
}
bool enemy1_log() {
    static const int on = std::getenv("GOWC_EN1LOG") ? 1 : 0;
    return on != 0;
}
}

void enemy_ai_destruct2(u8* a);   // 0x4a840
void enemy_ai_destroy2(u8* a);    // 0x4a4ec
void site_release2(u8* s);        // 0x52b58

namespace {
#define R(fn) reinterpret_cast<VFn>(fn)
u32 ai_mode_bit_200(u8* ai) { return u16(h16(ai, 0x78)) & 0x200; }   // 0x39c59c
u32 ai_byte_90(u8* ai) { return ai[0x90]; }                            // 0x39c5ac
f32 ai_radius(u8* ai) { return f(ai, 0x70); }                         // 0x39c5b4
const VFn k_enemy_ai_vt2[] = {R(enemy_ai_destruct2), R(enemy_ai_destroy2), R(game::enemy_ai_damage_rate2), R(ai_mode_bit_200), R(game::enemy_ai_block2),
                              R(ai_byte_90), R(ai_radius)};   // 0x511378
#undef R
}

// @gow2 0039c59c
// @gow2 0039c5ac
// @gow2 0039c5b4

// @gow2 000463a4 @gow2 0004755c
void enemy_ai_base_construct2(u8* a) {
    w(a, 0) = 0x005113c8u;
    w(a, 4) = 0u;
    w(a, 8) = 0u;
    w(a, 0) = 0x005113a0u;
    w(a, 0x10) = 0u;
    w(a, 0x18) = 0u;
    w(a, 0x14) = 0u;
    w(a, 0x2c) = 0u;
    w(a, 0xc) = 0u;
    auto* n = static_cast<u8*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    u8* head = g_00576868 + 0x280;
    w(n, 4) = 0u;
    w(n, 8) = addr_of(a);
    const u32 last = w(head, 4);
    w(n, 0) = addr_of(head);
    w(head, 4) = addr_of(n);
    w(n, 4) = last;
    w(p8(last), 0) = addr_of(n);
}

// @gow2 000479a0 @gow2 000478c4
void enemy_ai_base_destruct2(u8* a) {
    w(a, 0) = 0x005113a0u;
    u8* head = g_00576868 + 0x280;
    u32 n = w(head, 0);
    while (n != addr_of(head) && u32(w(p8(n), 8)) != addr_of(a)) n = w(p8(n), 0);
    if (n != addr_of(head)) {
        u8* nd = p8(n);
        const u32 prev = w(nd, 4);
        w(p8(prev), 0) = u32(w(nd, 0));
        const u32 next = w(nd, 0);
        w(nd, 0) = 0u;
        w(p8(next), 4) = prev;
        w(nd, 4) = 0u;
        mem::pool_free(mem::g_heaps.pool_12.get(), nd);
    }
    if (u8* site = p8(w(a, 0x2c))) site_release2(site);
    w(a, 0) = 0x005113c8u;
}

// @gow2 000470ac
void enemy_ai_base_delete_c17(u8* a) {
    enemy_ai_base_destruct2(a);
    mem::free_checked(a);
}

// @gow2 00045a24
void enemy_ai_reset2(u8* a) {
    w(a, 0x54) = 0u;
    const s32 r = rng_below(&g_rng, 10);
    h16(a, 0x7a) = 0;
    a[0x8a] = u8(r);
    w(a, 0x58) = 0u;
}

// @gow2 00045998
void enemy_ai_reroll2(u8* a) { a[0x8a] = u8(rng_below(&g_rng, 0x14)); }

// @gow2 000469b4 @gow2 000468d8
void enemy_ai_construct2(u8* a) {
    enemy_ai_base_construct2(a);
    w(a, 0) = addr_of(k_enemy_ai_vt2);
    f(a, 0x40) = 0.0f;
    f(a, 0x4c) = 0.0f;
    f(a, 0x44) = 0.0f;
    f(a, 0x48) = 0.0f;
    a[0x90] = 1;
    a[0x98] = 0xff;
    w(a, 0x60) = 2u;
    f(a, 0x6c) = 1.0f;
    h16(a, 0x78) = 4;
    f(a, 0x68) = 1.0e30f;
    a[0x8b] = 0;
    w(a, 0x5c) = 0u;
    f(a, 0x94) = 0.0f;
    w(a, 0x64) = 0u;
    w(a, 4) = 0u;
    a[0x91] = 0;
    w(a, 0xc) = 0u;
    w(a, 0x38) = 0u;
    h16(a, 0x74) = 0;
    h16(a, 0x76) = 0;
    h16(a, 0x32) = 0;
    f(a, 0x80) = 0.0f;
    f(a, 0x7c) = 0.0f;
    f(a, 0x8c) = 0.0f;
    a[0x99] = 0xff;
    enemy_ai_reset2(a);
}

// @gow2 000466d8
void enemy_ai_hit_move2(u8* a, u32 hash, s32 now) {
    u8* c = p8(w(a, 4));
    u8* set = static_cast<u8*>(find_named_hash2(hash, p8(w(c, 0xc))));
    if (!set) return;
    game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, u32(now));
    const u16 mode = u16(u16(h16(a, 0x78)) | 0x400);
    h16(a, 0x78) = mode;
    if (mode & 0x20) w(a, 0x64) = u32(w(a, 0x64)) | 0x20u;
    w(a, 0x5c) = addr_of(rel(set));
    a[0x8b] = 0;
}

// @gow2 000457f4
void enemy_ai_drop_target2(u8* a) {
    const u32 t = w(a, 0x54);
    if (!t) return;
    u8 m[0x14] = {};
    at<be<u16>>(m, 0) = 0x3f4;
    w(m, 4) = t;
    message_post2(class_by_type(0x13), p8(w(p8(w(a, 4)), 4)), m);
}

// @gow2 00048988
void enemy_ai_hunt_hero2(u8* a) {
    w(a, 0x64) = u32(w(a, 0x64)) | 1u;
    h16(a, 0x78) = u16(u16(h16(a, 0x78)) | 0x800);
    u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
    u32 hd = 0;
    if (const u32 pl = g_00577968) {
        if (u8* head = p8(w(p8(w(p8(w(p8(pl), 4)), 4)), 0xf4))) {
            for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
                if (!(u32(w(n, 8)) & 0xe0000000u)) {
                    hd = w(n, 8);
                    break;
                }
            }
        }
    }
    w(hv, 0x48) = hd;
    if (!(hd & 0xe0000000u)) {
        u8* e = p8(u32(g_00577518) + 8 + (hd & 0x1ff) * 12);
        if (u32(w(e, 0)) == hd) {
            if (u8* t = p8(w(e, 8))) {
                Vec4 v;
                void* const* vt = reinterpret_cast<bep<void* const>*>(t)->get();
                reinterpret_cast<void (*)(Vec4*, u8*, u32)>(vt[32])(&v, t, 0);
                f(hv, 0x20) = f32(v.x);
                f(hv, 0x24) = f32(v.y);
                f(hv, 0x28) = f32(v.z);
                f(hv, 0x2c) = f32(v.w);
                f(hv, 0x5c) = -1.0f;
            }
        }
    }
    enemy_ai_drop_target2(a);
}

// @gow2 00045d18
void enemy_ai_set_team2(u8* a) {
    u8* t = p8(w(a, 0x38));
    u8* c = p8(w(a, 4));
    u8* in = p8(w(c, 4));
    const bool good = u16(h16(t, 2)) & 1;
    if (good) {
        if (!(u32(w(in, 0xec)) & 1)) {
            w(a, 0x58) = 2u;
            w(in, 0xec) = (u32(w(in, 0xec)) & ~3u) | 1u;
            enemy_ai_drop_target2(a);
        }
    } else if (!(u32(w(in, 0xec)) & 2)) {
        w(a, 0x58) = 1u;
        w(in, 0xec) = (u32(w(in, 0xec)) & ~3u) | 2u;
        enemy_ai_drop_target2(a);
    }
    u8* b = rel(p8(w(a, 0x3c)) + 8);
    f32 r = f(b, 4);
    const f32 r0 = f(b, 0);
    if (!(r > r0)) r = r0;
    if (f32(f(c, 0x174)) != r) f(c, 0x174) = r;
    game::creature_movement_init2(c);
}

namespace {
be<s32>& site_count() { return at<be<s32>>(g_00576b08, 0); }
u8* site_entry(s32 i) { return g_00576b08 + 4 + u32(i) * 8; }
void sites_changed() { w(g_00576b08, 0x104) = u32(render::g_video.frame); }
f32 site_point_width(u8* s, u32 i) {
    u8* path = p8(w(s, 0x10));
    return f(p8(u32(w(path, 0x30)) + u32(w(s, 0x14)) + i * u32(w(p8(w(path, 0x20)), 0x4c))), 0);
}
}

// @gow2 000527c4
void site_use2(u8* s) {
    const s32 n = site_count();
    for (s32 i = 0; i < n; ++i) {
        if (u32(w(site_entry(i), 4)) == addr_of(s)) {
            w(site_entry(i), 0) = u32(w(site_entry(i), 0)) + 1;
            return;
        }
    }
    w(site_entry(n), 4) = addr_of(s);
    w(site_entry(n), 0) = 1u;
    site_count() = n + 1;
    sites_changed();
}

// @gow2 00052860
u8* site_find2(u8* path) {
    const s32 n = site_count();
    for (s32 i = 0; i < n; ++i) {
        u8* s = p8(w(site_entry(i), 4));
        if (u32(w(s, 0x10)) == addr_of(path)) return s;
    }
    return nullptr;
}

// @gow2 00052b58
void site_release2(u8* s) {
    const s32 n = site_count();
    s32 i = 0;
    for (; i < n; ++i)
        if (u32(w(site_entry(i), 4)) == addr_of(s)) break;
    if (i == n) return;
    u8* e = site_entry(i);
    const s32 uses = s32(u32(w(e, 0))) - 1;
    w(e, 0) = u32(uses);
    if (uses > 0) return;
    std::memmove(e, e + 8, u32(n - i) * 8);
    site_count() = s32(site_count()) - 1;
    sites_changed();
    if (s) mem::free_checked(s);
}

// @gow2 00044f64
s32 enemy_levels2(u32 any, be<u32>* out) {
    if (!(any & 1)) return 0;
    u8* l0 = p8(g_0057664c[0]);
    out[0] = w(l0, 0x14);
    const u32 i = (u32(w(l0, 0x24)) >> 3) & 1;
    u8* l1 = p8(g_0057664c[1]);
    out[i] = w(l1, 0x14);
    return s32(i + ((u32(w(l1, 0x24)) >> 3) & 1));
}

// @gow2 002bd4bc
void* waypoint_find_in2(const char* name, s32 count, const be<u32>* levels) {
    char full[0x60];
    std::snprintf(full, sizeof full, "CLI_WYP_%s", name);
    void* found = find_named(full);
    for (s32 i = 0; !found && i < count && levels; ++i) {
        u8* lvl = p8(levels[i]);
        ObjClass* c = class_by_type(u16(h16(lvl, 6)));
        c->vt->slot_40(c, reinterpret_cast<ObjHdr*>(lvl + 4));
        found = find_named(full);
        ObjClass* world = obj_class_by_index(0x16);
        world->vt->slot_44(world);
    }
    return found;
}

// @gow2 0004ab6c
void creature_frame2(u8* c, Mat4* out) {
    auto row = [&](u32 r, u32 off, bool neg) {
        for (u32 k = 0; k < 4; ++k) {
            const f32 v = f(c, off + 4 * k);
            out->m[r * 4 + k] = neg ? -v : v;
        }
    };
    if (!c) {
        *out = Mat4{};
        out->m[0] = out->m[5] = out->m[10] = out->m[15] = 1.0f;
        return;
    }
    const u32 fl = w(c, 0x168);
    if (fl & 0x30) {
        row(0, 0x50, false);
        row(1, 0x70, false);
        row(2, 0x60, false);
    } else if (fl & 0x800) {
        row(0, 0x50, false);
        row(1, 0x60, true);
        row(2, 0x70, false);
    } else {
        for (u32 r = 0; r < 4; ++r) row(r, 0x50 + 0x10 * r, false);
    }
}

// @gow2 00052c4c
u32 site_nearest2(u8* s, Vec4 p, f32 width, const Mat4* m) {
    u8* path = p8(w(s, 0x10));
    const u32 n = u16(h16(p8(w(path, 0x20)), 0x2e));
    if (n == 0) return 0xffff;
    f32 best = 3.40282347e38f;
    s32 found = -1;
    bool boxed = false;
    for (u32 i = 0; i < n; i = u16(i + 1)) {
        Vec4 v;
        waypoint_point(&v, p8(w(s, 0x10)), u16(i));
        const f32 half = site_point_width(s, i) * 16.0f;
        if (half < width) continue;
        const f32 dy = v.y - p.y, dx = v.x - p.x, dz = v.z - p.z;
        auto dot = [&](u32 r) {
            return std::fabs(dz * f32(m->m[r * 4 + 2]) + (dx * f32(m->m[r * 4 + 0]) + dy * f32(m->m[r * 4 + 1])));
        };
        const bool in_box = half > dot(0) && half > dot(2) && dot(1) < 64.0f;
        const f32 d = dz * dz + (dx * dx + dy * dy);
        if (d < best && !boxed) {
            best = d;
            found = s32(i);
            if (in_box) boxed = true;
        } else if (in_box && (d < best || !boxed)) {
            best = d;
            found = s32(i);
            boxed = true;
        }
    }
    return u16(found);
}

// @gow2 0004aa38
void enemy_ai_seek_site2(u8* a) {
    h16(a, 0x78) = 0x8000u;
    w(a, 0x64) = u32(w(a, 0x64)) | 1u;
    char name[0x18];
    std::snprintf(name, sizeof name, "Site%d", s32(f32(f(p8(w(a, 0x50)), 0x10))));
    be<u32> levels[2];
    const s32 n = enemy_levels2(1, levels);
    u8* wp = static_cast<u8*>(waypoint_find_in2(name, n, levels));
    u8* at = p8(w(wp, 0x24));
    const Vec4 pos{f(at, 0), f(at, 4), f(at, 8), 1.0f};
    Mat4 id{};
    id.m[0] = id.m[5] = id.m[10] = id.m[15] = 1.0f;
    h16(a, 0x74) = u16(site_nearest2(p8(w(a, 0x2c)), pos, 0.0f, &id));
}
// @gow2 0004b98c
void enemy_ai_set_site2(u8* a, s32 site) {
    char name[0x18];
    std::snprintf(name, sizeof name, "Site%d", site);
    be<u32> levels[4] = {};
    const s32 nl = enemy_levels2(1, levels);
    u8* path = static_cast<u8*>(waypoint_find_in2(name, nl, levels));
    if (u8* old = p8(w(a, 0x2c))) site_release2(old);
    h16(a, 0x30) = u16(site);
    u8* s = site_find2(path);
    w(a, 0x2c) = addr_of(s);
    if (!s) {
        s = static_cast<u8*>(mem::alloc(0x18));
        if (s) {
            f(s, 0xc) = 0.0f;
            w(s, 0x10) = addr_of(path);
            u8* hdr = p8(w(path, 0x20));
            const s32 nf = s32(u32(w(hdr, 0x40)));
            s32 field = -1;
            u8* fd = p8(w(path, 0x34));
            for (s32 i = 0; i < nf; ++i, fd += 0x4c) {
                if (sdk::stricmp("Radius", reinterpret_cast<const char*>(fd)) == 0) {
                    field = s32(u32(w(fd, 0x3c)));
                    break;
                }
            }
            w(s, 0x14) = u32(field);
            const f32 big = 3.40282347e38f;
            f32 x0 = big, x1 = -big, y0 = big, y1 = -big, z0 = big, z1 = -big;
            const s32 np = u16(h16(p8(w(path, 0x20)), 0x2e));
            u8* pts = p8(w(path, 0x24));
            for (s32 i = 0; i < np; ++i) {
                const f32 x = f(pts, 0x18 * i), y = f(pts, 0x18 * i + 4), z = f(pts, 0x18 * i + 8);
                if (x0 > x) x0 = x;
                if (x > x1) x1 = x;
                if (y0 > y) y0 = y;
                if (!(y1 >= y)) y1 = y;
                if (z0 > z) z0 = z;
                if (z > z1) z1 = z;
            }
            const f32 cx = (x1 - x0) * 0.5f + x0, cy = (y1 - y0) * 0.5f + y0, cz = (z1 - z0) * 0.5f + z0;
            u32 far = 0;
            f32 rr = f(s, 0xc);
            for (s32 i = 0; i < np; ++i) {
                const f32 dy = f(pts, 0x18 * i + 4) - cy, dx = f(pts, 0x18 * i) - cx, dz = f(pts, 0x18 * i + 8) - cz;
                const f32 d = dz * dz + (dx * dx + dy * dy);
                if (!(rr >= d)) {
                    rr = d;
                    far = u32(i);
                    f(s, 0xc) = d;
                }
            }
            f(s, 0) = cx;
            f(s, 4) = cy;
            f(s, 8) = cz;
            f(s, 0xc) = site_point_width(s, far) * 16.0f + std::sqrt(rr);
        }
        w(a, 0x2c) = addr_of(s);
    }
    Mat4 m;
    site_use2(p8(w(a, 0x2c)));
    u8* c = p8(w(a, 4));
    creature_frame2(c, &m);
    const Vec4 pos{f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0x8c)};
    const f32 width = vc<f32>(c, 25);
    h16(a, 0x32) = u16(site_nearest2(p8(w(a, 0x2c)), pos, width, &m));
}

// @gow2 00047d04
void enemy_ai_goal_near2(f32, u8* a, Vec4 dir) {
    const f32 dx = dir.x, dy = dir.y, dz = dir.z, dw = dir.w;
    const f32 ang = rng_next(&g_rng) - 0.5f;
    Mat4 m{};
    f32 r0x = dz - dy * 0.0f, r0y = dx * 0.0f - dz * 0.0f, r0z = dy * 0.0f - dx;
    if (std::fmaf(r0z, r0z, std::fmaf(r0x, r0x, r0y * r0y)) < 0.5f) {
        r0x = dz * 0.0f - dy * 0.0f;
        r0z = dy - dx * 0.0f;
        r0y = dx * 0.0f - dz;
    }
    m.m[0] = r0x, m.m[1] = r0y, m.m[2] = r0z, m.m[3] = 0.0f;
    m.m[4] = std::fmaf(r0z, dy, -(r0y * dz));
    m.m[5] = std::fmaf(dz, r0x, -(r0z * dx));
    m.m[6] = std::fmaf(r0y, dx, -(dy * r0x));
    m.m[7] = 0.0f;
    m.m[8] = dx, m.m[9] = dy, m.m[10] = dz, m.m[11] = dw;
    mat_rotate_y(&m, ang * 0.174533f);
    f(a, 0x1c) = f32(m.m[8]);
    f(a, 0x24) = f32(m.m[10]);
    f(a, 0x20) = f32(m.m[9]);
}

// @gow2 000498e0
void enemy_ai_goal_random2(f32 radius, u8* a) {
    u8* c = p8(w(a, 4));
    const f32 m0 = f(c, 0x50), m1 = f(c, 0x54), m2 = f(c, 0x58);
    const f32 m4 = f(c, 0x60), m5 = f(c, 0x64), m6 = f(c, 0x68);
    const f32 m8 = f(c, 0x70), m9 = f(c, 0x74), m10 = f(c, 0x78);
    const f32 r1 = rng_next(&g_rng);
    const f32 r2 = rng_next(&g_rng);
    const f32 r3 = rng_next(&g_rng);
    const u32 fl = w(c, 0x168);
    const f32 a3 = (r3 + r3) - 1.0f, a1 = (r1 + r1) - 1.0f, a2 = (r2 + r2) - 1.0f;
    f32 gx, gy, gz;
    if (fl & 0x40) {
        f32 x = a1, y = a2, z = a3;
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 r = 1.0f / len;
            z = z * r, x = x * r, y = y * r;
        }
        gx = radius * x, gz = radius * z, gy = radius * y;
    } else if (!(fl & 0x20) && !(fl & 0x10)) {
        f32 y = std::fmaf(a1, m1, a3 * m9), x = std::fmaf(a1, m0, a3 * m8), z = std::fmaf(a1, m2, a3 * m10);
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 r = 1.0f / len;
            z = z * r, x = x * r, y = y * r;
        }
        gx = radius * x, gz = radius * z, gy = radius * y;
    } else {
        f32 y = std::fmaf(a1, m1, a2 * m5), x = std::fmaf(a1, m0, a2 * m4), z = std::fmaf(a1, m2, a2 * m6);
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 r = 1.0f / len;
            z = z * r, x = x * r, y = y * r;
        }
        gx = radius * x, gz = radius * z, gy = radius * y;
    }
    f(a, 0x24) = gz;
    f(a, 0x1c) = gx;
    f(a, 0x20) = gy;
}

// @gow2 00047c74
Vec4* enemy_ai_goal_point2(Vec4* out, u8* a) {
    Vec4 p;
    waypoint_point(&p, p8(w(p8(w(a, 0x2c)), 0x10)), u16(h16(a, 0x76)));
    const f32 gy = f(a, 0x20), gz = f(a, 0x24), gx = f(a, 0x1c);
    out->y = gy + f32(p.y);
    out->z = gz + f32(p.z);
    out->x = gx + f32(p.x);
    out->w = f32(p.w) + 0.0f;
    return out;
}

// @gow2 00049bbc
void enemy_ai_go_point2(u8* a, u16 point, u16 next) {
    u8* s = p8(w(a, 0x2c));
    u8* path = p8(w(s, 0x10));
    u8* hdr = p8(w(path, 0x20));
    const s32 n = u16(h16(hdr, 0x2e));
    auto width = [&](u32 i) {
        return f32(*ptr<be<f32>>(u32(w(path, 0x30)) + u32(w(s, 0x14)) + i * u32(w(hdr, 0x4c))));
    };
    if (s32(next) < n) {
        if (s32(point) < n) {
            const f32 wd = width(point);
            Vec4 pn, pp;
            waypoint_point(&pn, path, next);
            waypoint_point(&pp, p8(w(p8(w(a, 0x2c)), 0x10)), point);
            f32 dy = f32(pn.y) - f32(pp.y), dx = f32(pn.x) - f32(pp.x), dz = f32(pn.z) - f32(pp.z);
            const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
            if (len != 0.0f) {
                const f32 r = 1.0f / len;
                dz = dz * r, dx = dx * r, dy = dy * r;
            }
            enemy_ai_goal_near2(wd * 16.0f, a, Vec4{dx, dy, dz, f32(pn.w) - f32(pp.w)});
            h16(a, 0x76) = point;
            f(a, 0x68) = 1.0e30f;
            return;
        }
    } else if (s32(point) < n) {
        enemy_ai_goal_random2(width(point) * 16.0f, a);
        h16(a, 0x76) = point;
        f(a, 0x68) = 1.0e30f;
        return;
    }
    f(a, 0x68) = 1.0e30f;
    w(a, 0x24) = 0u;
    w(a, 0x1c) = 0u;
    w(a, 0x20) = 0u;
    h16(a, 0x76) = point;
}

// @gow2 000515b8
void enemy_ai_patrol_off2(u8* a, u32 resume) {
    if (resume) {
        if (u8* s = p8(w(a, 0x2c))) {
            u8* c = p8(w(a, 4));
            h16(a, 0x78) = u16(u16(h16(a, 0x78)) | 0x40);
            const Vec4 pos{f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0x8c)};
            Mat4 id{};
            id.m[0] = id.m[5] = id.m[10] = id.m[15] = 1.0f;
            const f32 width = vc<f32>(c, 25);
            enemy_ai_go_point2(a, u16(site_nearest2(s, pos, width, &id)), 0xffff);
            return;
        }
    }
    h16(a, 0x78) = u16(u16(h16(a, 0x78)) & ~0x40u);
}

// @gow2 00045664
void enemy_ai_release2(u8* a, u32 keep) {
    game::creature_release2(p8(w(a, 4)), keep);
    if (keep == 0) game::stat_add2(0x10, 1);
}

// @gow2 000459d4
void enemy_ai_wander2(u8* a) {
    h16(a, 0x78) = 2;
    const u32 n = u16(h16(p8(w(p8(w(p8(w(a, 0x2c)), 0x10)), 0x20)), 0x2e));
    h16(a, 0x74) = u16(rng_below(&g_rng, n));
}

// @gow2 0004bd40
void enemy_ai_init2(u8* a, Obj* owner, s32 site, u32 hash, s32 b) {
    u8* home = reinterpret_cast<u8*>(owner->owner.get());
    u8* m = home + 0x20;
    if (s16(h16(home, 0x60)) != -1) {
        if (u64(at<be<u64>>(home, 0x68)) != u64(g_xform_stamp))
            node_update_world(reinterpret_cast<WorldNode*>(home), g_xform_stamp);
        m = home + 0x70;
    }
    const Vec4 pos{f(m, 0x30), f(m, 0x34), f(m, 0x38), f(m, 0x3c)};
    u8* t = static_cast<u8*>(find_named_hash2(hash, nullptr));
    w(a, 0x3c) = addr_of(t);
    u8* tw = rel(t + 4);
    w(a, 0x38) = addr_of(tw);
    w(a, 0x10) = addr_of(rel(tw + 0x74));
    u8* c = nullptr;
    if (rel(t)[0xc] == 1) {
        u8* brain = static_cast<u8*>(game::std_effects_alloc2(world_current_level()));
        game::std_effects_construct2(brain);
        c = static_cast<u8*>(game::creature_alloc2(world_current_level()));
        game::creature_construct2(c, owner, t, brain, 0);
    }
    w(a, 4) = addr_of(c);
    const u32 reset = (u16(h16(tw, 2)) & 8) ? 2u : 1u;
    if (c) w(c, 0x1b0) = addr_of(a);
    if (site == -1) {
        h16(a, 0x32) = u16(site);
    } else {
        enemy_ai_set_site2(a, site);
        enemy_ai_reroll2(a);
        Mat4 id{};
        id.m[0] = id.m[5] = id.m[10] = id.m[15] = 1.0f;
        const f32 width = vc<f32>(c, 25);
        h16(a, 0x32) = u16(site_nearest2(p8(w(a, 0x2c)), pos, width, &id));
    }
    if (enemy1_log())
        std::fprintf(stderr, "en1 init t %08x tw %08x kind %u site %d pt %d pos %.1f %.1f %.1f mode %u flags %04x\n",
                     addr_of(t), addr_of(tw), rel(t)[0xc], site, s32(s16(h16(a, 0x32))), f32(pos.x), f32(pos.y),
                     f32(pos.z), tw[0], u32(u16(h16(tw, 2))));
    u8* s = rel(t);
    game::creature_movement_setup2(f(s, 0x18), 4.0f, c, w(s, 0x6c));
    u8* bl = rel(t + 8);
    f32 r = f(bl, 4);
    const f32 r0 = f(bl, 0);
    if (!(r0 < r)) r = r0;
    f(c, 0x174) = r;
    vc<void>(c, 3, reset);
    actor_set_164(reinterpret_cast<Actor*>(c), f(rel(t + 8), 0));
    u8* ac = vc<u8*>(c, 13);
    ac[0xe6] = 0xff;
    const s8 n = s8(ac[0xe6] + 1);
    ac[0xe6] = u8(n);
    ac[0xe2 + n] = u8(b);
    w(c, 0x278) = 0x00a00000u;
    w(home, 0xf8) = 0u;
    if (u16(h16(p8(w(a, 0x38)), 2)) & 0x40) {
        u8* l = p8(w(c, 0x1c4));
        l[0x1a] = u8(l[0x1a] | 2);
    }
    enemy_ai_set_team2(a);
    u8* tw2 = p8(w(a, 0x38));
    if (u16(h16(tw2, 2)) & 0x10) w(a, 0x64) = u32(w(a, 0x64)) | 4u;
    f(a, 0x70) = f32(f(tw2, 0x54)) * 16.0f;
}

namespace {
using HandleFn = HfsmState* (*)(HfsmState*, Hfsm*, HfsmMsg*);
using ExitFn = void (*)(HfsmState*, HfsmState*, Hfsm*, HfsmMsg*);
#define HF(a) reinterpret_cast<HandleFn>(a)
#define EF(a) reinterpret_cast<ExitFn>(a)
}

u8* enemy_ai_group2(u8* a);
void enemy_ai_set_group2(u8* a, u8* g);
void enemy_ai_set_target2(u8* a, u32 h);
void enemy1_destruct2(Behaviour* b);
void enemy1_destroy2(Behaviour* b);
HfsmState* enemy1_enter2(Behaviour* b, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_root_handle2(HfsmState*, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_wait_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_guard_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_wander_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_patrol_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_path_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
void enemy1_path_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_s128_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_s138_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_s140_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_s130_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_s140_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_s128_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_s138_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_hidden_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
void enemy1_wait_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_hidden_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_opening_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
void enemy1_opening_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_contact_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_state148_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_fight_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_closing_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_search_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_bc_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_pass4_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
HfsmState* enemy1_used_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg);
void enemy1_search_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_closing_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);
void enemy1_fight_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);

namespace {
const BehaviourVt k_enemy1_vt2 = {enemy1_destruct2, enemy1_destroy2, enemy1_enter2};   // 0x512410
const HfsmStateVt k_enemy1_states2[21] = {
    {enemy1_root_handle2, foe::enemy1_exit_none},       // 0x512448
    {enemy1_wait_handle2, enemy1_wait_exit2},               // 0x512458
    {enemy1_bc_handle2, foe::enemy1_child_exit},    // 0x512468
    {enemy1_pass4_handle2, foe::enemy1_child_exit},   // 0x512478
    {enemy1_hidden_handle2, enemy1_hidden_exit2},   // 0x512488
    {enemy1_opening_handle2, enemy1_opening_exit2}, // 0x512498
    {enemy1_patrol_handle2, foe::enemy1_child_exit},      // 0x5124a8
    {enemy1_guard_handle2, foe::enemy1_child_exit},      // 0x5124b8
    {enemy1_wander_handle2, foe::enemy1_child_exit},      // 0x5124c8
    {enemy1_path_handle2, enemy1_path_exit2},       // 0x5124d8
    {enemy1_fight_handle2, enemy1_fight_exit2},     // 0x5124e8
    {enemy1_contact_handle2, foe::enemy1_child_exit},   // 0x5124f8
    {enemy1_search_handle2, enemy1_search_exit2},   // 0x512508
    {enemy1_closing_handle2, enemy1_closing_exit2},  // 0x512518
    {enemy1_s128_handle2, enemy1_s128_exit2},             // 0x512528
    {enemy1_s130_handle2, foe::enemy1_child_exit},      // 0x512538
    {enemy1_s138_handle2, enemy1_s138_exit2},             // 0x512548
    {enemy1_s140_handle2, enemy1_s140_exit2},             // 0x512558
    {enemy1_state148_handle2, foe::enemy1_child_exit},   // 0x512568
    {enemy1_used_handle2, foe::enemy1_data_child_exit},   // 0x512578
};
const u16 k_state_off[21] = {0xa0, 0xac, 0xbc, 0xc4, 0xcc, 0xd4, 0xe0, 0xe8, 0xf0, 0xf8, 0x100,
                             0x10c, 0x114, 0x120, 0x128, 0x130, 0x138, 0x140, 0x148, 0x150, 0};
const u8 k_parent_link[21] = {0, 0xc, 4, 4, 4, 8, 4, 4, 4, 4, 8, 4, 8, 4, 4, 4, 4, 4, 4, 8, 0};
const s8 k_parent[21] = {-1, 0, 1, 1, 1, 1, 1, 6, 6, 6, 1, 10, 10, 10, 0, 0, 0, 0, 0, 0, -1};
HfsmState* st(u8* e, u32 off) { return reinterpret_cast<HfsmState*>(e + off); }
}

// @gow2 000f838c
u8* enemy1_alloc2(u8* level) {
    mem::Pool* pool = dyna_pool_find(g_0058cc30 + 4, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<u8*>(mem::pool_alloc(pool)) : nullptr;
}

// @gow2 000f8328
void enemy1_free2(u8* e) {
    if (mem::Pool* pool = dyna_pool_find(g_0058cc30 + 4, mem::heap_of(addr_of(e)))) mem::pool_free(pool, e);
}

// @gow2 000f83dc
void* enemy1_create2(behavior::BehaviorType*) {
    u8* e = enemy1_alloc2(world_current_level());
    w(e, 0) = addr_of(&k_enemy1_vt2);
    enemy_ai_construct2(e + 4);
    for (u32 i = 0; i < 20; ++i) {
        u8* s = e + k_state_off[i];
        w(s, 0) = addr_of(&k_enemy1_states2[i]);
        if (k_parent[i] >= 0) w(s, k_parent_link[i]) = addr_of(e + k_state_off[u32(k_parent[i])]);
    }
    return e;
}

// @gow2 0004a840 @gow2 00047a7c
void enemy_ai_destruct2(u8* a) {
    w(a, 0) = addr_of(k_enemy_ai_vt2);
    game::creature_release_extra2(p8(w(a, 4)));
    u8* tw = p8(w(a, 0x38));
    if (u8* c = p8(w(a, 4))) {
        if (u16(h16(tw, 2)) & 0x100) {
            if (u8* grp = p8(w(c, 0x1c4)))
                if (u8* o = p8(w(grp, 8))) vc(o, 1);
        }
        vc(c, 1);
        tw = p8(w(a, 0x38));
    }
    if (tw && (u32(w(a, 0x64)) & 4u)) {
        u8* g = p8(u32(g_005761f4));
        const s32 i = s32(s8(tw[0x10]));
        be<u32>& shown = w(g, 0x1ffc + 4 * u32(i));
        if (u32(shown)) {
            w(g, i == 0 ? 0x32c : i == 1 ? 0x330 : 0x334) = 0u;
            shown = 0u;
            game::game_prompts_redraw2(addr_of(g));
        }
        w(g, i == 0 ? 0x20 : i == 1 ? 0x24 : 0x28) = 0u;
    }
    enemy_ai_base_destruct2(a);
}

// @gow2 0004a70c
void enemy_ai_meter_hide2(u8* a) {
    w(a, 0x64) = u32(w(a, 0x64)) & ~4u;
    u8* g = p8(u32(g_005761f4));
    const s32 i = s32(s8(p8(w(a, 0x38))[0x10]));
    be<u32>& shown = w(g, u32(0x1ffc + 4 * i));
    if (u32(shown)) {
        w(g, i == 0 ? 0x32c : i == 1 ? 0x330 : 0x334) = 0u;
        shown = 0u;
        game::game_prompts_redraw2(addr_of(g));
    }
    w(g, i == 0 ? 0x20 : i == 1 ? 0x24 : 0x28) = 0u;
}

// @gow2 0004a4ec
void enemy_ai_destroy2(u8* a) {
    enemy_ai_destruct2(a);
    mem::free_checked(a);
}

// @gow2 003a905c
void enemy1_destruct2(Behaviour* b) {
    u8* e = reinterpret_cast<u8*>(b);
    w(e, 0) = addr_of(&k_enemy1_vt2);
    enemy_ai_destruct2(e + 4);
    b->vt = &k_behaviour_base_vt2;
}

// @gow2 003aa3ec
void enemy1_destroy2(Behaviour* b) {
    enemy1_destruct2(b);
    enemy1_free2(reinterpret_cast<u8*>(b));
}

// @gow2 003aa9b8
void enemy1_setup2(u8* root, Hfsm* h, u8* a, HfsmMsg*) {
    Obj* obj = &h->obj;
    u8* d = data_of(h);
    if (enemy1_log()) {
        std::fprintf(stderr, "en1 data");
        for (u32 i = 0; i < 0x1c; ++i) std::fprintf(stderr, " %02x", d[i]);
        std::fprintf(stderr, "\n");
    }
    enemy_ai_init2(a, obj, s16(h16(d, 4)), u32(w(d, 0)), s8(d[7]));
    h16(a, 0x88) = data_of(h)[0xd];
    game::creature_set_state_byte2(p8(w(a, 4)), data_of(h)[0x18]);
    if (u16(h16(data_of(h), 0xc)) & 0xff00) enemy_ai_hunt_hero2(a);
    w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
    const u32 intro = w(data_of(h), 8);
    w(root, 4) = intro;
    u8* home = reinterpret_cast<u8*>(obj->owner.get());
    if (intro == 0) {
        w(home, 0xf8) = 0xffffffffu;
        w(a, 0x64) = u32(w(a, 0x64)) & ~0x40u;
    } else {
        game::actor_wake_tree2(p8(w(a, 4)));
        w(home, 0xf8) = 0u;
        a[0x91] = 1;
        w(a, 0x64) = u32(w(a, 0x64)) | 0x40u;
    }
    const s16 hp = s16(h16(data_of(h), 0x14));
    if (hp < 0) game::stat_add2(0xf, 1);
    else actor_set_164(reinterpret_cast<Actor*>(p8(w(a, 4))), f32(s32(hp)));
    root[8] = 1;
    h16(root, 0xa) = h16(data_of(h), 0xe);
    {
        u8* c = p8(w(a, 4));
        u32 bits = w(data_of(h), 0x10);
        s32 i = 0;
        while (bits) {
            game::actor_effects_start2(0.0f, 0.0f, 0.0f, c, i);
            bits >>= 1;
            ++i;
        }
    }
    const s8 hk = s8(data_of(h)[0x16]);
    if (hk == 1 || hk == 2) {
        u8* o = reinterpret_cast<u8*>(game::c4_handle_create2(0x1000, hk == 1 ? reinterpret_cast<void*>(game::scr_seek_mount2) : reinterpret_cast<void*>(game::scr_seek_rider2)));
        u32 first = 0;
        if (u8* list = p8(w(p8(w(p8(w(a, 4)), 4)), 0xf4))) {
            for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0)))
                if (!(u32(w(n, 8)) & 0xe0000000u)) {
                    first = w(n, 8);
                    break;
                }
        }
        w(o, 0x64) = first;
        if (hk == 1) {
            w(o, 0x78) = 1u;
            w(o, 0x6c) = 0u;
            w(o, 0x7c) = u32(s32(s8(data_of(h)[0x17])));
        }
        h16(o, 0x2c) = 0x4000;
        ObjClass* cls = obj_class_of(reinterpret_cast<ObjHdr*>(o));
        cls->vt->activate(cls, reinterpret_cast<ObjHdr*>(o));
    }
    const s16 k = s16(h16(data_of(h), 0xc));
    if (k == 5 || k == 10) {
        post(reinterpret_cast<u8*>(obj->owner.get()), 0x407);
        if (u16(h16(data_of(h), 0xc)) == 10) post(reinterpret_cast<u8*>(obj->owner.get()), 0x3f9);
        h16(a, 0x88) = 0;
    }
    root[9] = 0;
}

void enemy1_opening_play2(u8* s, u8* a) {
    u8* c = p8(w(a, 4));
    u8* body = p8(w(c, 0x1c0));
    const u32 set = game::body_find_named2(body, w(p8(w(p8(w(s, 8)), 0xc)), 4));
    w(s, 4) = set;
    if (set) {
        u8* ctl = vc<u8*>(c, 13);
        game::hit_volumes_set2(-1.0f, body, p8(set), 1);
        game::stance_frame2(ctl, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, f(c, 0x160), 0);
        game::hit_volumes_frame2(body);
        anim_player_update2(ptr<Obj>(u32(w(ctl, 0x90))));
        w(a, 0x60) = 1u;
    }
    w(p8(w(s, 8)), 4) = 0xffffffffu;
}

// @gow2 003ab7f0
HfsmState* enemy1_start2(u8* wait, Hfsm* h, u8* a, HfsmMsg*) {
    u8* e = wait - 0xac;
    u8* tw = p8(w(a, 0x38));
    u8* root = p8(w(wait, 0xc));
    if (enemy1_log())
        std::fprintf(stderr, "en1 start kind %d mode %u flags %04x intro %08x pending %u\n", s32(s16(h16(a, 0x88))), tw[0],
                     u32(u16(h16(tw, 2))), u32(w(root, 4)), root[8]);
    if (u16(h16(tw, 2)) & 0x1000) {
        if (root[8] && w(root, 4)) {
            root[8] = 0;
            enemy1_opening_play2(e + 0xd4, a);
            return st(e, 0xd4);
        }
    } else if (root[8] && w(root, 4)) {
        root[8] = 0;
        const s32 t = s32(w(wait, 4));
        if (t != -1) {
            hfsm2_timer_stop(h, t);
            w(wait, 4) = 0xffffffffu;
        }
        w(a, 0x60) = 3u;
        game::actor_tree_deactivate_10_2(p8(w(a, 4)));
        return st(e, 0xcc);
    }
    u16 kind = u16(h16(a, 0x88));
    if (kind == 9) {
        enemy_ai_chase_on2(a);
        return st(e, 0xbc);
    }
    if (kind == 7) {
        enemy_ai_seek_site2(a);
        return st(e, 0xc4);
    }
    if (tw[0] == 2) {
        h16(a, 0x88) = 0;
        kind = 0;
    }
    switch (kind) {
    case 0:
        h16(a, 0x78) = 4;
        return st(e, 0xe8);
    case 5:
    case 6:
        return st(e, 0xe0);
    case 2:
    case 4: {
        s32 p = -1;
        bool go = w(a, 0xc) != 0;
        if (!go) {
            p = s16(h16(root, 0xa));
            go = p >= 0;
        }
        if (go) enemy_ai_patrol_from2(a, p);
        if (u16(h16(a, 0x88)) == 4) enemy_ai_hunt_hero2(a);
        return st(e, 0xf8);
    }
    case 1:
        enemy_ai_patrol_off2(a, 0);
        enemy_ai_wander2(a);
        return st(e, 0xf0);
    default:
        return st(e, 0xac);
    }
}

// @gow2 000f8934
HfsmState* enemy1_enter2(Behaviour* b, Hfsm* h, HfsmMsg* msg) {
    u8* e = reinterpret_cast<u8*>(b);
    u8* wait = e + 0xac;
    enemy1_setup2(e + 0xa0, h, e + 4, msg);
    w(wait, 8) = 0u;
    w(wait, 4) = u32(hfsm2_timer_start(h, 2000));
    return enemy1_start2(wait, h, e + 4, msg);
}

namespace {
u8* ai_of(Hfsm* h) { return p8(u32(at<be<u32>>(h, 0x2c))) + 4; }
HfsmState* cur_state(Hfsm* h) { return ptr<HfsmState>(u32(at<be<u32>>(h, 0x30))); }
HfsmState* parent_at(HfsmState* self, u32 off) { return ptr<HfsmState>(u32(w(self, off))); }
HfsmState* to_parent(HfsmState* self, u32 off, Hfsm* h, HfsmMsg* msg) {
    HfsmState* p = parent_at(self, off);
    return p->vt->handle(p, h, msg);
}
void leave(Hfsm* h, HfsmState* next, HfsmMsg* msg) {
    HfsmState* c = cur_state(h);
    c->vt->exit(c, next, h, msg);
}
u8* handle_instance(u32 hd) {
    u8* e = p8(u32(g_00577518) + 8 + (hd & 0x1ff) * 12);
    return u32(w(e, 0)) == hd ? p8(w(e, 4)) : nullptr;
}
u32 first_handle(u8* in) {
    u8* list = p8(w(in, 0xf4));
    if (!list) return 0;
    for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0)))
        if (!(u32(w(n, 8)) & 0xe0000000u)) return w(n, 8);
    return 0;
}
}

void enemy_ai_think_body2(u8* a);   // 0x51940
void enemy_ai_wander_step2(u8* a);  // 0x4f9dc
void enemy_ai_walk_path2(u8* a);    // 0x516ec
void enemy_ai_patrol_step2(u8* a);  // 0x4d8a4
void enemy_ai_hunt_step2(u8* a);    // 0x4f868
void enemy_ai_fight_square2(f32 dist, u8* a, u8* foe);   // 0x4e134
u8* group_near2(Vec4 p);            // 0x2ef78
u8* group_random_member2(u8* g, u32 team);   // 0x2ee84
void enemy_ai_first_contact2(u8* a);         // 0x4b43c
void enemy_ai_resume2(u8* a);                // 0x4664c
u32 enemy_ai_held_back2(u8* a);     // 0x46514
void enemy_ai_steer_stand2(u8* a);  // 0x4a478
void enemy_ai_take_pending2(u8* a);           // 0x46d54
void enemy_ai_fight_step2(u8* a, u8* foe);    // 0x502e8
s32 enemy_ai_act2(u8* a);                     // 0x4856c
s32 enemy_ai_start_action2(u8* a, u8* tl);    // 0x45524

// PC: runtime variable forms of GOWC_ENEMY_IDLE, GOWC_FOE_HP, GOWC_FOE_HP_HURT
namespace {
gowc::harness::Var g_var_enemy_idle("enemy_idle", "GOWC_ENEMY_IDLE", "enemies stand idle (skip AI think)");
gowc::harness::Var g_var_foe_hp("foe_hp", "GOWC_FOE_HP", "cap every Enemy1 health to N when > 0");
const bool g_var_foe_hp_env = [] {
    // PC: match old GOWC_FOE_HP atof parsing (non-numeric/non-positive -> 0; positive floats rounded, min 1)
    if (const char* s = std::getenv("GOWC_FOE_HP"); s && *s) {
        const double v = std::atof(s);
        if (!std::isfinite(v) || v <= 0.0) {
            g_var_foe_hp.set(0);
        } else if (v >= 2147483647.0) {
            g_var_foe_hp.set(2147483647);
        } else {
            const long r = std::lround(v);
            g_var_foe_hp.set(r > 0 ? int(r) : 1);
        }
    }
    return true;
}();
gowc::harness::Var g_var_foe_hp_hurt("foe_hp_hurt", "GOWC_FOE_HP_HURT", "apply foe_hp cap as damage so health marks trigger");
}

void enemy_ai_think2(u8* a) {
    if (g_var_enemy_idle) return;
    enemy_ai_think_body2(a);
}

void enemy_ai_snap_home2(u8* a);   // 0x49738
// @gow2 000452f8
void enemy1_meter_show2(u8* ai) { *reinterpret_cast<be<u32>*>(ai + 0x64) = u32(*reinterpret_cast<be<u32>*>(ai + 0x64)) | 4u; }

// @gow2 003a916c
HfsmState* enemy1_root_handle2(HfsmState*, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    switch (u16(msg->type)) {
    case 0x41f:
        enemy1_meter_show2(a);
        break;
    case 0x420:
        enemy_ai_meter_hide2(a);
        break;
    case 0x403:
        enemy_ai_hunt_hero2(a);
        break;
    case 0x404:
        w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
        break;
    case 0x42a:
        game::actor_effects_start2(-1.0f, 0.0f, 0.0f, p8(w(a, 4)), s32(u32(msg->a)) - 1);
        break;
    case 0x42c:
        game::actor_effects_stop2(-1.0f, 0.0f, 0.0f, p8(w(a, 4)), s32(u32(msg->a)) - 1, 1);
        break;
    case 0x433: {
        u8* c = p8(w(a, 4));
        w(c, 0x16c) = u32(w(c, 0x16c)) | 0x40000u;
        break;
    }
    case 0x434: {
        u8* c = p8(w(a, 4));
        w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x40000u;
        break;
    }
    case 0x3f0:
        game::enemy_ai_take_damage2(a, 10000);
        break;
    case 0x3fb: {
        u8* c = p8(w(a, 4));
        u8* hv = p8(w(c, 0x1c0));
        if (vc<u32>(c, 28)) break;
        if (!(u32(w(c, 0x364)) & 0x10000u)) {
            if (w(hv, 0xb0) && f32(f(p8(w(hv, 0x30)), 0x170)) <= 0.0f) break;
            if (game::hit_volumes_has_tag2(hv, "SCR_ExplodeDeath")) break;
        }
        enemy_ai_hit_move2(a, u32(msg->a), s32(u32(msg->b)));
        break;
    }
    case 0x42f:
        game::reactive_obj_move_stop2(a, u32(msg->a));   // 0x464c0
        break;
    case 0x40f:
        game::enemy_ai_take_damage2(a, s32(u32(msg->a)));
        break;
    case 0x40e:
        enemy_ai_snap_home2(a);
        break;
    default:
        break;
    }
    return nullptr;
}

// @gow2 003abb88
HfsmState* enemy1_wait_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* s = reinterpret_cast<u8*>(self);
    u8* a = ai_of(h);
    u8* root = p8(w(s, 0xc));
    auto restart = [&]() {
        u8* wt = root + 0xc;
        w(wt, 8) = 0u;
        w(wt, 4) = u32(hfsm2_timer_start(h, 2000));
        return enemy1_start2(wt, h, a, msg);
    };
    auto off_group = [&]() {
        enemy_ai_set_group2(a, nullptr);
        game::enemy_ai_gone2(a);
    };
    switch (u16(msg->type)) {
    case 100: {
        {   // PC: GOWC_FOE_HP=<n> / harness var foe_hp caps every Enemy1's health at n
            const f32 cap = f32(g_var_foe_hp.get());
            u8* c = p8(w(a, 4));
            if (cap > 0.0f && f32(f(c, 0x170)) > cap) {
                if (g_var_foe_hp_hurt) engine::vcall<s32>(c, 10, f32(f(c, 0x170)) - cap);
                else f(c, 0x170) = cap;
            }
        }
        enemy_ai_think2(a);
        if (enemy1_log() && (u32(render::g_video.frame) % 120) < 3) {   // PC: GOWC_EN1LOG: where the enemies are
            u8* c = p8(w(a, 4));
            auto* n = reinterpret_cast<engine::WorldNode*>(p8(w(c, 4)));
            u8* hv = p8(w(c, 0x1c0));
            std::fprintf(stderr, "en1 at %s %.0f %.0f %.0f hp %.0f f%u st %08x %08x mv %x tie %08x\n",
                         reinterpret_cast<const char*>(p8(w(p8(w(c, 4)), 0x1c) + 8)),
                         f32(n->local.m[12]), f32(n->local.m[13]), f32(n->local.m[14]), f32(f(c, 0x170)),
                         u32(render::g_video.frame) - u32(render::g_video.frame) % 120,
                         u32(w(c, 0x168)), u32(w(c, 0x16c)), u32(*reinterpret_cast<be<u16>*>(p8(w(c, 0x3b0)) + 0xd0)),
                         hv ? u32(w(hv, 0x4c)) : 0u);
        }
        u8* r = p8(w(s, 0xc));
        if (!r[9]) return nullptr;
        r[9] = u8(r[9] - 1);
        u8* c = p8(w(a, 4));
        if (!(f32(f(c, 0x170)) <= 0.0f)) return nullptr;
        if (u32(w(c, 0x364)) & 0x10000u) return nullptr;
        if (static const bool dl = std::getenv("GOWC_DEADLOG") != nullptr; dl)
            std::fprintf(stderr, "[gone] 0x405 wait %s c %08x hp %.1f count %u\n",
                         reinterpret_cast<const char*>(p8(w(p8(w(c, 4)), 0x1c) + 8)), addr_of(c), f32(f(c, 0x170)), u32(r[9]));
        post(p8(w(c, 4)), 0x405);
        return nullptr;
    }
    case 0x412: {
        leave(h, self, msg);
        off_group();
        u8* c = p8(w(a, 4));
        game::actor_tree_deactivate_10_2(c);
        game::script_instance_end2(ptr<engine::Instance>(u32(w(c, 4))));
        u8* o = vc<u8*>(c, 16);
        vc<void>(o, 6, c);
        return st(root, 0xa8);
    }
    case 0x405: {
        leave(h, self, msg);
        off_group();
        root[0xb4] = 0;
        u8* c = p8(w(a, 4));
        game::actor_tree_deactivate_10_2(c);
        game::actor_sleep_tree2(c);
        enemy_ai_take_pending2(a);
        game::script_instance_end2(ptr<engine::Instance>(u32(w(c, 4))));
        return st(root, 0xb0);
    }
    case 0x3ec:
        if (!w(a, 0x2c)) break;
        leave(h, self, msg);
        h16(a, 0x88) = 2;
        return restart();
    case 0x3f4: {
        if (!w(a, 0x54) || u32(w(a, 0x54)) != u32(msg->a)) break;
        u8* c = p8(w(a, 4));
        u8* hv = p8(w(c, 0x1c0));
        u8* list = hv + 0xa8;
        if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000u)) {
            for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0))) {
                u8* mv = p8(w(n, 8));
                const u32 frame = u32(render::g_video.frame);
                if (u32(w(mv, 0x50)) != frame) {
                    w(mv, 0x50) = frame;
                    game::move_events2(mv);
                }
            }
        }
        u32 busy = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x600000u;
        for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0))) busy |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x600000u;
        if (busy) break;
        leave(h, self, msg);
        u8* g = enemy_ai_group2(a);
        u8* m = nullptr;
        if (g) {
            const u32 x = u32(w(p8(w(c, 4)), 0xec)) ^ 1u;
            m = group_random_member2(g, x != 0 ? 1u : 2u);
        }
        if (!m) {
            enemy_ai_patrol_off2(a, 1);
            enemy_ai_set_target2(a, 0);
        } else if (const u32 hd = first_handle(p8(w(m, 4)))) {
            enemy_ai_seen2(a, hd);
        } else {
            enemy_ai_set_target2(a, 0);
        }
        return restart();
    }
    case 0x3f1: {
        if (!w(a, 0x2c)) break;
        if (enemy_ai_held_back2(a)) break;
        if (u32(w(a, 0x64)) & 0x80) break;
        const u32 d = u32(msg->d);
        u8* in = handle_instance(d);
        if (u16(h16(p8(w(a, 0x38)), 2)) & 0x80) return nullptr;
        if (u16(h16(a, 0x78)) & 0x100) return nullptr;
        if (!in || u32(w(a, 0x54)) == d) return nullptr;
        const u32 ours = u32(w(p8(w(p8(w(a, 4)), 4)), 0xec)) & 1;
        if ((u32(w(in, 0xec)) & 1) == ours) return nullptr;
        enemy_ai_set_target2(a, first_handle(in));
        return nullptr;
    }
    case 0x74:
        if (w(s, 8)) {
            if (u32(w(s, 4)) != u32(msg->a)) break;
            leave(h, self, msg);
            w(a, 0x60) = 0u;
            f(p8(w(a, 4)), 0x164) = 1.0f;
            off_group();
            return st(root, 0x90);
        }
        if (u32(w(s, 4)) != u32(msg->a)) break;
        w(a, 0x60) = 0u;
        f(p8(w(a, 4)), 0x164) = 1.0f;
        return nullptr;
    case 0x414:
        f(p8(w(a, 4)), 0x164) = 0.01f;
        w(s, 4) = u32(hfsm2_timer_start(h, u32(msg->a)));
        return nullptr;
    case 0x3f7:
        leave(h, self, msg);
        enemy_ai_set_target2(a, 0);
        return restart();
    case 0x3f9: {
        leave(h, self, msg);
        u8* c = p8(w(a, 4));
        game::actor_tree_deactivate_10_2(c);
        game::actor_sleep_tree2(c);
        w(a, 0x64) = u32(w(a, 0x64)) | 0x100u;
        enemy_ai_think2(a);
        return st(root, 0x88);
    }
    case 0x407:
        if (!w(a, 0x2c)) break;
        leave(h, self, msg);
        f(p8(w(a, 4)), 0x164) = 1.0f;
        enemy_ai_stand2(a);
        enemy_ai_set_target2(a, 0);
        return st(root, 0x98);
    case 0x401: {
        leave(h, self, msg);
        const u32 k = u32(msg->a);
        if (k == 7 || k == 9) {
            w(a, 0x50) = msg->b;
            enemy_ai_set_target2(a, k == 9 ? u32(msg->c) : 0u);
        } else {
            enemy_ai_set_target2(a, 0);
        }
        w(a, 0xc) = 0u;
        h16(a, 0x88) = u16(k);
        if (u16(k) == 2 || u16(k) == 4) h16(root, 0xa) = u16(u32(msg->b));
        return restart();
    }
    case 0x402:
        leave(h, self, msg);
        enemy_ai_set_site2(a, s32(u32(msg->a)));
        return restart();
    case 0x40a:
        leave(h, self, msg);
        enemy_ai_hit_move2(a, u32(msg->a), s32(u32(msg->b)));
        off_group();
        return st(root, 0x90);
    default:
        break;
    }
    return to_parent(self, 0xc, h, msg);
}

// @gow2 003a9dcc
HfsmState* enemy1_guard_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 100) return to_parent(self, 4, h, msg);
    enemy_ai_think2(ai_of(h));
    return nullptr;
}

// @gow2 003a9cf0
HfsmState* enemy1_wander_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 0x409) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    enemy_ai_wander2(ai_of(h));
    return reinterpret_cast<HfsmState*>(p8(w(self, 4)) + 0x10);
}

// @gow2 003aa444
HfsmState* enemy1_path_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    u8* patrol = p8(w(self, 4));
    if (u16(msg->type) == 0x411) {
        if (p8(w(a, 0x38))[0] == 3) {
            leave(h, self, msg);
            h16(a, 0x78) = 4;
            return st(patrol, 8);
        }
        leave(h, self, msg);
        enemy_ai_wander2(a);
        return st(patrol, 0x10);
    }
    if (u16(msg->type) != 0x409) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    enemy_ai_patrol_off2(a, 1);
    s16 point = -1;
    bool go = true;
    if (!w(a, 0xc)) {
        point = s16(h16(p8(w(p8(w(p8(w(patrol, 0x1c)), 4)), 0xc)), 0xa));
        go = point >= 0;
    }
    if (go) enemy_ai_patrol_from2(a, point);
    if (u16(h16(a, 0x88)) == 4) enemy_ai_hunt_hero2(a);
    return st(patrol, 0x18);
}

namespace {
HfsmState* enemy1_put_away(HfsmState* self, u8* a) {
    p8(w(self, 4))[0xb4] = 0;
    u8* c = p8(w(a, 4));
    game::actor_tree_deactivate_10_2(c);
    game::actor_sleep_tree2(c);
    enemy_ai_take_pending2(a);
    game::script_instance_end2(ptr<engine::Instance>(u32(w(c, 4))));
    return st(p8(w(self, 4)), 0xb0);
}
}

// @gow2 003aca18
HfsmState* enemy1_s130_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    bool gone = false;
    if (type == 100) {
        u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
        if (u8* v = p8(w(hv, 0xb0))) {
            if (f(p8(w(hv, 0x30)), 0x170) <= 0.0f && (p8(w(v, 0x6c))[4] & 1)) {
                u8* play = p8(w(v, 4));
                f32 len = 0.0f;
                if (u8* clip = p8(w(play, 0x3c))) len = f(clip, 0x14);
                const f32 r = f32(f(play, 0xc)) / len;
                if (r > 0.0f && (r >= 1.0f || r > 0.99f)) gone = true;
            }
        }
        if (!gone) {
            enemy_ai_think2(a);
            return nullptr;
        }
    } else if (type == 0x405) {
        leave(h, self, msg);
        return enemy1_put_away(self, a);
    } else if (type != 0x412) {
        return to_parent(self, 4, h, msg);
    }
    leave(h, self, msg);
    u8* c = p8(w(a, 4));
    game::actor_tree_deactivate_10_2(c);
    game::script_instance_end2(ptr<engine::Instance>(u32(w(c, 4))));
    u8* o = p8(vcall<u32>(c, 16));
    vcall<void>(o, 6, c);
    return st(p8(w(self, 4)), 0xa8);
}

// @gow2 003ac858
HfsmState* enemy1_s140_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    if (u16(msg->type) == 0x3fa) {
        leave(h, self, msg);
        return st(p8(w(self, 4)), 0x98);
    }
    if (u16(msg->type) != 0x405) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    enemy_ai_release2(a, 0);
    game::script_event_post2(0x416, 0, 0, 0, u32(w(p8(w(a, 4)), 4)));
    return enemy1_put_away(self, a);
}

namespace {
HfsmState* enemy1_restart(HfsmState* self, Hfsm* h, u8* a, HfsmMsg* msg) {
    u8* wait = p8(w(self, 4)) + 0xc;
    w(wait, 8) = 0u;
    w(wait, 4) = u32(hfsm2_timer_start(h, 2000));
    return enemy1_start2(wait, h, a, msg);
}
}

// @gow2 003ad26c
HfsmState* enemy1_s128_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    if (u16(msg->type) == 0x3fa) {
        leave(h, self, msg);
        return enemy1_restart(self, h, a, msg);
    }
    if (u16(msg->type) != 0x405) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    enemy_ai_set_group2(a, nullptr);
    game::enemy_ai_gone2(a);
    return enemy1_put_away(self, a);
}

// @gow2 0004719c
u32 enemy_ai_hold_over2(u8* a) {
    u8* c = p8(w(a, 4));
    const u32 hd = w(c, 0x3cc);
    u8* hv = p8(w(c, 0x1c0));
    u8* e = p8(u32(g_00577518) + 8 + (hd & 0x1ff) * 12);
    u8* in = u32(w(e, 0)) == hd ? p8(w(e, 4)) : nullptr;
    if (in) {
        f32 share = f(a, 0x5c);
        const f32 len = f(p8(w(a, 0x38)), 0x64);
        const f32 dx = rng_next(&g_rng) - 0.5f;
        const f32 dz = rng_next(&g_rng) - 0.5f;
        share = ((share / len) * 16.0f) * 0.1f;
        const f32 dy = share * 0.0f;
        f(in, 0x50) = std::fmaf(dx, share, f(in, 0x50));
        f(in, 0x54) = dy + f32(f(in, 0x54));
        f(in, 0x58) = std::fmaf(dz, share, f(in, 0x58));
        f(in, 0x5c) = dy + f32(f(in, 0x5c));
        const u64 stamp = u64(g_xform_stamp) + 1;
        g_xform_stamp = stamp;
        at<be<u64>>(in, 0x68) = s16(h16(in, 0x60)) == -1 ? stamp : 0ull;
        f(a, 0x5c) = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), f(a, 0x5c));
        vcall<void>(c, 2, 4u);
        return len >= f32(f(a, 0x5c)) ? 0u : 1u;
    }
    vcall<void>(c, 2, 1u);
    bool dead_free = false;
    if (f(c, 0x170) <= 0.0f) dead_free = !(u16(h16(c, 0x364)) & 1);
    bool same = false;
    u8* link = p8(w(c, 0x3ac)) + 0x54;
    if (const u32 off = w(link, 0)) {
        u8* q = link + off;
        u8* rec = w(q, 0) ? q + u32(w(q, 0)) : nullptr;
        const u8* cur = nullptr;
        if (u8* v = p8(w(hv, 0xb0))) cur = p8(w(v, 0x6c));
        same = rec == cur;
    }
    if (dead_free) return 1u;
    return same ? 0u : 1u;
}

// @gow2 003acd04
HfsmState* enemy1_s138_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    if (type == 100) {
        if (enemy_ai_hold_over2(a)) {
            leave(h, self, msg);
            enemy_ai_release2(a, 1);
            return enemy1_restart(self, h, a, msg);
        }
    } else if (type == 0x405) {
        leave(h, self, msg);
        enemy_ai_release2(a, 0);
        game::script_event_post2(0x416, 0, 0, 0, u32(w(p8(w(a, 4)), 4)));
        return enemy1_put_away(self, a);
    } else if (type == 0x3f9) {
        leave(h, self, msg);
        w(a, 0x64) = u32(w(a, 0x64)) | 0x100u;
        return st(p8(w(self, 4)), 0xa0);
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003a989c
void enemy1_s128_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    w(a, 0x64) = u32(w(a, 0x64)) & ~0x100u;
    game::actor_wake_tree2(p8(w(a, 4)));
    game::actor_tree_activate_10_2(p8(w(a, 4)));
    if (self == next) return;
    HfsmState* parent = parent_at(self, 4);
    parent->vt->exit(parent, next, h, msg);
}

// @gow2 003a9834
void enemy1_s138_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    HfsmState* parent = parent_at(self, 4);
    reinterpret_cast<u8*>(parent)[9] = 2;
    if (self == next) return;
    parent->vt->exit(parent, next, h, msg);
}

// @gow2 003a97bc
void enemy1_s140_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    w(a, 0x64) = u32(w(a, 0x64)) & ~0x100u;
    if (self == next) return;
    HfsmState* parent = parent_at(self, 4);
    parent->vt->exit(parent, next, h, msg);
}

// @gow2 003a960c
void enemy1_path_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    if (u16(msg->type) != 0x3f7 && u16(h16(a, 0x88)) == 4) {
        h16(a, 0x88) = p8(w(a, 0x38))[0] == 3 ? 0 : 1;
        w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
    }
    if (self == next) return;
    HfsmState* parent = parent_at(self, 4);
    parent->vt->exit(parent, next, h, msg);
}

// @gow2 003aaf70
HfsmState* enemy1_patrol_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    if (type == 0x3ed || type == 1000) {
        const u32 d = u32(msg->d);
        u8* foe = nullptr;
        if (!(d & 0xe0000000u)) {
            u8* e = p8(u32(g_00577518) + 8 + (d & 0x1ff) * 12);
            if (u32(w(e, 0)) == d) foe = p8(w(e, 8));
        }
        u8* tw = p8(w(a, 0x38));
        const bool ignore = type == 1000 && (u16(h16(tw, 2)) & 4);
        const bool can = w(a, 0x2c) || tw[0] == 2;
        if (can && !ignore && !enemy_ai_held_back2(a) && foe && w(foe, 0x1c4)) {
            leave(h, self, msg);
            u8* fight = p8(w(self, 4)) + 0x54;
            w(fight, 4) = d;
            enemy_ai_patrol_off2(a, 0);
            enemy_ai_set_target2(a, w(fight, 4));
            if (u16(msg->type) == 0x3ed) {
                enemy_ai_first_contact2(a);
                enemy_ai_set_target2(a, w(a, 0x54));
                if (u8* set = rel(p8(w(a, 0x38)) + 0x14))
                    game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, 0);
                return st(fight, 0xc);
            }
            if (u8* site = p8(w(a, 0x2c))) {
                if (u32(w(p8(w(site, 0x10)), 0x24)) == u32(msg->b)) {
                    h16(a, 0x7a) = u16(u32(msg->a));
                } else {
                    u8* q = p8(u32(msg->b) + u32(msg->a) * 0x18);
                    Mat4 id{};
                    id.m[0] = id.m[5] = id.m[10] = id.m[15] = 1.0f;
                    enemy_ai_head_to2(a, Vec4{f(q, 0), f(q, 4), f(q, 8), 1.0f}, &id);
                }
            }
            enemy_ai_resume2(a);
            return st(fight, 0x20);
        }
    }
    return to_parent(self, 4, h, msg);
}

namespace {
struct HiddenQuery {
    f32 x, y, z, r;
    u8* self;
    u32 clear;
};
}

// @gow2 000f8774
void enemy1_hidden_query2(u8* in, void* arg) {
    auto* q = static_cast<HiddenQuery*>(arg);
    if (in == q->self) return;
    if (u32(w(in, 0x1c)) == u32(w(q->self, 0x1c))) return;
    u32 hd = 0;
    if (u8* list = p8(w(in, 0xf4))) {
        for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0))) {
            if (!(u32(w(n, 8)) & 0xe0000000u)) {
                hd = w(n, 8);
                break;
            }
        }
    }
    if (hd & 0xe0000000u) return;
    u8* e = p8(u32(g_00577518) + 8 + (hd & 0x1ff) * 12);
    if (u32(w(e, 0)) != hd) return;
    u8* o = p8(w(e, 8));
    if (!o) return;
    const f32 dy = f32(f(o, 0x84)) - q->y;
    const f32 dx = f32(f(o, 0x80)) - q->x;
    const f32 dz = f32(f(o, 0x88)) - q->z;
    const f32 height = f(o, 0x124);
    const f32 dy2 = dy * dy;
    const f32 left = dy2 - (std::fmaf(dz, dz, std::fmaf(dx, dx, dy2)) - q->r * q->r);
    if (!(left > 0.0f)) return;
    const f32 s = std::sqrt(left);
    const f32 lo = -dy - s;
    const f32 hi = s - dy;
    if (lo > 0.0f && height > lo) {
        q->clear = 0;
        return;
    }
    if (hi > 0.0f && height > hi) {
        q->clear = 0;
        return;
    }
    if (!(lo < 0.0f)) return;
    if (height < hi) q->clear = 0;
}

// @gow2 003aa08c
HfsmState* enemy1_hidden_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 100) return to_parent(self, 4, h, msg);
    u8* a = ai_of(h);
    u8* c = p8(w(a, 4));
    HiddenQuery q;
    q.x = f(c, 0x80);
    q.y = f(c, 0x84);
    q.z = f(c, 0x88);
    q.clear = 1;
    q.self = p8(w(c, 4));
    q.r = f32(f(p8(w(a, 0x38)), 4)) * 16.0f;
    Vec4 sphere{};
    sphere.x = q.x;
    sphere.y = q.y;
    sphere.z = q.z;
    sphere.w = q.r * 4.0f;
    game::script_entities_in_sphere2(sphere, enemy1_hidden_query2, &q);
    game::actor_tree_deactivate_10_2(c);
    if (!q.clear) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    u8* opening = p8(w(self, 4)) + 0x28;
    enemy1_opening_play2(opening, a);
    return reinterpret_cast<HfsmState*>(opening);
}

// @gow2 003a9440
void enemy1_hidden_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* wait = p8(w(self, 4));
    w(wait, 4) = u32(hfsm2_timer_start(h, 2000));
    u8* c = p8(w(ai_of(h), 4));
    if (u16(h16(p8(w(c, 4)), 4)) & 4) game::actor_tree_activate_10_2(c);
    if (self == next) return;
    HfsmState* p = parent_at(self, 4);
    p->vt->exit(p, next, h, msg);
}

// @gow2 003a9e48
HfsmState* enemy1_opening_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 100) return to_parent(self, 8, h, msg);
    u8* a = ai_of(h);
    u8* set = p8(w(self, 4));
    auto let_go = [&]() {
        w(p8(w(p8(w(a, 4)), 4)), 0xf8) = 0xffffffffu;
        a[0x91] = 0;
    };
    u8* inst = p8(w(h, 0x1c));
    if (!set) {
        if (a[0x91]) let_go();
        post(inst, 0x3f7);
        return nullptr;
    }
    u8* c = p8(w(a, 4));
    u8* mv = p8(w(p8(w(c, 0x1c0)), 0xb0));
    if (!mv) return to_parent(self, 8, h, msg);
    if (addr_of(rel(set)) != u32(w(mv, 0x6c))) {
        post(inst, 0x3f7);
        return nullptr;
    }
    u8* m4 = p8(w(mv, 4));
    f32 t2 = 0.0f;
    if (u8* l = p8(w(m4, 0x3c))) t2 = f(l, 0x14);
    const f32 t = f(m4, 0xc);
    if ((t > 0.125f || t2 < 0.125f) && a[0x91]) {
        let_go();
        return to_parent(self, 8, h, msg);
    }
    const char* name = reinterpret_cast<const char*>(p8(w(inst, 0x1c)) + 8);
    if (sdk::stricmp(name, "gosister01") == 0 || sdk::stricmp(name, "gosister02") == 0 ||
        sdk::stricmp(name, "goskelly00") == 0 || sdk::stricmp(name, "gozeusswd") == 0)
        let_go();
    return to_parent(self, 8, h, msg);
}

// @gow2 003a96c4
void enemy1_opening_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    if (a[0x91]) {
        w(p8(w(p8(w(a, 4)), 4)), 0xf8) = 0xffffffffu;
        a[0x91] = 0;
    }
    w(a, 0x64) = u32(w(a, 0x64)) & ~0x40u;
    if (self == next) return;
    HfsmState* p = parent_at(self, 8);
    p->vt->exit(p, next, h, msg);
}

// @gow2 003a90a4
void enemy1_wait_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    f(p8(w(ai_of(h), 4)), 0x164) = 1.0f;
    const s32 t = s32(w(self, 4));
    if (t != -1) {
        hfsm2_timer_stop(h, t);
        w(self, 4) = 0xffffffffu;
    }
    if (self == next) return;
    HfsmState* p = parent_at(self, 0xc);
    p->vt->exit(p, next, h, msg);
}

// @gow2 00044f2c
u8* enemy_ai_group2(u8* a) {
    u8* c = p8(w(a, 4));
    if (!c) return nullptr;
    u8* l = p8(w(c, 0x1c4));
    return l ? p8(w(l, 0xc)) : nullptr;
}

// @gow2 00045764
void enemy_ai_set_group2(u8* a, u8* g) {
    if (u8* l = p8(w(p8(w(a, 4)), 0x1c4))) game::group_link_set2(l, g);
}

namespace {
u8* handle_entry(u32 h) { return p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12); }
void hv_aim_at(u8* hv, u32 h) {
    if (h & 0xe0000000u) return;
    u8* e = handle_entry(h);
    if (u32(w(e, 0)) != h) return;
    u8* t = p8(w(e, 8));
    if (!t) return;
    Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(t)->get();
    reinterpret_cast<void (*)(Vec4*, u8*, u32)>(vt[32])(&v, t, 0);
    f(hv, 0x20) = f32(v.x);
    f(hv, 0x24) = f32(v.y);
    f(hv, 0x28) = f32(v.z);
    f(hv, 0x2c) = f32(v.w);
    f(hv, 0x5c) = -1.0f;
}
Vec4 instance_point(u8* in) {
    const u8* m = in + 0x20;
    if (s16(h16(in, 0x60)) != -1) {
        if (u64(at<be<u64>>(in, 0x68)) != u64(g_xform_stamp))
            node_update_world(reinterpret_cast<WorldNode*>(in), g_xform_stamp);
        m = in + 0x70;
    }
    auto rd = [m](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(m + off)); };
    return Vec4{rd(0x30), rd(0x34), rd(0x38), 1.0f};
}
}

// @gow2 00045a78
void enemy_ai_patrol_num2(u8* a, s32 num) {
    if (s16(num) == -1) return;
    char name[0x38];
    be<u32> levels[2];
    h16(a, 0x34) = u16(num);
    std::snprintf(name, sizeof name, "Patrol%d", s32(s16(num)));
    const s32 n = enemy_levels2(1, levels);
    w(a, 0xc) = addr_of(waypoint_find_in2(name, n, levels));
}

// @gow2 0004b6ec
void enemy_ai_patrol_from2(u8* a, s32 num) {
    h16(a, 0x78) = u16((u16(h16(a, 0x78)) & 0x40) | 0x20);
    enemy_ai_patrol_num2(a, num);
    u8* c = p8(w(a, 4));
    const Vec4 me = instance_point(p8(w(c, 4)));
    u8* path = p8(w(a, 0xc));
    u8* hdr = p8(w(path, 0x20));
    const s32 n = s32(u32(w(hdr, 0x2c)));
    h16(a, 0x74) = 0xffffu;
    f32 best = 1.0e32f;
    for (s32 i = 0; i < n; ++i) {
        u8* q = p8(u32(w(path, 0x24)) + u32(i) * 0x18);
        const f32 dy = f32(me.y) - f32(f(q, 4)), dx = f32(me.x) - f32(f(q, 0)), dz = f32(me.z) - f32(f(q, 8));
        const f32 d = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (best > d) {
            best = d;
            h16(a, 0x74) = u16(i);
        }
    }
    const u32 pt = u16(h16(a, 0x74));
    const u32 recs = w(path, 0x30);
    u8* hdr2 = p8(w(path, 0x20));
    const s32 nf = s32(u32(w(hdr2, 0x40)));
    const u32 rec_size = w(hdr2, 0x4c);
    s32 off = -1;
    u8* fd = p8(w(path, 0x34));
    for (s32 i = 0; i < nf; ++i, fd += 0x4c) {
        if (sdk::stricmp("Radius", reinterpret_cast<const char*>(fd)) == 0) {
            off = s32(u32(w(fd, 0x3c)));
            break;
        }
    }
    enemy_ai_goal_random2(f32(f(p8(recs + u32(off) + rec_size * pt), 0)) * 16.0f, a);
    Mat4 fr;
    creature_frame2(p8(w(a, 4)), &fr);
    u8* q = p8(u32(w(p8(w(a, 0xc)), 0x24)) + u32(u16(h16(a, 0x74))) * 0x18);
    const Vec4 at{f(q, 0), f(q, 4), f(q, 8), 1.0f};
    u8* site = p8(w(a, 0x2c));
    const f32 width = vc<f32>(c, 25);
    h16(a, 0x32) = u16(site_nearest2(site, at, width, &fr));
    w(a, 0x8c) = 0u;
}

// @gow2 00048b3c
void enemy_ai_set_target2(u8* a, u32 h) {
    u8* tw = p8(w(a, 0x38));
    if (tw[0] == 4) return;
    u8* c = p8(w(a, 4));
    u8* link = p8(w(c, 0x1c4));
    u8* tobj = nullptr;
    if (!(h & 0xe0000000u)) {
        u8* e = handle_entry(h);
        if (u32(w(e, 0)) == h) {
            tobj = p8(w(e, 8));
            if (tobj) {
                u8* so = game::screen_obj2();
                if (so && addr_of(so) + 0x38 == addr_of(tobj)) {
                    tobj = p8(w(p8(u32(g_00577968)), 4));
                    h = first_handle(p8(w(tobj, 4)));
                }
            }
        }
    }
    if (!link) return;
    auto own_size = [](u8* cr) { return u16(h16(p8(w(cr, 0x3ac)), 0x1e4)); };
    const u32 old = w(a, 0x54);
    if (old != h) {
        if (!(old & 0xe0000000u)) {
            u8* e = handle_entry(old);
            u8* oobj = u32(w(e, 0)) == old ? p8(w(e, 8)) : nullptr;
            if (u8* ol = oobj ? p8(w(oobj, 0x1c4)) : nullptr) {
                if ((u16(h16(tw, 2)) & 0x40) && !(link[0x1a] & 2) && tw[0] == 1) {
                    const u16 own = own_size(c);
                    const u16 booked = h16(ol, 0x10);
                    h16(ol, 0x10) = own > booked ? u16(0) : u16(booked - own);
                    link[0x1a] = u8(link[0x1a] | 2);
                }
                enemy_ai_take_pending2(a);
            }
        }
        if (tobj && tw[0] == 1) {
            u8* tl = p8(w(tobj, 0x1c4));
            const Vec4 tp = instance_point(p8(w(tobj, 4)));
            const Vec4 cp = instance_point(p8(w(c, 4)));
            const f32 dy = f32(tp.y) - f32(cp.y), dx = f32(tp.x) - f32(cp.x), dz = f32(tp.z) - f32(cp.z);
            const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
            if (u16(h16(tw, 2)) & 0x40) {
                const f32 r = f32(f(tw, 0xc)) * 16.0f * 1.1f;
                if (r > dist && tl && game::group_link_fits2(tl, own_size(c))) {
                    link[0x1a] = u8(link[0x1a] & ~2u);
                    h16(tl, 0x10) = u16(u16(h16(tl, 0x10)) + own_size(c));
                } else {
                    a[0x98] = 0xff;
                    link[0x1a] = u8(link[0x1a] | 2);
                }
            }
        }
    }
    w(a, 0x54) = h;
    u8* hv = p8(w(c, 0x1c0));
    w(hv, 0x48) = h;
    hv_aim_at(hv, h);
    if (tobj) {
        if (u32(w(p8(w(tobj, 4)), 0xec)) & 0x800000u) return;
        if (u8* tl = p8(w(tobj, 0x1c4))) {
            h16(a, 0x78) = 0x10;
            u8* g = p8(w(tl, 0xc));
            if (!g) {
                g = enemy_ai_group2(a);
                if (!g) {
                    const Vec4 p{f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0x8c)};
                    g = group_near2(p);
                }
                game::group_link_set2(tl, g);
            }
            enemy_ai_set_group2(a, g);
            return;
        }
        w(a, 0x54) = 0u;
        w(hv, 0x48) = 0u;
        hv_aim_at(hv, 0);
    }
    h16(a, 0x78) = u16(u16(h16(a, 0x78)) & ~0x10u);
    enemy_ai_set_group2(a, nullptr);
    w(c, 0x364) = u32(w(c, 0x364)) & ~1u;
}

namespace {
u8* handle_obj2(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = handle_entry(h);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
bool moves_all_flag8(u8* hv) {
    u8* head = hv + 0xa8;
    u32 all = 8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) all &= p8(w(p8(w(n, 8)), 0x6c))[4];
    return all != 0;
}
u8* hv_move_rec(u8* hv) {
    u8* m = p8(w(hv, 0xb0));
    return m ? p8(w(m, 0x6c)) : nullptr;
}
void health_meter_update2(u8* a, u8* c) {
    u32 alive = 0;
    if (const u32 pl = g_00577968) alive = f32(f(p8(w(p8(pl), 4)), 0x170)) > 0.0f ? 1u : 0u;
    s32 pct = s32(f32(f(c, 0x170)) / f32(f(c, 0x174)) * 100.0f + 0.99f);
    if (pct > 100) pct = 100;
    u8* g = p8(u32(g_005761f4));
    const s32 i = s8(p8(w(a, 0x38))[0x10]);
    const u32 want = s32(u32(w(g, 0x2020))) == 0 ? alive : 0u;
    be<u32>& shown = w(g, 0x1ffc + 4 * i);
    const u32 slot = i == 0 ? 0u : i == 1 ? 1u : 2u;
    be<u32>& state = w(g, 0x32c + 4 * slot);
    be<u32>& value = w(g, 0x20 + 4 * slot);
    if (u32(shown) != want) {
        state = want != 0 ? 1u : 0u;
        shown = want;
        game::game_prompts_redraw2(addr_of(g));
    } else if (want && (i == 0 || i == 1 || i == 2) && s32(u32(value)) != pct) {
        state = 2u;
        game::game_prompts_redraw2(addr_of(g));
    }
    value = u32(pct);
}
void think_end(u8* c) {
    vc(c, 2, 1u);
    u8* o = vc<u8*>(c, 12);
    w(o, 0x38) = u32(w(o, 0x38)) & 0xfffe1200u;
}
}

// @gow2 000f1624
void* grid_alloc2(u8* level) {
    mem::Pool* pool = dyna_pool_find(game::g_combat_files.disk_desc, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? mem::pool_alloc(pool) : nullptr;
}

// @gow2 00049318
void enemy_ai_grid_place2(u8* a) {
    if (!(u16(h16(p8(w(a, 0x38)), 2)) & 0x100)) return;
    u8* l = p8(w(p8(w(a, 4)), 0x1c4));
    if (!l) return;
    u8* grid = p8(w(l, 8));
    if (!grid) {
        grid = static_cast<u8*>(grid_alloc2(world_current_level()));
        game::watched_xform_construct(reinterpret_cast<game::WatchedXform*>(grid));
        w(l, 8) = addr_of(grid);
    }
    u8* c = p8(w(a, 4));
    if (u32(w(c, 0x168)) & 0x104c) return;
    alignas(16) Mat4 jl;
    const Mat4* joint = nullptr;
    if (u8* n = p8(w(c, 0x26c))) {
        if (auto* m = ptr<Model>(u32(w(n, 0xfc)))) {
            const s32 j = s32(u32(w(c, 0x270)));
            if (u64(m->stamp) != u64(g_xform_stamp)) model_update(m, g_xform_stamp);
            jl = m->world_joints.get()[j];
            joint = &jl;
        }
    }
    auto pos_of = [](u8* ci) {
        const u8* m = ci + 0x20;
        if (s16(h16(ci, 0x60)) != -1) {
            if (u64(at<be<u64>>(ci, 0x68)) != u64(g_xform_stamp))
                node_update_world(reinterpret_cast<WorldNode*>(ci), g_xform_stamp);
            m = ci + 0x70;
        }
        auto rd = [m](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(m + off)); };
        return Vec4{rd(0x30), rd(0x34), rd(0x38), rd(0x3c)};
    };
    Mat4 b;
    const u32 st = u32(w(c, 0x168));
    if ((st & 0x20) || (st & 0x10)) {
        const f32 nx = f(c, 0x240), ny = f(c, 0x244), nz = f(c, 0x248), nw = f(c, 0x24c);
        const f32 x0 = nx * 0.0f, y0 = ny * 0.0f;
        const Vec4 p = pos_of(p8(w(c, 4)));
        const f32 h = vc<f32>(c, 24);
        b = Mat4{{y0 - nz, std::fmaf(nz, 0.0f, -x0), nx - y0, 0.0f,
                  nx, ny, nz, nw,
                  0.0f, 1.0f, 0.0f, 0.0f,
                  f32(p.x) + 0.0f, std::fmaf(h, 8.0f, f32(p.y)), f32(p.z) + 0.0f, f32(p.w) + 0.0f}};
    } else {
        const Vec4 p = pos_of(p8(w(p8(w(a, 4)), 4)));
        b = Mat4{{1.0f, 0.0f, 0.0f, 0.0f,
                  0.0f, 1.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 1.0f, 0.0f,
                  p.x, p.y, p.z, p.w}};
    }
    foe::grid_place(reinterpret_cast<game::WatchedXform*>(grid), joint, b);
}

// @gow2 00045b0c
s32 enemy_ai_cull2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* in = p8(w(c, 4));
    const s32 kind = s32(u32(w(a, 0x60)));
    if (kind == 3) {
        a[0x90] = 1;
        return 1;
    }
    if (u32(w(in, 0xb8 + 4 * child_slot(15))) == 0 || kind == 1) return 0;
    const u32 pl = g_00577968;
    if (!pl) return 0;
    u8* hc = p8(w(p8(pl), 4));
    const f32 cull = f32(f(p8(w(a, 0x38)), 0x2c)) * 16.0f;
    const f32 dy = f32(f(hc, 0x84)) - f32(f(c, 0x84)), dx = f32(f(hc, 0x80)) - f32(f(c, 0x80)),
              dz = f32(f(hc, 0x88)) - f32(f(c, 0x88));
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (dist >= cull) {
        game::actor_set_alpha2(0.0f, c);
        if (a[0x90] == 0) {
            a[0x90] = 1;
            game::actor_sleep_tree2(c);
            if (s32(u32(w(a, 0x60))) == 2) return 0;
            post(in, 0x3f7);
        }
        return s32(u32(w(a, 0x60))) != 2 ? 1 : 0;
    }
    f32 alpha = (cull - dist) / 160.0f;
    if (alpha <= 0.0f) alpha = 0.0f;
    else if (!(alpha < 1.0f)) alpha = 1.0f;
    game::actor_set_alpha2(alpha, c);
    if (a[0x90] != 0 && a[0x91] == 0) {
        a[0x90] = 0;
        game::actor_wake_tree2(c);
    }
    return 0;
}

// @gow2 00045438
void enemy_ai_world_idle2(u8* a) {
    u8* set = rel(p8(w(a, 0x38)) + 0x1c);
    if (!set) return;
    u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
    const bool idle = (u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) || u32(w(hv, 0xa8)) == addr_of(hv) + 0xa8;
    if (!idle && hv_move_rec(hv) == rel(set)) return;
    game::hit_volumes_set2(-1.0f, hv, set, 1);
}

namespace {
struct SightScan2 {
    f32 back[4];      // 0x00
    be<u32> a;        // 0x10
    be<u32> eyes;     // 0x14
    be<u32> seen[5];  // 0x18
    s8 last;          // 0x2c
};
u32 tweak_flags(u8* a) { return u16(h16(p8(w(a, 0x38)), 2)); }
void post_ai(u8* a, u16 type, u32 w1, u32 w2, u32 w3, u32 w4) {
    u8 m[0x14] = {};
    at<be<u16>>(m, 0) = type;
    w(m, 4) = w1;
    w(m, 8) = w2;
    w(m, 0xc) = w3;
    w(m, 0x10) = w4;
    message_post2(class_by_type(0x13), p8(w(p8(w(a, 4)), 4)), m);
}
s32 enemy_ai_report_soft2();
void query_soft2(u8* a, be<u32>* soft, u32 mask) {
    CollQuery2& q = coll_query2();
    q._00 = 0x80000000u;
    q._20 = 0u;
    q.flags = 2u;
    q.mask = mask;
    q._10[1] = w(p8(w(a, 4)), 4);
    q.data = addr_of(soft);
    q._10[0] = 0u;
    q._10[2] = 0u;
    q.report = enemy_ai_report_soft2;
}

// @gow2 000452a4
s32 enemy_ai_report_soft2() {
    const u32 mat = coll_hit2().material;
    if (mat && (u32(w(p8(mat + u32(g_00576838)), 0)) & 0x10000u)) {
        *ptr<be<u32>>(u32(coll_query2().data)) = 1u;
        return kCollContinue;
    }
    return 0;
}

// @gow2 000458a8
s32 enemy_ai_clear_to2(u8* a, Vec4 p) {
    if (tweak_flags(a) & 0x200) return 1;
    u8* c = p8(w(a, 4));
    const u32 st = w(c, 0x168);
    const f32 fx = f(c, 0x80), fy = f(c, 0x84), fz = f(c, 0x88);
    const f32 r = ((st & 0x20) || (st & 0x10)) ? 8.0f : 1.6f;
    const u32 n = level_hit_swept_sphere2(u32(g_006b9ce8), Vec4{fx, fy, fz, r},
                                          Vec4{f32(p.x) - fx, f32(p.y) - fy, f32(p.z) - fz, 0.0f});
    return n == 0 ? 1 : 0;
}

// @gow2 000475fc
void enemy_ai_report_seen2(u8* in, void* arg) {
    auto* s = static_cast<SightScan2*>(arg);
    u8* a = p8(s->a);
    u8* t = handle_obj2(u32(w(a, 0x54)));
    if (!(u32(w(a, 0x58)) & u32(w(in, 0xec)))) return;
    if (t && u32(w(t, 4)) == addr_of(in)) return;
    const u32 h = first_handle(in);
    if (s->last > 3) return;
    ++s->last;
    s->seen[s->last] = h;
}

// @gow2 0004ad74
s32 enemy_ai_sight_check2(f32 cos_half, SightScan2* s, u32 h) {
    u8* in = handle_instance(h);
    if (!in) return 0;
    const f32 ty = f32(f(in, 0x54)) + 16.0f;
    const f32 tx = f32(f(in, 0x50)) + 0.0f;
    const f32 tz = f32(f(in, 0x58)) + 0.0f;
    f32 tw = f(in, 0x5c);
    u8* a = p8(s->a);
    const Mat4& e = *ptr<Mat4>(u32(s->eyes));
    const f32 dy = ty - f32(e.m[13]), dx = tx - f32(e.m[12]), dz = tz - f32(e.m[14]);
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    const u32 st = w(p8(w(a, 4)), 0x168);
    if (!(st & 0x20) && !(st & 0x10)) {
        const f32 inv = 1.0f / len;
        const f32 dot = std::fmaf(dz * inv, s->back[2], std::fmaf(dx * inv, s->back[0], (dy * inv) * s->back[1]));
        if (!(dot > cos_half)) return 0;
    }
    u8* obj = handle_obj2(h);
    if (!obj) return 0;
    if (!u32(w(obj, 0x1c4))) return 0;
    be<u32> soft;
    soft = 0u;
    if (!enemy_ai_can_reach2(a, obj)) return 0;
    query_soft2(a, &soft, 0x49a20000u);
    tw = tw + 0.0f;
    if (level_hit_segment2(u32(g_006b9ce8), Vec4{e.m[12], e.m[13], e.m[14], e.m[15]}, Vec4{tx, ty, tz, tw}) &&
        !(tweak_flags(a) & 0x200))
        return 0;
    if (u32(soft) && !(tweak_flags(a) & 2)) {
        Mat4 m;
        creature_frame2(obj, &m);
        enemy_ai_head_to2(a, Vec4{tx, ty, tz, tw}, &m);
        post_ai(a, 1000, u16(h16(a, 0x7a)), w(p8(w(p8(w(a, 0x2c)), 0x10)), 0x24), 0u, first_handle(in));
        return 1;
    }
    enemy_ai_seen2(a, h);
    return 1;
}
}

// @gow2 000457a0
void enemy_ai_seen2(u8* a, u32 h) { post_ai(a, 0x3ed, 0u, 0u, 0u, h); }

// @gow2 00045308
void enemy_ai_head_to2(u8* a, Vec4 p, const Mat4* m) {
    h16(a, 0x7a) = u16(site_nearest2(p8(w(a, 0x2c)), p, 0.0f, m));
}

// @gow2 00045130
s32 enemy_ai_can_fight2(u8* a, u8* foe) {
    if (p8(w(a, 0x38))[0] == 3) return 1;
    const u32 ff = w(foe, 0x168);
    const u32 cf = w(p8(w(a, 4)), 0x168);
    if (ff & 0x800) {
        if (!(cf & 0x800) && !(cf & 0x40)) return 0;
    } else if (cf & 0x800) {
        return 0;
    }
    if ((ff & 0x20) || (ff & 0x10)) {
        if (!(cf & 0x20) && !(cf & 0x40) && !(cf & 0x10)) return 0;
    }
    if (ff & 0x400) {
        if (!(cf & 0x400) && !(cf & 0x40)) return 0;
    } else if (cf & 0x400) {
        return 0;
    }
    if ((cf & 0x10) && !(ff & 0x10)) return 0;
    if ((ff & 0x80) || (ff & 0x100)) {
        if (!(cf & 0x80) && !(cf & 0x100)) return 0;
    }
    if (!(ff & 1)) return 1;
    if ((cf & 1) || (cf & 2) || (cf & 8)) return 1;
    return s32((cf >> 6) & 1);
}

// @gow2 0004806c
s32 enemy_ai_can_reach2(u8* a, u8* foe) {
    if (p8(w(a, 0x38))[0] == 3) return 1;
    u8* c = p8(w(a, 4));
    u8* hv = p8(w(c, 0x1c0));
    u8* head = hv + 0xa8;
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            u8* m = p8(w(n, 8));
            const u32 frame = u32(render::g_video.frame);
            if (u32(w(m, 0x50)) != frame) {
                w(m, 0x50) = frame;
                game::move_events2(m);
            }
        }
    }
    u32 bits = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x10000000u;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) bits |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x10000000u;
    if (bits) return 1;
    const u32 ff = w(foe, 0x168);
    const u32 ab = w(c, 0x36c);
    if ((ff & 0x800) && !(ab & 0x80000) && !(ab & 4)) return 0;
    if (((ff & 0x20) || (ff & 0x10)) && !(ab & 1) && !(ab & 4)) return 0;
    if ((ff & 0x400) && !(ab & 1) && !(ab & 4)) return 0;
    if (((ff & 0x80) || (ff & 0x100)) && !(ab & 8)) return 0;
    u8* so = game::screen_obj2();
    const u32 held = so ? addr_of(so) + 0x38 : 0u;
    if (held != addr_of(foe)) return 1;
    const u32 pl = g_00577968;
    if (!pl) return 0;
    return s32((u32(w(p8(w(p8(pl), 4)), 0x168)) >> 14) & 1);
}

// @gow2 0004c23c
Vec4* creature_point2(Vec4* out, u8* c) {
    out->x = f(c, 0x80);
    out->y = f(c, 0x84);
    out->z = f(c, 0x88);
    out->w = f(c, 0x8c);
    const u32 st = w(c, 0x168);
    f32 k;
    if ((st & 0x800) || ((st & 0x400) && (u32(w(c, 0x16c)) & 0x20))) {
        k = 16.0f;
    } else if ((st & 0x20) || (st & 0x10)) {
        k = 8.0f;
    } else {
        if (!(st & 0x40)) return out;
        const u32 f4 = u32(w(c, 8)) + 4;
        const u32 off = w(p8(f4), 0);
        if (!off) return out;
        const u32 r = u32(off + f4);
        if (!r || p8(r)[0] != 1) return out;
        const f32 d = vc<f32>(p8(w(c, 0x1b0)), 6);
        Mat4 m;
        creature_frame2(game::hv_target2(p8(w(c, 0x1c0))), &m);
        const f32 r8 = d * f32(m.m[8]), r9 = d * f32(m.m[9]), r10 = d * f32(m.m[10]), r11 = d * f32(m.m[11]);
        out->y = f32(out->y) - r9;
        out->x = f32(out->x) - r8;
        out->z = f32(out->z) - r10;
        out->w = f32(out->w) - r11;
        return out;
    }
    const f32 h = vc<f32>(c, 24);
    out->x = f32(out->x) + 0.0f;
    out->y = std::fmaf(h, k, f32(out->y));
    out->z = f32(out->z) + 0.0f;
    out->w = f32(out->w) + 0.0f;
    return out;
}

// @gow2 0004b18c
void enemy_ai_look_around2(u8* a) {
    SightScan2 s;
    s.last = -1;
    u8* c = p8(w(a, 4));
    const f32 vis = f(p8(w(a, 0x38)), 0x34);
    Mat4 m;
    for (u32 i = 0; i < 16; ++i) m.m[i] = f(c, 0x50 + 4 * i);
    const f32 hgt = vc<f32>(c, 24);
    m.m[12] = f32(m.m[12]) + 0.0f;
    m.m[13] = std::fmaf(hgt, 12.0f, f32(m.m[13]));
    m.m[14] = f32(m.m[14]) + 0.0f;
    m.m[15] = f32(m.m[15]) + 0.0f;
    f32 rx = m.m[8], ry = m.m[9], rz = m.m[10];
    const f32 len = std::sqrt(std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        rz *= inv;
        rx *= inv;
        ry *= inv;
    }
    s.back[0] = -rx;
    s.back[1] = -ry;
    s.back[2] = -rz;
    s.back[3] = -f32(m.m[11]);
    s.a = addr_of(a);
    s.eyes = addr_of(&m);
    game::script_entities_in_sphere2(Vec4{m.m[12], m.m[13], m.m[14], vis * 16.0f}, enemy_ai_report_seen2, &s);
    const f32 cos_half = math::sin_cos(f32(f(p8(w(a, 0x38)), 0x38)) / 360.0f * 6.28318548f, 1);
    for (s32 i = s.last; i >= 0; i = --s.last) {
        const u32 h = s.seen[i];
        if (!handle_instance(h)) continue;
        if (enemy_ai_sight_check2(cos_half, &s, h)) break;
    }
}

// @gow2 00050874
void enemy_ai_target_look2(u8* a, u8* , s32 mode) {
    if (a[0x8a] % 10 != 0) return;
    u8* o = handle_obj2(u32(w(a, 0x54)));
    if (!o) {
        enemy_ai_look_around2(a);
        return;
    }
    be<u32> soft;
    soft = 0u;
    query_soft2(a, &soft, 0xa00000u);
    u8* ti = p8(w(o, 4));
    const f32 x = f(ti, 0x50), z = f(ti, 0x58), ww = f(ti, 0x5c), y = f(ti, 0x54);
    const f32 hgt = vc<f32>(o, 24);
    const bool blocked = enemy_ai_clear_to2(a, Vec4{x + 0.0f, std::fmaf(hgt, 15.2f, y), z + 0.0f, ww + 0.0f}) == 0;
    const bool ignore = (tweak_flags(a) & 2) != 0;
    auto head_to_target = [a] {
        if (u8* t = handle_obj2(u32(w(a, 0x54)))) {
            Mat4 m;
            creature_frame2(t, &m);
            Vec4 p;
            creature_point2(&p, t);
            enemy_ai_head_to2(a, p, &m);
        }
    };
    if (mode & 0x88) {
        if (!blocked && enemy_ai_can_fight2(a, o)) {
            if (ignore || !u32(soft)) post_ai(a, 0x3ea, 0u, 0u, 0u, 0u);
            else head_to_target();
        }
    } else if (!enemy_ai_can_fight2(a, o) || blocked || (u32(soft) && !ignore)) {
        u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
        post_ai(a, 0x3eb, 0u, 0u, 0u, 0u);
        if (game::hit_volumes_has_tag2(hv, "SCR_TrigCustIfTarLost")) game::actor_hit_volume_mark2(p8(w(a, 4)));
    }
    if (!enemy_ai_can_reach2(a, o)) enemy_ai_drop_target2(a);
    if (!blocked) head_to_target();
}

// @gow2 00051324
void enemy_ai_sight2(u8* a, u8* foe, s32 mode) {
    if (p8(w(a, 0x38))[0] == 2) {
        if (!foe) {
            if (const u32 pl = g_00577968) enemy_ai_seen2(a, first_handle(p8(w(p8(w(p8(pl), 4)), 4))));
        }
        a[0x8a] = u8(a[0x8a] + 1);
        return;
    }
    u8* l = foe ? p8(w(foe, 0x1c4)) : nullptr;
    if (l && u32(w(l, 8)) != 0 && enemy_ai_can_fight2(a, foe)) enemy_ai_look_grid2(a, foe, mode);
    else enemy_ai_target_look2(a, foe, mode);
    if (a[0x8a] % 10 == 0 && (p8(w(p8(w(a, 4)), 0x1c4))[0x1a] & 2) && !(u16(h16(a, 0x78)) & 0x100)) {
        if (u8* t = handle_obj2(u32(w(a, 0x54)))) {
            if (u8* rec = rel(p8(w(t, 8)))) {
                if (rec[0xc] == 1) enemy_ai_look_around2(a);
            }
        }
    }
    a[0x8a] = u8(a[0x8a] + 1);
}

// @gow2 00051940
void enemy_ai_think_body2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* hv = p8(w(c, 0x1c0));
    u8* in = p8(w(c, 4));
    if (u8* held = handle_obj2(u32(w(c, 0x1b8)))) {
        if ((u32(w(held, 0x168)) & 0x2000) && handle_obj2(u32(w(held, 0x1b4))) != c) w(c, 0x1b8) = 0u;
    }
    w(c, 0x368) = u32(w(c, 0x368)) & ~0x80u;
    if (u32(w(c, 0x16c)) & 0x10000u) {
        if (static const bool dl = std::getenv("GOWC_DEADLOG") != nullptr; dl)
            std::fprintf(stderr, "[gone] 0x405 flag %s c %08x hp %.1f\n",
                         reinterpret_cast<const char*>(p8(w(in, 0x1c) + 8)), addr_of(c), f32(f(c, 0x170)));
        post(in, 0x405);
    }
    const f32 rate = obj_time_rate2(reinterpret_cast<ObjHdr*>(p8(w(p8(w(a, 4)), 4))), 0);
    if (u32(render::g_video.frame) != u32(g_00570584) && f32(g_00570580) > 0.0f) {
        g_00570584 = u32(render::g_video.frame);
        g_00570580 = f32(g_00570580) - rate;
    }
    enemy_ai_grid_place2(a);
    f(a, 0x80) = f32(f(a, 0x80)) - f32(g_0056bafc[0]) * f32(g_0056baf0);
    if ((u32(w(a, 0x64)) & 4) && s32(g_00577de8) == 0xb && u32(g_00576758) == 0) health_meter_update2(a, c);
    {
        u8* ci = p8(w(c, 4));
        const u8* m = ci + 0x20;
        if (s16(h16(ci, 0x60)) != -1) {
            if (u64(at<be<u64>>(ci, 0x68)) != u64(g_xform_stamp))
                node_update_world(reinterpret_cast<WorldNode*>(ci), g_xform_stamp);
            m = ci + 0x70;
        }
        const f32 x = *reinterpret_cast<const be<f32>*>(m + 0x30), y = *reinterpret_cast<const be<f32>*>(m + 0x34),
                  z = *reinterpret_cast<const be<f32>*>(m + 0x38);
        const f32 wd = vc<f32>(c, 24);
        const f32 ht = vc<f32>(p8(w(a, 4)), 25);
        u8* mv = p8(w(hv, 0xb0));
        if (mv && (p8(w(mv, 0x6c))[4] & 4)) {
            const Vec4 sph{x + 0.0f, std::fmaf(wd * 0.5f, 16.0f, y), z + 0.0f, ht * 16.0f};
            if (!game::sphere_in_view2(sph)) {
                bool keep = false;
                if (u8* t = handle_obj2(u32(w(a, 0x54)))) {
                    if (u8* rec = rel(p8(w(t, 8)))) keep = (u16(h16(rec, 0xe)) & 0x20) != 0;
                }
                if (!keep) game::hit_volumes_clear2(hv);
            }
        }
    }
    if (enemy_ai_cull2(a) && !handle_obj2(u32(w(p8(w(a, 4)), 0x1b4)))) return;
    if ((u16(h16(p8(w(c, 0x3ac)), 0xe)) & 0x10) && (u32(w(c, 0x364)) & 0x40000u) && !(u32(w(c, 0x368)) & 0x8000u)) {
        think_end(c);
        return;
    }
    u8* foe = handle_obj2(u32(w(a, 0x54)));
    if (u32(g_00576758) == 0) w(a, 0x64) = u32(w(a, 0x64)) & ~2u;
    u8* tw = p8(w(a, 0x38));
    if (tw[0] == 2 && !foe) {
        if (const u32 pl = g_00577968) enemy_ai_seen2(a, first_handle(p8(w(p8(w(p8(pl), 4)), 4))));
    }
    u8* blk = a + 0x10;
    if (u32(g_00576758) != 0) {
        u8* o = vc<u8*>(c, 12);
        w(o, 0x38) = u32(w(o, 0x38)) & 0xfffe1200u;
        if (!(u32(w(a, 0x64)) & 2)) {
            w(a, 0x64) = u32(w(a, 0x64)) | 2;
            enemy_ai_world_idle2(a);
        }
    } else {
        u16 m = h16(a, 0x78);
        if ((m & 0x600) == 0x400) {
            if (a[0x8b] <= 2) a[0x8b] = u8(a[0x8b] + 1);
            else if (enemy_ai_hit_wait_done2(a)) h16(a, 0x78) = u16(u16(h16(a, 0x78)) & ~0x400u);
        } else if (u32(w(a, 0x2c)) != 0 || tw[0] == 2 || tw[0] == 4) {
            if (tw[0] != 4 && !(m & 0x40)) {
                enemy_ai_sight2(a, foe, s32(m));
                m = h16(a, 0x78);
            }
            if (m & 2) {
                enemy_ai_wander_step2(a);
            } else if (m & 0x8000) {
                enemy_ai_seek_site_step2(a);
            } else if (m & 0x100) {
                enemy_ai_seek_target_step2(a);
            } else if (m & 0x40) {
                enemy_ai_walk_path2(a);
            } else if (m & 4) {
                enemy_ai_steer_stand2(a);
            } else if (m & 0x20) {
                enemy_ai_patrol_step2(a);
            } else if (m & 0x280) {
            } else if (!(m & 0x10)) {
                if (m == 0) post(p8(w(p8(w(a, 4)), 4)), 0x401);
            } else if (m & 8) {
                if (p8(w(a, 0x38))[0] == 1) enemy_ai_hunt_step2(a);
                else post(in, 0x406);
            } else if (foe) {
                u8* pending = p8(w(blk, 4));   // +0x14
                if (pending) {
                    if (pending[0] == 0 &&
                        ((u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) || moves_all_flag8(hv))) {
                        enemy_ai_take_pending2(a);
                        if (p8(w(a, 0x38))[0] == 1) enemy_ai_fight_step2(a, foe);
                        else enemy_ai_act2(a);
                    }
                } else {
                    Vec4 pc, pf;
                    creature_point2(&pc, p8(w(a, 4)));
                    creature_point2(&pf, foe);
                    const f32 dy = f32(pf.y) - f32(pc.y), dx = f32(pf.x) - f32(pc.x), dz = f32(pf.z) - f32(pc.z);
                    enemy_ai_fight_square2(std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))), a, foe);
                    u8* cur = p8(w(hv, 0xb0));
                    if (!cur || (p8(w(cur, 0x6c))[5] & 8)) {
                        if (p8(w(a, 0x38))[0] == 1) enemy_ai_fight_step2(a, foe);
                        else enemy_ai_act2(a);
                    }
                }
            }
        }
    }
    tw = p8(w(a, 0x38));
    if (tw[0] == 2) {
        f32 dx = -f32(f(c, 0x70)), dy = -f32(f(c, 0x74)), dz = -f32(f(c, 0x78));
        const f32 dw = -f32(f(c, 0x7c));
        const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
        if (len != 0.0f) {
            const f32 r = 1.0f / len;
            dz = dz * r, dx = dx * r, dy = dy * r;
        }
        const Vec4 d{dx, dy, dz, dw};
        foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), d, Vec4{0.0f, 0.0f, 0.0f, 0.0f}, d);
        tw = p8(w(a, 0x38));
    }
    if (tw[0] == 4 && f32(f(a, 0x80)) <= 0.0f &&
        ((u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) || moves_all_flag8(hv))) {
        u8* leaf = game::ai_pick2(blk, c, nullptr);
        const u32 r = leaf ? addr_of(leaf) : 0u;
        w(a, 0x18) = r;
        if (r != 0 && (f32(f(c, 0x170)) > 0.0f || (u32(w(c, 0x364)) & 0x10000u))) {
            u8* act = game::ai_choose2(0.0f, blk, leaf, c, nullptr, 0, 0, 0);
            w(a, 0x14) = act ? addr_of(act) : 0u;
            enemy_ai_start_action2(a, nullptr);
        }
    }
    if (u8* st = rel(p8(w(c, 0x3ac)) + 0x54)) {
        if (rel(st) == hv_move_rec(hv)) enemy_ai_release2(a, 1);
    }
    think_end(c);
}

namespace {
f32 frame_step() { return f32(g_0056bafc[0]) * f32(g_0056baf0); }
be<u16>* way_at(u32 slot) { return reinterpret_cast<be<u16>*>(g_00576868 + slot * 0x14); }
}

// @gow2 0004cb40
void enemy_ai_toward2(u8* a, Vec4 t, f32* dist, Vec4* raw, Vec4* dir, Vec4* pos) {
    u8* c = p8(w(a, 4));
    Vec4 p;
    creature_point2(&p, c);
    const f32 dw = f32(t.w) - f32(p.w), dz = f32(t.z) - f32(p.z), dy = f32(t.y) - f32(p.y), dx = f32(t.x) - f32(p.x);
    *pos = p;
    *dir = Vec4{dx, dy, dz, dw};
    *raw = Vec4{dx, dy, dz, dw};
    const u32 st = w(c, 0x168);
    f32 x = dx, y = dy, z = dz;
    if (st & 0x30) {
        f32 nx = f(c, 0x70), ny = f(c, 0x74), nz = f(c, 0x78);
        const f32 nw = f(c, 0x7c);
        const f32 len = std::sqrt(std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny)));
        if (len != 0.0f) {
            const f32 r = 1.0f / len;
            nz = r * nz;
            nx = r * nx;
            ny = r * ny;
        }
        const f32 along = std::fmaf(nz, z, std::fmaf(nx, x, ny * y));
        x = dx - along * nx;
        y = dy - along * ny;
        z = dz - along * nz;
        *dir = Vec4{x, y, z, dw - along * nw};
    } else if (!(st & 0x40)) {
        y = 0.0f;
        dir->y = 0.0f;
    }
    *dist = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
}

// @gow2 000456b4
s32 enemy_ai_path_slot2(u8* a, u16 from, u16 to) {
    for (u32 i = 0; i < 32; ++i) {
        be<u16>* slot = way_at(i);
        if (u16(slot[0]) != 0xffff) continue;
        foe::enemy_path_find(0.25f, reinterpret_cast<foe::PatrolSite*>(p8(w(a, 0x2c))), from, to, slot);
        return s32(i);
    }
    return 0xff;
}

// @gow2 00044d0c
s32 enemy_ai_stuck2(u8* a, Vec4 pos, Vec4 goal) {
    u8* c = p8(w(a, 4));
    const f32 dy = f32(goal.y) - f32(pos.y), dx = f32(goal.x) - f32(pos.x), dz = f32(goal.z) - f32(pos.z);
    const be<f32>* td = vc<be<f32>*>(c, 36);
    const f32 d = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    u8* tw = p8(w(a, 0x38));
    if (!(u16(h16(tw, 2)) & 0x20)) return 0;
    const f32 st = frame_step();
    bool reset = true;
    if (f32(td[0]) * (st * 16.0f * 0.25f) > f32(f(a, 0x68)) - d) {
        u8* hv = p8(w(c, 0x1c0));
        const bool idle = (u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) || moves_all_flag8(hv);
        const u32 s = w(c, 0x168);
        if (idle && !(s & 0xc) && !(s & 0x10) && !((s & 0x20) && (u32(w(c, 0x364)) & 0x78))) {
            if (f32(f(tw, 0x60)) < f32(f(a, 0x94))) return 1;
            f(a, 0x94) = st + f32(f(a, 0x94));
            reset = false;
        }
    }
    if (reset) w(a, 0x94) = 0u;
    f(a, 0x68) = d;
    const f32 keep = engine::pc_decay2(0.55f);
    f(a, 0x44) = f32(f(a, 0x44)) * keep;
    f(a, 0x48) = f32(f(a, 0x48)) * keep;
    f(a, 0x4c) = f32(f(a, 0x4c)) * keep;
    f(a, 0x40) = f32(f(a, 0x40)) * keep;
    return 0;
}

// @gow2 00049dd8
void enemy_ai_shake2(u8* a) {
    const f32 r1 = rng_next(&g_rng);
    const f32 r2 = rng_next(&g_rng);
    const f32 r3 = rng_next(&g_rng);
    f(a, 0x4c) = f32(f(a, 0x4c)) + 0.0f;
    f(a, 0x48) = std::fmaf(0.5f - r3, 0.025f, f32(f(a, 0x48)));
    f(a, 0x40) = std::fmaf(0.5f - r1, 0.025f, f32(f(a, 0x40)));
    f(a, 0x44) = std::fmaf(0.5f - r2, 0.025f, f32(f(a, 0x44)));
    const f32 y = f(a, 0x44), x = f(a, 0x40), z = f(a, 0x48);
    const f32 sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (!(sq > 1.0f)) return;
    const f32 len = std::sqrt(sq);
    f32 nx = x, ny = y, nz = z;
    if (len != 0.0f) {
        const f32 r = 1.0f / len;
        nz = z * r;
        nx = x * r;
        ny = y * r;
    }
    f(a, 0x40) = nx;
    f(a, 0x44) = ny;
    f(a, 0x48) = nz;
}

// @gow2 00044fc0
void enemy_ai_jump_after2(f32 after, u8* a) {
    const f32 t0 = f(a, 0x8c);
    const f32 t = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), t0);
    f(a, 0x8c) = t;
    if (t0 == 0.0f) return;
    if (!(t > after)) return;
    u8* o = vc<u8*>(p8(w(a, 4)), 12);
    w(o, 0x38) = u32(w(o, 0x38)) | 1u;
    f(a, 0x8c) = 0.0f;
}

// @gow2 000467f4
void enemy_ai_timer_8000_c17(f32 after, u8* a) {
    const f32 t0 = f(a, 0x8c);
    const f32 t = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), t0);
    f(a, 0x8c) = t;
    if (t0 == 0.0f) return;
    if (!(t > after)) return;
    u8* o = vc<u8*>(p8(w(a, 4)), 12);
    w(o, 0x38) = u32(w(o, 0x38)) | 0x8000u;
    f(a, 0x8c) = 0.0f;
}

// @gow2 00047e68
void enemy_ai_steer_tied2(f32 dist, f32 near, u8* a, Vec4 dir, Vec4* move, s32 brake) {
    u8* c = p8(w(a, 4));
    const be<f32>* td = vc<be<f32>*>(c, 36);
    if (!(dist > 0.0f)) {
        *move = Vec4{-f32(f(c, 0x70)), -f32(f(c, 0x74)), -f32(f(c, 0x78)), 0.0f};
        return;
    }
    move->z = f32(dir.z) / dist;
    move->w = f32(dir.w) / dist;
    move->y = f32(dir.y) / dist;
    move->x = f32(dir.x) / dist;
    if (!brake) {
        move->w = 1.0f;
        return;
    }
    if (dist < near) {
        move->w = 0.0f;
        return;
    }
    const f32 slow = f32(td[8]) * frame_step() * 16.0f;
    if (dist >= slow) {
        move->w = 1.0f;
        return;
    }
    if (!(u16(h16(p8(w(a, 0x38)), 2)) & 0x400)) w(c, 0x368) = u32(w(c, 0x368)) | 0x80u;
    move->w = dist / slow;
}

// @gow2 00049f00
void enemy_ai_steer_climb2(f32 dist, f32 near, u8* a, Vec4 dir, Vec4* move, Vec4* look, s32 brake, const Mat4* fr) {
    u8* c = p8(w(a, 4));
    u8* rec = p8(w(c, 0x3ac));
    f32 rx = f(c, 0x50), ry = f(c, 0x54), rz = f(c, 0x58);
    {
        const f32 len = std::sqrt(std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            rz = k * rz;
            rx = rx * k;
            ry = ry * k;
        }
    }
    f32 ux = f(c, 0x60), uy = f(c, 0x64), uz = f(c, 0x68);
    {
        const f32 len = std::sqrt(std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            uz = k * uz;
            ux = k * ux;
            uy = k * uy;
        }
    }
    const f32 dx = dir.x, dy = dir.y, dz = dir.z;
    const f32 st = frame_step();
    bool stop;
    if (brake && dist < near &&
        std::fabs(std::fmaf(dz, f32(fr->m[6]), std::fmaf(dx, f32(fr->m[4]), dy * f32(fr->m[5])))) < 32.0f)
        stop = true;
    else
        stop = st * f32(f(rec, 0xc8)) * 16.0f > dist;
    if (stop) {
        *move = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    } else {
        f32 speed = f(rec, 0xd0);
        const f32 sp2 = f(rec, 0xcc);
        if (!(sp2 >= speed)) speed = sp2;
        f32 wv = 1.0f;
        if (brake) {
            const f32 slow = speed * 16.0f * st;
            if (slow > dist) wv = dist / slow;
        }
        const f32 on_r = std::fmaf(dz, rz, std::fmaf(rx, dx, ry * dy));
        const f32 on_u = std::fmaf(dz, uz, std::fmaf(ux, dx, uy * dy));
        f32 vy = std::fmaf(uy, on_u, ry * on_r);
        f32 vx = std::fmaf(ux, on_u, rx * on_r);
        f32 vz = std::fmaf(uz, on_u, on_r * rz);
        const f32 len = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            vz = vz * k;
            vx = vx * k;
            vy = vy * k;
        }
        *move = Vec4{vx, vy, vz, wv};
    }
    if (u32(w(c, 0x364)) & 0x78) {
        enemy_ai_jump_after2(f(p8(w(a, 0x38)), 0x5c), a);
        const u32 b = w(c, 0x364);
        if (b & 8) *move = Vec4{-rx, -ry, -rz, 1.0f};
        else if (b & 0x10) *move = Vec4{rx, ry, rz, 1.0f};
        return;
    }
    if (!(u32(w(c, 0x16c)) & 0x400)) return;
    const f32 s = dy > 0.0f ? 1.0f : -1.0f;
    *move = Vec4{0.0f, 0.0f, s, 1.0f};
    *look = Vec4{0.0f, s, 0.0f, 1.0f};
}

// @gow2 0004cd50
s32 enemy_ai_steer_to2(u8* a, Vec4 p, Vec4* move, Vec4* look, s32 brake, const Mat4* fr) {
    const f32 pw = p.w;
    const Vec4 t{std::fmaf(pw, f32(f(a, 0x40)), f32(p.x)), std::fmaf(pw, f32(f(a, 0x44)), f32(p.y)),
                 std::fmaf(pw, f32(f(a, 0x48)), f32(p.z)), std::fmaf(pw, f32(f(a, 0x4c)), pw)};
    u8* c = p8(w(a, 4));
    f32 dist;
    Vec4 raw, dir, pos;
    enemy_ai_toward2(a, t, &dist, &raw, &dir, &pos);
    *look = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    f32 nx, ny, nz;
    if (dist == 0.0f) {
        u8* in = p8(w(c, 4));
        const u8* m = in + 0x20;
        if (s16(h16(in, 0x60)) != -1) {
            if (u64(at<be<u64>>(in, 0x68)) != u64(g_xform_stamp))
                node_update_world(reinterpret_cast<WorldNode*>(in), g_xform_stamp);
            m = in + 0x70;
        }
        nz = -f32(*reinterpret_cast<const be<f32>*>(m + 0x28));
        nx = -f32(*reinterpret_cast<const be<f32>*>(m + 0x20));
        ny = -f32(*reinterpret_cast<const be<f32>*>(m + 0x24));
    } else {
        const f32 r = 1.0f / dist;
        nz = r * f32(dir.z);
        nx = r * f32(dir.x);
        ny = r * f32(dir.y);
    }
    const f32 raw_y = raw.y;
    f32 ux = raw.x, uy = raw_y, uz = raw.z;
    {
        const f32 len = std::sqrt(std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            uz = uz * k;
            ux = ux * k;
            uy = raw_y * k;
        }
    }
    const u32 st = w(c, 0x168);
    f32 near = t.w;
    s32 brake2 = brake;
    if ((st & 1) && std::fabs(raw_y) > 8.0f) {
        near = 8.0f;
        brake2 = 1;
    }
    const bool inside = dist < near;
    auto level_with = [&] {
        return std::fabs(std::fmaf(f32(raw.z), f32(fr->m[6]),
                                   std::fmaf(f32(raw.x), f32(fr->m[4]), raw_y * f32(fr->m[5])))) < 32.0f;
    };
    s32 arrived = inside && level_with() ? 1 : 0;
    u8* tw = p8(w(a, 0x38));
    if ((u32(w(c, 0x364)) & 1) && (st & 1)) {
        enemy_ai_steer_tied2(dist, near, a, dir, move, brake);
    } else if (st & 0x20) {
        enemy_ai_steer_climb2(dist, near, a, dir, move, look, brake, fr);
    } else if (st & 0x40) {
        const f32 sp = f(p8(w(c, 0x3ac)), 0x160);
        f32 wv;
        if (!brake2) {
            wv = 1.0f;
        } else if (inside && level_with()) {
            wv = 0.0f;
            arrived = 1;
        } else {
            const f32 slow = sp * frame_step() * 16.0f;
            if (dist >= slow) {
                wv = 1.0f;
            } else {
                wv = dist / slow;
                if (!(wv >= 0.001f)) arrived = 1;
            }
        }
        f32 vy = f32(t.y) - f32(pos.y), vx = f32(t.x) - f32(pos.x), vz = f32(t.z) - f32(pos.z);
        const f32 len = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            vz = vz * k;
            vx = vx * k;
            vy = vy * k;
        }
        *move = Vec4{vx, vy, vz, wv};
    } else if (st & 0x104c) {
        arrived = 0;
        *move = Vec4{ux, uy, uz, 1.0f};
    } else if (st & 0x400) {
        const u32 s2 = w(c, 0x16c);
        if ((s2 & 0x20) || (s2 & 0x40)) {
            *move = Vec4{nx, ny, nz, 1.0f};
            if (raw_y < -16.0f && !(uy >= -0.707f)) enemy_ai_jump_after2(0.0f, a);
            else if (!(dist >= 16.0f)) arrived = 1;
        } else if (vc<u8*>(c, 7)) {
            *look = *move;
            *move = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
            if (f32(pos.y) > f32(t.y)) {
                const f32 facing = std::fmaf(f32(f(c, 0x78)), f32(look->z),
                                             std::fmaf(f32(f(c, 0x70)), f32(look->x), f32(f(c, 0x74)) * f32(look->y)));
                const f32 ex = f32(f(c, 0x80)) - f32(t.x), ez = f32(f(c, 0x88)) - f32(t.z);
                const f32 off = std::sqrt(std::fmaf(ez, ez, std::fmaf(ex, ex, 0.0f)));
                if (!(facing > 0.707f)) *look = Vec4{1.0f, 0.0f, 0.0f, 1.0f};
                else if (off > 16.0f) enemy_ai_jump_after2(0.0f, a);
            }
        }
    } else if (st & 0x10) {
        bool down;
        u8* foe = handle_obj2(u32(w(a, 0x54)));
        if (foe && ((u32(w(foe, 0x168)) & 0x10) || (u32(w(foe, 0x168)) & 0x20))) {
            Vec4 pf, pc;
            creature_point2(&pf, foe);
            creature_point2(&pc, p8(w(a, 4)));
            const f32 d = std::fmaf(f32(pf.z) - f32(pc.z), f32(f(c, 0x68)),
                                    std::fmaf(f32(pf.x) - f32(pc.x), f32(f(c, 0x60)),
                                              (f32(pf.y) - f32(pc.y)) * f32(f(c, 0x64))));
            down = d > 8.0f;
        } else {
            down = raw_y > 8.0f;
        }
        f32 x = f(c, 0x70), y = f(c, 0x74), z = f(c, 0x78);
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            z = z * k;
            x = x * k;
            y = y * k;
        }
        if (down) {
            *move = Vec4{-x, -y, -z, 1.0f};
            enemy_ai_jump_after2(0.25f, a);
        } else {
            *move = Vec4{x, y, z, 1.0f};
        }
    } else {
        f32 wv = (u16(h16(a, 0x78)) & 0x22) ? f32(f(tw, 0x44)) : f32(f(tw, 0x48));
        {
            const f32 r = 1.0f / dist;
            move->w = r * f32(move->w);
            move->x = r * f32(move->x);
            move->y = r * f32(move->y);
            move->z = r * f32(move->z);
        }
        if (brake2) {
            const be<f32>* td = vc<be<f32>*>(p8(w(a, 4)), 36);
            if (near > dist) {
                arrived = 1;
                wv = 0.0f;
            } else {
                const f32 slow = f32(td[1]) * (wv * frame_step() * 16.0f);
                if (slow > dist) {
                    arrived = 1;
                    wv = 0.0f;
                } else {
                    const f32 s10 = slow * 10.0f;
                    if (!(dist >= s10)) wv = wv * (dist / s10);
                    if (!(wv >= 0.001f)) arrived = 1;
                }
            }
        }
        *move = Vec4{nx, ny, nz, wv};
        if (raw_y > 8.0f) {
            if (uy > 0.707f) {
                f32 bx = -f32(f(c, 0x70)), by = -f32(f(c, 0x74)), bz = -f32(f(c, 0x78));
                const f32 len = std::sqrt(std::fmaf(bz, bz, std::fmaf(bx, bx, by * by)));
                if (len != 0.0f) {
                    const f32 k = 1.0f / len;
                    bz = bz * k;
                    bx = bx * k;
                    by = by * k;
                }
                if (std::fmaf(nz, bz, std::fmaf(bx, nx, ny * by)) > 0.75f) enemy_ai_jump_after2(0.0f, a);
            }
        } else if (raw_y < -8.0f) {
            *move = Vec4{nx, ny, nz, 1.0f};
        }
    }
    const u32 st2 = w(c, 0x168);
    if (!(st2 & 0x20) && !(st2 & 0x10)) {
        const f32 dot = std::fmaf(nz, f32(move->z), std::fmaf(nx, f32(move->x), ny * f32(move->y)));
        tw = p8(w(a, 0x38));
        move->w = f32(move->w) * (dot > 0.0f ? f32(f(tw, 0x4c)) : f32(f(tw, 0x50)));
    }
    return arrived;
}

// @gow2 0004ddac
namespace {
const Mat4 k_identity2{{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
}
void enemy_ai_steer_surface2(u8* a, Vec4* move, Vec4* look, Vec4 goal, Vec4 pos) {
    u8* c = p8(w(a, 4));
    if (!(u32(w(c, 0x168)) & 0x400)) {
        if (!(u32(w(c, 0x16c)) & 0x400)) return;
        const f32 dy = f32(goal.y) - f32(pos.y);
        *look = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        if (dy >= 0.0f)
            *move = Vec4{-f32(f(c, 0x70)), -f32(f(c, 0x74)), -f32(f(c, 0x78)), -f32(f(c, 0x7c))};
        else
            *move = Vec4{f(c, 0x70), f(c, 0x74), f(c, 0x78), f(c, 0x7c)};
        f32 ux = f(c, 0x60), uy = f(c, 0x64), uz = f(c, 0x68);
        const f32 len = std::sqrt(std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy)));
        if (len != 0.0f) {
            const f32 k = 1.0f / len;
            uz = uz * k;
            ux = ux * k;
            uy = uy * k;
        }
        move->x = std::fmaf(dy, ux, f32(move->x));
        move->y = std::fmaf(dy, uy, f32(move->y));
        move->z = std::fmaf(dy, uz, f32(move->z));
        move->w = 1.0f;
        return;
    }
    const f32 dx = f32(goal.x) - f32(pos.x), dz = f32(goal.z) - f32(pos.z);
    const f32 sp = frame_step() * f32(f(p8(w(c, 0x3ac)), 0x11c)) * 16.0f;
    enemy_ai_steer_to2(a, goal, move, look, 1, &k_identity2);
    u8* rope = vc<u8*>(c, 7);
    f32 vx = dx, vy = 0.0f, vz = dz;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, 0.0f)));
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        vy = k * 0.0f;
        vz = dz * k;
        vx = dx * k;
    }
    const Vec4 delta{vx * sp, vy * sp, vz * sp, sp * (f32(goal.w) - f32(pos.w))};
    if (!rope::rope_anchor_can_move(reinterpret_cast<rope::SkinnedRope*>(rope), s32(u32(w(c, 0x31c))), delta)) {
        u8* c2 = p8(w(a, 4));
        const f32 d = std::fmaf(dz, -f32(f(c2, 0x78)), std::fmaf(-f32(f(c2, 0x74)), 0.0f, -(f32(f(c2, 0x70)) * dx)));
        if (d > 0.0f) {
            look->w = 0.0f;
            move->w = 0.0f;
        }
    }
    enemy_ai_act2(a);
}

// @gow2 0004e658
s32 enemy_ai_path_step2(f32 width, u8* a, Vec4* move, Vec4* look, u16 target, const Mat4* fr) {
    u8* c = p8(w(a, 4));
    u8* s = p8(w(a, 0x2c));
    Vec4 pos;
    creature_point2(&pos, c);
    const f32 cw = vc<f32>(c, 25);
    const u16 on = u16(site_nearest2(s, pos, cw, fr));
    Vec4 p;
    waypoint_point(&p, p8(w(s, 0x10)), on);
    f32 dist;
    Vec4 goal;
    enemy_ai_toward2(a, p, &dist, &goal, move, &pos);
    u16 use = on;
    s32 direct = 1;
    bool found = false;
    if (on != target) {
        const s32 slot = enemy_ai_path_slot2(a, on, target);
        a[0x99] = u8(slot);
        if (slot != 0xff && u16(way_at(u32(slot))[0]) != 0xffff) {
            const u16 n1 = way_at(u32(slot))[1];
            Vec4 q;
            waypoint_point(&q, p8(w(s, 0x10)), n1);
            const f32 dy = f32(q.y) - f32(pos.y), dx = f32(q.x) - f32(pos.x), dz = f32(q.z) - f32(pos.z);
            if (site_point_width(s, n1) * 16.0f > std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))))
                use = way_at(a[0x99])[1];
            direct = 0;
            waypoint_point(&goal, p8(w(s, 0x10)), way_at(a[0x99])[1]);
            goal.w = site_point_width(s, way_at(a[0x99])[1]) * 16.0f;
            found = true;
        }
    }
    if (!found) {
        waypoint_point(&goal, p8(w(s, 0x10)), on);
        goal.w = site_point_width(s, use) * 16.0f;
    }
    if (use == target && site_point_width(s, target) > width) goal.w = width * 16.0f;
    if (enemy_ai_stuck2(a, pos, goal)) enemy_ai_shake2(a);
    s32 r;
    if ((u32(w(c, 0x168)) & 0x20) && (u32(w(c, 0x16c)) & 0x400)) {
        enemy_ai_steer_surface2(a, move, look, goal, Vec4{f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0x8c)});
        r = 0;
    } else {
        r = enemy_ai_steer_to2(a, goal, move, look, use == target ? 1 : 0, fr);
    }
    if (a[0x99] <= 0x1f) {
        way_at(a[0x99])[0] = 0xffff;
        a[0x9a] = 0;
        a[0x99] = 0xff;
    }
    if (!r) return 0;
    return use == target ? 1 : direct;
}

// @gow2 0004f9dc
void enemy_ai_wander_step2(u8* a) {
    Mat4 fr;
    creature_frame2(handle_obj2(u32(w(a, 0x54))), &fr);
    Vec4 move, look;
    if (enemy_ai_path_step2(10000.0f, a, &move, &look, u16(h16(a, 0x74)), &fr)) enemy_ai_wander2(a);
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 0004d8a4
void enemy_ai_patrol_step2(u8* a) {
    u8* c = p8(w(a, 4));
    Vec4 pos;
    creature_point2(&pos, c);
    if (u32(w(a, 0x64)) & 0x20u) {
        w(a, 0x64) = u32(w(a, 0x64)) & ~0x20u;
        enemy_ai_patrol_from2(a, s16(u16(h16(a, 0x34))));
    }
    if (!(s32(u32(w(p8(w(p8(w(a, 0xc)), 0x20)), 0x2c))) > s32(u16(h16(a, 0x74))))) return;
    auto radius_of = [](u8* path, u32 pt) {
        u8* hdr = p8(w(path, 0x20));
        const s32 nf = s32(u32(w(hdr, 0x40)));
        s32 off = -1;
        u8* fd = p8(w(path, 0x34));
        for (s32 i = 0; i < nf; ++i, fd += 0x4c) {
            if (sdk::stricmp("Radius", reinterpret_cast<const char*>(fd)) == 0) {
                off = s32(u32(w(fd, 0x3c)));
                break;
            }
        }
        return f32(f(p8(u32(w(path, 0x30)) + u32(off) + u32(w(hdr, 0x4c)) * pt), 0));
    };
    Vec4 p;
    waypoint_point(&p, p8(w(a, 0xc)), u16(h16(a, 0x74)));
    Vec4 g{f32(p.x) + f32(f(a, 0x1c)), f32(p.y) + f32(f(a, 0x20)), f32(p.z) + f32(f(a, 0x24)), f32(p.w) + 0.0f};
    const f32 dy = f32(p.y) - f32(pos.y), dx = f32(p.x) - f32(pos.x), dz = f32(p.z) - f32(pos.z);
    Vec4 move{f32(g.x) - f32(pos.x), f32(g.y) - f32(pos.y), f32(g.z) - f32(pos.z), f32(g.w) - f32(pos.w)};
    Vec4 look{0.0f, 0.0f, 0.0f, 0.0f};
    enemy_ai_stuck2(a, pos, g);
    const f32 d = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (radius_of(p8(w(a, 0xc)), u16(h16(a, 0x74))) * 16.0f > d) {
        u8* path = p8(w(a, 0xc));
        u8* rec = p8(u32(w(path, 0x24)) + u32(u16(h16(a, 0x74))) * 0x18);
        const s32 n1 = s16(u16(h16(rec, 0xc))), n2 = s16(u16(h16(rec, 0x10)));
        const s32 first1 = s16(u16(h16(rec, 0x12))), first2 = s16(u16(h16(rec, 0x16)));
        u8* links = p8(w(path, 0x2c));
        if (n1 + n2 <= 0) {
            post(p8(w(c, 4)), 0x411);
        } else {
            const s32 r = s32(rng_below(&g_rng, u32(n1 + n2)));
            const s32 idx = n1 > r ? r + first1 : r - n1 + first2;
            const u16 next = h16(links, u32(idx) * 4);
            w(a, 0x1c) = 0u;
            h16(a, 0x74) = next;
            w(a, 0x24) = 0u;
            w(a, 0x20) = 0u;
        }
        waypoint_point(&p, p8(w(a, 0xc)), u16(h16(a, 0x74)));
        g = Vec4{f32(f(a, 0x1c)) + f32(p.x), f32(f(a, 0x20)) + f32(p.y), f32(f(a, 0x24)) + f32(p.z), f32(p.w) + 0.0f};
        move = Vec4{f32(g.x) - f32(pos.x), f32(g.y) - f32(pos.y), f32(g.z) - f32(pos.z), f32(g.w) - f32(pos.w)};
    }
    const f32 r = radius_of(p8(w(a, 0xc)), u16(h16(a, 0x74)));
    Mat4 fr;
    creature_frame2(c, &fr);
    enemy_ai_steer_to2(a, Vec4{g.x, g.y, g.z, r * 16.0f}, &move, &look, 0, &fr);
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 000516ec
void enemy_ai_walk_path2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* site = p8(w(a, 0x2c));
    const Vec4 pos{f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0x8c)};
    Vec4 g;
    enemy_ai_goal_point2(&g, a);
    enemy_ai_stuck2(a, pos, g);
    u8* path = p8(w(site, 0x10));
    const u32 rec = u32(w(path, 0x30)) + u32(w(site, 0x14)) + u32(h16(a, 0x76)) * u32(w(p8(w(path, 0x20)), 0x4c));
    const f32 width = f(p8(rec), 0) * 16.0f;
    Mat4 fr;
    creature_frame2(c, &fr);
    Vec4 move, look;
    if (enemy_ai_steer_to2(a, Vec4{g.x, g.y, g.z, width}, &move, &look, 1, &fr)) {
        const u16 at = h16(a, 0x76), to = h16(a, 0x32);
        if (to == at) {
            enemy_ai_patrol_off2(a, 0);
        } else {
            u8* cr = p8(w(a, 4));
            const f32 cw = engine::vcall<f32>(cr, 25);
            enemy_ai_go_point2(a, foe::enemy_path_next(cw, reinterpret_cast<foe::PatrolSite*>(site), at, to), 0xffff);
        }
    }
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 000450a8
s32 enemy_ai_hit_wait_done2(u8* a) {
    u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
    if (u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) return 1;
    const u32 head = addr_of(hv + 0xa8);
    u32 n = w(hv, 0xa8);
    if (n == head) return 1;
    u32 mask = 8;
    for (; n != head; n = w(p8(n), 0)) mask &= p8(w(p8(w(p8(n), 8)), 0x6c))[4];
    return mask != 0;
}

namespace {
Vec4 instance_pos2(u8* in) {
    const u8* m = in + 0x20;
    if (s16(at<be<u16>>(in, 0x60)) != -1) {
        if (u64(at<be<u64>>(in, 0x68)) != u64(g_xform_stamp)) node_update_world(reinterpret_cast<WorldNode*>(in), g_xform_stamp);
        m = in + 0x70;
    }
    return Vec4{f(const_cast<u8*>(m), 0x30), f(const_cast<u8*>(m), 0x34), f(const_cast<u8*>(m), 0x38), f(const_cast<u8*>(m), 0x3c)};
}
}

// @gow2 0004ec7c
void enemy_ai_seek_target_step2(u8* a) {
    u8* t = handle_obj2(u32(w(a, 0x54)));
    u8* c = p8(w(a, 4));
    if (!t || !w(a, 0x50) || (u32(w(t, 0x16c)) & 0x8000) || vcall<s32>(t, 28) != 0 || (u32(w(c, 0x168)) & 0x2000)) {
        w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
        enemy_ai_drop_target2(a);
        return;
    }
    u8* hv = p8(w(t, 0x1c0));
    u8* head = hv + 0xa8;
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            u8* m = p8(w(n, 8));
            const u32 frame = ::gowc::render::g_video.frame;
            if (u32(w(m, 0x50)) != frame) {
                w(m, 0x50) = frame;
                game::move_events2(m);
            }
        }
    }
    u32 bits = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x600000u;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) bits |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x600000u;
    if (bits) {
        const u32 pl = g_00577968;
        if (!pl || u32(w(p8(pl), 4)) != addr_of(t)) {
            w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
            enemy_ai_drop_target2(a);
            return;
        }
    }
    const Vec4 tp = instance_pos2(p8(w(t, 4)));
    Mat4 fr;
    creature_frame2(t, &fr);
    const u16 site = u16(site_nearest2(p8(w(a, 0x2c)), tp, 0.0f, &fr));
    Vec4 move{}, look{};
    if (enemy_ai_path_step2(10000.0f, a, &move, &look, site, &fr)) {
        const f32 r = f(p8(w(a, 0x50)), 0x20);
        const Vec4 p = instance_pos2(p8(w(c, 4)));
        const f32 k = r * 16.0f;
        const f32 dx = tp.x - p.x, dy = tp.y - p.y, dz = tp.z - p.z;
        if (!(k * k > dz * dz + (dx * dx + dy * dy))) {
            enemy_ai_steer_to2(a, tp, &move, &look, 1, &fr);
        } else {
            u8* cc = p8(w(a, 4));
            if (u8* chv = p8(w(cc, 0x1c0)); w(cc, 0x1c0)) {
                u32 h = 0;
                if (const u32 l = w(p8(w(t, 4)), 0xf4)) {
                    const u32 first = w(p8(l), 0);
                    if (first != l) h = w(p8(first), 8);
                }
                w(chv, 0x48) = h;
                if (u8* o = handle_obj2(h)) {
                    alignas(16) Vec4 v;
                    auto* vt = ptr<const VFn>(u32(w(o, 0)));
                    reinterpret_cast<void (*)(Vec4*, void*, u32)>(vt[32])(&v, o, 0u);
                    *reinterpret_cast<Vec4*>(chv + 0x20) = v;
                    f(chv, 0x5c) = -1.0f;
                }
                u8* ord = p8(w(a, 0x50));
                const u32 off = w(ord, 0x1c);
                const u32 set = off ? u32(addr_of(ord + 0x1c) + off) : 0u;
                if (set) game::hit_volumes_set2(-1.0f, chv, p8(set), 1);
                else post(p8(w(p8(w(a, 4)), 4)), 0x401);
            }
            u8* ord = p8(w(a, 0x50));
            if (ord[1] & 2) {
                Mat4 m{};
                m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
                mat_rotate_y(&m, f32(f(ord, 0x18)) / 360.0f * 6.28318548f);
                for (u32 k2 = 0; k2 < 12; ++k2) f(cc, 0x50 + 4 * k2) = f32(m.m[k2]);
            }
        }
    }
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 0004f33c
void enemy_ai_seek_site_step2(u8* a) {
    char name[0x18];
    std::snprintf(name, sizeof name, "Site%d", s32(f32(f(p8(w(a, 0x50)), 0x10))));
    be<u32> levels[2];
    const s32 n = enemy_levels2(1, levels);
    u8* wp = static_cast<u8*>(waypoint_find_in2(name, n, levels));
    Vec4 site;
    waypoint_point(&site, wp, 0);
    Mat4 fr;
    creature_frame2(handle_obj2(w(a, 0x54)), &fr);
    Vec4 move{}, look{};
    if (enemy_ai_path_step2(10000.0f, a, &move, &look, u16(h16(a, 0x74)), &fr)) {
        Vec4 cp;
        creature_point2(&cp, p8(w(a, 4)));
        u8* recs = p8(w(wp, 0x30));
        const s32 nf = s32(u32(w(p8(w(wp, 0x20)), 0x40)));
        s32 field = -1;
        u8* fd = p8(w(wp, 0x34));
        for (s32 i = 0; i < nf; ++i, fd += 0x4c) {
            if (sdk::stricmp("Radius", reinterpret_cast<const char*>(fd)) == 0) {
                field = s32(u32(w(fd, 0x3c)));
                break;
            }
        }
        const f32 radius = f(recs + field, 0) * 16.0f;
        const f32 dx = site.x - cp.x, dy = site.y - cp.y, dz = site.z - cp.z;
        const f32 d = dz * dz + (dx * dx + dy * dy);
        if (!(radius * radius > d)) {
            enemy_ai_steer_to2(a, Vec4{site.x, site.y, site.z, radius}, &move, &look, 1, &fr);
        } else if (u8* c = p8(w(a, 4)); u8* hv = p8(w(c, 0x1c0))) {
            u8* ev = p8(w(a, 0x50));
            if (ev[0x14] & 2) {
                Mat4 m{};
                m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
                mat_rotate_y(&m, f32(f(ev, 0x18)) / 360.0f * 6.28318548f);
                m.m[12] = site.x;
                m.m[13] = site.y;
                m.m[14] = site.z;
                m.m[15] = 1.0f;
                for (u32 k = 0; k < 16; ++k) f(c, 0x50 + 4 * k) = f32(m.m[k]);
                if (!(ev[0x14] & 4)) {
                    u8* q = c + 0x148;
                    w(q, 0x10) = 0u;
                    f(q, 8) = 0.1f;
                    f(q, 0xc) = 1.111f;
                    w(c, 0x16c) = u32(w(c, 0x16c)) | 0x100000u;
                    f(q, 4) = 1.111f;
                    f(q, 0) = 0.1f;
                    w(c, 0x16c) = u32(w(c, 0x16c)) | 0x80000u;
                }
                ev = p8(w(a, 0x50));
            }
            if (const u32 off = w(ev, 0x1c)) {
                if (const u32 set = addr_of(ev + 0x1c) + off) game::hit_volumes_set2(-1.0f, hv, p8(set), 1);
            }
            w(a, 0x64) = u32(w(a, 0x64)) & ~1u;
            enemy_ai_drop_target2(a);
            post(p8(w(p8(w(a, 4)), 4)), 0x401);
        }
    }
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 0004a478
void enemy_ai_steer_stand2(u8* a) {
    u8* c = p8(w(a, 4));
    const Vec4 d{-f32(f(c, 0x70)), -f32(f(c, 0x74)), -f32(f(c, 0x78)), 0.0f};
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), d, Vec4{0.0f, 0.0f, 0.0f, 1.0f}, d);
}

// @gow2 0002fd14
u32 game_kind_flag2(u8* g, u32 instance) {
    const u32 k = u32(game::script_entity_index2(instance));
    if (k >= 3) return 1;
    return u32(w(g, 0x2c0 + 0x10 * k)) & 2;
}

// @gow2 00046514
u32 enemy_ai_held_back2(u8* a) {
    if (u32(g_00576834) && !game_kind_flag2(p8(u32(g_005761f4)), u32(w(p8(w(a, 4)), 4)))) return 1;
    return u32(w(a, 0x64)) & 1;
}

namespace {
u8* group_member_obj(u8* g, u32 off, u32 i) { return handle_obj2(u32(w(g, off + 4 * i))); }
void group_remove_at(u8* g, u32 i, u32 off, u32 cnt, u32 other_off, u32 other_cnt) {
    u8 m[0x14] = {};
    at<be<u16>>(m, 0) = 0x3f4;
    w(m, 4) = w(g, off + 4 * i);
    ObjClass* sys = class_by_type(0x13);
    for (u32 k = 0; k < g[other_cnt]; ++k)
        if (u8* o = group_member_obj(g, other_off, k)) message_post2(sys, p8(w(o, 4)), m);
    std::memmove(g + off + 4 * i, g + off + 4 * i + 4, ((u32(g[cnt]) - i) * 4 - 4) & ~3u);
    g[cnt] = u8(g[cnt] - 1);
}
}

// @gow2 0002e454
void group_remove_team1_2(u8* g, u32 i) { group_remove_at(g, i, 0x18, 0x1a9, 0xe0, 0x1a8); }
// @gow2 0002e2cc
void group_remove_team2_2(u8* g, u32 i) { group_remove_at(g, i, 0xe0, 0x1a8, 0x18, 0x1a9); }

// @gow2 0002ecd8
void group_member_remove2(u8* g, u8* c) {
    const bool t1 = u32(w(p8(w(c, 4)), 0xec)) & 1;
    const u32 off = t1 ? 0x18 : 0xe0, cnt = t1 ? 0x1a9 : 0x1a8;
    for (u32 i = 0; i < g[cnt]; ++i) {
        if (group_member_obj(g, off, i) != c) continue;
        if (t1) group_remove_team1_2(g, i);
        else group_remove_team2_2(g, i);
        return;
    }
}

// @gow2 0002f068
void group_member_add2(u8* g, u8* c) {
    u8* in = p8(w(c, 4));
    const bool t1 = u32(w(in, 0xec)) & 1;
    const u32 off = t1 ? 0x18 : 0xe0, cnt = t1 ? 0x1a9 : 0x1a8;
    const u32 n = g[cnt];
    for (u32 i = 0; i < n; ++i)
        if (group_member_obj(g, off, i) == c) return;
    const u32 h = first_handle(in);
    g[cnt] = u8(n + 1);
    w(g, off + 4 * n) = h;
}

// @gow2 0002ee84
u8* group_random_member2(u8* g, u32 team) {
    const u32 off = team == 1 ? 0x18 : 0xe0, cnt = team == 1 ? 0x1a9 : 0x1a8;
    const u32 n = g[cnt];
    if (!n) return nullptr;
    return group_member_obj(g, off, rng_below(&g_rng, n));
}

// @gow2 0002eb24
u8* group_alloc2(u8* level) {
    mem::Pool* pool = dyna_pool_find(g_005753e4, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<u8*>(mem::pool_alloc(pool)) : nullptr;
}

// @gow2 0002df90 @gow2 0002ee28
void group_register2(u8* g) {
    u8* head = p8(u32(g_005753e0) + 4);
    w(g, 4) = 0u;
    w(g, 0) = addr_of(head);
    u8* last = p8(w(head, 4));
    w(head, 4) = addr_of(g);
    w(g, 4) = addr_of(last);
    w(last, 0) = addr_of(g);
    f(g, 8) = 0.0f;
    f(g, 0x14) = 1.0f;
    f(g, 0x10) = 0.0f;
    f(g, 0xc) = 0.0f;
    g[0x1a8] = 0;
    g[0x1a9] = 0;
}

// @gow2 0002ef78
u8* group_near2(Vec4 p) {
    u8* head = p8(u32(g_005753e0) + 4);
    u8* best = nullptr;
    f32 best_d = 1.0e30f;
    for (u8* g = p8(w(head, 0)); g != head; g = p8(w(g, 0))) {
        const f32 dy = f32(f(g, 0xc)) - f32(p.y), dx = f32(f(g, 8)) - f32(p.x), dz = f32(f(g, 0x10)) - f32(p.z);
        const f32 d = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (d < 102400.0f && best_d > d) {
            best_d = d;
            best = g;
        }
    }
    if (best) return best;
    u8* g = group_alloc2(game::level_perm_or_innermost2());
    group_register2(g);
    return g;
}

// @gow2 00046a90
s32 enemy_ai_report_1000_2() {
    u8* a = p8(u32(coll_query2().data));
    const u32 shape = coll_hit2().shape;
    u8* instance = shape ? p8(w(p8(shape), 0x18)) : nullptr;
    u8 m[0x14] = {};
    at<be<u16>>(m, 0) = 0x3e8;
    w(m, 4) = u32(u16(h16(a, 0x7a)));
    w(m, 8) = w(p8(w(p8(w(a, 0x2c)), 0x10)), 0x24);
    w(m, 0xc) = 0u;
    w(m, 0x10) = w(a, 0x54);
    message_post2(class_by_type(0x13), instance, m);
    return 0;
}

// @gow2 0004b43c
void enemy_ai_first_contact2(u8* a) {
    const u32 h = w(a, 0x54);
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return;
    u8* tin = p8(w(e, 4));
    if (!tin || !w(a, 0x2c)) return;
    const u32 h2 = first_handle(tin);
    if (h2 & 0xe0000000u) return;
    u8* e2 = p8(u32(g_00577518) + 8 + (h2 & 0x1ff) * 12);
    if (u32(w(e2, 0)) != h2) return;
    u8* obj = p8(w(e2, 8));
    if (!obj) return;
    const u8* tm = tin + 0x20;
    if (s16(h16(tin, 0x60)) != -1) {
        if (u64(at<be<u64>>(tin, 0x68)) != u64(g_xform_stamp))
            node_update_world(reinterpret_cast<WorldNode*>(tin), g_xform_stamp);
        tm = tin + 0x70;
    }
    auto rd = [tm](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(tm + off)); };
    const Vec4 tp{rd(0x30), rd(0x34), rd(0x38), rd(0x3c)};
    u8* c = p8(w(a, 4));
    CollQuery2& q = coll_query2();
    q._00 = 2u - ((u32(w(a, 0x58)) & 1u) ^ 1u);
    q.mask = 0u;
    q.flags = 0u;
    q._10[0] = 0u;
    q._10[2] = 0u;
    q._20 = 0u;
    q.report = enemy_ai_report_1000_2;
    q._10[1] = w(c, 4);
    q.data = addr_of(a);
    Mat4 fr;
    creature_frame2(obj, &fr);
    const f32 width = vc<f32>(c, 25);
    h16(a, 0x7a) = u16(site_nearest2(p8(w(a, 0x2c)), tp, width, &fr));
    level_touch_bounds2(f32(f(p8(w(a, 0x38)), 0x30)) * 16.0f, u32(g_006b9ce8),
                        Vec4{f32(f(c, 0x80)), f32(f(c, 0x84)), f32(f(c, 0x88)), f32(f(c, 0x8c))});
}

// @gow2 0004664c
void enemy_ai_resume2(u8* a) {
    u8* c = p8(w(a, 4));
    w(c, 0x364) = u32(w(c, 0x364)) & ~1u;
    h16(a, 0x74) = u16(h16(a, 0x7a));
    h16(a, 0x78) = u16(u16(h16(a, 0x78)) | 8u);
}

// @gow2 00046674
void enemy_ai_chase_on2(u8* a) {
    const u32 h = w(a, 0x54);
    if (h & 0xe0000000u) return;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h || !w(e, 8)) return;
    h16(a, 0x78) = u16(0x100);
    w(a, 0x64) = u32(w(a, 0x64)) | 1u;
}

namespace {
void path_slot_free2(u8* a) {
    const u32 k = a[0x99];
    if (k > 0x1f) return;
    *reinterpret_cast<be<u16>*>(g_00576868 + k * 0x14) = u16(0xffff);
    a[0x99] = 0xff;
    a[0x9a] = 0;
}
void parent_exit(HfsmState* self, u32 off, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    if (self == next) return;
    HfsmState* p = parent_at(self, off);
    p->vt->exit(p, next, h, msg);
}
}

// @gow2 003a9b50
HfsmState* enemy1_contact_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    if (type == 0x3eb) {
        if (!(tweak_flags(a) & 4)) {
            leave(h, self, msg);
            const u32 t = w(a, 0x54);
            if (!(t & 0xe0000000u)) {
                u8* e = p8(u32(g_00577518) + 8 + (t & 0x1ff) * 12);
                if (u32(w(e, 0)) == t) {
                    if (u8* o = p8(w(e, 8))) {
                        Mat4 fr;
                        creature_frame2(o, &fr);
                        Vec4 p;
                        creature_point2(&p, o);
                        enemy_ai_head_to2(a, p, &fr);
                    }
                }
            }
            enemy_ai_resume2(a);
            return st(reinterpret_cast<u8*>(parent_at(self, 4)), 0x20);   // 0x120
        }
    } else if (type == 0x3ee) {
        enemy_ai_set_group2(a, p8(u32(msg->a)));
        return nullptr;
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003ac6bc
HfsmState* enemy1_state148_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    bool gone = type == 0x405;
    if (!gone && type == 0x64) gone = vc<s32>(p8(w(a, 4)), 2, 2u) == 1;
    if (!gone) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    u8* root = reinterpret_cast<u8*>(parent_at(self, 4));
    root[0xb4] = 0;
    u8* c = p8(w(a, 4));
    game::actor_tree_deactivate_10_2(c);
    game::actor_sleep_tree2(c);
    enemy_ai_take_pending2(a);
    game::script_instance_end2(ptr<engine::Instance>(u32(w(c, 4))));
    return st(root, 0xb0);
}

// @gow2 003ab2b8
HfsmState* enemy1_closing_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    u8* fight = reinterpret_cast<u8*>(parent_at(self, 4));
    switch (u16(msg->type)) {
    case 0x3ea: {
        leave(h, self, msg);
        enemy_ai_first_contact2(a);
        enemy_ai_set_target2(a, w(a, 0x54));
        if (u8* set = rel(p8(w(a, 0x38)) + 0x14))
            game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, 0);
        return st(fight, 0xc);   // 0x10c
    }
    case 0x409:
        post(owner_of(h), 0x3f7);
        return nullptr;
    case 0x406: {
        leave(h, self, msg);
        u8* tw = p8(w(a, 0x38));
        u8* set = rel(tw + 0x18);
        const f32 pause = f(tw, 0x58);
        if (tw[0] == 1) {
            h16(a, 0x78) = u16(0x88);
            w(fight, 0x18) = u32(hfsm2_timer_start(h, u32(s32(pause * 1000.0f))));
            if (set) game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, 0);
        } else {
            post(owner_of(h), 0x3f7);
            w(fight, 0x18) = 0xffffffffu;
        }
        return st(fight, 0x14);   // 0x114
    }
    default:
        return to_parent(self, 4, h, msg);
    }
}

// @gow2 0004537c
void enemy_ai_stop_move2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* hv = p8(w(c, 0x1c0));
    if (!hv) return;
    if (u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000u) return;
    if (u32(w(hv, 0xa8)) == addr_of(hv) + 0xa8) return;
    u8* stand = rel(p8(w(c, 0x3ac)) + 0x54);
    if (!stand) return;
    const u32 cur = w(hv, 0xb0) ? u32(w(p8(w(hv, 0xb0)), 0x6c)) : 0u;
    if (addr_of(rel(stand)) == cur) return;
    game::hit_volumes_clear2(hv);
}

// @gow2 00046b20
void enemy_ai_stand2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* stand = rel(p8(w(c, 0x3ac)) + 0x54);
    u8* hv = p8(w(c, 0x1c0));
    game::actor_hit_volume_unmark2(c);
    w(a, 0x5c) = 0u;
    if ((u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000u) || u32(w(hv, 0xa8)) == addr_of(hv) + 0xa8) {
        game::hit_volumes_set2(-1.0f, hv, stand, 1);
        return;
    }
    if (stand) {
        const u32 cur = w(hv, 0xb0) ? u32(w(p8(w(hv, 0xb0)), 0x6c)) : 0u;
        if (addr_of(rel(stand)) == cur) return;
    }
    game::hit_volumes_clear2(hv);
    game::hit_volumes_set2(-1.0f, hv, stand, 1);
}

// @gow2 00049738
void enemy_ai_snap_home2(u8* a) {
    u8* c = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(a + 4)));
    const Mat4 m = *reinterpret_cast<const Mat4*>(c + 0x10);
    u8* in = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(c + 4)));
    enemy_ai_stop_move2(a);
    *reinterpret_cast<Mat4*>(in + 0x20) = m;
    node_touch(reinterpret_cast<Node*>(in));
    actor_set_xform(reinterpret_cast<Actor*>(c), &m);
}

// @gow2 003ab5a8
HfsmState* enemy1_search_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    const u16 type = u16(msg->type);
    if (type == 0x74 && u32(w(self, 4)) == u32(msg->a)) {
        u8* set = rel(p8(w(a, 0x38)) + 0x18);
        u8* hv = set ? p8(w(p8(w(a, 4)), 0x1c0)) : nullptr;
        post(owner_of(h), 0x3f7);
        if (set) {
            const u32 cur = w(hv, 0xb0) ? u32(w(p8(w(hv, 0xb0)), 0x6c)) : 0u;
            if (cur == addr_of(rel(set))) enemy_ai_stop_move2(a);
        }
        w(self, 4) = 0xffffffffu;
        return nullptr;
    }
    if (type == 0x3ea) {
        leave(h, self, msg);
        enemy_ai_first_contact2(a);
        enemy_ai_set_target2(a, w(a, 0x54));
        if (u8* set = rel(p8(w(a, 0x38)) + 0x14))
            game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, 0);
        return st(reinterpret_cast<u8*>(parent_at(self, 8)), 0xc);   // 0x10c
    }
    return to_parent(self, 8, h, msg);
}

// @gow2 003aa8c0
HfsmState* enemy1_bc_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    if (u16(msg->type) == 0x3f4 && u32(w(a, 0x54)) && u32(w(a, 0x54)) == u32(msg->a)) {
        leave(h, self, msg);
        enemy_ai_set_target2(a, 0);
        h16(a, 0x88) = 0;
        h16(a, 0x78) = 4;
        return st(reinterpret_cast<u8*>(parent_at(self, 4)), 0x3c);   // 0xe8
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003a8dec
HfsmState* enemy1_pass4_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) { return to_parent(self, 4, h, msg); }

// @gow2 003a9abc @gow2 003aff00
HfsmState* enemy1_used_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 100) return to_parent(self, 8, h, msg);
    u8& n = reinterpret_cast<u8*>(self)[4];
    n = u8(n + 1);
    if (static const bool dl = std::getenv("GOWC_PEGDIE") != nullptr; dl)   // PC: the used state's ticks
        std::fprintf(stderr, "[pegdie] used f %u hfsm %08x tick %u\n", u32(render::g_video.frame), addr_of(h), u32(n));
    if (n > 4) game::hfsm_used_up2(h);
    return nullptr;
}

// @gow2 003a9a04
void enemy1_search_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    const s32 t = s32(u32(w(self, 4)));
    if (t != -1) hfsm2_timer_stop(h, t);
    w(self, 4) = 0xffffffffu;
    parent_exit(self, 8, next, h, msg);
}

// @gow2 003a9968
void enemy1_closing_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    path_slot_free2(ai_of(h));
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003a9528
void enemy1_fight_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = ai_of(h);
    path_slot_free2(a);
    enemy_ai_set_target2(a, 0);
    parent_exit(self, 8, next, h, msg);
}

// @gow2 003aa65c
HfsmState* enemy1_fight_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 0x3ed) return to_parent(self, 8, h, msg);
    u8* a = ai_of(h);
    leave(h, self, msg);
    u8* fight = reinterpret_cast<u8*>(parent_at(self, 8)) + 0x54;
    w(fight, 4) = u32(msg->d);
    enemy_ai_patrol_off2(a, 0);
    enemy_ai_set_target2(a, w(fight, 4));
    enemy_ai_first_contact2(a);
    enemy_ai_set_target2(a, w(a, 0x54));
    if (u8* set = rel(p8(w(a, 0x38)) + 0x14))
        game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), set, 0);
    return st(fight, 0xc);   // 0x10c
}

namespace {
Vec4 aim_point2(u8* o) {
    Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(o)->get();
    reinterpret_cast<void (*)(Vec4*, u8*, u32)>(vt[32])(&v, o, 0);
    return v;
}
bool grid_cell_masked2(u8* g, s32 cell) {
    const s32 q = cell / 32, r = cell - q * 32;
    if (r < 0) return false;
    const u32 b = 1u << r;
    return (u32(w(g, 0x54 + u32(q) * 4)) & b) || (u32(w(g, 0x64 + u32(q) * 4)) & b);
}
}

// @gow2 000f1674
s32 grid_on2(u8* g, Vec4 p) {
    auto m = [g](u32 i) { return f32(f(g, 4 + i * 4)); };
    const f32 dy = m(13) - f32(p.y), dx = m(12) - f32(p.x), dz = m(14) - f32(p.z);
    const f32 u = std::fmaf(dz, m(2), std::fmaf(dx, m(0), dy * m(1)));
    if (!(u <= 176.0f) || !(u >= -176.0f)) return 0;
    const f32 v = std::fmaf(dz, m(10), std::fmaf(dx, m(8), dy * m(9)));
    if (!(v <= 176.0f) || !(v >= -176.0f)) return 0;
    const f32 t = std::fmaf(dz, m(6), std::fmaf(dx, m(4), dy * m(5)));
    return (t <= 32.0f && t >= -32.0f) ? 1 : 0;
}

// @gow2 0004c43c
s32 enemy_ai_target_far2(u8* a) {
    const u32 h = w(a, 0x54);
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return 0;
    u8* tin = p8(w(e, 4));
    if (!tin) return 0;
    const Vec4 tp = instance_point(tin);
    Vec4 cp;
    creature_point2(&cp, p8(w(a, 4)));
    const f32 dy = f32(tp.y) - f32(cp.y), dx = f32(tp.x) - f32(cp.x), dz = f32(tp.z) - f32(cp.z);
    const f32 d2 = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    const f32 r = f32(f(p8(w(a, 0x38)), 0x40)) * 16.0f;
    return d2 > r * r ? 1 : 0;
}

// @gow2 00050d04
void enemy_ai_look_grid2(u8* a, u8* foe, s32 mode) {
    const u8 kind = p8(w(a, 0x38))[0];
    if (kind != 1) {
        if (kind == 3) enemy_ai_target_look2(a, foe, mode);
        return;
    }
    u8* grid = p8(w(p8(w(foe, 0x1c4)), 8));
    auto* gx = reinterpret_cast<const game::WatchedXform*>(grid);
    u8* c = p8(w(a, 4));
    Vec4 pos;
    creature_point2(&pos, c);
    if (!(mode & 0x88)) {
        if (!enemy_ai_can_fight2(a, foe)) goto look;
        if (enemy_ai_target_far2(a) && !grid_on2(grid, pos)) goto look;
        if (grid_cell_masked2(grid, foe::grid_cell_of(gx, pos))) goto look;
        return;
    }
    {
        be<u32> soft;
        soft = 0u;
        query_soft2(a, &soft, 0xa00000u);
        const Vec4 ea = aim_point2(c);
        const Vec4 eb = aim_point2(foe);
        level_hit_segment2(u32(g_006b9ce8), ea, eb);
        if ((mode & 0x80) || u32(soft) || !enemy_ai_can_fight2(a, foe)) goto look;
        Vec4 wp;
        waypoint_point(&wp, p8(w(p8(w(a, 0x2c)), 0x10)), u16(h16(a, 0x74)));
        if (!grid_on2(grid, wp)) goto look;
        if (!grid_on2(grid, pos)) return;
        if (!enemy_ai_can_fight2(a, foe)) return;
        if (grid_cell_masked2(grid, foe::grid_cell_of(gx, pos))) return;
        const s32 from = foe::grid_cell_of(gx, pos);
        const s32 to = foe::grid_cell_of(gx, Vec4{f(foe, 0x80), f(foe, 0x84), f(foe, 0x88), f(foe, 0x8c)});
        if (foe::grid_path_next(gx, from, to) != -1) {
            post(p8(w(c, 4)), 0x3ea);
            return;
        }
        if (u8* o = handle_obj2(u32(w(a, 0x54)))) {
            Mat4 fr;
            creature_frame2(o, &fr);
            Vec4 p;
            creature_point2(&p, o);
            enemy_ai_head_to2(a, p, &fr);
        }
        return;
    }
look:
    enemy_ai_target_look2(a, foe, mode);
}

// @gow2 0004f868
void enemy_ai_hunt_step2(u8* a) {
    u8* in = p8(w(p8(w(a, 4)), 4));
    Mat4 fr;
    creature_frame2(handle_obj2(u32(w(a, 0x54))), &fr);
    Vec4 move, look;
    if (enemy_ai_path_step2(10000.0f, a, &move, &look, u16(h16(a, 0x74)), &fr)) post(in, 0x406);
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), move, look, move);
}

// @gow2 0002e014 @gow2 0002dfec
void group_unregister2(u8* g) {
    u8* prev = p8(w(g, 4));
    w(prev, 0) = w(g, 0);
    u8* next = p8(w(g, 0));
    w(g, 0) = 0u;
    w(next, 4) = addr_of(prev);
    w(g, 4) = 0u;
}

// @gow2 0002e634
void group_free2(u8* g) {
    if (mem::Pool* pool = dyna_pool_find(g_005753e4, mem::heap_of(addr_of(g)))) mem::pool_free(pool, g);
}

namespace {
void group_frame_list(u8* g, u32 list, u32 count_off, void (*remove)(u8*, u32)) {
    const u32 n = g[count_off];
    u32 live = 0, i = 0;
    while (n > i) {
        const u32 h = w(g, list + i * 4);
        u8* o = nullptr;
        if (!(h & 0xe0000000u)) {
            u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
            if (u32(w(e, 0)) == h) o = p8(w(e, 8));
        }
        if (!o) {
            remove(g, i);
            continue;
        }
        ++live;
        i = live & 0xff;
        f(g, 8) = f32(f(o, 0x80)) + f32(f(g, 8));
        f(g, 0xc) = f32(f(o, 0x84)) + f32(f(g, 0xc));
        f(g, 0x10) = f32(f(o, 0x88)) + f32(f(g, 0x10));
        f(g, 0x14) = f32(f(g, 0x14)) + f32(f(o, 0x8c));
        const f32 fx = -f32(f(o, 0x70)), fy = -f32(f(o, 0x74)), fz = -f32(f(o, 0x78));
        if (auto* fp = engine::vcall<be<f32>*>(o, 12)) {
            fp[0] = fx;
            fp[1] = fy;
            fp[3] = 0.0f;
            fp[2] = fz;
        }
    }
}
}

// @gow2 0002e698
void group_frame2(u8* g) {
    f(g, 8) = 0.0f;
    f(g, 0x10) = 0.0f;
    f(g, 0xc) = 0.0f;
    f(g, 0x14) = 1.0f;
    group_frame_list(g, 0xe0, 0x1a8, group_remove_team2_2);
    group_frame_list(g, 0x18, 0x1a9, group_remove_team1_2);
    const s32 n = s32(g[0x1a8]) + s32(g[0x1a9]);
    if (n > 0) {
        f(g, 0x14) = 1.0f;
        const f32 k = 1.0f / f32(n);
        f(g, 0x10) = k * f32(f(g, 0x10));
        f(g, 8) = k * f32(f(g, 8));
        f(g, 0xc) = k * f32(f(g, 0xc));
        return;
    }
    group_unregister2(g);
    group_free2(g);
}

// @gow2 0002e0f0
void group_join2(u8* a, u8* b) {
    for (u32 list : {0x18u, 0xe0u}) {
        const u32 count_off = list == 0x18u ? 0x1a9u : 0x1a8u;
        for (u32 i = 0; b[count_off] > (i & 0xff);) {
            const u32 h = w(b, list + (i & 0xff) * 4);
            ++i;
            u8* o = nullptr;
            if (!(h & 0xe0000000u)) {
                u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
                if (u32(w(e, 0)) == h) o = p8(w(e, 8));
            }
            if (!o) continue;
            game::group_link_set2(p8(w(o, 0x1c4)), a);
        }
    }
}

namespace {
u32 hv_moves_flags(u8* hv, u32 mask) {
    u8* head = hv + 0xa8;
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            u8* m = p8(w(n, 8));
            if (u32(w(m, 0x50)) != u32(::gowc::render::g_video.frame)) {
                w(m, 0x50) = u32(::gowc::render::g_video.frame);
                game::move_events2(m);
            }
        }
    }
    u32 v = u32(w(p8(w(hv, 0x44)), 0x5c)) & mask;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) v |= u32(w(p8(w(n, 8)), 0x2b0)) & mask;
    return v;
}
}

// @gow2 0004e134
void enemy_ai_fight_square2(f32 dist, u8* a, u8* foe) {
    u8* tw = p8(w(a, 0x38));
    if (!(u16(h16(tw, 2)) & 0x40) || tw[0] != 1) return;
    u8* c = p8(w(a, 4));
    if (p8(w(c, 0x1c4))[0x1a] & 2) {
        if (std::fmaf(f32(f(tw, 0xc)), 16.0f, 16.0f) <= dist) return;
        if (hv_moves_flags(p8(w(c, 0x1c0)), 0x08000000u)) return;
        u8* fh = p8(w(foe, 0x1c0));
        if (!fh) return;
        if (hv_moves_flags(fh, 0x01000000u)) return;
        if (u32(g_00576758) != 0) return;
        u8* tl = p8(w(foe, 0x1c4));
        u8* ol = p8(w(c, 0x1c4));
        if (!tl) return;
        const s16 n = s16(h16(p8(w(c, 0x3ac)), 0x1e4));
        if (!game::group_link_fits2(tl, u16(n))) return;
        h16(tl, 0x10) = u16(u16(h16(tl, 0x10)) + u16(n));
        ol[0x1a] = u8(ol[0x1a] & ~2u);
        return;
    }
    u8* fl = p8(w(foe, 0x1c4));
    u8* grid = fl ? p8(w(fl, 8)) : nullptr;
    u8* fh = p8(w(foe, 0x1c0));
    const f32 r = f(tw, 0xc);
    const u32 busy = hv_moves_flags(p8(w(c, 0x1c0)), 0x08000000u);
    u32 stop = 0;
    if (fh && (hv_moves_flags(fh, 0x01000000u) || u32(g_00576758) != 0)) stop = 1;
    u32 off = 0;
    if (grid) {
        Vec4 pos;
        creature_point2(&pos, c);
        off = grid_on2(grid, pos) == 0 ? 1u : 0u;
    }
    const u32 far = (r * 16.0f) * 1.5f < dist ? 1u : 0u;
    if (!(far | stop | off | busy)) return;
    u8* ol = p8(w(c, 0x1c4));
    a[0x98] = 0xff;
    ol[0x1a] = u8(ol[0x1a] | 2u);
    u8* tl = p8(w(foe, 0x1c4));
    if (!tl) return;
    const u16 n = u16(s16(h16(p8(w(c, 0x3ac)), 0x1e4)));
    const u16 have = u16(h16(tl, 0x10));
    h16(tl, 0x10) = n > have ? u16(0) : u16(have - n);
}

namespace {
Vec4 grid_cell_point2(u8* g, s32 cell) {
    auto m = [g](u32 i) { return f32(f(g, 4 + i * 4)); };
    const s32 q = cell / 11;
    const f32 row = f32(q - 5) * 32.0f;
    const f32 col = f32(cell - q * 11 - 5) * 32.0f;
    const f32 y = std::fmaf(row, m(1), m(13)), x = std::fmaf(row, m(0), m(12)), z = std::fmaf(row, m(2), m(14));
    return Vec4{std::fmaf(col, m(8), x), std::fmaf(col, m(9), y), std::fmaf(col, m(10), z), 0.0f};
}
bool grid_in_cell2(u8* g, Vec4 p, Vec4 pos) {
    auto m = [g](u32 i) { return f32(f(g, 4 + i * 4)); };
    const f32 dy = f32(p.y) - f32(pos.y), dx = f32(p.x) - f32(pos.x), dz = f32(p.z) - f32(pos.z);
    if (!(std::fmaf(dz, m(6), std::fmaf(dx, m(4), dy * m(5))) <= 0.0f)) return false;
    const f32 u = std::fmaf(dz, m(2), std::fmaf(dx, m(0), dy * m(1)));
    if (!(u <= 16.0f && u >= -16.0f)) return false;
    const f32 v = std::fmaf(dz, m(10), std::fmaf(dx, m(8), dy * m(9)));
    return v <= 16.0f && v >= -16.0f;
}
const game::WatchedXform* gxf(u8* g) { return reinterpret_cast<const game::WatchedXform*>(g); }
f32 step_add(f32 v) { return std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), v); }
Vec4 site_centre2(u8* s) {
    u8* path = p8(w(s, 0x10));
    const f32 x = f(s, 0), y = f(s, 4), z = f(s, 8);
    if (u32(w(p8(w(path, 0x20)), 8)) == 0) return Vec4{x, y, z, 1.0f};
    auto* in = ptr<Instance>(u32(w(path, 0x18)));
    if (!in) return Vec4{x, y, z, 1.0f};
    Model* md = in->model.get();
    if (!md) return Vec4{x, y, z, 1.0f};
    const be<f32>* r = md->root.m;
    if (s32(*reinterpret_cast<const be<s32>*>(md->skel.get() + 0x18)) < 0)
        r = md->local_joints.get()[u16(md->root_joint)].m;
    const f32 w0 = std::fmaf(z, r[11], std::fmaf(x, r[3], y * r[7])) + f32(r[15]);
    const f32 a0 = std::fmaf(z, r[8], std::fmaf(x, r[0], y * r[4])) + f32(r[12]);
    const f32 a1 = std::fmaf(z, r[9], std::fmaf(x, r[1], y * r[5])) + f32(r[13]);
    const f32 a2 = std::fmaf(z, r[10], std::fmaf(x, r[2], y * r[6])) + f32(r[14]);
    const be<f32>* n = in->local.m;
    if (s16(in->joint) != -1) {
        if (u64(in->stamp) != u64(g_xform_stamp)) node_update_world(in, g_xform_stamp);
        n = in->world.m;
    }
    return Vec4{std::fmaf(w0, n[12], std::fmaf(a2, n[8], std::fmaf(a0, n[0], a1 * n[4]))),
                std::fmaf(w0, n[13], std::fmaf(a2, n[9], std::fmaf(a0, n[1], a1 * n[5]))),
                std::fmaf(w0, n[14], std::fmaf(a2, n[10], std::fmaf(a0, n[2], a1 * n[6]))), 1.0f};
}
}

// @gow2 0004fb14
s32 enemy_ai_toward_site2(u8* a, Vec4* move, Vec4* look, Vec4 p, const Mat4* fr) {
    const u16 t = u16(site_nearest2(p8(w(a, 0x2c)), p, 0.0f, fr));
    return enemy_ai_path_step2(2.0f, a, move, look, t, fr);
}

// @gow2 0004c58c
void enemy_ai_grid_clock2(f32 radius, f32 len, u8* a, u8* grid, Vec4*, Vec4*, Vec4 pos, Vec4) {
    u8* c = p8(w(a, 4));
    const u8 lb = p8(w(c, 0x1c4))[0x1a];
    if (a[0x98] == 0xff) {
        a[0x98] = u8(foe::grid_free_cell(radius, gxf(grid), foe::grid_cell_of(gxf(grid), pos)));
        f(a, 0x84) = 0.0f;
        f(a, 0x7c) = 0.0f;
        return;
    }
    const u32 inside = lb & 2;
    const s32 out = enemy_ai_target_far2(a);
    const u8 cell = a[0x98];
    if (grid_in_cell2(grid, grid_cell_point2(grid, cell), pos)) {
        f(a, 0x84) = step_add(f(a, 0x84));
        f(a, 0x7c) = step_add(f(a, 0x7c));
    } else {
        f(a, 0x84) = step_add(f(a, 0x84));
        bool moved;
        if ((inside | u32(out)) == 0 && f32(f(a, 0x7c)) != 0.0f) moved = true;
        else moved = grid_cell_masked2(grid, cell);
        if (moved) a[0x98] = u8(foe::grid_cell_of(gxf(grid), pos));
        f(a, 0x7c) = 0.0f;
    }
    u8* tw = p8(w(a, 0x38));
    const f32 wait = (p8(w(c, 0x1c4))[0x1a] & 2) ? f32(f(tw, 0x70)) : f32(f(tw, 0x6c));
    u8* row = game::difficulty_row2();
    const f32 sc = row ? f32(f(row, 0x34)) : 1.0f;
    if (!(f32(f(a, 0x7c)) > f32(f(tw, 0x68)))) {
        if (f32(f(tw, 0x6c)) * sc >= f32(f(a, 0x84))) {
            if (!(f32(f(tw, 0x3c)) * 16.0f >= len)) return;
        }
    }
    const u32 st = w(c, 0x168);
    if (st & 0x10) return;
    if ((st & 0x20) && (u32(w(c, 0x364)) & 0x78)) return;
    s32 acted = 0;
    if (!inside) {
        acted = enemy_ai_act2(a);
    } else if (std::fmaf(f32(f(tw, 0xc)), 16.0f, -16.0f) <= len) {
        enemy_ai_act2(a);
    }
    if (!out || inside) return;
    if (acted) {
        f(a, 0x84) = 0.0f;
        f(a, 0x7c) = 0.0f;
        w(c, 0x364) = u32(w(c, 0x364)) & ~1u;
        a[0x98] = 0xff;
        return;
    }
    if (wait * sc <= f32(f(a, 0x84))) {
        f(a, 0x84) = 0.0f;
        f(a, 0x7c) = 0.0f;
        a[0x98] = u8(foe::grid_free_cell(radius, gxf(grid), foe::grid_cell_of(gxf(grid), pos)));
    }
}

// @gow2 0004fbc0
void enemy_ai_grid_step2(f32 radius, u8* a, u8* grid, Vec4* move, Vec4* look, Vec4 pos, Vec4) {
    u8* s = p8(w(a, 0x2c));
    auto to_foe = [&] {
        Mat4 fr;
        creature_frame2(handle_obj2(u32(w(a, 0x54))), &fr);
        enemy_ai_toward_site2(a, move, look,
                              Vec4{f32(move->x) + f32(pos.x), f32(pos.y) + f32(move->y), f32(pos.z) + f32(move->z),
                                   f32(pos.w) + f32(move->w)},
                              &fr);
    };
    if (a[0x98] == 0xff) {
        to_foe();
        return;
    }
    const s32 cell = foe::grid_cell_of(gxf(grid), pos);
    if (grid_cell_masked2(grid, cell)) {
        a[0x98] = 0xff;
        f(a, 0x7c) = 0.0f;
        to_foe();
        return;
    }
    s32 target = cell;
    s32 brake = 1;
    if (cell != s32(a[0x98])) {
        if (cell == -1) {
            target = a[0x98];
        } else {
            const u32 r = u32(foe::grid_path_next(gxf(grid), cell, a[0x98]));
            brake = u8(r ^ a[0x98]) == 0 ? 1 : 0;
            if (cell == s32(r & 0xff)) {
                f(a, 0x7c) = 0.0f;
                a[0x98] = u8(foe::grid_free_cell(radius, gxf(grid), foe::grid_cell_of(gxf(grid), pos)));
            } else {
                target = s32(r & 0xff);
            }
        }
    }
    const Vec4 p = grid_cell_point2(grid, target);
    if (!grid_in_cell2(grid, p, pos)) {
        const Vec4 ct = site_centre2(s);
        const f32 dy = f32(ct.y) - f32(p.y), dx = f32(ct.x) - f32(p.x), dz = f32(ct.z) - f32(p.z);
        if (f32(f(s, 0xc)) > std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)))) {
            Mat4 gm;
            for (u32 i = 0; i < 16; ++i) gm.m[i] = f32(f(grid, 4 + i * 4));
            enemy_ai_steer_to2(a, Vec4{p.x, p.y, p.z, 8.0f}, move, look, brake, &gm);
            return;
        }
    }
    *move = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
}

// @gow2 000502e8 @gow2-inline 0005053c
void enemy_ai_fight_step2(u8* a, u8* foe) {
    u8* c = p8(w(a, 4));
    Vec4 pc, pf;
    creature_point2(&pc, c);
    creature_point2(&pf, foe);
    Vec4 d{f32(pf.x) - f32(pc.x), f32(pf.y) - f32(pc.y), f32(pf.z) - f32(pc.z), f32(pf.w) - f32(pc.w)};
    f32 len = std::sqrt(std::fmaf(f32(d.z), f32(d.z), std::fmaf(f32(d.x), f32(d.x), f32(d.y) * f32(d.y))));
    if (len == 0.0f) len = 0.0001f;
    Vec4 look{0.0f, 0.0f, 0.0f, 1.0f};
    enemy_ai_fight_square2(len, a, foe);
    u32 st = w(c, 0x168);
    if ((st & 0x400) || ((st & 0x20) && (u32(w(c, 0x16c)) & 0x400))) {
        enemy_ai_steer_surface2(a, &d, &look, pf, pc);
        foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), d, look, d);
        return;
    }
    u8* tw = p8(w(a, 0x38));
    const f32 radius = f32(f(tw, (p8(w(c, 0x1c4))[0x1a] & 2) ? 0xc : 8)) * 16.0f;
    u8* grid = nullptr;
    s32 on = 1;
    if (u8* fl = p8(w(foe, 0x1c4))) {
        grid = p8(w(fl, 8));
        if (grid) on = grid_on2(grid, pc);
    }
    st = w(c, 0x168);
    bool stance = false;
    if (!(st & 0x30) && !(st & 0x40) && !(st & 0x800) && !(u16(h16(tw, 2)) & 0x800) && enemy_ai_can_fight2(a, foe))
        stance = true;
    if (stance) {
        if (!(u32(w(c, 0x364)) & 1)) {
            w(c, 0x2e0) = 0u;
            w(c, 0x2e4) = 0u;
            w(c, 0x2e8) = 0u;
            w(c, 0x2ec) = 0u;
        }
        w(c, 0x364) = u32(w(c, 0x364)) | 1u;
    } else {
        w(c, 0x364) = u32(w(c, 0x364)) & ~1u;
    }
    const Vec4 dir{f32(d.x) / len, f32(d.y) / len, f32(d.z) / len, f32(d.w) / len};
    if (grid) {
        if (on) {
            enemy_ai_grid_clock2(radius, len, a, grid, &d, &look, pc, dir);
            enemy_ai_grid_step2(radius, a, grid, &d, &look, pc, dir);
        } else {
            Mat4 fr;
            creature_frame2(handle_obj2(u32(w(a, 0x54))), &fr);
            enemy_ai_toward_site2(a, &d, &look,
                                  Vec4{f32(pc.x) + f32(d.x), f32(pc.y) + f32(d.y), f32(pc.z) + f32(d.z),
                                       f32(pc.w) + f32(d.w)},
                                  &fr);
        }
    }
    foe::enemy_ai_steer(reinterpret_cast<foe::EnemyAi*>(a), d, look, dir);
}

// @gow2 00046d54
void enemy_ai_take_pending2(u8* a) {
    u8* pend = p8(w(a, 0x14));
    if (!pend) return;
    if (u8* o = handle_obj2(u32(w(a, 0x54)))) {
        if (u8* tl = p8(w(o, 0x1c4))) {
            const u16 n = u16(s16(h16(pend, 0x10)));
            const u16 have = h16(tl, 0x12);
            h16(tl, 0x12) = n > have ? u16(0) : u16(have - n);
            const u16 n2 = u16(s16(h16(p8(w(a, 0x14)), 0x12)));
            const u16 have2 = h16(tl, 0x14);
            h16(tl, 0x14) = n2 > have2 ? u16(0) : u16(have2 - n2);
            pend = p8(w(a, 0x14));
        }
    }
    const u32 hb = u16(h16(pend, 0x14));
    const u32 bits = ((hb << 16) & 0x80000000u) | ((hb << 13) & 0x0fffe000u);
    f32 v;
    std::memcpy(&v, &bits, 4);
    u8* row = game::difficulty_row2();
    f(a, 0x80) = (v * 5.19229685853482763e33f) * (row ? f32(f(row, 0x30)) : 1.0f);
    w(a, 0x14) = 0u;
}

// @gow2 000e1834
s32 group_link_proof2(u8* l) {
    return (hv_moves_flags(p8(w(p8(w(l, 4)), 0x1c0)), 0x01000000u) || u32(g_00576758) != 0) ? 1 : 0;
}

// @gow2 000482f4
s32 enemy_ai_can_act2(u8* a) {
    u8* c = p8(w(a, 4));
    u8* in = p8(w(c, 4));
    const u8* m = in + 0x20;
    if (s16(h16(in, 0x60)) != -1) {
        if (u64(at<be<u64>>(in, 0x68)) != u64(g_xform_stamp))
            node_update_world(reinterpret_cast<WorldNode*>(in), g_xform_stamp);
        m = in + 0x70;
    }
    const f32 x = *reinterpret_cast<const be<f32>*>(m + 0x30), z = *reinterpret_cast<const be<f32>*>(m + 0x38),
              y = *reinterpret_cast<const be<f32>*>(m + 0x34);
    const f32 wd = vc<f32>(c, 25);
    u8* o = vc<u8*>(p8(w(a, 4)), 13);
    if (u8* k = p8(w(o, 0x9c))) {
        if (u16(h16(k, 0)) & 4) return 0;
    }
    if (!(f32(f(a, 0x80)) <= 0.0f)) return 0;
    u8* mv = p8(w(p8(w(c, 0x1c0)), 0xb0));
    if (!mv || !(p8(w(mv, 0x6c))[4] & 4)) return 1;
    if (game::sphere_in_view2(Vec4{x, y, z, wd * 16.0f})) return 1;
    u8* t = handle_obj2(u32(w(a, 0x54)));
    if (!t) return 0;
    u8* rec = rel(p8(w(t, 8)));
    if (!rec) return 0;
    return (u16(h16(rec, 0xe)) >> 5) & 1;
}

// @gow2 0004856c
s32 enemy_ai_act2(u8* a) {
    const u32 h = w(a, 0x54);
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return 0;
    u8* tin = p8(w(e, 4));
    u8* hv = p8(w(p8(w(a, 4)), 0x1c0));
    if (!tin) return 0;
    if (!enemy_ai_can_act2(a)) return 0;
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000) && !moves_all_flag8(hv)) return 0;
    if (!(u32(w(tin, 0xec)) & u32(w(a, 0x58)))) return 0;
    u8* obj = handle_obj2(h);
    if (!obj) return 0;
    u8* c = p8(w(a, 4));
    u8* ol = p8(w(c, 0x1c4));
    u8* tl = p8(w(obj, 0x1c4));
    u8* blk = a + 0x10;
    if (!ol) {
        w(a, 0x18) = addr_of(game::ai_pick2(blk, c, obj));
        return 0;
    }
    u8* grp = p8(w(ol, 0xc));
    u8* leaf = game::ai_pick2(blk, c, obj);
    w(a, 0x18) = leaf ? addr_of(leaf) : 0u;
    if (!grp || !tl || !leaf) return 0;
    if (!(f32(f(c, 0x170)) > 0.0f) && !(u32(w(p8(w(a, 4)), 0x364)) & 0x10000u)) return 0;
    const f32 dy = f32(f(c, 0x84)) - f32(f(obj, 0x84)), dx = f32(f(c, 0x80)) - f32(f(obj, 0x80)),
              dz = f32(f(c, 0x88)) - f32(f(obj, 0x88));
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    auto room = [tl](u32 cur, u32 max) -> u16 {
        if (tl[0x1a] & 1) return 0;
        if (group_link_proof2(tl) || u32(g_00576758) != 0) return 0;
        if (!(u16(h16(tl, max)) > u16(h16(tl, cur)))) return 0;
        u16 most = 0;
        if (!(tl[0x1a] & 1) && !group_link_proof2(tl) && u32(g_00576758) == 0) most = h16(tl, max);
        return u16(most - u16(h16(tl, cur)));
    };
    u16 ra = room(0x12, 0x16);
    const u16 rb = room(0x14, 0x18);
    if ((ol[0x1a] & 2) && p8(w(a, 0x38))[0] != 2) ra = 0;
    u8* act = game::ai_choose2(dist, blk, p8(w(a, 0x18)), p8(w(a, 4)), obj, 0, ra, rb);
    w(a, 0x14) = act ? addr_of(act) : 0u;
    return enemy_ai_start_action2(a, tl);
}

// @gow2 00045524
s32 enemy_ai_start_action2(u8* a, u8* tl) {
    u8* pend = p8(w(a, 0x14));
    if (!pend) return 0;
    if (tl) {
        h16(tl, 0x12) = u16(u16(h16(pend, 0x10)) + u16(h16(tl, 0x12)));
        h16(tl, 0x14) = u16(u16(h16(pend, 0x12)) + u16(h16(tl, 0x14)));
    }
    const u32 hb = u16(h16(pend, 0x14));
    const u32 bits = ((hb << 16) & 0x80000000u) | ((hb << 13) & 0x0fffe000u);
    f32 v;
    std::memcpy(&v, &bits, 4);
    f(a, 0x80) = (v * 5.19229685853482763e33f) * f32(f(game::difficulty_row2(), 0x30));
    if (pend[0] == 0) game::hit_volumes_set2(-1.0f, p8(w(p8(w(a, 4)), 0x1c0)), rel(pend + 0x18), 0);
    return 1;
}

}

namespace gowc::game {
using namespace gowc::engine;

// @gow2 00099914
void creature_free_1c4_2(u8* c) {
    if (u8* l = p8(w(c, 0x1c4))) vc<void>(l, 1);
    w(c, 0x1c4) = 0u;
}

// @gow2 00046580
void enemy_ai_gone2(u8* a) {
    at<be<u16>>(a, 0x78) = u16(0x200);
    if (u16(at<be<u16>>(p8(w(a, 0x38)), 2)) & 0x100) {
        if (u8* l = p8(w(p8(w(a, 4)), 0x1c4)))
            if (u8* g = p8(w(l, 8))) vc<void>(g, 1);
    }
    creature_free_1c4_2(p8(w(a, 4)));
    actor_effects_stop2(-1.0f, 0.0f, 0.0f, p8(w(a, 4)), -1, 1);
    stat_add2(0x10, 1);
}

}

namespace gowc::game {
u32 object_level2(u32 obj);
void actor_show_marker2(u8* a, u32 on, s32 which);   // 0x66874

// @gow2 00046ec8
void enemy_ai_level_gone2(engine::ObjClass* level) {
    const u32 lv = addr_of(level);
    u8* head = g_00576868 + 0x280;
    for (u32 n = w(head, 0); n != addr_of(head);) {
        u8* a = p8(w(p8(n), 8));
        n = w(p8(n), 0);
        engine::vcall<void>(p8(w(a, 4)), 9, level);
        if (const u32 s = w(a, 0x2c); s && object_level2(w(p8(w(p8(s), 0x10)), 0x18)) == lv) {
            site_release2(p8(s));
            w(a, 0x2c) = 0u;
            *reinterpret_cast<be<u16>*>(a + 0x30) = 0xffff;
        }
        if (const u32 t = w(a, 0xc); t && object_level2(w(p8(t), 0x18)) == lv) w(a, 0xc) = 0u;
        if (object_level2(w(p8(w(a, 4)), 4)) == lv) actor_show_marker2(p8(w(a, 4)), 0, -1);
    }
}

}
