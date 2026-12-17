#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct FadeKeys {
    be<f32> key[4][4];    // 0x00
    be<f32> length[3];    // 0x40
    be<s32> value[4];     // 0x4c
    be<f32> total;        // 0x5c
};
GOWC_SIZE(FadeKeys, 0x60);

struct FadeOutput {
    be<f32> time;         // 0x00
    be<u32> state;        // 0x04
    be<s32> red;          // 0x08
    be<s32> green;        // 0x0c
    be<s32> blue;         // 0x10
    be<s32> alpha;        // 0x14
    be<s32> value;        // 0x18
    be<u32> dirty;        // 0x1c
    be<s16> request;      // 0x20
    u8 _22[2];
};
GOWC_SIZE(FadeOutput, 0x24);

FadeOutput& fade_output();   // 0x52b264

void fade_start(const FadeKeys* f);   // 0x171c1c
void fade_update();                   // 0x171d14
void fade_nop();                      // 0x171f50
void fade_frame();                    // 0x172910

}
