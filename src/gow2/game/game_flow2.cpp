#include "engine/platform/movie.h"
#include "gow1/render/video.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/util_rng.h"
#include "gow1/platform/media.h"
#include "gow1/platform/sysutil_manager.h"
#include "gow1/sound/sound_init.h"
#include "gow2/game/follow_cam2.h"
#include "gow2/game/level_system2.h"
#include "platform/pc_camera.h"
#include "gow2/harness/harness_gow2.h"
#include "platform/harness/harness.h"
#include "sdk/libc.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <initializer_list>
#include <algorithm>

extern "C" {
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_0058b930;
extern gowc::u8 g_00577c30[];
extern gowc::be<gowc::u32> g_0054ecf8;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_005775b8[];
extern gowc::be<gowc::u32> g_00576830, g_00576834;
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_00577e9c;
extern gowc::be<gowc::u32> g_005752c0;
extern gowc::be<gowc::u32> g_00577e24;
extern gowc::be<gowc::u32> g_00577e48;
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::be<gowc::u32> g_008223e4;
extern gowc::be<gowc::u32> g_00821fc8;
extern gowc::be<gowc::u32> g_00577e1c;
extern gowc::be<gowc::u32> g_00577e28;
extern gowc::be<gowc::u32> g_00577e8c;
extern gowc::u8 g_00543448[0x58];        // +0x48
extern gowc::u8 g_005436a0[0x78];        // +0x50
extern gowc::be<gowc::f32> g_00577e0c[3];
extern gowc::be<gowc::u32> g_007f0790;
extern gowc::be<gowc::u32> g_00577e20;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577e94;
extern gowc::u8 g_0058c6d0[0x4e4];
extern gowc::be<gowc::u32> g_00575198;
extern gowc::be<gowc::u32> g_00577ea0;
extern gowc::be<gowc::u32> g_00577e54;
extern gowc::be<gowc::u32> g_00577e50;
extern gowc::be<gowc::u32> g_00577e58;
extern gowc::be<gowc::u32> g_00577e60;
extern gowc::be<gowc::u32> g_00577e64;
extern gowc::be<gowc::u32> g_00577e68;
extern gowc::u8 g_0057796c[0xb8];
extern gowc::u8 g_0056bc90[0x30];
extern gowc::be<gowc::f32> g_0056bafc;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::u32> g_00577e04, g_00577e08;
extern gowc::be<gowc::u32> g_00576830;
extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::u32> g_0057678c;
extern gowc::be<gowc::u32> g_00577e5c;
extern gowc::be<gowc::u32> g_00577cdc;
extern gowc::be<gowc::u32> g_00577ce0;
extern gowc::be<gowc::u32> g_00577e98;
extern gowc::be<gowc::u32> g_00577e70;
extern gowc::u8 g_005753f8[0xd90];
extern gowc::be<gowc::u32> g_007f2e44;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577dec;
extern gowc::be<gowc::u32> g_0056b914;
extern gowc::be<gowc::u32> g_007f0c40;
extern gowc::be<gowc::u32> g_00577e2c;   // +0x1fc
extern gowc::be<gowc::u32> g_00577e30;   // +0x200
extern gowc::be<gowc::u32> g_00577e34;   // +0x204
extern gowc::be<gowc::u32> g_00577e38;   // +0x208
extern gowc::be<gowc::u32> g_00577e3c;   // +0x20c
extern gowc::be<gowc::u32> g_00577e40;   // +0x210
extern gowc::be<gowc::u32> g_00577e44;   // +0x214
extern gowc::be<gowc::u32> g_00577e4c;   // +0x21c
extern gowc::u8 g_00577c30[0x278];
extern gowc::be<gowc::u32> g_00577d8c;
extern gowc::be<gowc::u32> g_00576768;

extern gowc::be<gowc::u32> g_0057676c, g_00576770, g_00576774, g_00576778, g_0057677c, g_00576780, g_00576784;
extern gowc::be<gowc::u32> g_00577df0;
extern gowc::be<gowc::u32> g_00577dfc;
extern gowc::be<gowc::f32> g_00577e18;
extern gowc::be<gowc::u32> g_00578170, g_00578174;
extern gowc::u8 g_008225c0[];
extern gowc::u8 g_00822544[];
extern gowc::be<gowc::u32> g_00577e90;
extern gowc::be<gowc::u32> g_00576788;
extern gowc::be<gowc::u32> g_00578158;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_00576670;
}
namespace gowc::game { gowc::s32 save_screen_step2(); }   // 0xbc364

namespace gowc::engine {
u32 flash_button_find2(u32 player, const char* sprite_name);               // 0x276538
u32 flash_sprite_find2(u32 player, const char* name, u32 sprite);          // 0x276290
void flash_inst_set_source2(u32 inst, const char* prefix, u32 src);          // 0x2767f8
u32 flash_inst_start2(const char* name);                                     // 0x2773a0
}

namespace gowc::render { void fade_start2(const u8* rec); }   // 0x267c0c
namespace gowc::render { void fade_stop2(); }   // 0x267bdc
namespace gowc::engine { void* find_named2(const char* name, u8* level); }   // 0x23301c
namespace gowc::game {
void game_levels_start2(const char* a, const char* b, s32 arg);   // 0x40418
void hero_stats_fill2(u8* p, u32 full);   // 0x8db88
void checkpoint_restart2();   // 0xcb2cc
void blood_pools_reset2();   // 0x1087c
void game_prompt_sounds_stop2(u32 game);   // 0x32084
void game_play_sound2(void* gv, s32 slot, const char* sound);   // 0x320c4
void game_prompt_drop2(u8* g, u32 post);   // 0x3d3d0
void stat_add2(u32 which, s32 n);   // 0xce150
void music_stop_all2(void* player, f32 fade);   // 0xcd318
void music_player_set_mix2(f32 fade, void* player, u32 mix);   // 0xcb810
void game_prompts_redraw2(u32 g);   // 0x31bc0
void game_hud_off2(u8* g, u32 all);   // 0x3c3b8
void actor_sleep_tree2(u8* a);   // 0x65c4c
void hero_reset2(u8* p);   // 0x8c3f4
}

