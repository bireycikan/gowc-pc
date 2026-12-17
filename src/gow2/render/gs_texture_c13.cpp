#include "gowc/types.h"
#include "gow1/render/gs_layout.h"
#include "gow1/render/gs_texture.h"
#include "engine/render/draw_passes_shared.h"

extern "C" {
extern gowc::be<gowc::u32> g_00823d3c;
}

namespace gowc::render {
void gs_texture_send_frame2(GsTexture* t);   // 0x2d8b7c
void gs_texture_lock_42(GsTexture* t);       // 0x2d86e0

namespace {
bool owns_slot(const GsTexture* t) {
    return t->vram && u32(*reinterpret_cast<const be<u32>*>(t->vram.get() + 4)) == addr_of(t);
}
}

// @gow2 0027ba14
void vram_slot_touch2(GsTexture* t) {
    if (t->flags & kGsTexAlpha) return;
    if (u32(g_gs_vram.table_pools[u32(t->block_table)]) != 0) return;
    g_gs_vram.ring_newest = addr_of(t);
    g_00823d3c = 1u;
}

// @gow2 002d8d88
s32 gs_texture_upload2(GsTexture* t) {
    if (!(t->flags & kGsTexInVram)) {
        t->uploads = u32(t->uploads) + 1;
        if (!owns_slot(t)) t->vram = vram_slot_take(t);
        t->sent_frame = u16(t->frame);
        gs_texture_send_frame2(t);
        t->flags = t->flags | kGsTexInVram;
        return 1;
    }
    vram_slot_touch2(t);
    if (u16(t->frame) == u16(t->sent_frame)) return 0;
    t->sent_frame = u16(t->frame);
    t->uploads = u32(t->uploads) + 1;
    gs_texture_send_frame2(t);
    return 1;
}

// @gow2 00297820
s32 tex_layer_upload2(TexLayer* l) {
    u32 changed = 0;
    if (l->clut) {
        changed = u32(gs_texture_upload2(l->clut.get()));
        gs_texture_lock_42(l->clut.get());
    }
    GsTexture* t = l->texture.get();
    if (t) {
        changed |= u32(gs_texture_upload2(t));
        gs_texture_lock_42(l->texture.get());
        t = l->texture.get();
    }
    const s32 uploads = s32(u32(t->uploads));
    if (s32(l->upload_stamp) == uploads) {
        GsTexture* c = l->clut.get();
        if (!c || s32(u32(c->uploads)) == s32(l->clut_stamp)) return s32(changed);
    }
    l->upload_stamp = uploads;
    if (GsTexture* c = l->clut.get()) l->clut_stamp = s32(u32(c->uploads));
    return 1;
}

}
