#include <cmath>
#include <cstring>

#include "gowc/game.h"
#include "gow1/core/trig.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/material_pages.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/mem/heap.h"
#include "gow1/render/gs_texture.h"
#include "gow1/render/material.h"
#include "gow1/render/microcode.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "gow1/render/vif_packet.h"
#include "engine/render/draw_passes_shared.h"

extern "C" {
extern gowc::be<gowc::u32> g_006a2498;
extern gowc::be<gowc::u32> g_006a249c, g_006a24a0;
extern gowc::be<gowc::u32> g_006a24a4;
extern gowc::be<gowc::u32> g_006a24a8;
extern gowc::be<gowc::u32> g_006a24b0;
extern gowc::be<gowc::u32> g_006a24b4[2];
extern gowc::be<gowc::u32> g_006a24bc;
extern gowc::be<gowc::u32> g_006a24c0;
extern gowc::be<gowc::f32> g_006a24d4[3];
extern gowc::be<gowc::u32> g_0069e1c8;
extern gowc::be<gowc::u32> g_0052b56c[13];
extern gowc::be<gowc::u32> g_006d0a24;
extern gowc::be<gowc::u64> g_006a24e0[5];
extern gowc::be<gowc::u32> g_006a0fd8;
extern gowc::be<gowc::u32> g_006a0fdc;
extern gowc::be<gowc::u32> g_006a0ffc;
extern gowc::bep<gowc::render::View> g_006a0fe0;
}

namespace gowc::engine {
void part_shader_hook(u32 shader);   // 0x19fac8
struct Obj;
struct ObjClass;
void material_anim_late_ext(Obj* mat);   // 0x18f5c4
}
namespace gowc::render {
void gs_texture_lock_42(GsTexture* t);   // 0x1df95c
}

namespace gowc::render {
struct PassList;
}

namespace gowc::render::vif {
void begin_dma2(u32 tag, u32 word1);                              // 0x170b18
void dma_ref_unpack(u32 addr, u32 qwc, u32 vu_addr, u32 offset);  // 0x170780
}

