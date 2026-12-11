#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::game {

// @gow1 00149ddc @gow1 00149ea8 @gow2 0023c6dc @gow2 0023c7a8
void record_links_free(u8* r) {
    if (const u32 buf = *reinterpret_cast<be<u32>*>(r + 0x20)) mem::free_checked(ptr<void>(buf));
    struct Ring {
        bep<Ring> next, prev;
        bep<void> item;
    };
    auto& field = *reinterpret_cast<be<u32>*>(r + 4);
    if (auto* ring = ptr<Ring>(u32(field))) {
        engine::set_link_pool(static_cast<mem::Pool*>(ring->item.get()));
        for (Ring* n = ring->next.get(); n != ring;) {
            Ring* next = n->next.get();
            engine::link_free(n);
            n = next;
        }
        ring->prev = ring;
        ring->next = ring;
        mem::pool_free(engine::link_pool(), ring);
    }
    field = 0;
}

}
