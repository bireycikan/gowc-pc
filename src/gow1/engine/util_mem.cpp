#include "gow1/mem/heap.h"

namespace gowc::engine {

// @gow1 0016ce94
void mem_static_init_empty() {}
// @gow1 0016ce90 @gow1 0016ce98 @gow2 002628c4 @gow2 002628c8 @gow2 002628cc
void mem_nop() {}

// @gow1 0016d368 @gow2 00262adc @gow1 0016d3dc @gow2 00262be8 @gow1 0016d3e0 @gow2 00262bec
void mem_free_forward(void* p) { mem::free(p); }

}
