#pragma once
#include "gowc/types.h"
#include "gow1/mem/heap.h"

namespace gowc::game {

struct ListHead {
    bep<ListHead> next;   // +0x00
    bep<ListHead> prev;   // +0x04
};
GOWC_SIZE(ListHead, 8);
inline void init(ListHead* h) {
    h->prev = h;
    h->next = h;
}

void list12_clear(ListHead* head);

void soldier_template_static_init();
void decision_tree_static_init();
void decision_tree_static_term();
void anim_navigation_static_init();
void ai_functions_static_init();
void script_entities_static_init();

void hero_static_init();
void hero_static_term();
void viewport_static_init();
void viewport_static_term();
void tu_00046c2c_static_init();
void tu_00046d6c_static_init();

void orbs_static_init();
void tu_00056834_static_init();
void aim_joint_static_init();
void far_clip_static_init();
void fog_static_init();
void chest_static_init();
void tandf_static_init();
void windup_static_init();
void lens_flare_static_init();
void player_stats_static_init();
void rope_skinned_static_init();
void springs_static_init();
void bmi_static_init();
void tu_00090764_static_init();
void tu_00092efc_static_init();
void water_static_init();
void weather_static_init();
void legal_screen_static_init();
void sky_static_init();
void save_files_static_init();
void tu_000a9104_static_init();
void arrows_static_init();
void force_feedback_pool_static_init();
void force_feedback_static_init();

void tu_000b71f8_static_init();
void music_playlist_static_init();
void weapon_attachment_static_init();
void combat_file_static_init();
void combat_file_static_term();
void tu_000d906c_static_init();
void pandora_static_init();
void balance_geom_static_init();
void breakable_static_init();
void creator_static_init();
void enemy1_static_init();
void hero_break_static_init();
void io_csm_static_init();
void io_tandf_static_init();
void player_hfsm_static_init();
void push_pull_static_init();
void save_point_static_init();
void archer_shoot_static_init();
void regen_bar_static_init();
void balance_meter_static_init();
void grow_adult_static_init();
void concussion_static_init();
void timed_press_static_init();
void sub_track_static_init();
void medusa_gaze_static_init();
void magic_static_init();
void berserk_blade_static_init();

void berserk_static_init();
void raise_dead_static_init();
void sonic_scream_static_init();
void save_data_static_init();
void language_static_init();
void language_static_term();
void bp_paths_static_init();
void bp_paths_static_term();
void bp_files_static_init();
void bp_files_static_term();
void file_utils_static_init();
void cloth_static_init();

void debug_render_static_init();
void bitfields_static_init();
void mirror_static_init();
void sword_trail_static_init();

using BehaviourSetupFn = void(u32 arg);
struct BehaviourSetupEntry {
    be<u32> name_hash;                 // +0x00
    bfn<BehaviourSetupFn> setup;       // +0x04
};
struct BehaviourSetupRegistry {
    be<u32> current_hfsm;              // 0x563774
    be<s32> count;                     // 0x563778
    BehaviourSetupEntry entries[64];   // 0x56377c
    u8 _unk_27c[4];
};
GOWC_OFFSET(BehaviourSetupRegistry, entries, 0x08);
GOWC_SIZE(BehaviourSetupRegistry, 0x20c);
extern BehaviourSetupRegistry g_behaviour_setups;
be<u32>& current_hfsm_word();
void register_behaviour_setup(const char* name, BehaviourSetupFn* setup);

void render_globals_static_init();
void render_globals_static_term();

const char* format_ints(const char* fmt, ...);
void tu_0010aa8c_nop();

}