namespace gowc::game {
void game_menu_hud_off2();   // 0xb65f4
struct GameView;
void game_view_list(GameView* g);     // 0x235d90
void game_view_unlist(GameView* g);   // 0x23662c
void game_prompts_redraw2(u32 g);   // 0x31bc0

u8* level_perm_or_innermost2();         // 0x40cbc
void music_frame2(void* player);        // 0xcd58c
void music_player_set_mix2(f32 fade, void* player, u32 mix);   // 0xcb810
}
namespace gowc::engine {
void c26_obj_stop2(u8* o);   // 0x2a4280
// PC: a level movie's button sprite by its name
void pc_button_named_sprite2(u32 def, const char* name);
}
namespace gowc::snd {
void sound_groups_fade2(s32 in, u32 mask);   // 0x2a7b90
}
namespace gowc::game {
void game_flow_boot_frame2();           // 0xb6158
void game_flow_hero_wait_frame2();      // 0xb8a40
void game_flow_level_in_frame2();       // 0xb94ec
void game_flow_fade_out_frame2();       // 0xb84f4
void game_flow_start2(s32 v);           // 0xb5f74
s32 checkpoint_save2();                 // 0xcb2f4
void story_flags_set_all2(u8* player);  // 0x89e74
u32 save_point_is_start2();             // 0xb422c
void game_set_pause2(s32 mode);         // 0xb5838
void fade_colour_set2(f32 r, f32 g, f32 b, f32 a);   // 0xb3df8
void front_end_start2();                // 0xb8904
void game_flow_death_frame2();          // 0xb91a8
void music_statics_clear2();            // 0xce12c
void music_stop_all2(void* player, f32 fade);   // 0xcd318
void flow_bytes_reset2();               // 0xb3ef4
void prompts_reset2();                  // 0xb62b4
void rage_counters_clear();             // 0x442e4
void game_flow_shell_frame2();          // 0xb67cc
void level_areas_unload2();             // 0x3f218
void hero_items_drop2();                // 0x40330
void player_entity_thaw2(const char* name);   // 0x2c110
void hero_stats_start2(u8* p);          // 0x8e9dc
void game_hud_page_stop2();             // 0x40250
void level_shell_enter2();              // 0x413cc
void level_savept_reload2();            // 0x3f19c
void level_load_with_shell2(const char* name);   // 0x401e4
u32 save_check_restart2();              // 0xbadec
u32 save_status_reset_for_load2();       // 0xbadb4
u32 save_status_reset_for2(s32 mode);    // 0xbad38
void game_flow_save_frame2();            // 0xb5b70
void game_flow_death_start2(s32 kind);   // 0xb71d4
void game_flow_save_ask2(s32 kind);      // 0xb6fd4
void flow_level_row_fill2();             // 0xb48ec
void save_player_to_record2(s32 d);      // 0xbae58
void level_rating_set2();                // 0xb53d8
void save_hero_to_record2(u8* player);   // 0x8c814
void game_hud_drop2();                   // 0xb46dc
void game_flow_menu_frame2();           // 0xb7e24
void game_flow_new_game_frame2();       // 0xb85e0
void level_start2(u32 arg, u32 front_end);   // 0xb8380
void game_hud_page_start2();            // 0x4029c
void level_shell_leave2();              // 0x40124
s32 level_slot_find2(const char* name); // 0x40d44
void level_slot_switch2(s32 slot);      // 0x41b54
void controls_lock_set2(s32 which, s32 on);   // 0x4475c
void game_flow_play_frame2();          // 0xb72e0
void game_flow_restart_start2();       // 0xb7120
const char* level_name_variant2(const char* name);   // 0xb7d70
void game_flow_state20_frame2();       // 0xb5a64
void game_flow_state7_frame2();        // 0xb5f10
void game_flow_restore_frame2();      // 0xb5e68
void game_flow_state17_frame2();      // 0xb5d08
void game_button_targets_all2(u8* g); // 0x2f670
void aura_release2(u8* a);                         // 0xd01a8
u32 aura_put_away2(const u8* a);                   // 0xd0254
void aura_put_away_all2(u8* a);                    // 0xd1100
u32 aura_attached_to2(u8* a, const char* name);    // 0xd1188
void hero_state_restore2(u8* p);      // 0x90290
void game_flow_state10_frame2();       // 0xb8334
void game_flow_quit_to_fade2();        // 0xb5fc0
void game_flow_paused_frame2();        // 0xb9344
void game_flow_continue2();            // 0xb87f0
void game_flow_quit2();                // 0xb8b80
void save_unlocks_set2(u32 v);         // 0xbaa98
s32 load_screen_step2();              // 0xbbc10
s32 save_shell_check2();              // 0xbb9c0
void game_flow_save_check_frame2();    // 0xb66f4
void game_flow_load_frame2();          // 0xb60ec
void game_flow_results_frame2();       // 0xb8f14
void game_flow_alt_frame2();           // 0xb8bc0

namespace {

// PC: runtime variable forms of GOWC_NO_CHECKPOINT and GOWC_NO_LOAD
gowc::harness::Var g_var_no_checkpoint("no_checkpoint", "GOWC_NO_CHECKPOINT", "skip saving a checkpoint on level entry");
const bool g_var_no_checkpoint_env = [] {
    // PC: match old GOWC_NO_CHECKPOINT predicate (first char == '1')
    if (const char* s = std::getenv("GOWC_NO_CHECKPOINT"); s && *s)
        g_var_no_checkpoint.set(s[0] == '1' ? 1 : 0);
    return true;
}();
gowc::harness::Var g_var_no_load("no_load", "GOWC_NO_LOAD", "treat menu Load choice as New Game");

void (*const kStateFrame2[21])() = {
    game_flow_boot_frame2, game_flow_shell_frame2, game_flow_save_check_frame2, game_flow_menu_frame2, game_flow_new_game_frame2, game_flow_load_frame2, game_flow_fade_out_frame2,
    game_flow_state7_frame2, game_flow_hero_wait_frame2, game_flow_level_in_frame2, game_flow_state10_frame2, game_flow_play_frame2, game_flow_paused_frame2, game_flow_restore_frame2,
    game_flow_death_frame2, game_flow_results_frame2, game_flow_alt_frame2, game_flow_state17_frame2, nullptr,     game_flow_save_frame2, game_flow_state20_frame2,
};

u32 word(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }

}

// @gow2 00270940
const char* object_name2(u32 o) {
    return ptr<const char>(word(word(word(word(o, 0xdc), 0xc64), 0x18), 0x1c) + 8);
}

// @gow2 000338b4
void game_note_pickup_button2(u32 game, u32 inst) {
    auto& kept = *ptr<be<u32>>(game + 0x1fc0);
    if (u32(kept)) return;
    kept = engine::flash_button_find2(word(inst, 0xdc), "GenericPickUp");
}

// @gow2 0002ff08
void game_movie_sprites_register2(u32, u32 inst) {
    const u32 player = word(inst, 0xdc);
    const u32 holder = engine::flash_sprite_find2(player, "FlashSprite", 0);
    if (!holder) return;
    const u32 movie = word(player, 0xc50);
    auto h16 = [](u32 a) -> u16 { return *ptr<be<u16>>(a); };
    for (u16 f = 0; f < h16(holder + 0xa); ++f) {
        const u32 frame = word(holder, 0) + 8 * u32(f);
        for (u16 i = 0; i < h16(frame + 6); ++i) {
            const u32 place = word(frame, 0) + 10 * u32(i);
            const u32 ch = word(movie, 4) + 4 * u32(h16(place + 2));
            if (h16(ch) != 7) continue;
            const u16 name_off = h16(place + 8);
            if (name_off == 0xffff) continue;
            const u32 name = u32(name_off) + word(movie, 0x2c);
            if (name == 0) continue;
            char buf[0x20] = {'P', 'B', '_', 0};
            std::strcat(buf, ptr<const char>(name));   // @lib gow2 0037264c strcat
            const u32 def = word(movie, 0x1c) + 0x18 * u32(h16(ch + 2));
            if (engine::frame_has(engine::current_frame(), buf)) engine::frame_set(engine::current_frame(), buf, def);
            else engine::frame_register(engine::current_frame(), buf, def);
            engine::pc_button_named_sprite2(def, ptr<const char>(name));   // PC: button icons
        }
    }
}

// @gow2 00033f08
u32 game_level_movie_start2(u32 game, const char* level) {
    auto* slots = ptr<be<u32>>(game + 0x1fcc);
    for (s32 i = 0; i < 3; ++i) {
        if (u32(slots[i]) && sdk::stricmp(level, object_name2(slots[i])) == 0) return 1;
    }
    u32 slot = 0;
    if (u32(slots[0])) {
        slot = 1;
        if (u32(slots[1])) {
            if (u32(slots[2])) return 1;
            slot = 2;
        }
    }
    const u32 f = engine::flash_inst_start2(level);
    slots[slot] = f;
    if (!f) return 1;
    engine::flash_inst_set_source2(f, "PS2_", game);
    game_note_pickup_button2(game, f);
    game_movie_sprites_register2(game, f);
    engine::ObjClass* c = engine::obj_class_by_index(27);
    auto* lvl = static_cast<engine::ObjClass*>(c->vt->slot_50(c, ptr<engine::ObjHdr>(f)));
    lvl->hdr.state = u16(u16(lvl->hdr.state) & ~engine::kObjStateNew);
    return 0;
}

// @gow2 0002f5c4
u32 game_button_first_target2(u32, u32 button) {
    const s32 n = s32(u32(*ptr<be<u16>>(button + 6)));
    if (n <= 0) return 0;
    const u32 list = *ptr<be<u32>>(button);
    for (s32 i = 0; i < n; ++i) {
        if (const u32 t = *ptr<be<u32>>(list + u32(i) * 8 + 4)) return t;
    }
    return 0;
}

// @gow2 0003377c
void game_memory_card_buttons_find2(u32 game, const char* name) {
    const auto* objs = ptr<be<u32>>(game + 0x1fcc);
    for (s32 i = 0; i < 3; ++i) {
        if (!u32(objs[i]) || sdk::stricmp(name, object_name2(objs[i])) != 0) continue;
        const u32 player = word(objs[i], 0xdc);
        auto* kept = ptr<be<u32>>(game + 0x1e94);
        char buf[0x28];
        for (s32 k = 1; k <= 10; ++k) {
            std::sprintf(buf, "MemoryCard_Image%d", int(k));   // @lib gow2 00373638 sprintf
            kept[k - 1] = engine::flash_button_find2(player, buf);
        }
        *ptr<be<u32>>(game + 0x1e90) = game_button_first_target2(game, kept[0]);
        return;
    }
}

// @gow2 000336c0
u32 game_object_find2(u32 game, const char* name) {
    const auto* objs = ptr<be<u32>>(game + 0x1fcc);
    for (s32 i = 0; i < 3; ++i) {
        if (name && u32(objs[i]) != 0 && sdk::stricmp(name, object_name2(objs[i])) == 0) return objs[i];
    }
    return 0;
}

namespace {
be<f32>& second_part() { return *reinterpret_cast<be<f32>*>(g_00577c30 + 0x9c); }
}

// @gow2 000b3e54
void play_time_add2(f32 step) {
    constexpr f32 kSecond = 1.0f;
    f32 t = f32(second_part()) + step;
    second_part() = t;
    if (!(t >= kSecond)) return;
    u32 n = g_00576768;
    do {
        t -= kSecond;
        ++n;
    } while (t >= kSecond);
    second_part() = t;
    g_00576768 = n;
}

// @gow2 000b4594
u8 movie_tick2(f32 step) {
    play_time_add2(step);
    return 0;
}

// @gow2 000b3e9c
void play_time_clear2() {
    second_part() = 0.0f;
    g_00576768 = 0;
}

// @gow2 000b44f4
void flow_prompt_count2() {
    if (u32(g_00577d8c) == 0) play_time_clear2();
    g_00577d8c = u32(g_00577d8c) + 1;
}

void game_set_prompt2(void* g, u32 hash);   // 0x2fdd4
void game_prompt_controls2(u8* g, s32 on);   // 0x3013c
void game_prompts_redraw2(u32 g);            // 0x31bc0
u32 flow_game_mode_bit2();                   // 0xb3eb8
void game_play_mode2();                      // 0xb6680

// @gow2 0008a1d8
void stats_timers_tick2(u8* st, f32 dt) {
    auto fl = [st](u32 off) -> be<f32>& { return *reinterpret_cast<be<f32>*>(st + off); };
    for (u32 i = 0; i < 12; ++i) {
        const f32 t = f32(fl(0x40 + 4 * i)) - dt;
        fl(0x40 + 4 * i) = t;
        if (t < 0.0f) *reinterpret_cast<be<u32>*>(st + 0x88 + 4 * i) = 0u;
    }
    for (u32 i = 0; i < 8; ++i) {
        const f32 t = dt + f32(fl(4 * i));
        fl(4 * i) = t;
        if (!(t >= 0.0f)) *reinterpret_cast<be<u16>*>(st + 0x30 + 2 * i) = 0xffff;
    }
}

// @gow2 00089fb0
void stats_move_note2(u8* st, const u8* data) {
    auto fl = [st](u32 off) -> be<f32>& { return *reinterpret_cast<be<f32>*>(st + off); };
    auto h = [st](u32 off) -> be<u16>& { return *reinterpret_cast<be<u16>*>(st + off); };
    f32 best = *reinterpret_cast<const be<f32>*>(g_0056bc90 + 0x28);
    s32 at = -1;
    for (s32 i = 0; i < 12; ++i) {
        if (u32(*reinterpret_cast<be<u32>*>(st + 0x88 + 4 * i)) == addr_of(data)) {
            at = i;
            break;
        }
        const f32 t = fl(0x40 + 4 * i);
        if (t < best) {
            best = t;
            at = i;
            h(0x70 + 2 * i) = 0;
        }
    }
    h(0x70 + 2 * at) = u16(u16(h(0x70 + 2 * at)) + 1);
    fl(0x40 + 4 * at) = 20.0f;
    *reinterpret_cast<be<u32>*>(st + 0x88 + 4 * at) = addr_of(data);
}

// @gow2 000b623c
void game_prompt_show_queued2() {
    u8* g = ptr<u8>(u32(g_005761f4));
    auto gw = [g](u32 off) { return u32(*reinterpret_cast<be<u32>*>(g + off)); };
    if (gw(0x1f9c) || gw(0x1fa0) || gw(0x1fa4)) return;
    u32 id = 0;
    for (s32 i = 7; i >= 0; --i) {
        id = *reinterpret_cast<be<u32>*>(g_00577c30 + 0x7c + 4 * u32(i));
        if (id) break;
    }
    // PC: GOWC_PROMPT_TEST=<name>[,<name>...] (without "PB_") shows those button sprites in turn
    static const char* const test = std::getenv("GOWC_PROMPT_TEST");
    if (test && !id) {
        static u32 calls = 0;
        u32 n = 1;
        for (const char* c = test; *c; ++c) n += *c == ',';
        u32 k = (calls++ / 120) % n;
        const char* s = test;
        while (k--) s = std::strchr(s, ',') + 1;
        char buf[0x28] = "PB_";
        std::strncat(buf, s, std::min<size_t>(std::strcspn(s, ","), 0x20));
        id = engine::name_hash(buf, 0);
    }
    game_set_prompt2(g, id);
}

// @gow2 000b3f0c
void prompt_queue_add2(const void* req) {
    u8* q = g_00577c30;
    const u8 tail = q[0x7a];
    if (q[0x79] == tail) return;
    std::memcpy(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(q + 0x74)) + u32(tail) * 0x1c), req, 0x1c);
    if (q[0x79] == 0xff) q[0x79] = tail;
    q[0x7a] = u8((tail + 1) & (q[0x78] - 1));
}

