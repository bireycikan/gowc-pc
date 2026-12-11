#include <cstring>

#include "gow1/render/video.h"
#include "gow1/engine/object.h"
#include "gow1/game/actor.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/game_object.h"
#include "gow1/game/level_system.h"
#include "gow1/game/player.h"
#include "gow1/game/player_aim_b.h"
#include "gow1/savedata/save_data.h"

extern "C" {
extern gowc::u8 g_0053b060[0x118];
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_00563a08[];
extern gowc::be<gowc::u32> g_0053b178;
}

namespace gowc::game {

struct MusicPlayer;
MusicPlayer* music_player();
void music_player_stop(MusicPlayer* p, f32 fade);
void music_player_set_mix(f32 fade, MusicPlayer* p, u32 mix);
void game_set_pause(s32 mode);
u32 save_point_ready();
void game_flow_clear_08();
void game_flow_start_bonus();
u32 level_savept_loaded();
void game_memory_card_targets_reset(Game* g);

namespace {

be<u32>& fw(u32 off) { return *reinterpret_cast<be<u32>*>(g_0053b060 + off); }
be<f32>& ff(u32 off) { return *reinterpret_cast<be<f32>*>(g_0053b060 + off); }
be<s32>& flow_state() { return *reinterpret_cast<be<s32>*>(g_0053b060 + 0x20); }
Game* game() { return g_game_statics.game.get(); }
be<u32>& gw(u32 off) { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(game()) + off); }

const be<f32>* kept_row(u32 row) { return &ff(0xd4 + row * 0x10); }

}

// @gow1 000a62f0
u32 shell_camera_slide(s32 out) {
    auto* mai = reinterpret_cast<engine::Instance*>(reinterpret_cast<bep<engine::Instance>*>(g_0053b060 + 0xd0)->get());
    if (!mai) return 0;
    const f32 elapsed = f32(g_0052b74c) + f32(ff(8));
    ff(8) = elapsed;
    f32 t = elapsed * 0.5f;
    if (t <= 1.0f) {
        if (out == 0) t = 1.0f - t;
        for (u32 r = 0; r < 3; ++r)
            for (u32 c = 0; c < 4; ++c) mai->local.m[r * 4 + c] = f32(kept_row(r)[c]);
        mai->local.m[12] = t * 6.5f + f32(kept_row(3)[0]);
        mai->local.m[13] = f32(kept_row(3)[1]) + 0.0f;
        mai->local.m[14] = f32(kept_row(3)[2]) + 0.0f;
        mai->local.m[15] = f32(kept_row(3)[3]) + 0.0f;
        engine::node_touch(mai);
        gw(0x1bc) = 0;
        g_0053b178 = 1;
        return 1;
    }
    if (u32(g_0053b178) != 0) {
        gw(0x1bc) = 1;
        g_0053b178 = 0;
    }
    if (out != 0) return 0;
    std::memcpy(&mai->local, g_0053b060 + 0xd4, sizeof(engine::Mat4));
    engine::node_touch(mai);
    return 0;
}

// @gow1 000a2d70
void game_flow_hero_load(s32 arg) {
    fw(0x30) = u32(arg);
    level_hero_load(s32(gw(0x1c4)));
    flow_state() = 8;
}

// @gow1 000a2e04
void game_flow_to_death() {
    if (s32(flow_state()) != 0xb) return;
    game_hud_drop();
    music_player_stop(music_player(), 0.5f);
    music_player_set_mix(3.0f, music_player(), 1);
    controls_lock_set(0, 1);
    gw(0x278) = 0;
    gw(0x260) = 1;
    game_prompts_redraw(game());
    gw(0x27c) = 0;
    render::g_video._4c = 0;
    flow_state() = 0xe;
}

// @gow1 000a34f8
void game_flow_after_save_frame() {
    game_set_pause(1);
    if (u32(fw(0x58)) != 0) {
        if (s32(fw(0x5c)) == 1 && save_point_ready() == 0) return;
        if (u32(fw(0x60)) == 0) {
            Game* g = game();
            gw(0x274) = 0;
            game_prompts_redraw(g);
        }
        fw(0x58) = 0;
        return;
    }
    const u32 n = fw(0x64);
    if (n != 0) {
        fw(0x64) = n - 1;
        return;
    }
    Game* g = game();
    gw(0x268) = 0;
    game_prompts_redraw(g);
    flow_state() = 0xb;
}

