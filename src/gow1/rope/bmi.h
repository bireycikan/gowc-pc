#pragma once
#include "gow1/rope/creature.h"

namespace gowc::engine { struct C4Obj; }

namespace gowc::rope {

struct BmiTuning {
    be<f32> camera_target_weight;       // 0x00
    be<f32> camera_target_radius;       // 0x04
    be<f32> damage_per_vent_stage;      // 0x08
    be<f32> damage_per_armor_stage;     // 0x0c
    be<f32> no_armor_health_threshold;  // 0x10
    be<s16> moves[20];                  // 0x14
    be<f32> dists[9];                   // 0x3c
};
GOWC_SIZE(BmiTuning, 0x60);

enum : u32 {
    kBmiWalkForward, kBmiLeapBack, kBmiDodge, kBmiStaggerFirstTime, kBmiStagger, kBmiStunned, kBmiArmorStagger,
    kBmiArmorStunned, kBmiNoArmorStunned, kBmiPlatformStaggerFirstTime, kBmiPlatformStagger, kBmiPlatformStunned,
    kBmiPlatformArmorStagger, kBmiPlatformArmorStunned, kBmiPlatformNoArmorStunned, kBmiPlatformMount,
    kBmiPlatformDismount, kBmiVictory, kBmiPlatformVictory, kBmiRetreat,
};

enum : u32 {
    kBmiOnPlatform = 0x1,
    kBmiFirstStagger = 0x2,
    kBmiStageDone = 0x4,
    kBmiNoDodge = 0x8,
    kBmiFresh = 0x10,
};

struct Bmi : Creature {
    engine::Vec4 home;                  // 0x33c
    be<f32> damage;                     // 0x34c
    be<s32> stage;                      // 0x350
    be<s32> broken;                     // 0x354
    be<s32> pieces;                     // 0x358
    be<s32> _35c;                       // 0x35c
    be<s16> vent_joints[8];             // 0x360
    bep<engine::Instance> vents[8];     // 0x370
    be<s16> piece_joints[8];            // 0x390
    bep<engine::Instance> armor[8];     // 0x3a0
    be<u32> flags;                      // 0x3c0
    be<f32> move_timer;                 // 0x3c4
    bep<u8> camera_target;              // 0x3c8
    bep<engine::Obj> vent_sound;        // 0x3cc
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Bmi, home, 0x33c);
GOWC_OFFSET(Bmi, flags, 0x3c0);
GOWC_OFFSET(Bmi, vent_sound, 0x3cc);
#pragma clang diagnostic pop
GOWC_SIZE(Bmi, 0x3d0);

extern bep<mem::Pool> g_bmi_pool;
extern const engine::ActorFn k_bmi_vt[];

void bmi_sound_loop(Bmi* b, const char* name);
void bmi_vents_show(Bmi* b);
void bmi_sound_play(Bmi* b, const char* name);
u32 bmi_walking(Bmi* b);
void bmi_play_move(Bmi* b, s32 move);
void bmi_react(f32 wait, Bmi* b, s32 move);
void bmi_hurt_no_armor(f32 amount, Bmi* b);
void bmi_hurt_armor(Bmi* b);
void bmi_hurt_vents(Bmi* b);
void bmi_release_parts(Bmi* b);
void bmi_pool_destroy();
void bmi_pool_create();
void bmi_free(void* p);
void* bmi_alloc();
void bmi_destruct(Bmi* b);
void bmi_delete(Bmi* b);
u32 bmi_hurt(f32 amount, Bmi* b);
void bmi_construct(Bmi* b, engine::Obj* owner, vfs::TemplateInstance* t, u8* brain);
void bmi_pieces_update(Bmi* b);
void bmi_think(Bmi* b);
u32 bmi_update(Bmi* b, u32 arg);
extern bep<const char> g_bmi_camera_joint;
extern const bep<const char> g_bmi_armor_joints[8];
extern const bep<const char> g_bmi_armor_pieces[8];

void scr_bmi_no_dodge(engine::C4Obj* o);
void scr_bmi_no_dodge_release(engine::C4Obj* o);
void scr_bmi_on_platform(engine::C4Obj* o);
void scr_bmi_broken_pieces(engine::C4Obj* o);
void scr_bmi_turn_off_vents(engine::C4Obj* o);
void scr_glow_enemy_meter(engine::C4Obj* o);
void scr_glow_enemy_meter_release(engine::C4Obj* o);

}