// @gow2 000b3ffc
void prompt_queue_held2(s32 id, s32 a, s32 b, s32 c) {
    if (s32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_005761f4)) + 0x1fa4)) == id) return;
    u8 q[0x20] = {};
    auto* w = reinterpret_cast<be<u32>*>(q);
    w[0] = 0xffffffffu;
    w[1] = 0xffffffffu;
    w[2] = u32(id);
    w[3] = u32(a);
    w[4] = u32(b);
    w[5] = u32(c);
    prompt_queue_add2(q);
}

// @gow2 000b4054
void prompt_queue_note2(s32 id, s32 kind) {
    if (s32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_005761f4)) + 0x1fa0)) == id) return;
    u8 q[0x20] = {};
    auto* w = reinterpret_cast<be<u32>*>(q);
    w[0] = 0xffffffffu;
    w[1] = u32(id);
    w[2] = 0xffffffffu;
    w[3] = u32(kind);
    prompt_queue_add2(q);
}

// @gow2 000b4118
void game_prompt_show2(u8* g, s32 prompt, f32 time, s32 kind);   // 0x3d184
void game_choice_open2(u8* g, s32 choice, s32 kind);   // 0x3c5ec

u32 prompt_queue_take2(void* out) {
    u8* q = g_00577c30;
    const u8 head = q[0x79];
    if (head == 0xff) return 0;
    const u8* e = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(q + 0x74)) + u32(head) * 0x1c);
    std::memcpy(out, e, 0x1c);
    const u8 next = u8((head + 1) & (q[0x78] - 1));
    q[0x79] = next;
    if (q[0x7a] == next) {
        q[0x7a] = 0;
        q[0x79] = 0xff;
    }
    return 1;
}

// @gow2 000b63c0
u32 game_prompt_take_request2() {
    u8* g = ptr<u8>(u32(g_005761f4));
    auto gw = [&g](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(g + off); };
    if (s32(u32(gw(0x304))) != -1) return 0;
    if (u32(gw(0x1fe8)) != 2) return 0;
    struct Request {
        be<s32> prompt;   // 0x00
        be<s32> choice;   // 0x04
        be<s32> held;     // 0x08
        be<s32> flag;     // 0x0c
        be<s32> hint_a;   // 0x10
        be<s32> hint_b;   // 0x14
        be<f32> time;     // 0x18
    } r;
    if (prompt_queue_take2(&r) == 0) return 0;
    if (s32(r.prompt) >= 0) {
        game_prompt_show2(g, s32(r.prompt), f32(r.time), s32(r.flag));
        return 1;
    }
    if (s32(r.choice) >= 0) {
        game_choice_open2(g, s32(r.choice), s32(r.flag));
        return 1;
    }
    const s32 held = r.held;
    if (held < 0) return 1;
    if (s32(r.hint_a) != 0) {
        if (s32(u32(gw(0x14))) != s32(r.hint_a)) {
            gw(0x14) = u32(s32(r.hint_a));
            gw(0x30c) = 2;
            game_prompts_redraw2(addr_of(g));
        }
    } else if (s32(r.hint_b) != 0 && s32(u32(gw(0x18))) != s32(r.hint_b)) {
        gw(0x18) = u32(s32(r.hint_b));
        gw(0x310) = 2;
        game_prompts_redraw2(addr_of(g));
    }
    g = ptr<u8>(u32(g_005761f4));
    gw(0x6c) = u32(s32(r.flag));
    gw(0x1fa4) = u32(held);
    gw(0x324) = u32(held);
    game_prompts_redraw2(addr_of(g));
    if (held == 0) return 1;
    game_hud_off2(g, 1);
    *reinterpret_cast<be<f32>*>(g + 0x1fb0) = 0.0f;
    game_prompt_controls2(g, 1);
    gw(0x394) = 0;
    return 1;
}

// @gow2 000b72e0
void game_flow_play_frame2() {
    u8* game = ptr<u8>(u32(g_005761f4));
    if (u32(g_00577e54)) {
        g_00577e50 = 1;
        g_00577e54 = 0;
        g_00577e58 = 0;
        game_hud_off2(game, 1);
        game_flow_death_start2(s32(u32(g_00577e50)));
        return;
    }
    if (u32(g_00577e58)) {
        g_00577e54 = 0;
        g_00577e58 = 0;
        game_hud_off2(game, 1);
        game_flow_death_start2(s32(u32(g_00577e50)));
        return;
    }
    if (u32(g_00577e5c) || u32(g_00577e60)) {
        g_00577e5c = 0;
        g_00577e60 = 0;
        game_hud_off2(game, 1);
        game_flow_restart_start2();
        return;
    }
    // PC: photo mode (platform/pc_camera.h) holds the world as the pause menu does, without the menu
    if (platform::pc_camera::photo_active()) {
        game_set_pause2(1);
        pc_photo_camera_frame2();
        return;
    }
    platform::pc_camera::note_play_frame();
    if (flow_game_mode_bit2()) game_set_pause2(0);
    game_play_mode2();
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) & ~0x40u;
    if (!u32(g_00577e48) && f32(g_00577e18) > 0.0f) {
        const f32 a = f32(g_00577e18) - f32(g_0056baec);
        g_00577e18 = a;
        fade_colour_set2(g_00577e0c[0], g_00577e0c[1], g_00577e0c[2], a);
        return;
    }
    stats_timers_tick2(g_0057796c, f32(g_0056bafc) * f32(g_0056baf0));
    const u32 held = *reinterpret_cast<const be<u32>*>(g_00822544 + 0x28);
    const u32 changed = held ^ u32(*reinterpret_cast<const be<u32>*>(g_00822544 + 0x2c));
    const u32 pressed = held & changed;
    const u32 released = changed & ~held;
    if (pressed & 0x100) g_00577e64 = 1;
    if (pressed & 0x800) g_00577e68 = 1;
    bool menu = u32(g_00577e48) != 0;
    const bool start_down = u32(g_00577e64) != 0;
    if (!menu && start_down && !u32(g_00577e68) && (released & 0x100)) menu = true;
    if (!menu && platform::g_sysutil->pads_intercepted != 0) menu = true;
    if (menu) {
        game_menu_hud_off2();
        u32 page = 3;
        if (!u32(g_00576830)) page = u32(g_00576834) ? 2u : 1u;
        game = ptr<u8>(u32(g_005761f4));
        *reinterpret_cast<be<u32>*>(game + 0x364) = page;
        game_prompts_redraw2(addr_of(game));
        g_00577e64 = 0;
        g_00577de8 = 0xc;
        g_00577e68 = 0;
    } else if (u32(g_00577e68) && !start_down && (released & 0x800)) {
        game_menu_hud_off2();
        game = ptr<u8>(u32(g_005761f4));
        auto& w22c = *reinterpret_cast<be<u32>*>(game + 0x22c);
        if (u32(w22c) && !(u32(*reinterpret_cast<be<u32>*>(game + 0x3c0)) & 2)) w22c = 0u;
        *reinterpret_cast<be<u32>*>(game + 0x368) = 1u;
        game_prompts_redraw2(addr_of(game));
        g_00577e64 = 0;
        g_00577de8 = 0xd;
        g_00577e68 = 0;
    } else {
        if (released & 0x100) g_00577e64 = 0;
        if (released & 0x800) g_00577e68 = 0;
        if (game_prompt_take_request2() == 0) game_prompt_show_queued2();
    }
    if (u32(g_00577e20)) g_007f0790 = 1;
}

// @gow2 000b5838
void game_set_pause2(s32 mode) {
    const u32 menu = word(addr_of(g_00577c30), 0);
    auto& registry = *ptr<u8>(u32(g_00821fc8));
    auto pause_asked = [&] { *reinterpret_cast<be<u32>*>(&registry + 0x30) = 1; };
    auto resume_asked = [&] { *reinterpret_cast<be<u32>*>(&registry + 0x34) = 1; };
    void* const player = ptr<void>(u32(g_0058b930));
    switch (mode) {
    case 0:
        if (menu == 0) {
            if (u32(g_008223e4) != 0) {
                resume_asked();
                music_player_set_mix2(1.0f, player, 0);
            }
        } else if (u32(g_008223e4) == 0) {
            pause_asked();
        }
        if (menu != 0)
            snd::sound_groups_fade2(1, 1);
        else if (s32(g_00577de8) == 0xf)
            snd::sound_groups_fade2(1, 0x7ebf);
        else if (s32(media::g_movie.stage) != 0xb)
            snd::sound_groups_fade2(0, 0x7fff);
        level_system2().paused = 0;
        return;
    case 1:
        if (u32(g_008223e4) == 0) pause_asked();
        snd::sound_groups_fade2(1, 0x7ebf);
        return;
    case 2:
        if (u32(g_008223e4) != 0) return;
        pause_asked();
        snd::sound_groups_fade2(1, 0x7cbd);
        if (s32(g_00577de8) == 0xd) music_player_set_mix2(0.6f, player, 1);
        return;
    case 3:
        if (u32(g_008223e4) != 0) resume_asked();
        if (u32(g_00577dec) == 0) snd::sound_groups_fade2(1, 0x7fff);
        level_system2().paused = 0;
        return;
    default:
        return;
    }
}

