#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

namespace {
struct RecordRing {
    bep<RecordRing> next, prev;   // 0x00
    bep<void> item;               // 0x08
};
}

// @gow1 001d729c
void c30_record_done(ObjClass*, void*, ObjHdr* o) {
    auto& ring_word = *reinterpret_cast<bep<RecordRing>*>(reinterpret_cast<u8*>(o) + 4);
    RecordRing* ring = ring_word.get();
    if (!ring) return;
    for (RecordRing* n = ring->next.get(); n != ring; n = n->next.get()) {
        auto* item = static_cast<u8*>(n->item.get());
        if (obj_class(*reinterpret_cast<be<u32>*>(item)) != 4) continue;
        bep<ObjHdr>* owner = reinterpret_cast<bep<bep<ObjHdr>>*>(item + 0x24)->get();
        *owner = o;
    }
    ring = ring_word.get();
    if (ring) {
        set_link_pool(static_cast<mem::Pool*>(ring->item.get()));
        for (RecordRing* n = ring->next.get(); n != ring;) {
            RecordRing* next = n->next.get();
            link_free(n);
            n = next;
        }
        ring->prev = ring;
        ring->next = ring;
        mem::pool_free(link_pool(), ring);
    }
    ring_word = nullptr;
}

}
