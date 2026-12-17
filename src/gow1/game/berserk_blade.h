#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct BerserkBladeStage {
    be<f32> scale;              // +0x00
    char blade_object[0x18];    // +0x04
};
GOWC_SIZE(BerserkBladeStage, 0x1c);
extern BerserkBladeStage g_berserk_blade_stages[3];   // 0x562268

}
