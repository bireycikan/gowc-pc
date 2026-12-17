#include <cmath>
#include <cstring>

#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/script_types.h"
#include "gow2/game/c4_handle2.h"

namespace gowc::engine { struct C4Obj; }
namespace gowc::game {
void scr_wind_throw2(engine::C4Obj* co);   // 0x144b40
void scr_pegasus_flight_c9(engine::C4Obj* co);    // 0x1206d4
void scr_pegasus_lock_on_c9(engine::C4Obj* co);   // 0x1207d0
void scr_mount_pegasus_c9(engine::C4Obj* co);     // 0x1208e4
void scr_medusa_head_bomb_c10(engine::C4Obj* co);    // 0x119e3c
void scr_medusa_head_flash_c10(engine::C4Obj* co);   // 0x11bd48
void scr_eye_beam_c10(engine::C4Obj* co);            // 0x119cd0
void scr_medusa_head_chrg_evts_c10(engine::C4Obj* co);   // 0x119f60
void scr_electric_core_c10(engine::C4Obj* co);           // 0x10aad4
void scr_medusa_head_beam_c10(engine::C4Obj* co);    // 0x11c8c0
void scr_olympus_bolt_c10(engine::C4Obj* co);        // 0x11e720
void scr_sub_track_c9(engine::C4Obj* co);         // 0x1073dc
void scr_hammer_souls_c9(engine::C4Obj* co);   // 0x11129c
void scr_air_current_first_run2(engine::C4Obj* o);   // 0x3b4340
void scr_hermes_beam_first_run2(engine::C4Obj* o);   // 0x3b5f48
}

