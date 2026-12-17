#include "gow1/mem/heap.h"

extern "C" {
extern gowc::bep<void> g_00810340;
}

namespace gowc::engine {
void spurs_manager_construct(void* self);
}

namespace gowc::boot {

// @gow1 0014f3dc @gow2 00242310
void spurs_setup() {
    mem::heap_push(mem::g_heaps.bp);
    void* spurs = mem::alloc(0x38);
    engine::spurs_manager_construct(spurs);
    g_00810340 = spurs;
    mem::heap_pop();
}

}
