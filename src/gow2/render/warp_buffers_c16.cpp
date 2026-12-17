#include "gow2/render/effects.h"

#include "gow1/mem/heap.h"

namespace gowc::render {

void warp_block_construct(be<f32>* w);   // 0x2c7c38

namespace {
template <class T>
void rel_set(be<s32>& field, T* p) {   // 0x42d684
    field = s32(addr_of(p) - addr_of(&field));
}
void* heap16(u32 size) { return mem::heap_alloc(mem::heap_current(), size, 0x10); }
}

// @gow2 002cd340 @gow2 002cd60c
void warp_buffers_construct_for_c16(WarpBuffers* w, const u8* state) {
    rel_set(w->rel[0], state);
    for (int i = 1; i < 8; i++) w->rel[i] = 0;
    rel_set(w->rel[8], heap16(8));
    rel_set(w->rel[9], heap16(0x20));
    w->ready = 0;
    switch (state[1]) {
    case 1: rel_set(w->rel[1], mem::alloc(0x1c)); break;
    case 2: rel_set(w->rel[2], mem::alloc(8)); break;
    case 3: rel_set(w->rel[3], mem::alloc(0x18)); break;
    case 4: rel_set(w->rel[4], heap16(0x20)); break;
    default: break;
    }
    switch (state[2]) {
    case 2: {
        auto* b = static_cast<be<f32>*>(heap16(0x50));
        warp_block_construct(b);
        rel_set(w->rel[6], b);
        break;
    }
    case 3: rel_set(w->rel[7], heap16(0x40)); break;
    case 1: rel_set(w->rel[5], heap16(0x20)); break;
    default: break;
    }
}

}
