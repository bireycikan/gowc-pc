#pragma once
#include "gowc/types.h"

namespace gowc::spu {

void particle_job(const u8* job, u8* buffer);

constexpr u32 kParticleBufferBytes = 0x20000 + 0x1000;

}
