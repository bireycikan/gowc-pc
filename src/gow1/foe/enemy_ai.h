#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

namespace gowc::rope { struct Creature; }
namespace gowc::behavior { struct BehaviorType; }
namespace gowc::vfs { struct TemplateInstance; }
namespace gowc::foe { struct CombatCtl; }

namespace gowc::foe {

struct Ai1Tweaks {
    u8 _hdr[0x14];                  // 0x00
    bep<vfs::TemplateInstance> soldier;   // 0x14
    bep<u8> dtree;                  // 0x18
    be<u16> inside_square_time;     // 0x1c
    be<u16> force_action_time;      // 0x1e
    be<u16> pass_force_act_time;    // 0x20
    be<s16> block_mod;              // 0x22
    be<s32> soldier_ref;            // 0x24
    be<s32> hit_points;             // 0x28
    be<s32> max_hit_points;         // 0x2c
    be<f32> damage_mult;            // 0x30
    be<u32> abilities;              // 0x34
    be<s32> dtree_ref;              // 0x38
    be<u32> auto_smash_time;        // 0x3c
    be<s16> ai_mode;                // 0x40
    u8 _42[2];
    be<f32> alert_radius;           // 0x44
    be<f32> visual_radius;          // 0x48
    be<f32> visual_degree;          // 0x4c
    be<f32> flight_height;          // 0x50
    be<f32> cull_radius;            // 0x54
    be<f32> scale_range;            // 0x58
    be<f32> scale_center;           // 0x5c
    be<f32> wander_speed;           // 0x60
    be<f32> chase_speed;            // 0x64
    be<f32> projectile_block;       // 0x68
    be<f32> block;                  // 0x6c
    be<f32> prox_radius;            // 0x70
    be<f32> safe_zone_radius;       // 0x74
    be<f32> family_distract_time;   // 0x78
    be<u32> stamp;                  // 0x7c
    be<u32> flags;                  // 0x80
    be<u16> pause_time;             // 0x84
    be<u16> anticipate_jump_time;   // 0x86
    be<s16> first_contact_move;     // 0x88
    be<s16> search_move;            // 0x8a
    be<s16> timed_retaliate_move;   // 0x8c
    be<s16> world_idle_move;        // 0x8e
    be<u16> fight_radius;           // 0x90
    be<u16> second_fight_radius;    // 0x92
    u8 toward_mult;                 // 0x94
    u8 away_mult;                   // 0x95
    u8 frames_till_lost;            // 0x96
    s8 health_meter_idx;            // 0x97
    be<s16> id;                     // 0x98
    be<s16> level;                  // 0x9a
    be<s16> circle_threshold[6];    // 0x9c
    be<f32> circle_scale;           // 0xa8
    be<f32> circle_offset[3];       // 0xac
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Ai1Tweaks, ai_mode, 0x40);
GOWC_OFFSET(Ai1Tweaks, flags, 0x80);
GOWC_OFFSET(Ai1Tweaks, health_meter_idx, 0x97);
#pragma clang diagnostic pop
GOWC_SIZE(Ai1Tweaks, 0xb8);

constexpr s16 kAiModeHunt = 0, kAiModeIdle = 1, kAiModeStatic = 2, kAiMode3 = 3, kAiMode4 = 4, kAiModeNone = 5;

struct PatrolSite {
    be<f32> center[3];      // 0x00
    be<f32> radius;         // 0x0c
    bep<u8> path;           // 0x10
    be<s32> width_field;    // 0x14
};
GOWC_SIZE(PatrolSite, 0x18);

struct EnemyAi {
    bep<const void> vt;             // 0x00
    bep<rope::Creature> creature;   // 0x04
    bep<const void> brain_vt;       // 0x08
    be<f32> _0c, _10, _14, _18;     // 0x0c
    be<u32> _1c;                    // 0x1c
    bep<Ai1Tweaks> tweaks;          // 0x20
    bep<u8> dtree;                  // 0x24
    bep<u8> dt_choice;              // 0x28
    bep<PatrolSite> site;           // 0x2c
    be<u32> target;                 // 0x30
    be<u32> team;                   // 0x34
    bep<u8> _38;                    // 0x38
    be<s32> _3c;                    // 0x3c
    be<s32> _40;                    // 0x40
    be<u32> flags;                  // 0x44
    be<f32> _48;                    // 0x48
    be<f32> _4c;                    // 0x4c
    be<f32> goal[3];                // 0x50
    be<f32> _5c;                    // 0x5c
    be<f32> projectile_block;       // 0x60
    be<f32> block;                  // 0x64
    be<u16> _68;                    // 0x68
    be<u16> _6a;                    // 0x6a
    be<u16> _6c;                    // 0x6c
    be<u16> mode;                   // 0x6e
    be<u16> _70;                    // 0x70
    be<u16> _72;                    // 0x72
    be<u16> _74;                    // 0x74
    be<u16> _76;                    // 0x76
    be<s16> _78;                    // 0x78
    be<s16> patrol_num;             // 0x7a
    be<s16> site_num;               // 0x7c
    u8 _7e;                         // 0x7e
    u8 _7f;                         // 0x7f
    u8 _80;                         // 0x80
    u8 _81;                         // 0x81
    u8 _82;                         // 0x82
    u8 _83;                         // 0x83
    u8 grid_cell;                   // 0x84
    u8 slot;                        // 0x85
    u8 _86;                         // 0x86
    u8 _87;
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(EnemyAi, tweaks, 0x20);
GOWC_OFFSET(EnemyAi, goal, 0x50);
GOWC_OFFSET(EnemyAi, mode, 0x6e);
GOWC_OFFSET(EnemyAi, site_num, 0x7c);
GOWC_OFFSET(EnemyAi, grid_cell, 0x84);
#pragma clang diagnostic pop
GOWC_SIZE(EnemyAi, 0x88);

void enemy_ai_construct(EnemyAi* a);                       // 0x3bbc4
void enemy_ai_destruct(EnemyAi* a);                        // 0x3fe60
void enemy_ai_init(EnemyAi* a, engine::Obj* owner, s32 site, s32 ai1_ref, s16 stance_a0);   // 0x3ef60
void enemy_ai_set_team(EnemyAi* a);                        // 0x3edfc
void enemy_ai_set_target(EnemyAi* a, u32 handle);          // 0x3e7c8
void enemy_ai_set_site(EnemyAi* a, s32 site);              // 0x3d950
void enemy_ai_reroll(EnemyAi* a);                          // 0x3ae14
void enemy_ai_wander(EnemyAi* a);                          // 0x3ae50
void enemy_ai_set_group(EnemyAi* a, u8* group);            // 0x3ada8
void enemy_ai_hit_move(EnemyAi* a, s32 move, s32 stop);    // 0x3b0e4
void enemy_ai_take_damage(EnemyAi* a, s32 amount);         // 0x3b198
void enemy_ai_family_timer(EnemyAi* a);                    // 0x3b2cc
void enemy_ai_head_to(EnemyAi* a, engine::Vec4 p);         // 0x3bb54
void enemy_ai_resume(EnemyAi* a);                          // 0x3b5b8
void enemy_ai_release(EnemyAi* a, u32 keep);               // 0x3ab28
void enemy_ai_stand(EnemyAi* a);                           // 0x3b5e0
u8* enemy_ai_group(EnemyAi* a);                            // 0x39dc8
void enemy_ai_gone(EnemyAi* a);                            // 0x3b4c0
void enemy_ai_stop_move(EnemyAi* a);                       // 0x3a854
s32 enemy_ai_can_fight(EnemyAi* a, u8* foe);               // 0x3a200
void enemy_ai_snap_home(EnemyAi* a);                       // 0x3c6f0
void enemy_ai_destroy(EnemyAi* a);                         // 0x3fb6c
void enemy_ai_health_meter_off(EnemyAi* a);
void enemy_ai_think(EnemyAi* a);                           // 0x4503c
void enemy_ai_patrol_off(EnemyAi* a, u32 resume);          // 0x40d90
void enemy_ai_patrol_from(EnemyAi* a, s16 num);            // 0x4090c
void enemy_ai_first_contact(EnemyAi* a);                   // 0x3f400
u16 site_nearest(f32 width, PatrolSite* s, engine::Vec4 p);   // 0x45c98
void enemy_ai_post_411(EnemyAi* a);                        // 0x3a9b8
void enemy_ai_go_point(EnemyAi* a, u16 point, u16 next);   // 0x40b88
void enemy_ai_distract_tick(EnemyAi* a);                   // 0x3aa0c
void enemy_ai_steer(EnemyAi* a, engine::Vec4 move, engine::Vec4 look, engine::Vec4 face);   // 0x4049c

s32 enemy_ai_stuck(EnemyAi* a, engine::Vec4 pos, engine::Vec4 goal);              // 0x39c0c
void enemy_ai_jump_after(f32 after, EnemyAi* a);                                   // 0x39ef4
s32 enemy_ai_hit_wait_done(EnemyAi* a);                                            // 0x3a0d8
s32 enemy_ai_can_reach(EnemyAi* a, u8* foe);                                       // 0x3a2fc
s32 enemy_ai_report_soft();                                                        // 0x3a3dc
engine::Vec4* enemy_ai_goal_point(engine::Vec4* out, EnemyAi* a);                  // 0x3a7c4
s32 enemy_ai_path_slot(EnemyAi* a, u16 from, u16 to);                              // 0x3ac98
void enemy_ai_toward(EnemyAi* a, engine::Vec4 t, f32* dist, engine::Vec4* raw, engine::Vec4* dir,
                     engine::Vec4* pos);                                           // 0x40140
s32 enemy_ai_steer_to(EnemyAi* a, engine::Vec4 p, engine::Vec4* move, engine::Vec4* look, s32 brake);   // 0x425b8
s32 enemy_ai_path_step(EnemyAi* a, engine::Vec4* move, engine::Vec4* look, u16 target);                 // 0x43a70
void enemy_ai_walk_path(EnemyAi* a);                                               // 0x434cc
void enemy_ai_patrol_step(EnemyAi* a);                                             // 0x42fc8
void enemy_ai_steer_surface(EnemyAi* a, engine::Vec4* move, engine::Vec4* look, engine::Vec4 goal,
                            engine::Vec4 pos);                                     // 0x4377c

void enemy_ai_fight_square(f32 dist, EnemyAi* a, u8* foe);                         // 0x3c898
s32 enemy_ai_target_far(EnemyAi* a);                                               // 0x3d7c8
void enemy_ai_grid_place(EnemyAi* a);                                              // 0x3ce3c
s32 enemy_ai_can_act(EnemyAi* a);                                                  // 0x3aea0
s32 enemy_ai_act(EnemyAi* a);                                                      // 0x3dd2c
void enemy_ai_grid_clock(f32 radius, f32 len, EnemyAi* a, u8* grid, engine::Vec4 pos);   // 0x3e220
s32 enemy_ai_toward_site(EnemyAi* a, engine::Vec4* move, engine::Vec4* look, engine::Vec4 p);   // 0x44418
void enemy_ai_grid_step(f32 radius, EnemyAi* a, u8* grid, engine::Vec4* move, engine::Vec4* look,
                        engine::Vec4 pos);                                         // 0x444ac
void enemy_ai_fight_step(EnemyAi* a, u8* foe);                                     // 0x4498c
s32 enemy_ai_block(EnemyAi* a, u32 who, s16 move, s16 ctx);                        // 0x3bf1c
s32 enemy_ai_away_tick(EnemyAi* a);                                                // 0x3b808

s32 enemy_ai_report_seen();                                                        // 0x3bd08
void enemy_ai_look(EnemyAi* a, u8* foe, u16 mode);                                 // 0x40e7c
void enemy_ai_look_grid(EnemyAi* a, u8* foe, u16 mode);                            // 0x41758
void enemy_ai_debug_mark(f32 height, engine::Vec4 p);                              // 0x3ccdc

void enemy_path_find(f32 width, PatrolSite* s, u16 from, u16 to, be<u16>* out);   // 0x466f8
void patrol_site_destruct(PatrolSite* s);                                          // 0x45b94
u16 enemy_path_next(f32 width, PatrolSite* s, u16 from, u16 to);                  // 0x46830

void* enemy1_create(behavior::BehaviorType* t);            // 0xdf5c0

}
