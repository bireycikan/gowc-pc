#include "gow1/game/sub_track.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::be<gowc::u32> g_00563a1c;
}

namespace gowc::game {

namespace {
struct LightTarget {
    u8 _unk_00[0x10];
    be<u32> flags;            // +0x10
    u8 _unk_14[0xe4];
    be<u32> light_set;        // +0xf8
};
GOWC_OFFSET(LightTarget, flags, 0x10);
GOWC_OFFSET(LightTarget, light_set, 0xf8);
}

// @gow1 000e9dbc
void sub_track_flash_update() {
    SubTrackState& s = g_sub_track_state;
    u8* level_obj = ptr<u8>(u32(g_hero_cam));
    const f32 t = f32(s.flash_time) - f32(g_0052b750);
    s.flash_time = t;
    if (t <= 0.0f) {
        if (s16(s.flash_on) != -1) *reinterpret_cast<be<s32>*>(level_obj + 0x8b0) = s16(s.flash_on);
        s.flash_time = 1.0f / f32(s16(s.flash_rate)) + f32(s.flash_time);
    } else {
        if (s16(s.flash_off) != -1) *reinterpret_cast<be<s32>*>(level_obj + 0x8b0) = s16(s.flash_off);
    }
    if (s16(s.flash_light) == -1) return;

    auto* target = ptr<LightTarget>(u32(g_00563a1c));
    const u32 lights = addr_of(&s.vectors);
    if (u32(target->light_set) != lights) {
        target->light_set = lights;
        target->flags = u32(target->flags) | 2;
    }
    s.unk_98 = -1;
    s.lit_stamp = u32(render::g_video.frame);
}

// @gow1 000eac38
void sub_track_update() {
    SubTrackState& s = g_sub_track_state;
    s.flash_left = f32(s.flash_left) - f32(g_0052b750);
    if (f32(s.flash_left) >= 0.0f) sub_track_flash_update();
}

}