static u32 flow_first_listed2() {
    const u32 head = u32(*reinterpret_cast<be<u32>*>(g_00577c30 + 0xa0)) + 0x360;
    const u32 first = *ptr<be<u32>>(head);
    return first != head ? u32(*ptr<be<u32>>(first + 8)) : 0u;
}

void front_end_mode2();
void display_hold2(u32 v);

// @gow2 000b65f4
void game_menu_hud_off2() {
    u8* g = ptr<u8>(u32(g_005761f4));
    auto gw = [](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_005761f4)) + off); };
    gw(0x398) = 0u;
    gw(0x39c) = 0u;
    g_00577e04 = u32(gw(0x21c));
    gw(0x21c) = 1u;
    g_00577e08 = u32(gw(0x390));
    gw(0x390) = 0u;
    game_hud_off2(g, 0);
    front_end_mode2();
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) | 0x40u;
    display_hold2(1);
}

// @gow2 000b6568
void front_end_mode2() {
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) & ~0x10u;
    auto& w = *ptr<be<u32>>(flow_first_listed2() + 0x100);
    w = u32(w) & ~8u;
    game_view_unlist(ptr<GameView>(u32(g_007f2e44)));
}

// @gow2 000b6680
void game_play_mode2() {
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) | 0x10u;
    auto& w = *ptr<be<u32>>(flow_first_listed2() + 0x100);
    w = u32(w) | 8u;
    game_view_list(ptr<GameView>(u32(g_007f2e44)));
}

// @gow2 000b8210
void game_mode_set2(u32 front_end) {
    const u32 g = u32(g_005761f4);
    const u32 mode = front_end ? 3u : 2u;
    auto at = [g](u32 off) -> be<u32>& { return *ptr<be<u32>>(g + off); };
    if (u32(at(0x1fe8)) != mode) {
        at(0x2018) = 0;
        at(0x304) = mode;
        for (u32 off = 0x1ff0; off <= 0x2014; off += 4) at(off) = 0;
        at(0x424) = 0;
        at(0x1fe8) = mode;
        game_prompts_redraw2(g);
    }
    if (front_end)
        front_end_mode2();
    else
        game_play_mode2();
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) & ~0x40u;
}

// @gow2 000b8334
void game_flow_state10_frame2() {
    game_set_pause2(2);
    if (*reinterpret_cast<be<u32>*>(g_00577c30 + 0x264) != 0u) return;
    game_mode_set2(0);
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0xbu;
}

// @gow2 000b5fc0
void game_flow_quit_to_fade2() {
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1c0) = 0u;
    *reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e8) = 1.1f;
    music_stop_all2(ptr<void>(u32(g_0058b930)), 1.0f);
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 6u;
}

// @gow2 000b5b70
void game_flow_save_frame2() {
    game_set_pause2(1);
    be<s32>& count = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x1cc);
    be<u32>& asked = *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1c8);
    const s32 kind = s32(*reinterpret_cast<be<s32>*>(g_00577c30 + 0x1d0));
    u8* g = ptr<u8>(u32(g_005761f4));
    const s32 n = count;
    if (n == 0) {
        if (u32(g_00576670) == 0) return;
        if (u32(asked) != 0) {
            save_status_reset_for2(kind);
            asked = 0u;
        }
        const s32 r = save_screen_step2();
        if (r == 0) return;
        asked = r == -1 ? 1u : 0u;
        if (r == -1) {
            *reinterpret_cast<be<u32>*>(g + 0x38c) = 0u;
            game_prompts_redraw2(addr_of(g));
        }
        count = 10;
        return;
    }
    count = n - 1;
    if (n - 1 != 0) return;
    if (u32(asked) != 0) {
        *reinterpret_cast<be<u32>*>(g + 0x390) = 0u;
        *reinterpret_cast<be<s32>*>(g + 0x380) = kind;
        game_prompts_redraw2(addr_of(g));
        *reinterpret_cast<be<u32>*>(g + 0x394) = 0u;
        *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0x11u;
        return;
    }
    game_button_targets_all2(g);
    count = 10;
    stat_add2(1, 1);
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1c4) = 1u;
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0x14u;
}

// @gow2 000b6fd4
void game_flow_save_ask2(s32 kind) {
    const u32 st = *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8);
    if (st != 0xb && st != 0xf && st != 0x10) return;
    game_hud_drop2();
    *reinterpret_cast<be<s32>*>(g_00577c30 + 0x1d0) = kind;
    if (u32(kind - 2) <= 2) level_rating_set2();
    u8* g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x390) = 0u;
    *reinterpret_cast<be<s32>*>(g + 0x380) = s32(*reinterpret_cast<be<s32>*>(g_00577c30 + 0x1d0));
    game_prompts_redraw2(addr_of(g));
    *reinterpret_cast<be<u32>*>(g + 0x394) = 0u;
    front_end_mode2();
    if (u32(g_0057678c) != 0) save_player_to_record2(s32(s16(u16(g_005434a0))));
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0x11u;
}

// @gow2 000b71d4
void game_flow_death_start2(s32 kind) {
    if (*reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) != 0xbu) return;
    game_hud_drop2();
    u8* g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x390) = 0u;
    *reinterpret_cast<be<u32>*>(g + 0x394) = 0u;
    *reinterpret_cast<be<s32>*>(g_005436a0 + 0x68) = -1;
    if (kind != 1) {
        const s32 cur = *reinterpret_cast<be<s32>*>(g + 0x29c);
        be<s32>& top = *reinterpret_cast<be<s32>*>(g + 0x158);
        if (!(s32(top) > cur)) top = cur + 1 > 7 ? 7 : cur + 1;
        flow_level_row_fill2();
        if (const u32 pl = u32(g_00577968)) save_hero_to_record2(ptr<u8>(pl));
    }
    *reinterpret_cast<be<s32>*>(g_00577c30 + 0x220) = kind;
    *reinterpret_cast<be<s32>*>(g + 0x374) = kind;
    game_prompts_redraw2(addr_of(g));
    front_end_mode2();
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1cc) = 0u;
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0xfu;
}

// @gow2 000b66f4
void game_flow_save_check_frame2() {
    game_set_pause2(0);
    be<s32>& count = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x1cc);
    const s32 n = count;
    if (n == 0) {
        if (save_shell_check2() != 0) count = 10;
        return;
    }
    count = n - 1;
    if (n - 1 != 0) return;
    u8* g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x38c) = 0u;
    game_prompts_redraw2(addr_of(g));
    game_play_mode2();
    *reinterpret_cast<be<u32>*>(g + 0x394) = 0u;
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 3u;
}

// @gow2 000b60ec
void game_flow_load_frame2() {
    game_set_pause2(0);
    const s32 r = load_screen_step2();
    if (r == 0) return;
    if (r == 1) {
        *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1ec) = 1u;
        game_flow_quit_to_fade2();
        return;
    }
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 7u;
}

// @gow2 00040bf0
void shell_load2() {
    if (const u32 actor = u32(g_00577968)) hero_reset2(ptr<u8>(actor));
    level_load_cancel_except2(nullptr, nullptr);
    level_zone_load2(nullptr, 0);
    LevelSystem2& l = level_system2();
    if (u32(l.levels[0]->flags) & kSlot2Started) level_post2(kLvl2Activate, 0, 0, nullptr);
    if (u32(l.levels[1]->flags) & kSlot2Started) level_post2(kLvl2Activate, 1, 0, nullptr);
    level_post2(kLvl2LoadShell, 0, 0, nullptr);
    l.shell_loaded = 0;
}

// @gow2 00032084
void game_prompt_sounds_stop2(u32 game) {
    engine::c26_obj_stop2(ptr<u8>(u32(*ptr<be<u32>>(game + 0x1fd8))));
    g_005753f8[0xd88] = 0;
    g_005753f8[0xd28] = 0;
    g_005753f8[0xd48] = 0;
    g_005753f8[0xd68] = 0;
}

// @gow2 000b8904
void front_end_start2() {
    g_007f0790 = 0;
    g_00577e20 = 0;
    game_mode_set2(1);
    shell_load2();
    const u32 rel = u32(g_00576790) + 0x408;
    const u32 off = *ptr<be<u32>>(rel);
    std::strcpy(reinterpret_cast<char*>(g_005436a0 + 0x50), ptr<const char>(off ? rel + off : 0));
    g_00577e94 = 1;
    if (s32(*reinterpret_cast<be<s32>*>(g_0058c6d0)) > 0) g_00575198 = 1;
    g_00577ea0 = 0;
    g_00577e54 = 0;
    g_00576830 = 0;
    g_00576834 = 0;
    g_0057678c = 0;
    g_00577e5c = 0;
    g_00577ce0 = 0;
    g_00577cdc = 0;
    g_00577e98 = 0;
    *reinterpret_cast<be<u32>*>(g_00577c30) = 0;
    music_statics_clear2();
    flow_bytes_reset2();
    prompts_reset2();
    rage_counters_clear();
    if (const u32 r = u32(g_follow_vols2.state)) *ptr<be<u16>>(r + 2) = 1;
    music_stop_all2(ptr<void>(u32(g_0058b930)), 0.0f);
    game_prompt_sounds_stop2(u32(g_005761f4));
    g_00577de8 = 1;
}

// @gow2 0010bf7c
void viewports_set_far2(f32 far_plane) {
    auto* v = static_cast<u8*>(engine::find_named("The_Viewport"));
    *reinterpret_cast<be<f32>*>(v + 0x38c) = far_plane;
    *reinterpret_cast<be<u32>*>(v + 0x3a0) = 1u;
    if (auto* v2 = static_cast<u8*>(engine::find_named("The_Viewport2"))) {
        *reinterpret_cast<be<u32>*>(v2 + 0x3a0) = 1u;
        *reinterpret_cast<be<f32>*>(v2 + 0x38c) = far_plane;
    }
}

