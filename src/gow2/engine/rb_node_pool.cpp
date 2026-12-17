#include "gow1/engine/rb_tree.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_00821ea4[0x108];
}

namespace gowc::engine {

// @gow2 002abf3c
void rb_node_pool_init() {
    RbNodePool& r = rb_nodes();
    if (r.pool) return;
    mem::Heap* previous = mem::heap_current();
    void* block = mem::heap_alloc(mem::g_root_heap.get(), 0x402bc, 8);
    mem::Heap* h = mem::heap_create(block, 0x402bc, "RB NODE Heap", 0, 0);
    mem::Pool* p = mem::pool_create(h, 0x10, 0x4000, 0, 0x10);
    r.pool = p;
    r.base = (u32(uintptr_t(p->heap->lo.get())) & ~0xfu) + 0x10;
    mem::heap_set_current(previous);
}

// @gow2 002aaf0c
void dyna_desc_register_pending() {
    u8* q = g_00821ea4;
    auto* root = reinterpret_cast<bep<RbNode>*>(q + 0x104);
    for (u32 i = 0; i < q[0]; ++i) {
        const u32 d = *reinterpret_cast<be<u32>*>(q + 4 + 4 * i);
        rb_node_create(root, d, *ptr<be<u32>>(d));
    }
    q[0] = 0;
}

}
