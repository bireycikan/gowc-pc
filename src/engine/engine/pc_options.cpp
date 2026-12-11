#include "gow1/engine/flash_player.h"
#include "platform/pc_menu.h"
#include "platform/settings.h"

#include <cmath>
#include <cstring>
#include <unordered_map>

namespace gowc::engine {

namespace {
be<u32> g_words[platform::settings::kKeyCount];
double g_frame_frac = 0.0;
s32 g_frame_offset = 0;
std::unordered_map<const void*, s32> g_flash_offset;
}

void pc_frame_step(f32 step) {
    if (!platform::settings::fps_unlocked()) return;
    g_frame_frac += double(step) * 60.0 - 1.0;
    const double whole = std::floor(g_frame_frac);
    g_frame_offset += s32(whole);
    g_frame_frac -= whole;
}

void pc_flash_start(const void* player) { g_flash_offset[player] = g_frame_offset; }

s32 pc_flash_ticks(const void* player, s32 ticks) {
    const auto it = g_flash_offset.find(player);
    return it == g_flash_offset.end() ? ticks : ticks + g_frame_offset - it->second;
}

bool pc_option_get(const char* name, u32* type, const void** val) {
    const int k = platform::settings::menu_var(name);
    if (k < 0) return false;
    const auto key = platform::settings::Key(k);
    g_words[k] = u32(platform::settings::menu_value(key, platform::settings::get(key)));
    *type = 7;
    *val = &g_words[k];
    return true;
}

bool pc_option_set(const char* name, u32 type, const void* val) {
    if (std::strcmp(name, "PC_Controls") == 0) {
        platform::pc_menu::open();
        return true;
    }
    const int k = platform::settings::menu_var(name);
    if (k < 0) return false;
    const auto key = platform::settings::Key(k);
    platform::settings::set(key, platform::settings::from_menu(key, value_int(type, val)));
    return true;
}

}
