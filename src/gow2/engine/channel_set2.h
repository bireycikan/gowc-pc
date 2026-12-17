#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct ChannelSet2 {
    bep<const void> vt;      // 0x00
    bep<u8> owner;           // 0x04
    bep<const u8> desc;      // 0x08
    bep<be<f32>> value;      // 0x0c
    bep<be<f32>> prev;       // 0x10
    be<u32> _14;             // 0x14
    be<u64> bits;            // 0x18
    be<u64> prev_bits;       // 0x20
};
GOWC_SIZE(ChannelSet2, 0x28);

void channel_set_construct2(ChannelSet2* s, void* owner, const void* desc);   // 0x2b3124

}
