#include "gow1/engine/heap_array.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

extern const HeapArrayVt g_model_data_array_vt;   // 0x4d5ae8
extern const HeapArrayVt g_class4_array_vt;       // 0x4d5c10

namespace {
struct EmptyModelDesc {
    be<u32> id;          // 0x00
    be<u32> ring;        // 0x04
    HeapArray class8;    // 0x08
    HeapArray model_data;   // 0x20
    HeapArray class4;    // 0x38
    be<u32> _50;         // 0x50
    be<u32> _54;         // 0x54
    be<u64> _58;         // 0x58
    be<u64> _60;         // 0x60
    u8 _68[0x40];        // 0x68
};
static_assert(sizeof(EmptyModelDesc) == 0xa8);
}

// @gow1 0038cd20
u32 model_desc_make_empty(ObjClass*) {
    auto* d = static_cast<EmptyModelDesc*>(mem::alloc(sizeof(EmptyModelDesc)));
    d->ring = 0;
    d->id = 0x2000f;
    heap_array_init(&d->class8, &g_class8_array_vt, 0);
    heap_array_init(&d->model_data, &g_model_data_array_vt, 0);
    heap_array_init(&d->class4, &g_class4_array_vt, 0);
    d->_58 = 0;
    d->_60 = ~u64(0);
    d->_50 = 0;
    return addr_of(d);
}

}
