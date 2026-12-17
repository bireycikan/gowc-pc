#include "gow1/engine/flash_player.h"
#include "platform/pc_menu.h"
#include "platform/settings.h"

#include <cmath>
#include <cstring>
#include <unordered_map>

namespace gowc::engine {

namespace {
be<u32> g_words[platform::settings::kKeyCount];
double g_frame_frac = 0.0;                         // PC: unlocked frame rate: game time against video frames
s32 g_frame_offset = 0;
std::unordered_map<const void*, s32> g_flash_offset;
}

// PC: with an unlocked frame rate the Flash movies (menus
void pc_frame_step(f32 step) {
    if (!platform::settings::fps_unlocked()) return;
    g_frame_frac += double(step) * 60.0 - 1.0;
    const double whole = std::floor(g_frame_frac);
    g_frame_offset += s32(whole);
    g_frame_frac -= whole;
}

// PC: the 60 Hz frames a frame steps at the PS3's frame rate (frame_timing_update / GOW2's frame_timing_update2
f32 pc_even_frames(f32 frames, f32 percent, f32 least) {
    static f32 ahead = 0.0f;
    if (platform::settings::fps_unlocked()) {
        ahead = 0.0f;
        return frames;
    }
    const f32 real = percent < 400.0f ? percent / 100.0f : 4.0f;
    if (frames > least) frames = std::fmax(least, frames - ahead);
    ahead = std::fmin(std::fmax(ahead + frames - real, 0.0f), 1.0f);
    return frames;
}

void pc_flash_start(const void* player) { g_flash_offset[player] = g_frame_offset; }

s32 pc_flash_ticks(const void* player, s32 ticks) {
    const auto it = g_flash_offset.find(player);
    return it == g_flash_offset.end() ? ticks : ticks + g_frame_offset - it->second;
}

namespace {
constexpr const char* kResNames[4] = {"720p", "1080p", "1440p", "4K"};
s32 g_res_frame = -1;
s32 g_res_of[3] = {};
u32 g_res_gen = 0;

void res_sync() {
    const s32 c = platform::pc_menu::resolution_step();
    if (g_res_frame < 0) {
        static const s32 kFrame[4] = {0, 1, 1, 2};
        g_res_frame = kFrame[c];
    } else if (g_res_of[g_res_frame] == c) {
        return;
    }
    for (s32 f = 0; f < 3; ++f) g_res_of[f] = (c + f - g_res_frame + 4) % 4;
    ++g_res_gen;
}

void res_set(s32 v) {
    res_sync();
    v = (v % 3 + 3) % 3;
    const s32 d = (v - g_res_frame + 3) % 3;
    if (d == 0) return;
    const s32 step = d == 1 ? 1 : 3;
    const s32 c = (g_res_of[g_res_frame] + step) % 4;
    g_res_of[v] = c;
    g_res_of[3 - v - g_res_frame] = (c + step) % 4;
    g_res_frame = v;
    ++g_res_gen;
    platform::pc_menu::set_resolution_step(c);
}
}

const char* pc_res_label(s32 f) {
    res_sync();
    return kResNames[g_res_of[(f % 3 + 3) % 3]];
}
u32 pc_res_label_gen() {
    res_sync();
    return g_res_gen;
}

bool pc_option_get(const char* name, u32* type, const void** val) {
    const int k = platform::settings::menu_var(name);
    if (k < 0) return false;
    const auto key = platform::settings::Key(k);
    if (key == platform::settings::kRenderScale) {
        res_sync();
        g_words[k] = u32(g_res_frame);
        *type = 7;
        *val = &g_words[k];
        return true;
    }
    g_words[k] = u32(platform::settings::menu_value(key, platform::settings::get(key)));
    *type = 7;
    *val = &g_words[k];
    return true;
}

bool pc_option_set(const char* name, u32 type, const void* val) {
    // PC: the Options lists' "PC Settings" row (GOW1 flash_movie.cpp, GOW2 flp_load2.cpp) sets PS2_PC_Controls
    if (std::strcmp(name, "PC_Controls") == 0) {
        platform::pc_menu::open(platform::pc_menu::kSettings);
        return true;
    }
    const int k = platform::settings::menu_var(name);
    if (k < 0) return false;
    const auto key = platform::settings::Key(k);
    if (key == platform::settings::kRenderScale) {
        res_set(value_int(type, val));
        return true;
    }
    platform::settings::set(key, platform::settings::from_menu(key, value_int(type, val)));
    return true;
}

}
