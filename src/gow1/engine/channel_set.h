#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct ChannelInput {        // 0x10
    u8 byte, channel, bias, range;
    be<f32> offset, scale;
    be<u32> table;           // 0x0c
};
struct ChannelButton {       // 0x08
    u8 pad_bit, bit, _2[2];
    be<u32> kind;            // 0x04
};
struct ChannelRange {        // 0x0c
    be<f32> lo, hi;
    be<u32> _8;
};
GOWC_SIZE(ChannelInput, 0x10);
GOWC_SIZE(ChannelButton, 0x8);
GOWC_SIZE(ChannelRange, 0xc);

struct ChannelDesc {
    be<u32> inputs;          // 0x00
    be<u32> input_count;     // 0x04
    be<u32> combos;          // 0x08
    be<u32> combo_count;     // 0x0c
    be<u32> codes;           // 0x10
    be<u32> code_count;      // 0x14
    be<u32> ranges;          // 0x18
    be<u32> channels;        // 0x1c
};

struct ChannelSet {
    bep<const void> vt;          // 0x00
    bep<u8> owner;               // 0x04
    bep<const ChannelDesc> desc; // 0x08
    bep<be<f32>> value;          // 0x0c
    bep<be<f32>> prev;           // 0x10
    be<u32> bits;                // 0x14
    be<u32> prev_bits;           // 0x18
    be<u32> code_bits;           // 0x1c
};
GOWC_SIZE(ChannelSet, 0x20);

void channel_set_construct(ChannelSet* s, void* owner, const void* desc);   // 0x1be6cc
void channel_set_destruct(ChannelSet* s);                                   // 0x1be560
void channel_set_destroy(ChannelSet* s);                                    // 0x1be4e8
void channel_set_set_desc(ChannelSet* s, const void* desc);                 // 0x1be158
void channel_set_update(ChannelSet* s);                                     // 0x1be160

}
