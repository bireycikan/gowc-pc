#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

u32 lcg_rand15();                          // 0x3d8a78
void seed_random(u16 seed);                // 0x3d8aa0
s32 get_random_index();                    // 0x3d8b80

}