namespace gowc::render {

namespace {

MicrocodeTable* mc_table() { return ptr<MicrocodeTable>(u32(g_006a24bc)); }

struct DrawNode {
    bep<DrawNode> next;   // 0x00
    be<u32> chunk;        // 0x04
    be<u32> source;       // 0x08
    be<u32> part;         // 0x0c
    be<f32> fade;         // 0x10
    u8 lod;               // 0x14
    u8 strip;             // 0x15
    u8 second;            // 0x16
    u8 _17;
};
GOWC_SIZE(DrawNode, 0x18);

u32 word(u32 addr, u32 off) { return *ptr<be<u32>>(addr + off); }

void put(u32 v) {
    *g_0069e1d0.get() = v;
    g_0069e1d0 = g_0069e1d0.get() + 1;
}

void ref_with_nops(u32 qwc, u32 addr) {
    vif::align16();
    be<u32>* p = g_0069e1d0.get();
    g_0069e1d0 = p + 2;
    p[1] = addr;
    p[0] = qwc | 0x30000000u;
    put(0);
    put(0);
}

}

// @gow1 0019ae9c
void draw_debug_print(u32, ...) {}

// @gow1 0019bb60
void vu_buffers_mark() {
    vif::begin_dma(0x10000000);
    put(0x01000101);
    for (int i = 0; i < 2; ++i) {
        const u32 t = 1 - u32(g_006a24b0);
        g_006a24b0 = t;
        vif::begin_unpack(g_006a24b4[t], 0x60000000, 0);
        put(0x80008000u);
        vif::end_unpack();
    }
    vif::end_dma();
}

// @gow1 0019bc64
void vu_buffers_reset() {
    if (u32(g_006a2498) != 0x1010) {
        g_0069e1c8 = 0;
        vu_upload_ref_base(0x1010, 0x1020, 0, 0);
        microcode_reload_all(mc_table());
    }
    g_006a24b4[1] = 0xf6;
    g_006a24b0 = 0;
    g_006a24b4[0] = 0x24b;
    vu_buffers_mark();
}

namespace {

// @gow1 001a1294 @gow2-twin 002be7f4 @gow1 0019f608 @gow2-twin 00296f28
void pass_list_note(PassListView*, u32, u32, u32, u32) {}

// @gow1 001a15f4 @gow2-twin 002beb54 @gow1 0019f64c @gow2-twin 00296f6c
void pass_list_clear(PassListView* p, u32 group, u32 half) {
    PassTable* t = &p->tables[group][half != 0 ? 1 : 0];
    if (u32(t->capacity) == 0) return;
    u32 i = 0;
    do {
        ptr<be<u32>>(u32(t->words))[i] = 0u;
        ++i;
    } while (i < u32(t->capacity));
}

struct FlushState {
    u32 shown[2];
    u32 prev;
};

u32 flush_begin(FlushState& st, const DrawNode* n, u32& block) {
    const u32 t = 1 - u32(g_006a24b0);
    g_006a24b0 = t;
    const u32 vu = g_006a24b4[t];
    block = word(word(u32(n->source), 0), 0);
    if (st.shown[t] != block) {
        vif::dma_ref_unpack(block, 5, vu, 0x40);
        st.shown[u32(g_006a24b0)] = block;
    }
    if (block != st.prev) ref_with_nops(4, word(block, 0x148 + u32(g_006a24b0) * 4));
    return vu;
}

u32 chunk_matrix(u32 chunk, const DrawNode* n, u32 i) {
    const u32 rows = word(chunk, 0xc) * word(chunk, 4) * *ptr<u8>(chunk + 0x18);
    const u32 at = chunk + (*ptr<be<u16>>(chunk + 0xa) * n->lod + i) * 4 + (rows << 4) + 0x20;
    return word(at, 0);
}

void flush_end(const DrawNode* n, u32 chunk, u32 vu, u32 words) {
    vif::dma_ref_unpack(words, 1, vu, 0x45);
    const u32 strip = (u32(n->lod) * *ptr<u8>(chunk + 0x18) + n->strip) * word(chunk, 4);
    vif::begin_dma2(0x50000000, chunk + 0x20 + (strip << 4));
    *g_0069e1d0.get() = u32(g_0052b56c[u32(g_0052b56c[0])]) | 0x03000000u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    *g_0069e1d0.get() = 0x02000000u;
    g_0069e1d0 = g_0069e1d0.get() + 1;
    vif::end_dma();
    const u32 step = *ptr<be<u16>>(chunk + 0x1a);
    if (step != 0) g_0052b56c[0] = u32(g_0052b56c[step * 4 + u32(g_0052b56c[0])]);
}

be<u32>* arena_qword() {
    mem::Arena* a = g_video.arena.get();
    a->hi = a->hi.get() - 0x10;
    return reinterpret_cast<be<u32>*>(a->hi.get());
}

// @gow1 0019f710
void pass_list_b_flush(PassListView* p, u32 group, u32, u32 slot, u32 variant) {
    DrawNode* n = ptr<DrawNode>(u32(ptr<be<u32>>(u32(p->tables[group][0].words))[slot]));
    const u32 prog = microcode_load(mc_table(), variant + u32(mc_table()->first_extra), 0);
    const u32 prog_second = microcode_load(mc_table(), variant + u32(mc_table()->first_extra), 1);
    if (!n) return;
    FlushState st{{0, 0}, 0};
    do {
        u32 block;
        const u32 vu = flush_begin(st, n, block);
        const u32 chunk = n->chunk;
        DrawNode* next = n->next.get();
        vif::dma_ref_unpack(word(u32(n->source), 8) + (chunk_matrix(chunk, n, 0) << 6), 4, vu, 0x10);
        be<u32>* q = arena_qword();
        if (n->second) {
            q[1] = prog_second;
            q[0] = 0x2400;
        } else {
            q[1] = prog;
            q[0] = 0x400;
        }
        flush_end(n, chunk, vu, addr_of(q));
        st.prev = block;
        n = next;
    } while (n);
}

// @gow1 001a16b8
void pass_list_a_flush(PassListView* p, u32 group, u32, u32 slot, u32 variant) {
    DrawNode* n = ptr<DrawNode>(u32(ptr<be<u32>>(u32(p->tables[group][0].words))[slot]));
    const u32 first = mc_table()->first_extra;
    const u32 prog = microcode_load(mc_table(), variant + first, 0);
    const u32 prog_second = microcode_load(mc_table(), variant + u32(mc_table()->first_extra), 1);
    const u32 prog2 = microcode_load(mc_table(), variant + 2 + u32(mc_table()->first_extra), 0);
    const u32 prog2_second = microcode_load(mc_table(), variant + 2 + u32(mc_table()->first_extra), 1);
    if (!n) return;
    FlushState st{{0, 0}, 0};
    do {
        u32 block;
        DrawNode* next = n->next.get();
        const u32 chunk = n->chunk;
        const u32 vu = flush_begin(st, n, block);
        be<u32>* q = arena_qword();
        const bool alt = (word(chunk, 0x10) & 0x40) != 0;
        const u32 mats = word(u32(n->source), alt ? 0xc : 8);
        const u32 strips = *ptr<be<u16>>(chunk + 0xa);
        for (u32 i = 0; i < strips; ++i)
            vif::dma_ref_unpack(mats + (chunk_matrix(chunk, n, i) << 6), 4, vu, (i * 4 + 0x10) & ~3u);
        if (alt) {
            q[0] = n->second ? 0x6400 : 0x4400;
            q[1] = n->second ? prog2_second : prog2;
        } else {
            q[1] = n->second ? prog_second : prog;
            q[0] = n->second ? 0x2400 : 0x400;
        }
        flush_end(n, chunk, vu, addr_of(q));
        st.prev = block;
        n = next;
    } while (n);
}

}

// @gow1 001a1bd4 @gow2-twin 002bf1bc
void pass_list_draw_chain(PassListView* p, u32 group, u32 kind, u32 slot) {
    vu_buffers_reset();
    const u64 first[2] = {0x3f8000000000ff00ull, 1};
    gs_regs(1, first);
    p->vt->flush(p, group, kind, slot, 0);
    const u64 second[2] = {0x3f80000000000100ull, 1};
    gs_regs(1, second);
    p->vt->flush(p, group, kind, slot, 1);
}

// @gow1 0019c21c
void pass_lists_draw_slot(void* , u32 group, u32 kind, u32 base, s32 extra) {
    const u32 slot = base + u32(extra);
    if (pass_list_chain_empty(list_b(), group, slot) != 0 && pass_list_chain_empty(list_a(), group, slot) != 0)
        return;
    pass_obj_begin(ptr<void>(u32(g_006a24c0)));
    const u64 state[10] = {
        u64(u32(g_video.color_fmt)) << 24 | (u64(u32(g_video.offsets[1])) | 1ull << 32), 0x4e,
        0x50000, 0x47,
        0x8000000068ull, 0x42,
        gs_frame(0xffff00ffull), 0x4c,
        0, 0x46,
    };
    gs_regs(5, state);
    pass_list_draw_chain(list_b(), group, kind, slot);
    pass_list_draw_chain(list_a(), group, kind, slot);
    const u64 reset[4] = {1, 0x46, gs_frame(0), 0x4c};
    gs_regs(2, reset);
    pass_obj_end(ptr<void>(u32(g_006a24c0)), extra);
}

// @gow1 0019da84
void draw_cost_estimate() {
    auto list_sum = [](PassListView* p) {
        u32 n = 0;
        for (u32 g = 0; g < 2; ++g)
            for (u32 i = 0; i < 8; ++i) n += u32(p->used[g][i]);
        return n;
    };
    auto table_sum = [] {
        u32 n = 0;
        const u8* t = ptr<u8>(u32(g_006a24a4));
        for (u32 g = 0; g < 2; ++g)
            for (u32 kind = 0; kind < 5; ++kind)
                for (u32 slot = 0; slot < 7; ++slot)
                    n += u32(*reinterpret_cast<const be<u32>*>(t + g * 0x8c + kind * 0x1c + slot * 4));
        return n;
    };
    const u32 extra = *ptr<be<u32>>(u32(g_006a24a8) + 0x78);
    u32 a_w, b_w, t_w, x_w;
    if (u32(g_video.display_w) != 0x280) {
        a_w = 0xa0;
        b_w = 0xc8;
        t_w = 0x177;
        x_w = 0xa0;
    } else if (u32(g_video.render_w) != 0x280) {
        a_w = 0xa0;
        b_w = 0xf0;
        t_w = 0x1ae;
        x_w = 0xa0;
    } else {
        a_w = 0xfa;
        b_w = 0x168;
        t_w = 0x1ae;
        x_w = 0xe1;
    }
    const u32 a = list_sum(list_a()), b = list_sum(list_b()), t = table_sum();
    const u32 cost = ((a * a_w) >> 4) + ((b * b_w) >> 4) + ((t * t_w) >> 4) + ((extra * x_w) >> 4) + 0x500;
    *reinterpret_cast<be<u32>*>(&g_006a24d4[0]) = cost;
}

// @gow1 0019fe98
void tex_layer_regs_set(TexLayer* l, u32 base, u64 bits, u64 mask) {
    u32 regs_addr;
    tex_layer_state(l, &regs_addr, bits, mask);
    const s32 top = s32(*reinterpret_cast<be<s32>*>(g_0069e1b4 + 0x10));
    u8* cache = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(g_0069e1b4 + top * 4)));
    auto set = [cache](u32 r, u64 v) {
        auto* dirty = reinterpret_cast<be<u64>*>(cache + 0x630 + (r >> 6) * 8);
        *reinterpret_cast<be<u64>*>(cache + 0x318 + r * 8) = v;
        *dirty = u64(*dirty) | 1ull << (r & 63);
    };
    const be<u64>* regs = ptr<be<u64>>(regs_addr);
    set(base + 6, regs[0]);
    set(base + 0x14, regs[1]);
    set(base + 8, regs[2]);
    if (l->next) {
        set(base + 0x34, regs[3]);
        set(base + 0x36, regs[4]);
    }
}