// PC: GOWC_START_LEVEL=<name> (up to 15 chars, e.g
static void start_level_override2(char* start) {
    const char* sl = std::getenv("GOWC_START_LEVEL");
    if (!sl || !*sl || std::strlen(sl) >= 16) return;
    std::fprintf(stderr, "start: level %s instead of %s\n", sl, start);
    std::strcpy(start, sl);
}

// @gow2 000b67cc
void game_flow_shell_frame2() {
    game_set_pause2(3);
    if (u32(level_system2().shell_loaded) == 0) return;
    level_areas_unload2();
    hero_items_drop2();
    player_entity_thaw2(nullptr);
    hero_stats_start2(ptr<u8>(u32(g_00577968)));
    for (auto* g : {&g_0057676c, &g_00576770, &g_00576774, &g_00576778, &g_0057677c, &g_00576780, &g_00576784})
        *g = 0u;
    actor_sleep_tree2(ptr<u8>(word(u32(g_00577968), 4)));
    game_hud_page_stop2();
    level_shell_enter2();
    level_savept_reload2();
    g_00577df0 = 1;
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) | 0x20u;
    g_00577e28 = 0;
    gowc::harness::gow2_clear_level_load_flags();   // PC: clear any stale menu level_load flags
    viewports_set_far2(-10000.0f);
    g_00577ce0 = 0;
    const u32 rel = u32(g_00576790) + 0x408;
    const u32 off = *ptr<be<u32>>(rel);
    char* start = reinterpret_cast<char*>(g_005436a0 + 0x50);
    std::strcpy(start, ptr<const char>(off ? rel + off : 0));
    start_level_override2(start);
    level_load_with_shell2(start);
    snd::sound_groups_fade2(0, 0x7fff);
    auto& first = *reinterpret_cast<be<u32>*>(g_005436a0 + 0x64);
    if (u32(first) && (u32(g_00578170) || u32(g_00578174))) {
        save_check_restart2();
        g_00577dfc = 0;
        g_00577de8 = 2;
    } else {
        game_play_mode2();
        fade_colour_set2(0.0f, 0.0f, 0.0f, 1.0f);
        g_00577e18 = 1.0f;
        *ptr<be<u32>>(u32(g_005761f4) + 0x394) = 0u;
        g_00577de8 = 3;
    }
    first = 0u;
}

// @gow2 000b8a40
void game_flow_hero_wait_frame2() {
    game_set_pause2(3);
    fade_colour_set2(g_00577e0c[0], g_00577e0c[1], g_00577e0c[2], 1.0f);
    const HeroSlot* hero = level_system2().hero.get();
    if (!(u32(hero->flags) & kSlot2Loaded)) return;
    if (s32(hero->index) != s32(*reinterpret_cast<be<s32>*>(g_00543448 + 0x48))) return;
    if (u32(g_00577e1c) == 0 && u32(g_00577e28) == 0) {
        front_end_start2();
        return;
    }
    game_hud_page_start2();
    g_00577e8c = 1;
    if (u32(g_00577e1c) != 0)
        checkpoint_restart2();
    else
        game_levels_start2(reinterpret_cast<const char*>(g_005436a0 + 0x50), nullptr, 0);
    level_start2(u32(g_00577e1c) == 0 ? 1u : 0u, 1);
    // PC: clear g_00577e28 once a harness menu level_load has launched so later state-9 entries
    if (gowc::harness::gow2_consume_menu_level_load()) g_00577e28 = 0u;
}

// @gow2 000b5f10
// @gow2 000b5d08
void game_flow_state17_frame2() {
    game_set_pause2(1);
    u8* g = ptr<u8>(u32(g_005761f4));
    auto fw = [](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(g_00577c30 + off); };
    if (*reinterpret_cast<be<u32>*>(g + 0x394) == 0u) return;
    const u32 kind = *reinterpret_cast<be<u32>*>(g + 0x390);
    if (kind == 0) {
        game_button_targets_all2(g);
        fw(0x1b8) = 0x14u;
        fw(0x1cc) = 0xau;
        fw(0x1c4) = 1u;
        return;
    }
    if (kind != 1) return;
    controls_lock_set2(1, 0);
    if (u32(g_00576670) == 0) {
        if (const u32 pl = u32(g_00577968)) {
            u8* a = engine::vcall<u8*>(ptr<u8>(word(pl, 4)), 14);
            if (aura_attached_to2(a, "ATT_Chains")) {
                if (!aura_put_away2(a)) {
                    aura_put_away_all2(a);
                    return;
                }
                aura_release2(a);
            }
        }
        level_savept_reload2();
        fw(0x1c0) = 1u;
        fw(0x1c8) = 1u;
        fw(0x1b8) = 0x13u;
    }
    fw(0x1cc) = 0u;
    fw(0x1c4) = 0u;
}

// @gow2 000b5e68
void game_flow_restore_frame2() {
    game_set_pause2(2);
    u8* g = ptr<u8>(u32(g_005761f4));
    if (*reinterpret_cast<be<u32>*>(g + 0x39c) == 0u) return;
    *reinterpret_cast<be<u32>*>(g + 0x21c) = u32(*reinterpret_cast<be<u32>*>(g_00577c30 + 0x1d4));
    g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x390) = u32(*reinterpret_cast<be<u32>*>(g_00577c30 + 0x1d8));
    if (const u32 pl = u32(g_00577968)) hero_state_restore2(ptr<u8>(pl));
    g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x344) = 1000u;
    game_prompts_redraw2(addr_of(g));
    display_hold2(0);
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 0xbu;
}

void game_flow_state7_frame2() {
    game_set_pause2(0);
    u8* g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x38c) = 0u;
    game_prompts_redraw2(addr_of(g));
    g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x394) = 0u;
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 3u;
}

// @gow2 000b5a64
void game_flow_state20_frame2() {
    game_set_pause2(1);
    auto fw = [](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(g_00577c30 + off); };
    auto gw = [](u32 off) -> be<u32>& { return *ptr<be<u32>>(u32(g_005761f4) + off); };
    level_system2().paused = 0;
    fw(0x1c0) = 0u;
    if (u32(fw(0x1c4)) == 0) {
        const u32 left = fw(0x1cc);
        if (left != 0) {
            fw(0x1cc) = left - 1;
            return;
        }
        gw(0x380) = 0u;
        game_prompts_redraw2(u32(g_005761f4));
        gw(0x344) = 1000u;
        game_prompts_redraw2(u32(g_005761f4));
        fw(0x1b8) = 0xbu;
        return;
    }
    if (!save_point_is_start2()) return;
    if (u32(fw(0x1c8)) == 0) {
        gw(0x38c) = 0u;
        game_prompts_redraw2(u32(g_005761f4));
    }
    fw(0x1c4) = 0u;
}

void save_hero_to_record2(u8* player);   // 0x8c814
void game_hud_drop2();                   // 0xb46dc
void game_hud_drop2();                   // 0xb46dc

// @gow2 000b7120
void game_flow_restart_start2() {
    if (s32(g_00577de8) != 0xb) return;
    game_hud_drop2();
    *ptr<be<u32>>(u32(g_005761f4) + 0x390) = 0u;
    *ptr<be<u32>>(u32(g_005761f4) + 0x394) = 0u;
    *ptr<be<u32>>(u32(g_005761f4) + 0x378) = 1u;
    game_prompts_redraw2(u32(g_005761f4));
    front_end_mode2();
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1cc) = 0u;
    if (const u32 pl = g_00577968) save_hero_to_record2(ptr<u8>(pl));
    g_00577de8 = 0x10;
}

// @gow2 000b7d70
// @lib gow2 00372eec strncpy
const char* level_name_variant2(const char* name) {
    char* buf = reinterpret_cast<char*>(g_00577c30 + 0x248);
    std::strncpy(buf, name, 0xf);
    buf[0xf] = 0;
    auto& last = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x258);
    s32 r;
    do {
        r = s32(std::fmaf(engine::rng_next(&engine::g_rng), 3.0f, 1.0f));
    } while (r == s32(last) || r <= 0 || r > 3);
    last = r;
    buf[5] = char(r + '0');
    return buf;
}

// @gow2 000b84f4
void game_flow_fade_out_frame2() {
    game_set_pause2(0);
    const f32 a = f32(g_00577e18) - f32(g_0056baec);
    g_00577e0c[0] = 0.0f;
    g_00577e0c[1] = 0.0f;
    g_00577e0c[2] = 0.0f;
    g_00577e18 = a;
    fade_colour_set2(0.0f, 0.0f, 0.0f, 1.0f - a);
    if (!(f32(g_00577e18) <= 0.0f)) return;
    level_shell_leave2();
    if (u32(g_00577e1c) == 0) {
        game_flow_start2(0);
        return;
    }
    game_hud_page_start2();
    g_00577e8c = 1;
    checkpoint_restart2();
    level_start2(0, 1);
}

