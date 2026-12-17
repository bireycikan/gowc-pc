#pragma once
#include "gowc/types.h"
#include "gow1/engine/c13_part.h"
#include "gow1/particle/particle_writer.h"

namespace gowc::fx {

struct BlockIter {
    u8 scratch[0x10];                   // 0x00
    be<u32> base[6];                    // 0x10
    be<u32> stride1;                    // 0x28
    be<s32> count;                      // 0x2c
    be<f32> step;                       // 0x30
    u8 format[12];                      // 0x34
    bep<engine::C13Part> part;          // 0x40
    bep<particle::ParticleBlock> block; // 0x44
};
GOWC_SIZE(BlockIter, 0x48);

void block_iter_setup(BlockIter* it);                                   // 0x195810
void block_iter_begin(BlockIter* it, engine::C13Part* part, f32 step);  // 0x195bcc

inline be<f32>* block_iter_read(BlockIter& it, u8 code, u8 align_mask) {
    return ptr<be<f32>>(u32(it.base[2 + (code & 3)]) + (code & align_mask));
}
inline be<f32>* block_iter_write(BlockIter& it, u8 code, u8 align_mask) {
    return ptr<be<f32>>(u32(it.base[2 - (code & 3)]) + (code & align_mask));
}

inline void block_iter_next(BlockIter& it) {
    const s32 n = s32(it.count) - 1;
    it.base[2] = u32(it.base[2]) + u32(it.base[5]) * 16;
    it.base[1] = u32(it.base[1]) + u32(it.stride1) * 16;
    it.base[3] = u32(it.base[3]) + u32(it.stride1) * 16;
    it.count = n;
    if (n != 0) return;
    const u32 next = u32(it.block->next);
    it.block = ptr<particle::ParticleBlock>(next);
    if (next != 0) block_iter_setup(&it);
}

}
