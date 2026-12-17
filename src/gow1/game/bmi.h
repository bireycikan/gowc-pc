#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct SpringAnimSet {
    be<u16> ids_a[8];      // +0x00
    be<u16> id_10;         // +0x10
    u8 _unk_12[2];
    be<f32> weight_14;     // +0x14
    be<u16> ids_b[4];      // +0x18
    be<f32> weight_20;     // +0x20
};
GOWC_SIZE(SpringAnimSet, 0x24);
extern SpringAnimSet g_spring_anim_sets[4];   // 0x53ae38

}
