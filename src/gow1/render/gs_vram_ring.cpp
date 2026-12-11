#include "gow1/mem/heap.h"
#include "gow1/render/gs_layout.h"
#include "gow1/render/gs_texture.h"

extern "C" {
}

namespace gowc::render {


void vram_ring_remove(GsTexture* t, void*);

// @gow1 00185e9c
void vram_slot_touch(GsTexture* t) {
    if (t->flags & kGsTexAlpha) return;
    if (u32(render::g_gs_vram.table_pools[u32(t->block_table)]) != 0) return;
    render::g_gs_vram.ring_newest = addr_of(t);
}

void vram_slot_free(u8* slot);

}
