#include "gow1/engine/heap_array.h"

namespace gowc::particle {

// @gow1 0019689c @gow2 0028cf7c
void owner_array_push(u8* owner, u32 v) { engine::heap_array_push(reinterpret_cast<engine::HeapArray*>(owner + 0x10), v); }

}
