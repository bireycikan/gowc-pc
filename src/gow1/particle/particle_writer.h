#pragma once
#include "gowc/types.h"
#include "gow1/engine/c13_part.h"

namespace gowc::particle {

struct ParticleBlock {
    be<f32> seed[4];          // 0x00
    be<f32> center[3];        // 0x10
    be<f32> radius;           // 0x1c
    be<u32> next;             // 0x20
    be<f32> birth;            // 0x24
    be<s16> _28, _2a;         // 0x28
    be<s16> used;             // 0x2c
    be<s16> qwords;           // 0x2e
};
GOWC_SIZE(ParticleBlock, 0x30);

struct ParticleWriter {
    u8 scratch[0x10];               // 0x00
    be<u32> stream[4];              // 0x10
    be<u32> stride1;                // 0x20
    be<s32> count;                  // 0x24
    be<f32> birth;                  // 0x28
    bep<const u8> format;           // 0x2c
    bep<ParticleBlock> block;       // 0x30
    bep<engine::C13Part> system;    // 0x34
    be<s32> remaining;              // 0x38
    be<u32> copy_src;               // 0x3c
    be<u32> copy_dst;               // 0x40
    be<s32> copy_qwords;            // 0x44
};
GOWC_SIZE(ParticleWriter, 0x48);

inline be<f32>* writer_field(ParticleWriter& w, u8 code, u8 align_mask) {
    return ptr<be<f32>>(u32(w.stream[code & 3]) + (code & align_mask));
}

s32 writer_advance(ParticleWriter& w);

void writer_begin(ParticleWriter* w, engine::C13Part* system, s32 count);   // 0x19682c
void writer_next_batch(ParticleWriter* w);                                  // 0x19678c

struct ParticleSpan {
    f32 birth;
    u32 stream0;
    u32 stream1;
    u32 copy;
    u32 block;
};
s32 part_alloc_particles(engine::C13Part* p, s32 want, ParticleSpan* out);   // 0x1964f4
void rand_stir(be<f32>* out, const f32 in[4], s32 times);                    // 0x1963f8
ParticleBlock* part_block_alloc(engine::ObjClass* mgr);                       // 0x197714

bool part_update_world(engine::C13Part* p, u64 stamp);   // 0x196968
f32 part_camera_fade(engine::C13Part* p);                 // 0x196a64
f32 nearest_camera_distance(f32 x, f32 y, f32 z);

}