// @gow2 000b94ec
void game_flow_level_in_frame2() {
    game_set_pause2(3);
    if (u32(g_00577e94) != 0) return;
    if (u32(g_00577968) == 0) return;
    if (u32(g_00577dec) != 0) {
        g_00577e18 = 1.0f;
        fade_colour_set2(g_00577e0c[0], g_00577e0c[1], g_00577e0c[2], 1.0f);
    }
    if (u32(g_00577e8c) != 0) {
        if (u32(g_00577e1c) == 0) player_entity_thaw2(reinterpret_cast<const char*>(g_005436a0 + 0x50));
        g_00577e8c = 0;
        return;
    }
    if (u32(g_00577e28) != 0 && u32(g_00577e54) == 0 && u32(g_00577e5c) == 0) {
        story_flags_set_all2(ptr<u8>(u32(g_00577968)));
        rage_counters_clear();
    }
    g_00577e70 = 1;
    u8* cr = ptr<u8>(word(u32(g_00577968), 4));
    if (f32(*reinterpret_cast<be<f32>*>(cr + 0x170)) <= 0.0f) return;
    if (save_point_is_start2() == 0) return;
    if (u32(g_00577e9c) != 0 && (word(addr_of(cr), 0x168) & 8) != 0) {
        g_00577e9c = u32(g_00577e9c) - 1;
        return;
    }
    if (u32(g_00577dfc) != 0) {
        g_00577dfc = u32(g_00577dfc) - 1;
        return;
    }
    g_00577e70 = 0;
    if (u32(g_00577e98) != 0) {
        g_00577e98 = 0;
        if (u32(g_00577dec) != 0) play_time_clear2();
        // PC: test option GOWC_NO_CHECKPOINT=1 / harness var no_checkpoint: skip the checkpoint save; off by default
        if (!g_var_no_checkpoint) {
            checkpoint_save2();
            extern bool g_gowc_start_save2;
            g_gowc_start_save2 = true;
        }
    }
    if (u32(g_00577e1c) != 0) g_00577e1c = 0;
    snd::sound_groups_fade2(0, 0x7fff);
    g_00577dec = 0;
    if (u32(g_00577e54) == 0 && u32(g_00577e5c) == 0) {
        game_mode_set2(0);
        g_00577de8 = 0xb;
        return;
    }
    const u32 g = u32(g_005761f4);
    auto at = [g](u32 off) -> be<u32>& { return *ptr<be<u32>>(g + off); };
    if (s32(u32(at(0x304))) == -1 && u32(at(0x1fe8)) == 2) {
        g_00577de8 = 0xb;
        return;
    }
    controls_lock_set2(0, 1);
    if (u32(at(0x1fe8)) != 2) {
        at(0x2018) = 0;
        at(0x304) = 2;
        for (u32 off = 0x1ff0; off <= 0x2014; off += 4) at(off) = 0;
        at(0x424) = 0;
        at(0x1fe8) = 2;
        game_prompts_redraw2(g);
    }
    g_00577dfc = 1;
}

// @gow2 000b422c
u32 save_point_is_start2() {
    const u32 list_at = u32(g_00576790) + 0xc0;
    const s32 off = s32(*ptr<be<u32>>(list_at));
    const u32 data = off != 0 ? list_at + u32(off >> 12) : 0u;
    const s32 idx = s32(level_system2().hero->index);
    const u32 entry = data + u32(idx) * 0x24;
    u32 key = 0;
    if (*ptr<u8>(entry + 0x20) & 2) key = u32(idx) << 16;
    key |= g_005775b8[0x89];
    const NamedSlot2* sp = level_system2().items[0].get();
    const u32 bits = sp->flags;
    if (!(bits & kSlot2Loaded) || s32(key) != s32(sp->arg)) return 0;
    return (bits >> 3) & 1;
}

// @gow2 000b8380
void level_start2(u32 arg, u32 front_end) {
    controls_lock_set2(1, 0);
    if (front_end != 0) {
        game_mode_set2(1);
    } else {
        const u32 g = u32(g_005761f4);
        auto at = [g](u32 off) -> be<u32>& { return *ptr<be<u32>>(g + off); };
        if (u32(at(0x1fe8)) != 1) {
            at(0x2018) = 0;
            at(0x304) = 1;
            for (u32 off = 0x1ff0; off <= 0x2014; off += 4) at(off) = 0;
            at(0x424) = 0;
            at(0x1fe8) = 1;
            game_prompts_redraw2(g);
        }
        if (u32(g_00577dec) == 0) front_end_mode2();
    }
    g_00577de8 = 9;
    g_00577e94 = 1;
    g_00577e98 = arg;
    g_00577e9c = 0x3c;
    g_00577dfc = 0x10;
}

// @gow2 000b85e0
void game_flow_new_game_frame2() {
    game_set_pause2(0);
    const f32 z = 0.0f;
    g_00577e0c[2] = z;
    g_00577e0c[1] = z;
    g_00577e0c[0] = z;
    fade_colour_set2(z, z, z, 1.0f);
    const s32 n = s32(u32(g_00577dfc));
    if (n != 0) {
        const s32 left = n - 1;
        g_00577dfc = u32(left);
        if (left != 0) return;
        if (u32(g_005752c0) != 0 && save_point_is_start2() != 0) {
            g_00577dec = 1;
            level_start2(1, 0);
            const s32 slot = level_slot_find2(reinterpret_cast<const char*>(g_005436a0 + 0x50));
            level_slot_switch2(slot);
            g_00577e94 = u32(left);
            return;
        }
        g_00577dfc = 2;
        return;
    }
    if (u32(g_00577e8c) != 0) {
        if (u32(g_00577e90) == 0) {
            const s32 slot = level_slot_find2(reinterpret_cast<const char*>(g_005436a0 + 0x50));
            if (slot < 0 || !(u32(level_system2().levels[slot]->flags) & kSlot2Started)) return;
            g_00577e90 = 1;
        }
    } else {
        const HeroSlot* hero = level_system2().hero.get();
        if ((u32(hero->flags) & kSlot2Loaded) && s32(hero->index) == s32(*reinterpret_cast<be<s32>*>(g_00543448 + 0x48))) {
            g_00577e90 = 0;
            g_00577e8c = 1;
            const u32 rel = u32(g_00576790) + 0x408;
            const u32 off = *ptr<be<u32>>(rel);
            char* start = reinterpret_cast<char*>(g_005436a0 + 0x50);
            std::strcpy(start, ptr<const char>(off ? rel + off : 0));
            start_level_override2(start);
            level_load_with_shell2(start);
        }
        if (u32(g_00577e90) == 0) return;
    }
    level_shell_leave2();
    game_hud_page_start2();
    g_00577dfc = 2;
}

// @gow2 000b7e24
void game_flow_menu_frame2() {
    if (!(f32(g_00577e18) <= 0.0f)) {
        const f32 a = f32(g_00577e18) - f32(g_0056baec);
        g_00577e18 = a;
        fade_colour_set2(0.0f, 0.0f, 0.0f, a);
        return;
    }
    auto at = [](u8* b, u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(b + off); };
    if (media::pad_code_entered(g_008225c0, 0x8b044410u)) {
        save_unlocks_set2(0xffffffffu);
        at(g_00822544, 0xb0) = 0;
        at(g_00822544, 0xac) = 0;
    }
    if (media::pad_code_entered(g_008225c0, 0x24840410u)) {
        g_00577e20 = u32(g_00577e20) == 0 ? 1u : 0u;
        at(g_00822544, 0xb0) = 0;
        at(g_00822544, 0xac) = 0;
    }
    game_set_pause2(0);
    const u32 asked = g_00577e28;
    render::g_video.mode = u32(render::g_video.mode) & ~0x40u;
    if (asked != 0) {
        engine::rng_seed(&engine::g_rng, u32(render::g_video.frame) * 0x25);
        char* start = reinterpret_cast<char*>(g_005436a0 + 0x50);
        if (u32(g_00576830) != 0) std::strcpy(start, level_name_variant2(ptr<const char>(u32(g_00577e28))));
        else std::strcpy(start, ptr<const char>(u32(g_00577e28)));
        const u32 g = g_005761f4;
        at(ptr<u8>(g), 0x20c) = u32(g_00576834);
        at(ptr<u8>(u32(g_005761f4)), 0x224) = 0;
        at(ptr<u8>(u32(g_005761f4)), 0x220) = 1;
        g_005434a0 = 1;
        at(ptr<u8>(u32(g_005761f4)), 0x3c0) = 0;
        g_00577e24 = 1;
        g_00577e5c = u32(g_00576834);
        g_00577e54 = u32(g_00576830);
        game_flow_quit_to_fade2();
        return;
    }
    u8* g = ptr<u8>(u32(g_005761f4));
    if (u32(at(g, 0x394)) == 0) return;
    at(g, 0x1d8) = 0;
    g = ptr<u8>(u32(g_005761f4));
    s32 choice = s32(u32(at(g, 0x390)));
    // PC: GOWC_NO_LOAD=1 / harness var no_load, not PS3 code: takes a Load pick as New Game
    if (choice == 2 && g_var_no_load) choice = 1;
    if (choice == 2) {
        if (u32(g_00576670) == 0) return;
        save_status_reset_for_load2();
        g_00577de8 = 5;
        return;
    }
    if (choice != 1) return;
    g_00577e8c = 0;
    g_00577e90 = 0;
    g_005434a0 = u16(u32(at(g, 0x220)));
    s32 hero = s32(u32(at(g, 0x224)));
    if (hero == 0) hero = 1;
    hero_load2(hero);
    const s32 diff = s16(u16(g_005434a0));
    g_00577e24 = 1;
    g_00577df0 = 0;
    g_00576788 = 0;
    const u32 bits = g_00578158;
    switch (diff) {
    case 0: g_00576788 = bits & 1; [[fallthrough]];
    case 1: g_00576788 = u32(g_00576788) | (bits & 2); [[fallthrough]];
    case 2: g_00576788 = u32(g_00576788) | (bits & 4); [[fallthrough]];
    case 3: g_00576788 = u32(g_00576788) | (bits & 8); break;
    default: break;
    }
    g = ptr<u8>(u32(g_005761f4));
    u32 on = 0;
    bool test = true;
    if (s32(u32(at(g, 0x3c0))) == 3) {
        if (u32(g_00576788) != 0 || diff == 3) {
            at(g, 0x3c0) = 0;
        } else if (diff == 2) {
            at(g, 0x3c0) = u32(diff);
        } else {
            g_0057678c = u32(at(g, 0x228));
            test = false;
        }
    }
    if (test) {
        g = ptr<u8>(u32(g_005761f4));
        g_0057678c = u32(at(g, 0x228));
        if (u32(g_00576788) != 0 && u32(at(g, 0x228)) != 0) on = 1;
    }
    at(g, 0x20c) = on;
    g_00577de8 = 4;
}

// @gow2 00267bc4
void display_hold2(u32 v) {
    g_0056b914 = 1;
    g_007f0c40 = v;
}

// @gow2 000b3eb8
u32 flow_game_mode_bit2() { return *ptr<be<u32>>(flow_first_listed2() + 0x100) & 8u; }