namespace gowc::engine {
struct C4Obj;
void level_collide_pairs2(ObjClass* level);   // 0x23053c
}
namespace gowc::game {
void rumble_handle_release2(u8* o);   // 0x3a665c
void scr_grapple_point_first_run2(u8* o);   // 0x3b5da4
void scr_grapple_point_run2(u8* o);         // 0x3b5d98
void scr_projectile_mode_on2(engine::C4Obj* co);   // 0x120bb4
void scr_pegasus_off_track2(engine::C4Obj* co);    // 0x120b2c
void scr_pegasus_confuse_enemy2(engine::C4Obj* co);   // 0x11fd04
void scr_pegasus_boost_cancel2(engine::C4Obj* co);    // 0x11fd9c
void scr_peg_turn_off_travelers2(engine::C4Obj* co);  // 0x11fddc
void scr_pegasus_wind_off2(engine::C4Obj* co);        // 0x11fe1c
void scr_vis_pegasus_off2(engine::C4Obj* co);         // 0x11fe58
void scr_pegasus_end_only2(engine::C4Obj* co);        // 0x11feb0
void scr_concussion2(engine::C4Obj* o);   // 0x105180
void scr_grow_timer2(engine::C4Obj* o);   // 0x101a04
void scr_god_mode_combo_blast2(engine::C4Obj* o);   // 0x10e0fc
void scr_olympus_orbs2(engine::C4Obj* o);   // 0x11e87c
void scr_olympus_sphere2(engine::C4Obj* o);   // 0x11ec84
void scr_hermes_line_of_sight2(engine::C4Obj* o);   // 0x112d78
void scr_hermes_amulet2(engine::C4Obj* o);   // 0x113bc8
void scr_hermes_enable2(engine::C4Obj* o);   // 0x113cd0
void scr_switch_nav_banks2(engine::C4Obj* o);   // 0x12d900
void scr_explode_death2(engine::C4Obj* o);   // 0x11e3a8
void scr_seek_site2(engine::C4Obj* co);          // 0x1348a4
void scr_cancel_seek_site2(engine::C4Obj* co);   // 0x1347e0
void scr_sound2(engine::C4Obj* o);   // 0xf1088
void scr_no_shadow2(engine::C4Obj* o);   // 0xf0d40
void scr_no_player_jumping2(engine::C4Obj* o);   // 0xf0c4c
void scr_no_player_bars2(engine::C4Obj* o);   // 0xf1260
void scr_aim_left_right2(engine::C4Obj* o);   // 0xf05b8
void scr_aim_down_up2(engine::C4Obj* o);   // 0xf06cc
void scr_delay_targeting2(engine::C4Obj* o);   // 0xf0fec
void scr_send_break_event2(engine::C4Obj* o);   // 0x12e2a4
void scr_icarus_wings_visual2(engine::C4Obj* o);   // 0x114fe4
void scr_ignore_hit_response2(engine::C4Obj* o);   // 0x134c20
void scr_cancel_seek_ai2(engine::C4Obj* o);   // 0x134d5c
void scr_retarget_ai2(engine::C4Obj* o);   // 0x134e68
void scr_seek_ai2(engine::C4Obj* o);   // 0x134fec
void scr_seek_target2(engine::C4Obj* o);   // 0x1349a0
void scr_clear_radius2(engine::C4Obj* co);     // 0x103104
void scr_repeat_press2(engine::C4Obj* co);     // 0x11d3cc
void scr_timed_press2(engine::C4Obj* co);      // 0x11d8f8
void scr_kamikaze2(engine::C4Obj* co);         // 0x123054
void scr_sonic_scream2(engine::C4Obj* co);     // 0x13dc20
void scr_pegasus_force_hero2(engine::C4Obj* co);   // 0x121ad8
void scr_pegasus_traveler2(engine::C4Obj* co);      // 0x125118
void scr_peg_ai_no_accel2(engine::C4Obj* co);       // 0x1202d4
void scr_pegasus_exit_lock_on2(engine::C4Obj* co);  // 0x120614
void scr_stop_pegasus2(engine::C4Obj* co);          // 0x120af8
void scr_medusa_head_evts2(engine::C4Obj* s);     // 0x11a1f0
void scr_wind_show_bow2(engine::C4Obj* co);       // 0x143528
void scr_fade2(engine::C4Obj* co);             // 0xfdf34
void scr_teleport2(engine::C4Obj* co);   // 0xfdc38
void scr_enter_flight2(engine::C4Obj* co);   // 0xfdea8
void scr_set_flight_height2(engine::C4Obj* co);   // 0xfde28
void scr_un_freeze2(engine::C4Obj* co);           // 0x13fdf8
void scr_exit_flight2(engine::C4Obj* co);   // 0xfdb98
void scr_fleece_is_active2(engine::C4Obj* co);   // 0xf11a4
void scr_allow_off_screen2(engine::C4Obj* co);   // 0x120350
void scr_play_replace2(engine::C4Obj* co);   // 0xf0ab4
void scr_reset_hud2(engine::C4Obj* co);   // 0x11cd10
void scr_clear_velocity2(engine::C4Obj* co);   // 0xf0710
void scr_trig_cust_if_tar_lost2(engine::C4Obj* co);   // 0xf0704
void scr_detach_from_wall2(engine::C4Obj* co);   // 0xf0820
void scr_detach_from_ceiling2(engine::C4Obj* co);   // 0xf0a10
void scr_detach_from_grapple2(engine::C4Obj* co);   // 0xf096c
void scr_detach_from_rope2(engine::C4Obj* co);   // 0xf08c4
void scr_spawn2(engine::C4Obj* co);            // 0x13e430
}

extern "C" {
extern gowc::u8 g_0058bad0[0x48];
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_0054ed0c[0x20];
extern gowc::be<gowc::f32> g_0056bafc[3];
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::be<gowc::f32> g_0056baf8;
extern gowc::u8 g_0058da44[0x3c];
extern gowc::be<gowc::u32> g_006b9ce8;
#define TM_RUN(a) void fn_##a(gowc::engine::C4Obj*);
TM_RUN(000f1088) TM_RUN(000f0d40) TM_RUN(000f0c4c)
TM_RUN(000f1260) TM_RUN(000f0fec)

#undef TM_RUN
}

extern "C" {

void scr_hermes_beam_run2(gowc::engine::C4Obj*);
}