// @gow1 001a0060
u64 tex_layer_gs_check(TexLayer* l, MaterialLayer* ml, u64 bits, u64 mask, u32 regs) {
    const u64 m = (u64(l->mode) & mask) | bits;
    u8* b = reinterpret_cast<u8*>(ml);
    const u32 k = g_006d0a24;
    if (*reinterpret_cast<be<u32>*>(b + 0xa0 + k * 4) != regs ||
        s32(l->stamp) != s32(*reinterpret_cast<be<s32>*>(b + 0x90 + u32(g_006d0a24) * 4)) ||
        (u64(*reinterpret_cast<be<u64>*>(b + 0x78 + u32(g_006d0a24) * 8)) & 0x18004) != (m & 0x18004))
        tex_layer_gs(l, ml, m, ptr<u8>(regs));
    return m;
}

// @gow1 001a0144
void tex_layer_gs_default(TexLayer* l, MaterialLayer* ml, engine::ObjHdr* obj) {
    u8* b = reinterpret_cast<u8*>(ml);
    if (s32(l->stamp) == s32(*reinterpret_cast<be<s32>*>(b + 0x88 + u32(g_006d0a24) * 4))) return;
    const u64 mode = l->mode_default;
    if (u32(ml->_98[0]) == 0) material_alloc_layer_buffers(obj, 0, ml);
    *reinterpret_cast<be<s32>*>(b + 0xa8) = s32(g_video.frame);
    tex_layer_gs(l, ml, mode, ptr<u8>(u32(*reinterpret_cast<be<u32>*>(b + 0x98 + u32(g_006d0a24) * 4))));
}