// @gow2 000b69e4
u32 pad_removed_frame2() {
    auto word = [](u32 off) -> be<u32>& {
        switch (off) {
        case 0x1fc: return g_00577e2c;
        case 0x200: return g_00577e30;
        case 0x204: return g_00577e34;
        case 0x208: return g_00577e38;
        case 0x20c: return g_00577e3c;
        case 0x210: return g_00577e40;
        case 0x214: return g_00577e44;
        default: return g_00577e48;   // 0x218
        }
    };
    auto gw = [](u32 off) -> be<u32>& { return *ptr<be<u32>>(u32(g_005761f4) + off); };
    if (!(u32(s32(g_00577de8) - 2) <= 5)) {
        if (s32(u32(gw(0x304))) != -1) return 0;
        if (u32(gw(0x1fe8)) != 2) return 0;
    }
    const s32 status = *reinterpret_cast<const be<s32>*>(g_00822544 + 8);
    const s32 now = s32(gowc::render::g_video.frame);
    const u32 gone_0 = status == 0 ? 1u : 0u;
    const u32 not_7 = (status ^ 7) != 0 ? 1u : 0u;
    const u32 held = u32(word(0x1fc));
    if (u32(word(0x214)) != 0 || held != 0) {
        const u32 gone = gone_0 | not_7;
        if (gone != 0 || !(now - 4 > s32(u32(word(0x200))))) return 1;
        gw(0x388) = gone;
        game_prompts_redraw2(u32(g_005761f4));
        word(0x204) = 6;
        if (u32(word(0x208)) == 0 && u32(word(0x20c)) == 0) {
            if (u32(word(0x210)) != 0) game_play_mode2();
            else front_end_mode2();
            word(0x1fc) = 0;
            word(0x214) = 0;
            if (u32(word(0x208)) == 0 && u32(word(0x20c)) == 0) {
                game_set_pause2(0);
                word(0x218) = 1;
                gw(0x21c) = 1;
            }
        } else {
            word(0x1fc) = 0;
            word(0x214) = 0;
        }
        word(0x200) = u32(now);
        return 1;
    }
    if ((gone_0 | not_7) != 0 && now - 4 > s32(u32(word(0x200)))) {
        game_set_pause2(1);
        display_hold2(1);
        gw(0x388) = 1;
        game_prompts_redraw2(u32(g_005761f4));
        game_hud_off2(ptr<u8>(u32(g_005761f4)), 0);
        gw(0x21c) = held;
        if (u32(word(0x208)) == 0 && u32(word(0x20c)) == 0) {
            word(0x210) = flow_game_mode_bit2();
            front_end_mode2();
        }
        word(0x200) = u32(now);
        word(0x214) = gone_0;
        word(0x1fc) = not_7;
        return 1;
    }
    const u32 wait = word(0x204);
    if (wait == 0) return 0;
    word(0x204) = wait - 1;
    if (wait - 1 != 0) return 1;
    word(0x218) = 1;
    display_hold2(0);
    return 0;
}

// @gow2 000b6cb8
u32 disc_removed_frame2() {
    auto gw = [](u32 off) -> be<u32>& { return *ptr<be<u32>>(u32(g_005761f4) + off); };
    if (!(u32(s32(g_00577de8) - 2) <= 5)) {
        if (s32(u32(gw(0x304))) != -1) return 0;
        if (u32(gw(0x1fe8)) != 2) return 0;
    }
    const s32 now = s32(gowc::render::g_video.frame);
    const u32 disc = *reinterpret_cast<const be<u32>*>(sound::g_smpd_shared.state_ptr.get() + 0x5ac);
    if (disc == 0) {
        if (u32(g_00577e38) == 0 && u32(g_00577e3c) == 0) return 0;
        if (!(now - 4 > s32(u32(g_00577e4c)))) return 0;
        gw(0x384) = 0;
        game_prompts_redraw2(u32(g_005761f4));
        if (u32(g_00577e44) == 0 && u32(g_00577e2c) == 0) {
            if (u32(g_00577e40) != 0) game_play_mode2();
            else front_end_mode2();
            g_00577e3c = 0;
            g_00577e38 = 0;
            if (u32(g_00577e44) == 0 && u32(g_00577e2c) == 0) {
                game_set_pause2(0);
                display_hold2(0);
                g_00577e48 = 1;
                gw(0x21c) = 1;
            }
        } else {
            g_00577e3c = 0;
            g_00577e38 = 0;
        }
        g_00577e4c = u32(now);
        return 0;
    }
    if (disc == 1) return 0;
    const bool open = disc == 2;
    const u32 mine = open ? u32(g_00577e38) : u32(g_00577e3c);
    if (mine != 0 || !(now - 4 > s32(u32(g_00577e4c)))) return 1;
    game_set_pause2(1);
    display_hold2(1);
    gw(0x384) = open ? 1u : 2u;
    game_prompts_redraw2(u32(g_005761f4));
    game_hud_off2(ptr<u8>(u32(g_005761f4)), 0);
    gw(0x21c) = 0;
    if (u32(g_00577e44) == 0 && u32(g_00577e2c) == 0 && (open ? u32(g_00577e3c) : u32(g_00577e38)) == 0) {
        g_00577e40 = flow_game_mode_bit2();
        front_end_mode2();
    }
    g_00577e4c = u32(now);
    g_00577e38 = open ? 1u : 0u;
    g_00577e3c = open ? 0u : 1u;
    return 1;
}

// @gow2 000b9344
void game_flow_paused_frame2() {
    if (media::pad_code_entered(g_008225c0, 0x8b044410u)) {
        save_unlocks_set2(0xffffffffu);
        if (const u32 pl = g_00577968) hero_stats_fill2(ptr<u8>(pl), 1u);
    }
    game_set_pause2(1);
    auto gw = [](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_005761f4)) + off); };
    if (u32(gw(0x398)) == 0) return;
    gw(0x21c) = u32(g_00577e04);
    const s32 choice = s32(u32(gw(0x390)));
    if (choice == 1) {
        if (u32(g_00576830) != 0) g_00577d8c = 0;
        game_flow_continue2();
    } else if (choice == 2) {
        gw(0x1d8) = 0u;
        game_flow_quit2();
    } else if (choice == 3) {
        g_00577de8 = 0xb;
        g_00577e5c = u32(g_00576834);
        g_00577e54 = u32(g_00576830);
    } else if (choice == 0) {
        gw(0x390) = u32(g_00577e08);
        gw(0x344) = 1000u;
        game_prompts_redraw2(u32(g_005761f4));
        display_hold2(0);
        g_00577de8 = 0xb;
    }
}

// @gow2 000b97a0
void game_flow_frame2() {
    g_00577e48 = 0;
    if (const u32 page = game_object_find2(u32(g_005761f4), ptr<const char>(u32(level_system2()._488)))) {
        if (s32(*ptr<be<s32>>(u32(*ptr<be<u32>>(page + 0xdc)) + 0xc84)) > 1) {
            const u32 pad = pad_removed_frame2();
            if ((pad | disc_removed_frame2()) != 0) return;
        }
    }
    // PC: in play or a menu over it (paused 0xc, 0xd): the controller presets' Start / Select swap applies there
    platform::pc_camera::note_flow(s32(g_00577de8) >= 0xb && s32(g_00577de8) <= 0xd);
    if (s32(g_00577de8) == 0xc) {
        game_flow_paused_frame2();
        return;
    }
    if (s32(g_00577de8) == 0xb && u32(g_00577e24) != 0) {
        play_time_clear2();
        g_00577e24 = 0;
    } else {
        play_time_add2(g_0056baec);
    }
    const u32 state = u32(s32(g_00577de8));
    if (state > 0x14) return;
    if (void (*f)() = kStateFrame2[state]) f();
}

// @gow2 000b9ab8
u32 game_update2() {
    music_frame2(ptr<void>(u32(g_0058b930)));
    auto* level = reinterpret_cast<engine::ObjClass*>(level_perm_or_innermost2());
    engine::ObjClass* m = engine::obj_class_of(&level->hdr);
    m->vt->slot_40(m, &level->hdr);
    game_flow_frame2();
    engine::ObjClass* world = engine::world_class();
    world->vt->slot_44(world);
    return 0;
}

// @gow2 000b46dc
void game_hud_drop2() {
    game_prompt_drop2(ptr<u8>(u32(g_005761f4)), 1);
    game_hud_off2(ptr<u8>(u32(g_005761f4)), 1);
}

// @gow2 000b7b20
void game_flow_to_death2() {
    if (s32(g_00577de8) != 0xb) return;
    game_hud_drop2();
    music_stop_all2(ptr<void>(u32(g_0058b930)), 0.5f);
    music_player_set_mix2(3.0f, ptr<void>(u32(g_0058b930)), 1);
    controls_lock_set2(0, 1);
    auto gw = [](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(ptr<u8>(u32(g_005761f4)) + off); };
    gw(0x390) = 0u;
    gw(0x370) = 1u;
    game_prompts_redraw2(u32(g_005761f4));
    gw(0x394) = 0u;
    front_end_mode2();
    g_00577de8 = 0xe;
}

// @gow2 000b4690
void game_death_fade2() {
    *reinterpret_cast<be<f32>*>(g_00577c30 + 0x160) = f32(*reinterpret_cast<be<f32>*>(g_005436a0));
    render::fade_start2(static_cast<const u8*>(engine::find_named2("TWRP_DeathEffect", nullptr)));
}

// @gow2 000b6014
void game_flow_death2() {
    if (s32(g_00577de8) != 0xb) return;
    game_hud_drop2();
    stat_add2(0, 1);
    music_stop_all2(ptr<void>(u32(g_0058b930)), 0.5f);
    music_player_set_mix2(3.0f, ptr<void>(u32(g_0058b930)), 1);
    u8* g = ptr<u8>(u32(g_005761f4));
    *reinterpret_cast<be<u32>*>(g + 0x390) = 0u;
    *reinterpret_cast<be<u32>*>(g + 0x36c) = 1u;
    game_prompts_redraw2(addr_of(g));
    *ptr<be<u32>>(u32(g_005761f4) + 0x394) = 0u;
    game_death_fade2();
    g_00577de8 = 0xe;
}

