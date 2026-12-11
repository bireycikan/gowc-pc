#pragma once
#include "gow1/game/actor.h"

namespace gowc::engine {
struct CollHit;
}

namespace gowc::rope {

struct Creature : engine::PhysActor {
    engine::Vec4 _248;                  // 0x248
    engine::Vec4 hit_dir;               // 0x258
    be<f32> hit_amount;         // 0x268
    be<s32> hit_by;             // 0x26c
    be<f32> health;             // 0x270
    be<f32> health_max;         // 0x274
    be<u32> _278;               // 0x278
    be<f32> rope_dist;          // 0x27c
    be<u32> _280;               // 0x280
    be<s32> rope_anchor;        // 0x284
    be<f32> _288, _28c, _290, _294, _298, _29c;   // 0x288
    be<f32> timer;              // 0x2a0
    be<f32> _2a4;               // 0x2a4
    be<f32> _2a8, _2ac;         // 0x2a8
    be<f32> _2b0, _2b4, _2b8, _2bc;   // 0x2b0
    be<u32> flags;              // 0x2c0
    be<u32> flags2;             // 0x2c4
    be<u32> _2c8[12];           // 0x2c8
    be<u32> _2f8;               // 0x2f8
    bep<vfs::TemplateInstance> tmpl;   // 0x2fc
    bep<u8> anim_ctl;           // 0x300
    bep<u8> stance;             // 0x304
    bep<u8> _308;               // 0x308
    bep<u8> _30c;               // 0x30c
    bep<u8> _310;               // 0x310
    bep<u8> aura;               // 0x314
    bep<u8> brain;              // 0x318
    bep<engine::Node> spawned;          // 0x31c
    be<s16> _320, _322;         // 0x320
    be<f32> _324, _328;         // 0x324
    be<s16> joint_a, joint_b;   // 0x32c
    be<f32> aim, aim_to;        // 0x330
    u8 mode;                    // 0x338
    u8 _339;                    // 0x339
    u8 _33a[2];
};
#if GOWC_GAME == 1
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Creature, health, 0x270);
GOWC_OFFSET(Creature, timer, 0x2a0);
GOWC_OFFSET(Creature, flags, 0x2c0);
GOWC_OFFSET(Creature, tmpl, 0x2fc);
GOWC_OFFSET(Creature, brain, 0x318);
GOWC_OFFSET(Creature, mode, 0x338);
#pragma clang diagnostic pop
GOWC_SIZE(Creature, 0x33c);
#endif

extern const engine::ActorFn k_creature_vt[];

struct GrabSearch {
    be<u32> hit;                // 0x00
    be<u32> found;              // 0x04
    engine::Vec4 center;        // 0x08
    engine::Vec4 facing;        // 0x18
    be<f32> _28;                // 0x28
    engine::Vec4 normal;        // 0x2c
    engine::Vec4 point;         // 0x3c
    engine::Vec4 _4c;           // 0x4c
    be<s32> joint;              // 0x5c
    be<u32> index;              // 0x60
};
GOWC_SIZE(GrabSearch, 0x64);
extern GrabSearch g_grab_search;
extern engine::Vec4 g_tied_point;
u32 creature_grab_search(Creature* c);
void creature_grab_take(Creature* c, u8* obj, engine::Vec4 n, engine::Vec4 p, s32 joint, s32 alt);
s32 creature_grab_report();
engine::Vec4* creature_tied_step(engine::Vec4* out, Creature* c, engine::Vec4 d);
void creature_tie_move(Creature* c);
void creature_set_mode(Creature* s, u8 m);
void creature_try_grab(Creature* c, engine::Vec4 d);
engine::Vec4* creature_hold_move(engine::Vec4* out, Creature* c, engine::Vec4 d, engine::Vec4 push);
engine::Vec4* creature_rope_move_to(engine::Vec4* out, Creature* c, engine::Vec4 p);
void creature_rope_move(Creature* c);
void creature_rope_update(Creature* c);
void creature_rope_let_go(Creature* c, u32 fall);
u32 creature_rope_grab(Creature* c, u32 h, f32 dist);

struct SkinnedRope;
struct RopeClimb {
    be<s32> step;               // 0x00
    bep<SkinnedRope> rope;      // 0x04
    engine::Vec4 point;         // 0x08
    be<u32> found;              // 0x18
    be<f32> dist;               // 0x1c
    be<f32> time;               // 0x20
    engine::Vec4 row0;          // 0x24
    engine::Vec4 row2;          // 0x34
    engine::Vec4 up;            // 0x44
    be<s32> phase;              // 0x54
};
GOWC_SIZE(RopeClimb, 0x58);
extern RopeClimb g_rope_climb;
s32 rope_search_report();
engine::Vec4* creature_rope_leap(engine::Vec4* out, Creature* c, engine::Vec4 a, engine::Vec4 p);
void creature_rope_catch(Creature* c, u32 mask);
void creature_rope_set_xform(Creature* c, engine::Vec4 p);
void creature_wall_set(Creature* c, u32 fresh, u32 side);
void creature_wall_start(Creature* c);
void creature_drop_from_wall(Creature* c);
engine::Vec4* creature_wall_drop_step(engine::Vec4* out, Creature* c, engine::Vec4 p);
f32 creature_wall_anim(f32 spd, Creature* c);
engine::Vec4* creature_rope_climb(engine::Vec4* out, Creature* c, engine::Vec4 d, engine::Vec4 face);

