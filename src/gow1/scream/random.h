#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

u32 lcg_rand15();
void seed_random(u16 seed);
s32 get_random_index();

}
