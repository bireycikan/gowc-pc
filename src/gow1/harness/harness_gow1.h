#pragma once
#include "platform/harness/harness.h"

namespace gowc::harness {

extern Var g_var_god;
extern Var g_var_magic;
extern Var g_var_hero_log;
extern Var g_var_auto_qte;
extern Var g_var_player_dmg;
extern Var g_var_flow_log;
extern Var g_var_var_log;
extern Var g_var_countdown_hold;

bool gow1_take_warp(float& x, float& y, float& z);
bool gow1_take_glide(float out[6], int& frames);
void gow1_clear_pending_motion();
uint32_t gow1_motion_cancel_gen();

bool gow1_level_load_active();
const char* gow1_level_load_from();
void gow1_level_load_clear();

}