// @gow1 001a0240 @gow2-twin 00297820
s32 tex_layer_upload(TexLayer* l) {
    u32 changed = 0;
    if (l->clut) {
        changed = u32(gs_texture_upload(l->clut.get()));
        gs_texture_lock_42(l->clut.get());
    }
    GsTexture* t = l->texture.get();
    if (t) {
        changed |= u32(gs_texture_upload(t));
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

// @gow1 001a0324
void tex_layer_gs_regs(TexLayer* l, MaterialLayer* ml, u8* regs) { tex_layer_gs(l, ml, l->mode_default, regs); }

namespace {

DrawNode* new_node() {
    const u32 used = g_006a0fdc;
    g_006a0fdc = used + 0x18;
    return ptr<DrawNode>(used + u32(g_006a0fd8));
}

void link_chunk(u8* obj, u8* model, u32 i, u32 chunk, PassListView* list, u32 blend, f32 fade, u32 lod_base,
                u8 second) {
    u8* base = list ? reinterpret_cast<u8*>(list) + 4 : nullptr;
    const u32 mats = word(word(addr_of(obj), 0xd0), 8);
    u8* mat = ptr<u8>(word(mats, u32(*ptr<be<u16>>(chunk + 8)) * 4));
    engine::material_anim_late_ext(reinterpret_cast<engine::Obj*>(mat));
    const u32 flags = blend | u32(*reinterpret_cast<be<u16>*>(mat + 0x3c));
    u32 slot = 0, half = 0;
    if (flags & 0x8000) {
        slot = *reinterpret_cast<be<u16>*>(mat + 0x3e);
        half = slot != 0 ? 1 : 0;
    }
    const u32 set = g_006a0ffc;
    const s32 parts = s16(u16(*reinterpret_cast<be<u16>*>(mat + 0x40)));
    auto* used = reinterpret_cast<be<u32>*>(base + (set * 8 + slot) * 4);
    const u32 table = *reinterpret_cast<be<u32>*>(base + ((set * 2 + half) << 3) + 0x44);
    const u32 chains = ((flags << 2) & 0x1fffc) + table;
    const u32 lod = lod_base + (word(chunk, 0xc) >> 1) * u32(engine::g_model_pass.stream);
    *used = u32(*used) + u32(parts);
    for (s32 j = parts - 1; j >= 0; --j) {
        const u32 part = word(addr_of(mat), 0x64 + u32(j) * 4);
        if (word(part, 0x54) & 0xe) {
            const u32 rec = word(word(addr_of(obj), 0x1c), 0x7c);
            if (rec != 0 && word(rec, 0) < u32(u32(g_video.frame))) part_uv_animate(rec, u32(j), part);
        }
        auto* head = ptr<be<u32>>(chains + u32(j) * 4);
        const u32 next = *head;
        if (next == 0 && word(part, 0x38) != 0) engine::part_shader_hook(word(part, 0x38));
        DrawNode* n = new_node();
        *head = addr_of(n);
        const u8 strip = *(model + 0xc + word(addr_of(model), 4) * 4 + i * 4 + u32(j));
        n->next = ptr<DrawNode>(next);
        n->source = u32(*reinterpret_cast<const be<u32>*>(&engine::g_model_pass.rec));
        n->part = part;
        n->strip = strip;
        n->second = second;
        n->chunk = chunk;
        n->fade = fade;
        n->lod = u8(lod);
    }
}

u32 obj_blend(const u8* obj) {
    if (f32(*reinterpret_cast<const be<f32>*>(obj + 0xbc)) != 1.0f) return 0x8000;
    return (u64(*reinterpret_cast<const be<u64>*>(obj + 0xc0)) & 0x80000) != 0 ? 0x8000 : 0;
}

PassListView* chunk_list(u32 chunk, f32 fade) {
    if (*ptr<be<u16>>(chunk + 2) == 0xe || fade != 1.0f) return list_a();
    return list_b();
}

}

// @gow1 001915d0
void pass_lists_add_model(f32 fade, void* , u8* obj, u32 lod_base, u8* model, u32 ,
                          u8 second) {
    const u32 blend = obj_blend(obj);
    const u32 n = word(addr_of(model), 4);
    if (n == 0) return;
    for (u32 i = 0; i < n; ++i) {
        const u32 chunk = addr_of(model) + word(addr_of(model), 0xc + i * 4);
        link_chunk(obj, model, i, chunk, chunk_list(chunk, fade), blend, fade, lod_base, second);
    }
}

// @gow1 00192a40
void pass_lists_add_model_culled(f32 fade, void* , u8* obj, u32 lod_base, u8* model,
                                 u32 , const be<f32>* m) {
    const u32 blend = obj_blend(obj);
    const u32 n = word(addr_of(model), 4);
    if (n == 0) return;
    const u8* view = reinterpret_cast<const u8*>(g_006a0fe0.get());
    auto vf = [view](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(view + off)); };
    const be<f32>* spheres = ptr<be<f32>>(addr_of(model) + 0xc + n * 4 + n * 4);
    for (u32 i = 0; i < n; ++i) {
        const f32 x = spheres[i * 4], y = spheres[i * 4 + 1], z = spheres[i * 4 + 2];
        const f32 r = f32(spheres[i * 4 + 3]) * f32(engine::g_model_pass.scale);
        const f32 depth = std::fmaf(m[10], z, std::fmaf(m[2], x, f32(m[6]) * y)) + f32(m[14]);
        if (depth - r >= vf(0x388)) continue;
        if (depth + r <= vf(0x38c)) continue;
        const f32 sx = std::fabs((f32(m[12]) + std::fmaf(m[8], z, std::fmaf(m[0], x, f32(m[4]) * y))) * vf(0x2c0)) - r;
        if (depth * vf(0x2c8) <= sx) continue;
        const f32 sy = std::fabs((std::fmaf(m[9], z, std::fmaf(m[1], x, f32(m[5]) * y)) + f32(m[13])) * vf(0x2d4)) - r;
        if (depth * vf(0x2d8) <= sy) continue;
        const u32 chunk = addr_of(model) + word(addr_of(model), 0xc + i * 4);
        link_chunk(obj, model, i, chunk, chunk_list(chunk, fade), blend, fade, lod_base, 1);
    }
}

}

namespace gowc::render {
void pass_list_slot_note(PassList* p, u32 group, u32 kind, u32 row, u32 x) {
    pass_list_note(reinterpret_cast<PassListView*>(p), group, kind, row, x);
}
void pass_list_slot_clear(PassList* p, u32 group, u32 half) {
    pass_list_clear(reinterpret_cast<PassListView*>(p), group, half);
}
void pass_list_slot_a_flush(PassList* p, u32 group, u32 kind, u32 slot, u32 variant) {
    pass_list_a_flush(reinterpret_cast<PassListView*>(p), group, kind, slot, variant);
}
void pass_list_slot_b_flush(PassList* p, u32 group, u32 kind, u32 slot, u32 variant) {
    pass_list_b_flush(reinterpret_cast<PassListView*>(p), group, kind, slot, variant);
}
}
