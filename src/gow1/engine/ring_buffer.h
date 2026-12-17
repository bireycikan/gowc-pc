#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct RingBuffer {
    bep<u8> data;     // 0x00
    be<s32> write;    // 0x04
    be<s32> read;     // 0x08
    be<s32> size;     // 0x0c
    be<s32> count;    // 0x10
};
GOWC_SIZE(RingBuffer, 0x14);

void ring_construct(RingBuffer* b, u32 size);              // 0x1e7d40
void ring_destruct(RingBuffer* b);                         // 0x1e7c94
u8* ring_take(RingBuffer* b, s32 n);                       // 0x1e7b34
u8* ring_commit(RingBuffer* b, s32 n);                     // 0x1e7b70
u8* ring_write(RingBuffer* b, s32 n, const void* src);     // 0x1e7bac
u8* ring_read(RingBuffer* b, s32 n, void* dst);            // 0x1e7d9c

}
