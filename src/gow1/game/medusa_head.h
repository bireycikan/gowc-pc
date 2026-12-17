#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct GazeEffectSettings {
    be<f32> distance;              // +0x00
    be<f32> cone_base_radius;      // +0x04
    be<f32> cone_top_radius;       // +0x08
    be<f32> drain;                 // +0x0c
    be<f32> flash_distance;        // +0x10
    be<f32> flash_cone_base_radius;   // +0x14
    be<f32> flash_cone_top_radius;    // +0x18
    be<f32> flash_points;          // +0x1c
    be<u32> allow_flash_freeze;    // +0x20
    be<f32> nuke_points;           // +0x24
    be<u32> allow_nuke;            // +0x28
    be<u16> freeze_factor;         // +0x2c
    be<u16> flash_freeze_factor;   // +0x2e
    char beam_object[0x18];     // +0x30
    char flash_object[0x18];    // +0x48
};
GOWC_SIZE(GazeEffectSettings, 0x60);
extern GazeEffectSettings g_gaze_effects[3];   // 0x562110

}
