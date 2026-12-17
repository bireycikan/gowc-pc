#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct C4Obj; struct Obj; struct ObjClass; struct Vec4; struct Mat4; }

extern "C" gowc::u8 g_0050e8c8[0x40];

namespace gowc::magic {

extern bep<engine::Instance> g_medusa_head;   // 0x5620ec
extern be<s32> g_medusa_aimers;               // 0x5620f0
extern be<s32> g_medusa_users;                // 0x5620fc
extern be<u32> g_medusa_state_100;            // 0x562100
extern be<u32> g_medusa_head_kept;            // 0x562104
extern be<s16> g_medusa_turn_clip[2];         // 0x562108
extern be<u32> g_medusa_beam;                 // 0x56210c

struct MedusaCones;
extern MedusaCones g_medusa_cones;            // 0x562230
struct MedusaCones {
    be<s16> joint;               // 0x00
    u8 _02[2];
    be<u32> flash_pressed;       // 0x04
    u8 _08[4];                   // 0x08
    be<f32> gaze_cos;            // 0x0c
    be<f32> gaze_apex;           // 0x10
    be<f32> flash_cos;           // 0x14
    be<f32> flash_apex;          // 0x18
    be<u32> flashed;             // 0x1c
};
GOWC_SIZE(MedusaCones, 0x20);

struct MedusaHeadTuning {
    char head_name[0x18];        // 0x00
    char joint_name[0x18];       // 0x18
    be<s16> up_angle_degree;     // 0x30
    be<s16> down_angle_degree;   // 0x32
    be<f32> aim_speed;           // 0x34
    be<f32> flash_anim_pos;      // 0x38
    be<f32> anim_rate;           // 0x3c
};
GOWC_SIZE(MedusaHeadTuning, 0x40);
inline MedusaHeadTuning& medusa_head_tuning() { return *reinterpret_cast<MedusaHeadTuning*>(g_0050e8c8); }

struct EyeAttackSettings {
    u8 _00[0x14];                // 0x00
    be<f32> cone_degrees;        // 0x14
    be<f32> distance;            // 0x18
    be<f32> force_radius;        // 0x1c
    be<f32> lag;                 // 0x20
    be<f32> length;              // 0x24
    be<u16> freeze_factor;       // 0x28
    be<u16> player_freeze_move;  // 0x2a
    be<s16> end_move;            // 0x2c
    char effect_name[0x18];      // 0x2e
    char joint_name[0x18];       // 0x46
    u8 _5e[2];
};
GOWC_SIZE(EyeAttackSettings, 0x60);

struct EyeAttack {
    bep<EyeAttackSettings> settings;   // 0x00
    be<u32> beam;                      // 0x04
    u8 _08[0xc];                       // 0x08
    be<f32> cone_cos;                  // 0x14
    be<f32> _18;                       // 0x18
    be<s16> joint;                     // 0x1c
    be<s16> _1e;                       // 0x1e
};
GOWC_SIZE(EyeAttack, 0x20);

bool medusa_head_shown();                          // 0xec9c4
void medusa_aim_release(engine::C4Obj* o);         // 0xec9e4
void medusa_head_spawn();                          // 0xee450
void medusa_head_find_turn_clips();                // 0xee570
void medusa_head_play(const char* clip);           // 0xee60c
void scr_medusa_aim(engine::C4Obj* o);             // 0xee0fc
void scr_medusa_head(engine::C4Obj* o);            // 0xee6a8
void medusa_cones_init(void* actor);               // 0xeeab0

s32 gaze_sight_report();                           // 0xec8c4
u32 cone_test(f32 cos, f32 len, engine::Vec4 p, engine::Vec4 origin, engine::Vec4 dir);   // 0xefae8
s32 gaze_line_blocked(engine::Vec4 from, engine::Vec4 to);   // 0xed5e0
void eye_attack_free(void* p);                     // 0xec9f8
void gaze_pool_a_free(void* p);                    // 0xeca28
EyeAttack* eye_attack_alloc();                     // 0xeca58
void eye_attack_stop_beam(EyeAttack* ea);          // 0xecb50
void eye_attack_release(engine::C4Obj* o);         // 0xecbf8
engine::ObjClass* medusa_level();                  // 0xeccf8
void medusa_head_remove();                         // 0xecd74
void medusa_head_release(engine::C4Obj* o);        // 0xecdbc
void medusa_head_keep(u32 keep);                   // 0xece08
void player_clip_play(f32 weight, s32 clip);       // 0xece48
void medusa_turn_clips_reset();                    // 0xecf3c
void player_clip_set(f32 weight, f32 phase, s32 clip);   // 0xecf8c
void medusa_beam_drop(void* actor);                // 0xed0dc
void medusa_gaze_release(engine::C4Obj* o);        // 0xed6b8
void medusa_nuke_refused();                        // 0xedcc4
void medusa_beam_attach(void* actor);              // 0xedd50
void medusa_flash_effect(engine::Mat4 m);          // 0xede34
void scr_medusa_nuke(engine::C4Obj* o);            // 0xedf3c
void eye_attack_kill(engine::C4Obj* o);            // 0xed984
void scr_eye_beam_off(engine::C4Obj* o);           // 0xed9a0
void scr_eye_beam_on(engine::C4Obj* o);            // 0xeda70
void eye_attack_construct(EyeAttack* ea, void* creature, u32 ref);   // 0xeebc4
u32 eye_attack_update(EyeAttack* ea, void* creature);                // 0xf18ac
f32 medusa_aim_pitch();                            // 0xef6ac
void scr_medusa_aim_head(engine::C4Obj* o);        // 0xef8e0
void medusa_flash();                               // 0xf004c
void scr_medusa_flash(engine::C4Obj* o);           // 0xf0908
void medusa_gaze_update();                         // 0xf0a14
void scr_medusa_gaze(engine::C4Obj* o);            // 0xf14dc
void scr_explode_death(engine::C4Obj* o);          // 0xf22b0

}
