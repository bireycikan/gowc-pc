#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct SubTrackRanges {
    be<u32> cancel;             // 0x562018
    be<u32> allow_movement;     // +0x04
    be<u16> range_a[3];         // +0x08
    be<u16> range_b[3];         // +0x0e
};
GOWC_SIZE(SubTrackRanges, 0x14);
extern SubTrackRanges g_sub_track_ranges;   // 0x562018

struct SubTrackParams {
    be<f32> unk_00[4];          // +0x00
    be<f32> unk_10[4];          // +0x10
    be<u32> unk_20;             // +0x20
    be<f32> unk_24[3];          // +0x24
    be<u16> unk_30;             // +0x30
    be<u16> unk_32;             // +0x32
    be<u16> unk_34;             // +0x34
    be<u16> unk_36;             // +0x36
};
GOWC_SIZE(SubTrackParams, 0x38);
extern SubTrackParams g_sub_track_params[3];   // 0x56202c

}