void creature_fall_move(Creature* c);
void creature_land_move(Creature* c);
void creature_wall_fall_step(Creature* c, engine::Vec4 p);
engine::Vec4* creature_wall_catch(engine::Vec4* out, Creature* c, engine::Vec4 p, engine::Vec4 d);
engine::Vec4* creature_wall_move(engine::Vec4* out, Creature* c, engine::Vec4 d, engine::Vec4 face,
                                 engine::Vec4 off);
s32 plunge_report();
void creature_touch_down(Creature* c);
engine::Vec4* creature_jump_collide(engine::Vec4* out, Creature* c, engine::Vec4 p);
u32 creature_plunge_path(f32 t1, f32 t2, Creature* c, engine::Vec4 p);
void creature_plunge(Creature* c);
u32 creature_plunge_check(Creature* c, engine::Vec4 p);
engine::Vec4* creature_jump_ground_step(engine::Vec4* out, Creature* c, engine::Vec4 p);
void creature_jump_face(Creature* c, engine::Vec4 p);
engine::Vec4* creature_jump_move(engine::Vec4* out, Creature* c, engine::Vec4 d, engine::Vec4 off);

void creature_stand(Creature* s, u32 how);
void creature_get_up(Creature* s);
void creature_knock_down(Creature* s);
void creature_land_plain(Creature* c);
void creature_default_box(Creature* s);
s32 creature_check_ledge(Creature* c);
engine::Vec4* creature_step(engine::Vec4* out, Creature* c, engine::Vec4 p);

void creature_construct(Creature* s, engine::Obj* owner, vfs::TemplateInstance* t, u8* brain, u32 woken);
u32 creature_update(Creature* c, u32 arg);
void creature_destruct(Creature* s);
void creature_set_health(f32 h, Creature* s);
void creature_release_spawned(Creature* s, u32 keep);
engine::Node* creature_spawn_object(Creature* c);
engine::Vec4* creature_slide_move(engine::Vec4* out, Creature* c, engine::Vec4 p);
void creature_begin_slide(Creature* c);
void creature_dying_frame(Creature* c);
void instance_set_c30_value(f32 v, void*, engine::Instance* in);
void bar_meter_show(u8* o);
void bar_meter_hide(u8* o);
void bar_meter_next_stage(u8* o);
void bar_meter_lose(u8* o, s32 n);
void bar_meter_pick_prompt(u8* o, u32 pressed);
void bar_meter_set_model_mode(u8* o);
u32 bar_meter_count(u8* o);
u32 bar_meter_level(u8* o);
struct BodyPush {
    be<u32> flag;               // 0x00
    bep<engine::Actor> actor;   // 0x04
    bep<engine::Actor> skip;    // 0x08
    engine::Vec4 base;          // 0x0c
    be<f32> radius;             // 0x1c
    be<f32> height;             // 0x20
};
GOWC_SIZE(BodyPush, 0x24);
extern BodyPush g_body_push;
void actor_note_hit(engine::Actor* a, engine::CollHit* hit);
s32 body_report_mark();
s32 body_report_wall();
u32 body_push_test(engine::Actor* c, engine::Vec4* p);
u32 body_ray(engine::Actor* c, engine::Vec4* p, engine::Vec4 d);
u32 body_wall_test(engine::Actor* c, engine::Vec4* p, u32 mask);
u32 body_ray_pair(engine::Actor* c, engine::Vec4* p, engine::Vec4 a, engine::Vec4 b);
u32 creature_body_test(engine::Actor* c, engine::Vec4* p, u32 mask, s32 woken);
u32 creature_ceiling_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from, u32 mask, be<f32>* dot);
u32 creature_ground_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from, u32 mask, be<f32>* dot);
s32 body_push_report();
void creature_ladder_fit(engine::Actor* c, engine::Vec4* p);
u32 creature_feet_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from, be<f32>* dot);
u32 creature_water_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from, f32 h, u32 unused, u32 keep);
u32 creature_climb_test(engine::Actor* c, engine::Vec4* p);
u32 creature_corner_test(engine::Actor* c, engine::Vec4* p, u32 side);
u32 wall_ray_pair(const engine::Vec4* pts, engine::CollHit* hits, u32* mats, u32 flags);
void walltest_nop();
u32 creature_cling_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from);
u32 creature_side_test(engine::Actor* c, engine::Vec4* p, engine::Vec4 from, u32 ledge, u32 back, u32 stop);
engine::Vec4* creature_ride(engine::Vec4* out, engine::Actor* c, engine::Vec4 v);
u32 creature_land_test(engine::PhysActor* c, engine::Vec4* p, engine::Vec4 from, u32 mask, be<f32>* dot);

}