namespace gowc::game {
void frame_register_current(const char* name, void* value);   // 0x2500cc
void play_fx_run2(engine::C4Obj* co);                         // 0x12e688
void scr_seek_rider2(engine::C4Obj* co);                      // 0x130ca0
void scr_seek_mount2(engine::C4Obj* co);                      // 0x131100
void scr_attach_to_mount2(engine::C4Obj* co);                 // 0x1305cc
void scr_follow_player2(engine::C4Obj* co);                   // 0x13d6e4
void scr_kill_rider2(engine::C4Obj* co);                     // 0x12fe7c
void scr_detach_rider_c11(engine::C4Obj* co);                // 0x130688
void scr_turn_to_rock2(engine::C4Obj* co);                    // 0x1401d4
void scr_wind_gust_playback2(engine::C4Obj* co);              // 0x1444b8
void scr_wind_blow_hit2(engine::C4Obj* co);                   // 0x1432b0
void scr_wind_charge2(engine::C4Obj* co);                     // 0x1440fc
void scr_wind_trigger2(engine::C4Obj* co);                    // 0x1445f8
void scr_lightning2(engine::C4Obj* co);                        // 0x11728c
void scr_medusa_head_nuke2(engine::C4Obj* co);                // 0x11ca0c
void scr_medusa_head_update2(engine::C4Obj* co);              // 0x11928c
void scr_medusa_head_show2(engine::C4Obj* co);                // 0x118cb8
void scr_force_attachment_run2(engine::C4Obj* co);            // 0x13fbfc
void scr_enable_sub_weapon_run2(engine::C4Obj* co);           // 0x13f8b4
void scr_disable_sub_weapon_run2(engine::C4Obj* co);          // 0x13fadc
void scr_sub_weapon_toggle_run2(engine::C4Obj* co);           // 0x13fa3c
void scr_hide_sub_weapon_run2(engine::C4Obj* co);             // 0x13f90c
void scr_dismount_pegasus2(engine::C4Obj* co);                // 0x12baac
void scr_pegasus_boost2(engine::C4Obj* co);                   // 0x120490
void scr_pegasus_lock_on_clear2(engine::C4Obj* co);           // 0x11fd44
void magic_instances_set2(u32 on);   // 0x10f314
// @gow2 0010f3e4
void scr_golden_activate2(engine::C4Obj*) { magic_instances_set2(1); }
void scr_bone_shotgun2(engine::C4Obj* s);                    // 0xfcd40
void scr_bone_poison_inject2(engine::C4Obj* s);              // 0xfd2c4
void scr_pegasus_ram2(engine::C4Obj* co);                     // 0x1203e4
void scr_first_time_msg2(engine::C4Obj* co);                  // 0x12faf4
void scr_flash_sprite2(engine::C4Obj* co);                    // 0x12fc24
void scr_suck_player_orbs2(engine::C4Obj* co);                // 0xf0e7c
void scr_commend2(engine::C4Obj* co);                         // 0x12fbc4
void scr_add_pickup2(engine::C4Obj* co);                      // 0x12fb64
void scr_update_reticle2(engine::C4Obj* co);                  // 0x12fabc
void scr_earth_trigger2(engine::C4Obj* s);                     // 0x1097e4
void scr_earth_rock_trigger2(engine::C4Obj* s);                // 0x109970
void scr_earth_rain2(engine::C4Obj* s);                        // 0x109dd8
void scr_earth_stomp2(engine::C4Obj* s);                      // 0x108bd8
void scr_earth_echo2(engine::C4Obj* s);                       // 0x108fdc
void scr_earth_enter2(engine::C4Obj* s);                      // 0x1093e0
}

