#include "gow1/engine/rumble.h"
#include "gow1/vfs/tweak_template.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b658;
}

namespace gowc::game {

extern bep<engine::RumblePlayer> g_rumble_player;   // 0x53b64c
extern be<u32> g_rumble_0053b654;                   // 0x53b654

// @gow1 000b5700
u32 rumble_one_shot(s32 ref) {
    auto& left = reinterpret_cast<be<f32>&>(g_rumble_0053b654);
    if (f32(left) <= 0.0f) {
        auto* inst = reinterpret_cast<u8*>(vfs::template_instance(g_0053b658.get(), u16(ref), true));
        left = f32(*reinterpret_cast<be<f32>*>(inst + 0x9c));
        engine::rumble_player_set_param(g_rumble_player.get(), 100.0f, 0);
        engine::rumble_player_start(g_rumble_player.get(), reinterpret_cast<const engine::RumbleEffect*>(inst + 0x14));
    }
    if (f32(left) > 0.0f) {
        const f32 t = f32(left) - f32(g_0052b74c);
        left = t;
        if (t <= 0.0f) engine::rumble_player_release(g_rumble_player.get());
        engine::rumble_player_update(g_rumble_player.get());
    }
    return f32(left) > 0.0f ? 1u : 0u;
}

}
