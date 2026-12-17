#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

u32 sphere_tree_size(u32 n);   // 0x18f8c0

namespace {
be<u32>& w32(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
}

// @gow1 00191bb0
void c0f_sphere_tree_alloc(ObjClass* c) {
    s32 n = 0;
    for (ObjLink* l = c->active.get(); l; l = l->next.get()) {
        ObjHdr* h = obj_from_active_link(l);
        if (u16(h->state) & 3) continue;
        if (u32(w32(ptr<u8>(u32(w32(h, 0x18))), 0xf0)) & 2) continue;
        if (u64(*reinterpret_cast<be<u64>*>(reinterpret_cast<u8*>(h) + 0xc0)) & 0x4000000000000000ull) continue;
        if (n > 0x3ff) break;
        ++n;
    }
    w32(c, 0x54) = u32(n);
    w32(c, 0x58) = 0u;
    if (u32(w32(c, 0x50)) != 0) mem::free(ptr<void>(u32(w32(c, 0x50))));
    if (n <= 0) return;
    mem::heap_push(ptr<mem::Heap>(u32(w32(ptr<u8>(u32(w32(c, 0x44))), 0x74))));
    const u32 nodes = sphere_tree_size(u32(n));
    void* buf = mem::heap_alloc(mem::heap_current(), (u32(n) + nodes * 5) * 4, 0x20);
    w32(c, 0x50) = addr_of(buf);
    w32(c, 0x5c) = u32(n) * 4 + addr_of(buf);
    mem::heap_pop();
}

}