namespace gowc::game {

namespace {

void script_type_register3(const char* name, engine::C4Fn* first, engine::C4Fn* run, engine::C4Fn* release) {
    engine::ScriptTypeDesc* d = engine::script_type_alloc();
    d->_14 = 0;
    d->_00 = nullptr;
    d->_08 = 0;
    d->_10 = 0;
    d->first = first;
    d->run = run;
    d->release = release;
    frame_register_current(name, d);
}
}

using engine::script_type_register_run;

// @gow2 0012f980
void scripts_register_12f980() {
    script_type_register_run("SCR_FirstTimeMsg", scr_first_time_msg2);
    script_type_register_run("SCR_FlashSprite", scr_flash_sprite2);
    script_type_register_run("SCR_Commend", scr_commend2);
    script_type_register_run("SCR_AddPickup", scr_add_pickup2);
    script_type_register_run("SCR_UpdateReticle", scr_update_reticle2);
}

// @gow2 000fd8d4
void scripts_register_0fd8d4() {
    script_type_register_run("SCR_Teleport", gowc::game::scr_teleport2);
    script_type_register_run("SCR_Fade", gowc::game::scr_fade2);
    script_type_register_run("SCR_SetFlightHeight", gowc::game::scr_set_flight_height2);
    script_type_register_run("SCR_EnterFlight", gowc::game::scr_enter_flight2);
    script_type_register_run("SCR_ExitFlight", gowc::game::scr_exit_flight2);
}

// @gow2 001015f4
void scripts_register_1015f4() {
    script_type_register_run("SCR_GrowTimer", gowc::game::scr_grow_timer2);
}

// @gow2 0010430c
void scripts_register_10430c() {
    script_type_register_run("SCR_Concussion", gowc::game::scr_concussion2);
}

// @gow2 0011ccc4
void scripts_register_11ccc4() {
    script_type_register_run("SCR_ResetHUD", gowc::game::scr_reset_hud2);
    script_type_register_run("SCR_RepeatPress", gowc::game::scr_repeat_press2);
    script_type_register_run("SCR_TimedPress", gowc::game::scr_timed_press2);
}

// @gow2 0010706c
void scripts_register_10706c() {
    script_type_register_run("SCR_SubTrack", scr_sub_track_c9);
}

// @gow2 0011e37c
void scripts_register_11e37c() {
    script_type_register_run("SCR_ExplodeDeath", gowc::game::scr_explode_death2);
}

// @gow2 0011f888
void scripts_register_11f888() {
    script_type_register_run("SCR_PegasusForceHero", gowc::game::scr_pegasus_force_hero2);
    script_type_register_run("SCR_PegasusConfuseEnemy", gowc::game::scr_pegasus_confuse_enemy2);
    script_type_register_run("SCR_PegasusBoost", scr_pegasus_boost2);
    script_type_register_run("SCR_PegasusBoostCancel", gowc::game::scr_pegasus_boost_cancel2);
    script_type_register_run("SCR_PegasusTraveler", gowc::game::scr_pegasus_traveler2);
    script_type_register_run("SCR_PegasusLockOnClear", scr_pegasus_lock_on_clear2);
    script_type_register_run("SCR_PegasusLockOn", scr_pegasus_lock_on_c9);
    script_type_register_run("SCR_PegasusFlight", scr_pegasus_flight_c9);
    script_type_register_run("SCR_PegasusExitLockOn", gowc::game::scr_pegasus_exit_lock_on2);
    script_type_register_run("SCR_PegasusWindOff", gowc::game::scr_pegasus_wind_off2);
    script_type_register_run("SCR_PegAINoAccel", gowc::game::scr_peg_ai_no_accel2);
    script_type_register_run("SCR_BoundBranchOverride", gowc::game::scr_pegasus_end_only2);
    script_type_register_run("SCR_PegTurnOffTravelers", gowc::game::scr_peg_turn_off_travelers2);
    script_type_register_run("SCR_ProjectileModeOn", gowc::game::scr_projectile_mode_on2);
    script_type_register_run("SCR_MountPegasus", scr_mount_pegasus_c9);
    script_type_register_run("SCR_DismountPegasus", scr_dismount_pegasus2);
    script_type_register_run("SCR_Kamikaze", gowc::game::scr_kamikaze2);
    script_type_register_run("SCR_PegasusRam", scr_pegasus_ram2);
    script_type_register_run("SCR_PegasusOffTrack", gowc::game::scr_pegasus_off_track2);
    script_type_register_run("SCR_PegAINoConfuse", gowc::game::scr_pegasus_end_only2);
    script_type_register_run("SCR_VisPegasusOff", gowc::game::scr_vis_pegasus_off2);
    script_type_register_run("SCR_AllowOffScreen", gowc::game::scr_allow_off_screen2);
    script_type_register_run("SCR_StopPegasus", gowc::game::scr_stop_pegasus2);
}

// @gow2 0013d2f4
void scripts_register_13d2f4() {
    script_type_register_run("SCR_FollowPlayer", scr_follow_player2);
    script_type_register_run("SCR_SonicScream", gowc::game::scr_sonic_scream2);
    script_type_register_run("SCR_Spawn", gowc::game::scr_spawn2);
}

// @gow2 0012d7a4
void scripts_register_12d7a4() {
    script_type_register_run("SCR_PlayFX", play_fx_run2);
    script_type_register_run("SCR_SendBreakEvent", scr_send_break_event2);
    script_type_register_run("SCR_SwitchNavBanks", scr_switch_nav_banks2);
}

// @gow2 0013fd48
void scripts_register_13fd48() {
    script_type_register_run("SCR_TurnToRock", scr_turn_to_rock2);
    script_type_register_run("SCR_UnFreeze", gowc::game::scr_un_freeze2);
}

// @gow2 000fb874
void scripts_register_0fb874() {
    script_type_register_run("SCR_AirCurrent", game::scr_air_current_first_run2);
}

// @gow2 0010f3f4
void scripts_register_10f3f4() {
    script_type_register3("SCR_GrapplePoint", reinterpret_cast<engine::C4Fn*>(scr_grapple_point_first_run2),
                          reinterpret_cast<engine::C4Fn*>(scr_grapple_point_run2), reinterpret_cast<engine::C4Fn*>(rumble_handle_release2));
}

// @gow2 0012fdc8
void scripts_register_12fdc8() {
    script_type_register_run("SCR_AttachToMount", scr_attach_to_mount2);
    script_type_register_run("SCR_SeekRider", scr_seek_rider2);
    script_type_register_run("SCR_DetachRider", scr_detach_rider_c11);
    script_type_register_run("SCR_SeekMount", scr_seek_mount2);
    script_type_register_run("SCR_KillRider", scr_kill_rider2);
}

// @gow2 001346b0
void scripts_register_1346b0() {
    script_type_register_run("SCR_SeekSite", scr_seek_site2);
    script_type_register_run("SCR_SeekAI", scr_seek_ai2);
    script_type_register_run("SCR_RetargetAI", scr_retarget_ai2);
    script_type_register_run("SCR_CancelSeekAI", scr_cancel_seek_ai2);
    script_type_register_run("SCR_CancelSeekSite", scr_cancel_seek_site2);
    script_type_register_run("SCR_IgnoreHitResponse", scr_ignore_hit_response2);
    script_type_register_run("SCR_SeekTarget", scr_seek_target2);
}

// @gow2 001125e8
void scripts_register_1125e8() {
    script_type_register3("SCR_HermesBeam", game::scr_hermes_beam_first_run2, scr_hermes_beam_run2, reinterpret_cast<engine::C4Fn*>(rumble_handle_release2));
    script_type_register_run("SCR_HermesEnable", gowc::game::scr_hermes_enable2);
    script_type_register_run("SCR_HermesLineOfSight", scr_hermes_line_of_sight2);
    script_type_register_run("SCR_HermesAmulet", scr_hermes_amulet2);
}

// @gow2 00114504
void scripts_register_114504() {
    script_type_register_run("SCR_IcarusWingsVisual", scr_icarus_wings_visual2);
}

// @gow2 0010814c
void scripts_register_10814c() {
    script_type_register_run("SCR_EarthTrigger", scr_earth_trigger2);
    script_type_register_run("SCR_EarthEnter", scr_earth_enter2);
    script_type_register_run("SCR_EarthEcho", scr_earth_echo2);
    script_type_register_run("SCR_EarthRain", scr_earth_rain2);
    script_type_register_run("SCR_EarthRockTrigger", scr_earth_rock_trigger2);
    script_type_register_run("SCR_EarthStomp", scr_earth_stomp2);
}

// @gow2 0010a458
void scripts_register_10a458() {
    script_type_register_run("SCR_ElectricCore", scr_electric_core_c10);
}

// @gow2 00115f18
void scripts_register_115f18() {
    script_type_register_run("SCR_Lightning", scr_lightning2);
}

// @gow2 00118550
void scripts_register_118550() {
    script_type_register_run("SCR_MedusaHeadUpdate", scr_medusa_head_update2);
    script_type_register_run("SCR_MedusaHeadEvts", gowc::game::scr_medusa_head_evts2);
    script_type_register_run("SCR_MedusaHeadChrgEvts", scr_medusa_head_chrg_evts_c10);
    script_type_register_run("SCR_MedusaHeadBeam", scr_medusa_head_beam_c10);
    script_type_register_run("SCR_MedusaHeadFlash", scr_medusa_head_flash_c10);
    script_type_register_run("SCR_MedusaHeadNuke", scr_medusa_head_nuke2);
    script_type_register_run("SCR_MedusaHeadBomb", scr_medusa_head_bomb_c10);
    script_type_register_run("SCR_MedusaHeadShow", scr_medusa_head_show2);
    script_type_register_run("SCR_EyeBeam", scr_eye_beam_c10);
}

// @gow2 00142ba4
void scripts_register_142ba4() {
    script_type_register_run("SCR_WindCharge", scr_wind_charge2);
    script_type_register_run("SCR_WindThrow", scr_wind_throw2);
    script_type_register_run("SCR_WindTrigger", scr_wind_trigger2);
    script_type_register_run("SCR_WindGustPlayback", scr_wind_gust_playback2);
    script_type_register_run("SCR_WindShowBow", gowc::game::scr_wind_show_bow2);
    script_type_register_run("SCR_WindBlowHit", scr_wind_blow_hit2);
}

// @gow2 0013f848
void scripts_register_13f848() {
    script_type_register_run("SCR_ForceAttachment", scr_force_attachment_run2);
    script_type_register_run("SCR_EnableSubWeapon", scr_enable_sub_weapon_run2);
    script_type_register_run("SCR_DisableSubWeapon", scr_disable_sub_weapon_run2);
    script_type_register_run("SCR_SubWeaponToggle", scr_sub_weapon_toggle_run2);
    script_type_register_run("SCR_HideSubWeapon", scr_hide_sub_weapon_run2);
}

// @gow2 000fbeb4
void scripts_register_0fbeb4() {
    script_type_register_run("SCR_BoneShotgun", scr_bone_shotgun2);
    script_type_register_run("SCR_BonePoisonInject", scr_bone_poison_inject2);
}

// @gow2 001107ac
void scripts_register_1107ac() {
    script_type_register_run("SCR_HammerSouls", scr_hammer_souls_c9);
}

// @gow2 0011e460
void scripts_register_11e460() {
    script_type_register_run("SCR_OlympusBolt", scr_olympus_bolt_c10);
    script_type_register_run("SCR_OlympusSphere", gowc::game::scr_olympus_sphere2);
    script_type_register_run("SCR_OlympusOrbs", scr_olympus_orbs2);
}

// @gow2 0010ddc4
void scripts_register_10ddc4() {
    script_type_register_run("SCR_GodModeComboBlast", gowc::game::scr_god_mode_combo_blast2);
}

// @gow2 0010efa8
void scripts_register_10efa8() {
    script_type_register_run("SCR_GoldenActivate", scr_golden_activate2);
}

// @gow2 000efcf0
void tmove_scripts_register2() {
    script_type_register_run("SCR_AimLeftRight", scr_aim_left_right2);
    script_type_register_run("SCR_AimDownUp", scr_aim_down_up2);
    script_type_register_run("SCR_Sound", scr_sound2);
    script_type_register_run("SCR_NoShadow", scr_no_shadow2);
    script_type_register_run("SCR_NoPlayerJumping", scr_no_player_jumping2);
    script_type_register_run("SCR_SuckPlayerOrbs", scr_suck_player_orbs2);
    script_type_register_run("SCR_NoPlayerBars", scr_no_player_bars2);
    script_type_register_run("SCR_DelayTargeting", scr_delay_targeting2);
    script_type_register_run("SCR_PlayReplace", gowc::game::scr_play_replace2);
    script_type_register_run("SCR_DetachFromCeiling", gowc::game::scr_detach_from_ceiling2);
    script_type_register_run("SCR_DetachFromGrapple", gowc::game::scr_detach_from_grapple2);
    script_type_register_run("SCR_DetachFromRope", gowc::game::scr_detach_from_rope2);
    script_type_register_run("SCR_DetachFromWall", gowc::game::scr_detach_from_wall2);
    script_type_register_run("SCR_FleeceIsActive", gowc::game::scr_fleece_is_active2);
    script_type_register_run("SCR_ClearRadius", scr_clear_radius2);
    script_type_register_run("SCR_ClearVelocity", gowc::game::scr_clear_velocity2);
    script_type_register_run("SCR_TrigCustIfTarLost", gowc::game::scr_trig_cust_if_tar_lost2);
    scripts_register_12f980();
    scripts_register_0fd8d4();
    scripts_register_1015f4();
    scripts_register_10430c();
    scripts_register_11ccc4();
    scripts_register_10706c();
    scripts_register_11e37c();
    scripts_register_11f888();
    scripts_register_13d2f4();
    scripts_register_12d7a4();
    scripts_register_13fd48();
    scripts_register_0fb874();
    scripts_register_10f3f4();
    scripts_register_12fdc8();
    scripts_register_1346b0();
    scripts_register_1125e8();
    scripts_register_114504();
    scripts_register_10814c();
    scripts_register_10a458();
    scripts_register_115f18();
    scripts_register_118550();
    scripts_register_142ba4();
    scripts_register_13f848();
    scripts_register_0fbeb4();
    scripts_register_1107ac();
    scripts_register_11e460();
    scripts_register_10ddc4();
    scripts_register_10efa8();
}

// @gow2 000e4700
s32 tmove_zero2() { return 0; }

// @gow2 000e4708
void tmove_frame2() {
    const u32 gbl = g_00576790;
    auto rate = [gbl](u32 off) { return f32(*ptr<be<f32>>(gbl + off)); };
    const f32 k = *reinterpret_cast<be<f32>*>(g_0054ed0c + 4);
    f32 a = rate(0x374);
    g_0056bafc[0] = std::fmaf(1.0f - a, k, a);
    a = rate(0x378);
    g_0056bafc[1] = std::fmaf(k, 1.0f - a, a);
    f32 third = 1.0f;
    if (u32(*reinterpret_cast<be<u32>*>(g_0058da44)) & 4) {
        a = rate(0x37c);
        third = std::fmaf(k, 1.0f - a, a);
    }
    g_0056bafc[2] = third;
    auto* st = g_0058bad0;
    auto& timer = *reinterpret_cast<be<f32>*>(st + 0x3c);
    if (f32(timer) > 0.0f) {
        f32 r = *reinterpret_cast<be<f32>*>(st + 0x40);
        timer = f32(timer) - f32(g_0056baec);
        if (r < 0.001f) r = 0.001f;
        g_0056baf8 = r;
    } else {
        g_0056baf8 = 1.0f;
    }
    engine::level_collide_pairs2(ptr<engine::ObjClass>(u32(g_006b9ce8)));
}

// @gow2 000e4964
void tmove_init2() {
    auto* st = g_0058bad0;
    *reinterpret_cast<be<f32>*>(st + 0x40) = 1.0f;
    *reinterpret_cast<be<u32>*>(st + 0x3c) = 0u;
    engine::ObjHdr* h = c4_handle_spawn2(0x1000, reinterpret_cast<void*>(tmove_frame2));
    *reinterpret_cast<be<u32>*>(st + 0x44) = addr_of(h);
    tmove_scripts_register2();
}

}
