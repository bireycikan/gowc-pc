#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct C4Obj; struct Actor; struct CollHit; struct InstanceDef; struct Model; struct ObjClass; }

namespace gowc::foe {

struct CombatEvent {
    be<u32> hash;           // 0x00
    be<u16> arg_b;          // 0x04
    be<u16> arg_a;          // 0x06
    be<u16> start;          // 0x08
    be<u16> end;            // 0x0a
    be<s16> param;          // 0x0c
    s8 chance;              // 0x0e
    u8 action;              // 0x0f
    u8 condition;           // 0x10
    s8 difficulty;          // 0x11
    u8 flags;               // 0x12
    u8 _13;
};
GOWC_SIZE(CombatEvent, 0x14);

struct CombatLink {
    be<u32> flags;          // 0x00
    be<u16> start;          // 0x04
    be<s16> move;           // 0x06
    be<u16> end;            // 0x08
    be<u16> start_at;       // 0x0a
    be<s16> range_lo;       // 0x0c
    be<s16> range_hi;       // 0x0e
    be<s16> health_lo;      // 0x10
    be<s16> health_hi;      // 0x12
    be<s16> mode;           // 0x14
    be<s16> b;              // 0x16
    be<s16> a;              // 0x18
    be<s16> who;            // 0x1a
    s8 kind;                // 0x1c
    u8 _1d;                 // 0x1d
    u8 _1e[2];
    s8 x;                   // 0x20
    s8 difficulty;          // 0x21
};
GOWC_SIZE(CombatLink, 0x24);

struct CombatCtl {
    be<f32> _00[4];               // 0x00
    be<f32> _10[4];               // 0x10
    be<f32> _20, _24;             // 0x20
    be<u32> _28;                  // 0x28
    be<f32> _2c;                  // 0x2c
    be<f32> _30, _34;             // 0x30
    bep<u8> move_slot;            // 0x38
    bep<u8> combat_file;          // 0x3c
    bep<engine::InstanceDef> held_def;   // 0x40
    bep<const CombatEvent> event; // 0x44
    bep<engine::Actor> creature;  // 0x48
    bep<const CombatLink> playing;   // 0x4c
    be<s32> _50;                  // 0x50
    bep<u8> move;                 // 0x54
    be<s32> move_id;              // 0x58
    bep<u8> eval;                 // 0x5c
    be<u32> clip;                 // 0x60
    be<f32> _64;                  // 0x64
    be<u64> _68, _70;             // 0x68
    be<u64> fired;                // 0x78
    be<u32> target;               // 0x80
    be<u32> tie;                  // 0x84
    engine::ObjLink held;         // 0x88
    engine::ObjLink _90;          // 0x90
    be<s32> stamp;                // 0x98
    u8 _9c, _9d, _9e;             // 0x9c
    s8 slot;                      // 0x9f
    be<s32> _a0, _a4, _a8;        // 0xa0
    u8 _ac[0x1ac - 0xac];         // 0xac
    be<u32> flags;                // 0x1ac
    be<s32> _1b0;                 // 0x1b0
    be<f32> _1b4;                 // 0x1b4
    be<f32> _1b8;                 // 0x1b8
    be<f32> _1bc;                 // 0x1bc
    bep<u8> queue;                // 0x1c0
    u8 queue_size;                // 0x1c4
    u8 queue_head;                // 0x1c5
    u8 queue_tail;                // 0x1c6
    u8 _1c7;
    u8 _1c8[0x208 - 0x1c8];
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(CombatCtl, combat_file, 0x3c);
GOWC_OFFSET(CombatCtl, creature, 0x48);
GOWC_OFFSET(CombatCtl, eval, 0x5c);
GOWC_OFFSET(CombatCtl, fired, 0x78);
GOWC_OFFSET(CombatCtl, held, 0x88);
GOWC_OFFSET(CombatCtl, slot, 0x9f);
GOWC_OFFSET(CombatCtl, flags, 0x1ac);
GOWC_OFFSET(CombatCtl, queue, 0x1c0);
#pragma clang diagnostic pop
GOWC_SIZE(CombatCtl, 0x208);

struct CombatHitEvent {
    be<u16> push_ground[3]; // 0x00
    be<u16> push_air[3];    // 0x06
    be<u16> push_block[3];  // 0x0c
    be<u16> start;          // 0x12
    be<u16> end;            // 0x14
    be<s16> fx;             // 0x16
    s8 kind;                // 0x18
    s8 damage;              // 0x19
    u8 flags;               // 0x1a
    s8 block_reaction;      // 0x1b
    s8 reaction;            // 0x1c
    s8 death_reaction;      // 0x1d
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(CombatHitEvent, start, 0x12);
GOWC_OFFSET(CombatHitEvent, kind, 0x18);
GOWC_OFFSET(CombatHitEvent, death_reaction, 0x1d);
#pragma clang diagnostic pop

struct ClipQuery {
    be<u32> _00;                // 0x00
    be<u32> _04;
    engine::ObjLink ring;       // 0x08
    be<s32> clip;               // 0x10
    be<u32> count;              // 0x14
    be<u16> _18;                // 0x18
    u8 _1a[6];
};
GOWC_SIZE(ClipQuery, 0x20);

inline CombatCtl* combat_ctl(void* p) { return static_cast<CombatCtl*>(p); }

engine::Actor* combat_tied_creature(CombatCtl* c);
u32 combat_holds_event(CombatCtl* c, const CombatEvent* e);
void combat_events_update(CombatCtl* c);
void actor_add_164(f32 v, engine::Actor* a);
void actor_play_sound(engine::Actor* a, u32 hash);
void player_hit_count(void* player);

u32 combat_state_bits(engine::Actor* a);
u32 combat_link_matches(CombatCtl* c, const CombatLink* l, u32* score, s32 kind, u32 state, s32 x, s32 a,
                        s32 b, s32 y, s32 who);
const CombatLink* combat_pick_link(CombatCtl* c, s32 kind, s32 x, s32 a, s32 b, s32 y, s32 who);
void combat_queue_link(CombatCtl* c, const CombatLink* l, f32 t);
void combat_play_queued(CombatCtl* c);
u8* combat_move_find(u8* set, u32 id);
u8* combat_move_by_id(u8* combat_file, s32 id);
void combat_play_link(CombatCtl* c, const CombatLink* l);
void stance_find_clip(u8* stance, u32 hash, ClipQuery* q);
void clip_query_free(ClipQuery* q);
f32 combat_hit(CombatCtl* c, f32 amount, s32 a, s32 b, s32 who, engine::Vec4 push, s32 mask, s32 kind);

f32 combat_hit_by(CombatCtl* c, f32 damage, s32 a, s32 b, const be<u16>* impulses, engine::Vec4 line, s32 mask,
                  s32 kind);
void combat_react_now(CombatCtl* c, s32 a, s32 b);
void combat_refresh(CombatCtl* c);

void trail_obj_set_on(u8* o, u8 on);
void trail_on(u8* trail, s32 which);
void trail_off(u8* trail, s32 which);
void combat_trails(CombatCtl* c, s32 i, u32 on);
engine::Vec4* combat_facing(engine::Vec4* out, CombatCtl* c);
void combat_turn(CombatCtl* c);
void combat_face_focus(CombatCtl* c);
void combat_tie_align(CombatCtl* c);
void combat_tie_check(CombatCtl* c);
void combat_apply_blend(CombatCtl* c);
void combat_frame(CombatCtl* c);
// PC: the move's point as link windows test it, capped at last frame's forecast (issue #6)
f32 combat_seen_point(CombatCtl* c, f32 t);
// PC: last frame's forecast per controller (issue #6)
void combat_seen_set(const CombatCtl* c, u32 move, u32 eval, f32 point);

void anim_track_blend_xy(u8* ch, u8* track, f32 x, f32 y);
s32 anim_track_blend_line(u8* ch, u8* track, f32 a, f32 f, f32 g, s32 advanced);
s32 anim_track_blend_4way(u8* ch, u8* track, f32 a, f32 b, f32 f, f32 g, s32 advanced, s32 on);
s32 anim_track_blend_speed(u8* ch, u8* track, f32 a, f32 c, f32 f, f32 g, s32 advanced, be<s32>* picked);
s32 anim_channel_blend(u8* ch, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, u32 flags);
s32 anim_player_blend(u8* player, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, u32 flags);

void combat_event_script(CombatCtl* c, u32 hash, const CombatEvent* e, s32 param);
void combat_event_camera(CombatCtl* c, const CombatEvent* e);

void anim_channel_seek_clip(u8* ch, u32 idx, f32 t);
void anim_channel_clip_rate(u8* ch, u32 idx, f32 rate);
void anim_player_seek_clip(void* player, u32 idx, f32 t);
void anim_player_clip_rate(void* player, u32 idx, f32 rate);
void stance_seek(void* s, f32 frac);
void stance_rate(void* s, f32 rate);
void stance_fire_event(u8* s, u8* ev, s32 idx);
f32 stance_frame(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 t, void* stance, void* actor);

void plant_joint(f32 w, engine::Model* m, s32 j, engine::Vec4 pos, engine::Vec4 normal);

void* creature_find_in_set(u8* entry, engine::ObjClass* set);
void creature_material_sound(engine::Actor* a, u32 hash, s32 kind);
void creature_joint_fx(engine::Actor* a, s32 joint, s32 kind);
void creature_joint_fx_hash(engine::Actor* a, u32 joint_hash, s32 kind);
void creature_ride_fx(engine::Actor* a, u32 joint_hash);
void creature_named_sound(engine::Actor* a);
void creature_land_fx(u8* entry, engine::Actor* a, engine::ObjClass* set, engine::Vec4 pos, engine::Vec4 up);
void* creature_mfx_sound(u8* entry, engine::ObjClass* set, void* body);
u32* creature_mfx_effect(u32* out, u8* entry, engine::Vec4 pos, engine::Vec4 up, engine::ObjClass* set,
                         engine::Instance* parent, s32 joint);
void stance_event_sound(u8* s, u8* ev, const char* name, s32 n);
void stance_event_script(u8* s, u8* ev);

const CombatHitEvent* combat_hit_event(CombatCtl* c, u32 victim, s32 kind);
void combat_note_hit(CombatCtl* c, u32 victim, const CombatHitEvent* e);
void combat_count_blocked(CombatCtl* c);
void combat_count_hit(CombatCtl* c);
void combat_count_kill(CombatCtl* c);
f32 combat_damage_scale(CombatCtl* c);
engine::Vec4* combat_push(engine::Vec4* out, CombatCtl* c, engine::Vec4 line, const be<u16>* push);
void combat_push_apply(CombatCtl* c, engine::Vec4 line, const be<u16>* push);
u32 combat_deal_hit(s32 kind, engine::Instance* attacker, CombatCtl* actl, u16 attacker_joint,
                    engine::Instance* victim, engine::Actor* vactor, CombatCtl* vctl, u32 material,
                    u16 victim_joint, engine::CollHit* hit, const CombatHitEvent* e);
void combat_react(CombatCtl* c, u32 flags, s32 a, s32 b, s32 y, const CombatHitEvent* e, engine::Vec4 line);
s32 combat_try_block(CombatCtl* c, engine::Instance* attacker, u16 move_id, u16 x);
s32 combat_contact(engine::Instance* victim, u32 material, u16 joint, engine::Instance* attacker, s32 kind,
                   u16 attacker_joint, engine::CollHit* hit);
s32 combat_collision_report();
void mfx_camera_shake(u8* entry);
void mfx_contact_effect(f32 rate, u8* entry, engine::Vec4 pos, engine::Vec4 up, engine::ObjClass* set,
                        engine::Instance* parent, s32 joint);
void mfx_blood(u8* entry, u32 handle, s16 joint, engine::Vec4 normal, engine::Vec4 at);

engine::Actor* combat_target(CombatCtl* c);
s32 combat_target_param(CombatCtl* c);
s32 combat_target_health(CombatCtl* c);
s32 combat_target_mode(CombatCtl* c);
u32 combat_link_allowed(CombatCtl* c, const CombatLink* l, u8* pad);
void combat_choose(f32 point, CombatCtl* c, u32 pad);

void combat_ctl_free(CombatCtl* c);
void combat_file_set_free(void* inst);
void combat_file_free(void* inst);
void combat_ctl_pool_destroy();
void combat_cmd_add(CombatCtl* c, engine::C4Obj* cmd);
f32 combat_move_damage(CombatCtl* c, s32 kind);
engine::C4Obj* combat_cmd_find_like(CombatCtl* c, engine::C4Obj* cmd, u32 flags);
void combat_cmd_remove(CombatCtl* c, engine::C4Obj* cmd);
void combat_ctl_destruct(CombatCtl* c);

void scr_sound_release(engine::C4Obj* o);
void scr_no_player_bars_release(engine::C4Obj* o);
void scr_no_shadow_release(engine::C4Obj* o);
void scr_no_shadow(engine::C4Obj* o);
void scr_sound(engine::C4Obj* o);
void scr_no_player_bars(engine::C4Obj* o);
void aim_blend(f32 left, f32 right, engine::C4Obj* o);
void scr_right_aim(engine::C4Obj* o);
void scr_left_aim(engine::C4Obj* o);
void scr_left_right_aim(engine::C4Obj* o);

}

namespace gowc::engine {
void c26_obj_set_pitch(void* o, s32 v);
void c26_obj_set_switch(void* o, u32 i, s32 v);
struct ObjClass;
ObjClass* actor_ground_set(u8* a);
}