namespace {
be<u32>& flow_w(u32 off) { return *reinterpret_cast<be<u32>*>(g_00577c30 + off); }
be<u32>& game_w(u32 off) { return *ptr<be<u32>>(u32(g_005761f4) + off); }
}

// @gow2 000c9d2c
void continue_word_set2(u32 v) { g_0054ecf8 = v; }

// @gow2 000b4538
s32 death_timer_running2() { return f32(*reinterpret_cast<be<f32>*>(g_00577c30 + 0x160)) > 0.0f ? 1 : 0; }

// @gow2 000b455c
s32 death_timer_tick2() {
    be<f32>& t = *reinterpret_cast<be<f32>*>(g_00577c30 + 0x160);
    const f32 left = f32(t) - f32(g_0056baec);
    t = left;
    return left <= 0.0f ? 1 : 0;
}

// @gow2 000b65e4
void death_timer_clear2() {
    flow_w(0x160) = 0u;
    front_end_mode2();
}

// @gow2 0008cc10
s32 player_death_offer2(u32) {
    if (u32(u16(u16(g_005434a0) - 1)) > 1) return 0;
    const u32 deaths = *reinterpret_cast<be<u32>*>(g_005775b8 + 0x58);
    const s32 k = s8(*ptr<u8>(u32(g_00576790) + 0x14));
    const u32 r = deaths - (deaths / u32(k)) * u32(k);
    const s32 sr = s32(r);
    const s32 sgn = sr >> 31;
    const s32 abs_r = (sgn ^ sr) - sgn;
    return s32(u32(abs_r - 1) >> 31);
}

// @gow2 000b87f0
void game_flow_continue2() {
    flow_bytes_reset2();
    prompts_reset2();
    blood_pools_reset2();
    game_prompt_drop2(ptr<u8>(u32(g_005761f4)), 0);
    continue_word_set2(0);
    if (u32(game_w(0x3ac)) != 0) continue_word_set2(1);
    render::fade_stop2();
    const f32 one = 1.0f;
    *reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e8) = one;
    fade_colour_set2(f32(*reinterpret_cast<be<f32>*>(g_00577c30 + 0x1dc)), f32(*reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e0)),
                     f32(*reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e4)), one);
    music_stop_all2(ptr<void>(u32(g_0058b930)), 0.0f);
    game_prompt_sounds_stop2(u32(g_005761f4));
    game_play_sound2(ptr<void>(u32(g_005761f4)), 0, "SND_MM_RESTART_YES");
    if (u32(g_00576830) != 0) {
        flow_w(0xa4) = 0u;
        flow_w(0x1f4) = 1u;
        flow_w(0x180) = 0u;
    }
    flow_w(0x1ec) = 0u;
    checkpoint_restart2();
    level_start2(0, 1);
}

// @gow2 000b8b80
void game_flow_quit2() {
    render::fade_stop2();
    front_end_start2();
    game_play_sound2(ptr<void>(u32(g_005761f4)), 0, "SND_MM_QUIT_YES");
}

// @gow2 000b91a8
void game_flow_death_frame2() {
    const s32 running = death_timer_running2();
    if (running != 0) {
        game_set_pause2(0);
        if (death_timer_tick2() == 0) return;
        u32 screen = 2;
        if (u32(flow_w(0x1f8)) == 0) {
            if (const u32 pl = u32(g_00577968); pl && player_death_offer2(pl) != 0) screen = 3;
        }
        game_w(0x390) = 0u;
        game_w(0x36c) = screen;
        game_prompts_redraw2(u32(g_005761f4));
        game_w(0x394) = 0u;
        death_timer_clear2();
        return;
    }
    game_set_pause2(1);
    if (u32(game_w(0x394)) == 0) return;
    music_player_set_mix2(1.0f, ptr<void>(u32(g_0058b930)), 0);
    const s32 choice = s32(u32(game_w(0x390)));
    if (choice == 1) {
        flow_w(0x1d8) = u32(running);
        game_flow_quit2();
        return;
    }
    if (choice == 2) {
        flow_w(0x270) = 1u;
    } else if (choice == 3) {
        g_00577de8 = 0xb;
        flow_w(0x224) = u32(g_00576830);
        flow_w(0x22c) = u32(g_00576834);
        return;
    } else if (choice != 0) {
        return;
    }
    game_flow_continue2();
}

void flow_level_results2();             // 0xb5028
void script_start_reset2(u32 v);        // 0x1a04c
}
namespace gowc::engine { void c13_global_parts_release2(); }   // 0x28eacc
namespace gowc::game {

// @gow2 000b6308
void game_flow_level_restart2() {
    if (const u32 pl = u32(g_00577968)) hero_stats_start2(ptr<u8>(pl));
    music_statics_clear2();
    flow_w(0x15c) = 0u;
    flow_w(0x1f4) = 1u;
    flow_w(0x180) = 0u;
    flow_w(0xa4) = 0u;
    flow_bytes_reset2();
    prompts_reset2();
    blood_pools_reset2();
    game_prompt_drop2(ptr<u8>(u32(g_005761f4)), 0);
    continue_word_set2(0);
    if (game_w(0x3ac) != 0u) continue_word_set2(1);
    engine::c13_global_parts_release2();
}

// @gow2 000b8f14
void game_flow_results_frame2() {
    if (flow_game_mode_bit2()) front_end_mode2();
    controls_lock_set2(0, 1);
    game_set_pause2(0);
    gowc::render::g_video.mode = u32(gowc::render::g_video.mode) & ~0x40u;
    be<s32>& count = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x1cc);
    if (s32(count) != 0) {
        const s32 n = s32(count) - 1;
        count = n;
        if (n != 0) return;
        script_start_reset2(0);
        for (u32 off : {0x1dcu, 0x1e4u, 0x1e0u}) *reinterpret_cast<be<f32>*>(g_00577c30 + off) = 0.0f;
        *reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e8) = 1.0f;
        fade_colour_set2(0.0f, 0.0f, 0.0f, 1.0f);
        char name[0x10] = {'C', 'm', 'b', 't', '1', '1', 0};
        name[4] = char(s32(game_w(0x29c)) + 0x30);
        game_levels_start2(level_name_variant2(name), nullptr, 0);
        level_start2(1, 1);
        return;
    }
    be<s32>& done = *reinterpret_cast<be<s32>*>(g_005436a0 + 0x68);
    if (s32(game_w(0x29c)) != s32(done)) {
        flow_level_results2();
        done = s32(game_w(0x29c));
    }
    if (game_w(0x394) == 0u) return;
    const u32 sel = game_w(0x390);
    switch (sel) {
    case 0:
        if (s32(game_w(0x29c)) <= 7) game_w(0x29c) = u32(s32(game_w(0x29c)) + 1);
        [[fallthrough]];
    case 5:
        game_flow_level_restart2();
        flow_w(0x1cc) = 2u;
        return;
    case 6:
        flow_w(0x228) = 1u;
        game_flow_save_ask2(5);
        return;
    case 1:
        music_statics_clear2();
        flow_w(0x15c) = 0u;
        game_flow_continue2();
        return;
    case 2:
    case 3:
        game_w(0x1d8) = sel == 3 ? 1u : 0u;
        game_flow_quit2();
        return;
    case 4: {
        game_w(0x390) = 0u;
        game_w(0x394) = 0u;
        flow_w(0x220) = 1u;
        done = -1;
        game_w(0x374) = 1u;
        game_prompts_redraw2(u32(g_005761f4));
        return;
    }
    default:
        return;
    }
}

s32 game_msg_number2(void*, s32 n);     // 0x303d8
void game_alt_levels_pick2(u8* g);      // 0x3062c

// @gow2 000b8bc0
void game_flow_alt_frame2() {
    game_set_pause2(1);
    be<s32>& count = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x1cc);
    if (s32(count) != 0) {
        const s32 n = s32(count) - 1;
        count = n;
        if (n != 0) return;
        script_start_reset2(1);
        game_flow_level_restart2();
        for (u32 off : {0x1e4u, 0x1e0u, 0x1dcu}) *reinterpret_cast<be<f32>*>(g_00577c30 + off) = 0.0f;
        *reinterpret_cast<be<f32>*>(g_00577c30 + 0x1e8) = 1.0f;
        fade_colour_set2(0.0f, 0.0f, 0.0f, 1.0f);
        char name[0x10] = {'F', 'r', 'e', 'e', '1', '1', 0};
        const s32 k = s32(game_w(0x2b0));
        if (k != 0) {
            name[5] = char(k + 0x30);
        } else {
            be<s32>& last = *reinterpret_cast<be<s32>*>(g_00577c30 + 0x274);
            s32 r;
            do {
                r = s32(std::fmaf(engine::rng_next(&engine::g_rng), 3.0f, 1.0f));
            } while (s32(last) == r || r <= 0 || r > 3);
            last = r;
            name[5] = char(r + 0x30);
        }
        game_levels_start2(name, nullptr, 0);
        g_0057676c = u32(game_w(0x2a0));
        g_00576770 = u32(game_w(0x2a4));
        g_00576774 = u32(game_w(0x2a8));
        g_005434a0 = u16(u32(game_w(0x2ac)));
        level_start2(1, 1);
        return;
    }
    for (u32 k = 0; k < 3; ++k) {
        be<s32>& seen = *reinterpret_cast<be<s32>*>(g_005436a0 + 0x6c + k * 4);
        const s32 msg = s32(game_w(0x2c4 + k * 0x10));
        if (s32(seen) == msg) continue;
        seen = msg;
        const s32 v = game_msg_number2(ptr<u8>(u32(g_005761f4)), msg);
        game_w(0x2bc + k * 0x10) = u32(v);
        game_w(0x2b8 + k * 0x10) = v == 0 ? 1u : u32(v);
    }
    if (game_w(0x394) == 0u) return;
    switch (s32(game_w(0x390))) {
    case 0:
        game_alt_levels_pick2(ptr<u8>(u32(g_005761f4)));
        flow_w(0x1cc) = 2u;
        return;
    case 2:
    case 3:
        game_w(0x1d8) = s32(game_w(0x390)) == 3 ? 1u : 0u;
        game_flow_quit2();
        return;
    case 6:
        flow_w(0x230) = 1u;
        game_flow_save_ask2(6);
        return;
    default:
        return;
    }
}

}
