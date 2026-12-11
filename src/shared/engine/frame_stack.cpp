#include "gow1/engine/frame_registry.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_006cffa0[0x10];
}

namespace gowc::engine {

namespace {

struct FrameStack {
    bep<void> top;        // 0x00
    bep<bep<void>> data;  // 0x04
    be<u32> index;        // 0x08
    be<u32> capacity;     // 0x0c
};
static_assert(sizeof(FrameStack) == 0x10);

FrameStack& frames() { return *reinterpret_cast<FrameStack*>(g_006cffa0); }

}

// @gow1 001b6ec4 @gow2 002aa898
void frame_stack_init() {
    auto* f = static_cast<be<u32>*>(mem::alloc(8));
    f[1] = 0;
    FrameStack& s = frames();
    s.top = f;
    s.index = u32(s.index) - 1;
    s.data.get()[u32(s.index)] = f;
}

// @gow1 001b69fc @gow2 002aa754
void* top_frame() { return frames().top.get(); }

// @gow1 001b6ae8 @gow2 002aa778
void* current_frame() { return frames().data.get()[u32(frames().index)].get(); }

}
