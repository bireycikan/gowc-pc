#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct SubTrackState {   // 0x561f28
    be<u32> main_bolt;          // 0x561f28
    be<f32> flash_time;         // +0x04
    be<s16> flash_on;           // +0x08
    be<s16> flash_rate;         // +0x0a
    be<s16> flash_off;          // +0x0c
    be<s16> flash_light;        // +0x0e
    be<f32> vectors[3][4];      // +0x10
    be<u32> unk_40;             // +0x40
    be<u32> unk_44;             // +0x44
    be<s32> unk_48;             // +0x48
    be<u32> unk_4c[4];          // +0x4c
    be<f32> unk_5c;             // +0x5c
    be<f32> unk_60;             // +0x60
    be<f32> unk_64;             // +0x64
    be<f32> unk_68;             // +0x68
    be<f32> rect_a[4];          // +0x6c
    be<f32> rect_b[4];          // +0x7c
    be<f32> unk_8c;             // +0x8c
    be<u32> lit_stamp;          // +0x90
    u8 _unk_94[4];
    be<s32> unk_98;             // +0x98
    be<f32> flash_left;         // +0x9c
};
GOWC_OFFSET(SubTrackState, unk_40, 0x40);
GOWC_OFFSET(SubTrackState, rect_a, 0x6c);
GOWC_OFFSET(SubTrackState, unk_98, 0x98);
GOWC_SIZE(SubTrackState, 0xa0);
extern SubTrackState g_sub_track_state;   // 0x561f28

void sub_track_flash_update();   // 0xe9dbc
void sub_track_update();         // 0xeac38

}