// @gow1 000a35dc
void game_flow_save_screens_frame() {
    game_set_pause(1);
    const u32 n = fw(0x64);
    if (n != 0) {
        const u32 left = n - 1;
        fw(0x64) = left;
        if (left != 0) return;
        if (u32(fw(0x60)) != 0) {
            gw(0x278) = left;
            Game* g = game();
            gw(0x268) = u32(fw(0x5c));
            game_prompts_redraw(g);
            gw(0x27c) = left;
            flow_state() = 0xf;
            return;
        }
        game_memory_card_targets_reset(game());
        fw(0x64) = 10;
        flow_state() = 0x12;
        fw(0x58) = 1;
        return;
    }
    if (s32(fw(0x5c)) == 1 && level_savept_loaded() == 0) return;
    if (u32(fw(0x60)) != 0) {
        savedata::save_screens_begin(s32(fw(0x5c)) == 1 ? 1 : 0);
        fw(0x60) = 0;
    }
    const s32 r = savedata::save_screen_step();
    if (r == 0) return;
    const u32 done = r == -1 ? 1 : 0;
    fw(0x60) = done;
    if (done != 0) {
        Game* g = game();
        gw(0x274) = 0;
        game_prompts_redraw(g);
    }
    fw(0x64) = 10;
}

// @gow1 000a3798
void game_flow_save_question_frame() {
    game_set_pause(1);
    Game* g = game();
    if (u32(gw(0x27c)) == 0) return;
    const u32 answer = gw(0x278);
    if (answer == 0) {
        game_memory_card_targets_reset(g);
        flow_state() = 0x12;
        fw(0x64) = 10;
        fw(0x58) = 1;
        return;
    }
    if (answer != 1) return;
    controls_lock_set(1, 0);
    if (s32(fw(0x5c)) == 1 && level_savept_loaded() == 0) {
        auto* pc = ptr<PlayerCtl>(u32(g_player_obj));
        auto* actor = reinterpret_cast<engine::Actor*>(pc->creature.get());
        auto* aura = reinterpret_cast<CreatureAura* (*)(engine::Actor*)>(actor->vt.get()[13])(actor);
        if (aura_put_away(aura) == 0) {
            aura_put_away_all(aura);
            return;
        }
        aura_release(aura);
        level_savept_reload();
    }
    fw(0x60) = 1;
    flow_state() = 0x11;
    fw(0x64) = 0;
    fw(0x58) = 0;
}

// @gow1 000a38d8
void game_flow_menu_over_game_frame() {
    game_set_pause(2);
    if (u32(gw(0x284)) == 0) return;
    gw(0x1bc) = u32(fw(0x28));
    gw(0x278) = u32(fw(0x2c));
    if (u32(g_player_obj) != 0) player_stats_from_game(ptr<PlayerCtl>(u32(g_player_obj)));
    flow_state() = 0xb;
}

// @gow1 000a3bc0
void game_flow_fade_out_frame() {
    game_set_pause(0);
    const f32 t = f32(ff(0x34)) - f32(g_0052b74c);
    ff(0x34) = t;
    f32 alpha = 1.0f;
    if (!(t <= 0.0f)) alpha = t < 1.0f ? 1.0f - t : 0.0f;
    auto* fade = reinterpret_cast<be<f32>*>(g_00563a08);
    fade[0] = 0.0f;
    fade[1] = 0.0f;
    fade[2] = 0.0f;
    fade[3] = alpha;
    if (!(t <= 0.0f)) return;
    level_shell_leave();
    game_flow_hero_load(1);
}

// @gow1 000a3c98
void game_flow_save_check_frame() {
    game_set_pause(0);
    const u32 n = fw(0x64);
    if (n == 0) {
        if (savedata::save_start_check() != 0) fw(0x64) = 10;
        return;
    }
    fw(0x64) = n - 1;
    if (n - 1 != 0) return;
    Game* g = game();
    gw(0x274) = 0;
    game_prompts_redraw(g);
    flow_state() = 3;
    render::g_video._4c = 1;
}

// @gow1 000a66cc
void game_flow_load_back_frame() {
    game_set_pause(0);
    const u32 moving = shell_camera_slide(0);
    if (moving != 0) return;
    gw(0x1a8) = 2;
    level_shell_enter(0);
    gw(0x27c) = moving;
    flow_state() = 3;
}

// @gow1 000a6744
void game_flow_load_frame() {
    game_set_pause(0);
    if (shell_camera_slide(1) != 0) return;
    const s32 r = savedata::load_screen_step();
    if (r == 0) return;
    if (r == 1) {
        fw(0xc4) = u32(r);
        game_flow_start_bonus();
        return;
    }
    game_flow_clear_08();
    flow_state() = 7;
}

}

