#pragma once
#include "gow1/core/behavior_types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/orb/effect_handle.h"

namespace gowc::engine {
struct Actor;
}
namespace gowc::rope {
struct Creature;
}

namespace gowc::game {

struct WatchedXform {
    bep<const void> vt;           // 0x00
    engine::Mat4 m;               // 0x04
    be<u32> _44;                  // 0x44
    be<u32> flags;                // 0x48
    be<u32> _4c, _50;             // 0x4c
    be<u32> cells[4];             // 0x54
    be<u32> hidden[4];            // 0x64
    be<u32> stamp;                // 0x74
};
GOWC_SIZE(WatchedXform, 0x78);
void watched_xform_construct(WatchedXform* w);   // 0xd97b8
s32 grid_column_of(const WatchedXform* w, engine::Vec4 p);          // 0xda0a4
s32 grid_row_of(const WatchedXform* w, engine::Vec4 p);             // 0xda15c
void actor_grid_mark(engine::Actor* a, WatchedXform* w);            // 0x60a8c
void actor_minigame_tick(engine::Actor* a);                         // 0x60248
u8* ai_brain_alloc(u32 size);                     // 0xd4eb0
void ai_brain_construct(u8* brain);              // 0xd497c
void watched_xform_register(WatchedXform* w);    // 0xd8dd4
void watched_xform_unregister(WatchedXform* w);  // 0xd8df4

struct HeroBubbles {
    bep<engine::Instance> fx;     // 0x00
    bep<engine::Obj> emitter;     // 0x04
    be<s32> joints[6];            // 0x08
    be<f32> _20;                  // 0x20
    bep<rope::Creature> creature; // 0x24
    be<u32> _28;                  // 0x28
};
GOWC_SIZE(HeroBubbles, 0x2c);
struct HeroRipples {
    bep<engine::Instance> fx;     // 0x00
    bep<engine::Obj> emitter;     // 0x04
    bep<rope::Creature> creature; // 0x08
    be<s32> pelvis;               // 0x0c
    be<u32> _10;                  // 0x10
    u8 _14[8];
};
GOWC_SIZE(HeroRipples, 0x1c);

struct PlayerBrain {
    bep<const void> vt;           // 0x00
    be<u32> _04;                  // 0x04
    be<u32> _08[4];               // 0x08
    be<u32> _18;                  // 0x18
    be<u32> _1c;                  // 0x1c
    bep<struct HeroBubbles> bubbles;   // 0x20
    bep<struct HeroRipples> ripples;   // 0x24
    be<f32> _28, _2c;             // 0x28
    bep<engine::Obj> node;        // 0x30
    be<u32> _34;                  // 0x34
};
GOWC_SIZE(PlayerBrain, 0x38);

struct PlayerCtl {
    bep<const void> vt;           // 0x000
    bep<rope::Creature> creature; // 0x004
    bep<void> joints;             // 0x008
    be<u32> _0c;                  // 0x00c
    u8 _10[0x60];                 // 0x010
    be<u16> head_joint;           // 0x070
    be<u16> _72;                  // 0x072
    bep<engine::Obj> body;        // 0x074
    be<u32> _78, _7c;             // 0x078
    bep<engine::Instance> target; // 0x080
    be<u32> target_off;           // 0x084
    be<u32> _88;                  // 0x088
    u8 _8c[0x0c];                 // 0x08c
    WatchedXform xform;           // 0x098
    orb::BoneWeights bones;       // 0x110
    u8 _1b0[0x14];                // 0x1b0
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(PlayerCtl, head_joint, 0x70);
GOWC_OFFSET(PlayerCtl, xform, 0x98);
GOWC_OFFSET(PlayerCtl, bones, 0x110);
#pragma clang diagnostic pop
GOWC_SIZE(PlayerCtl, 0x1c4);

struct PlayerMoveState : engine::HfsmState {
    be<u32> _04;                  // 0x04
    be<s32> _08;                  // 0x08
    be<s32> _0c;                  // 0x0c
    bep<engine::HfsmState> parent;   // 0x10
};
GOWC_SIZE(PlayerMoveState, 0x14);

struct PlayerIdleState : engine::HfsmState {
    be<u32> _04;                  // 0x04
    bep<engine::HfsmState> parent;   // 0x08
};
struct PlayerState1ec : engine::HfsmState {
    be<u32> _04;
    bep<engine::HfsmState> parent;   // 0x08
};

struct Player : engine::Behaviour {
    PlayerCtl ctl;                   // 0x004
    engine::HfsmState root;          // 0x1c8
    PlayerMoveState move;            // 0x1cc
    PlayerIdleState idle;            // 0x1e0
    PlayerState1ec s1ec;             // 0x1ec
    engine::HfsmChildState s1f8;     // 0x1f8
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Player, root, 0x1c8);
GOWC_OFFSET(Player, idle, 0x1e0);
GOWC_OFFSET(Player, s1f8, 0x1f8);
#pragma clang diagnostic pop
GOWC_SIZE(Player, 0x200);

void player_bind(PlayerCtl* p, engine::Obj* owner);   // 0x7b2c8
void player_ctl_construct(PlayerCtl* p);              // 0x751b0
void* player_create(behavior::BehaviorType* t);       // 0xe03d0
u32 player_item_level(PlayerCtl* p, u32 item);        // 0x716b0
void player_items_frame(PlayerCtl* p);              // 0x7a958
bool player_magic_level_up(PlayerCtl* p);          // 0x7174c
void player_item_add(PlayerCtl* p, u32 stat, s32 count, s32 b);   // 0x7346c
bool player_all_upgraded(PlayerCtl* p);              // 0x71790
s32 game_var0();                                      // 0x3999c
u8* player_block_at(u32 off);
void player_control_tween(u8* js, f32 blend, const engine::Mat4* turn);   // 0x7b76c

void player_frame(PlayerCtl* p, u32 arg);            // 0x7a3a4
void player_levels_refresh(PlayerCtl* p);            // 0x765b0
void player_stick_shake(PlayerCtl* p);               // 0x7222c
void player_hint(PlayerCtl* p, u32 n);               // 0x72670
void player_hint_10(PlayerCtl* p);                   // 0x72764
void player_magic_pick(PlayerCtl* p, u32 m);         // 0x728c8
void player_magic_select(PlayerCtl* p);              // 0x7299c
void player_hit_counter(PlayerCtl* p);                // 0x72c20
void player_berserk_blade(PlayerCtl* p);              // 0x784d0
void player_hud(PlayerCtl* p);                       // 0x76928
void player_rage_frame(PlayerCtl* p);                // 0x77f08
void player_context_prompt(PlayerCtl* p);            // 0x72370
void player_rage_set(PlayerCtl* p, u32 on);          // 0x77c6c
void player_rage_add(PlayerCtl* p, f32 v);           // 0x72168
s32 player_bar_changed(PlayerCtl* p);                // 0x72148
void player_set_orbs(PlayerCtl* p, s32 n);            // 0x727a4
void player_give_orbs(PlayerCtl* p, s32 n, s32 msg);  // 0x72874
void player_targets(PlayerCtl* p);                   // 0x797cc
void player_commands(PlayerCtl* p);                   // 0x73a8c
void player_low_health(PlayerCtl* p);                 // 0x72a74
void player_grid_place(PlayerCtl* p);                // 0x7a094

void controls_lock_set(s32 which, s32 on);   // 0x39a5c
void cam_controls_hold(s32 frames);          // 0x519d0

}
