#include <cmath>
#include <cstring>

#include "gow1/core/int_format.h"
#include "gow1/engine/camera.h"
#include "gow1/mem/heap.h"
#include "gow1/render/compiled_shader.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/gfx.h"
#include "gow1/render/gs_packet.h"
#include "gow1/render/mesh.h"
#include "gow1/render/model_shader.h"
#include "gow1/render/shader.h"
#include "gow1/render/shader_hashes.h"
#include "gow1/render/shader_path.h"
#include "gow1/render/technique.h"
#include "gow1/render/view.h"
#include "sdk/gcm_inline.h"
#include "sdk/ps3_api.h"
#include "sdk/ps3std/vector.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::u8 g_00753180[];
extern gowc::u8 g_00562688[];
}

namespace gowc::engine { void flash_slot_draw(void* entry, s32 slot); }   // 0x15575c

namespace gowc::render {

extern u8 g_renderer_state[0x134980];
DrawList& g_gs_draw_list = *reinterpret_cast<DrawList*>(g_renderer_state + 0xf4948);   // 0x6583c0
ps3std::vector<be<u32>>& g_gs_packet_handles =   // 0x6983c8
    *reinterpret_cast<ps3std::vector<be<u32>>*>(g_renderer_state + 0x134950);
u8 g_gs_skip_type5;                          // @gow1 006d2138

struct GsVuJob {
    be<u32> type;                            // 0x00
    be<u32> vram_addr;                       // 0x04
    be<u32> vram_offset;                     // 0x08
    be<u32> size;                            // 0x0c
    be<u32> primitive;                       // 0x10
    be<u32> obj_17c;                         // 0x14
    be<u32> rec;                             // 0x18
    be<u32> rec_data;                        // 0x1c
    be<u32> vb_data;                         // 0x20
    be<u32> vb_bytes;                        // 0x24
    DrawXformPacket xform;                   // 0x28
    engine::Mat4 view_proj_screen;           // 0x90
    be<f32> step;                            // 0xd0
    be<u16> obj_152;                         // 0xd4
    be<u16> obj_15a;                         // 0xd6
    be<u16> tex_w;                           // 0xd8
    be<u16> tex_h;                           // 0xda
    be<f32> def_78;                          // 0xdc
};
static_assert(sizeof(GsVuJob) == 0xe0);

u8* gs_index_create(GsIndexBuffer* ib, u32 type, s32 count);
void gs_index_release(GsIndexBuffer* ib);
void gs_index_block_construct(GsIndexBuffer* ib, s32 type, s32 count);
void gs_index_block_construct_copy(GsIndexBuffer* ib, const ps3std::vector<be<u16>>* indices);
be<f32>* gs_packet_transform(RenderNode* self);
void gs_packet_set_transform(RenderNode* self, const be<f32>* m);
void gs_index_nop();
void gs_packet_node_destruct(RenderNode* self);
void gs_packet_node_destroy(RenderNode* self);
void gs_packet_draw(RenderNode* self, const u8* vertex_map);

const RenderNodeVt g_gs_packet_vt = {   // @gow1 004d7e48 @gow2-twin 00513288
    gs_packet_node_destruct, gs_packet_node_destroy, gs_packet_draw, gs_packet_transform, gs_packet_set_transform,
    reinterpret_cast<void (*)(RenderNode*)>(node_stamp_frame),
};

void gs_shader_destruct(Shader* self);
void gs_shader_destroy(Shader* self);
void gs_shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode, ConstWriter* w);
u64 gs_shader_sort_key(Shader* self, u32 data, u64 value);
void gs_shader_bind(Shader* self, u32 entry);

const ShaderVt g_gs_shader_vt = {   // @gow1 004d7e68 @gow2-twin 005132a8
    gs_shader_destruct, gs_shader_destroy, shader_write_no_parameters, gs_shader_set_constants,
    shader_slot_10_nothing, shader_begin_draw, shader_end_draw, GOWC_SHADER_CAN_BATCH(shader_never_batch) gs_shader_bind, gs_shader_begin_pass,
    gs_shader_end_pass, shader_draw, gs_shader_sort_key,
};

u8 g_particle_path_ready;        // @gow1 00812028
u8 g_blur_particle_path_ready;   // @gow1 00812030
ShaderPath g_blur_particle_path; // @gow1 00812038 @gow2-twin 0083b390
ShaderPath g_particle_path;      // @gow1 00812058 @gow2-twin 0083b3b0

namespace {

void method_or_skip(CellGcmContextData* ctx, u32 method, u32 value) {
    if (ctx->end.get() < ctx->current.get() + 2 && ctx->callback(ctx, 2) != 0) return;
    gcm::method1_unsafe(ctx, method, value);
}

void blend_on(CellGcmContextData* ctx, u16 sfactor, u16 dfactor) {
    if (ctx->end.get() < ctx->current.get() + 5) ctx->callback(ctx, 5);
    cellGcmSetBlendEnableUnsafe(ctx, 1);
    cellGcmSetBlendFuncUnsafe(ctx, sfactor, dfactor, sfactor, dfactor);
}

constexpr u32 kFuncAdd = 0x80068006, kFuncReverseSubtract = 0x800b800b;
constexpr u16 kOne = 1, kSrcAlpha = 0x302, kOneMinusSrcAlpha = 0x303;

void particle_bind(GsPacketShader* sh, ShaderPath* path, u8* ready, const char* fx, u16 over_src,
                   u16 add_src, u16 add_dst) {
    if (!*ready) {
        shader_path_construct(path, fx);
        *ready = 1;
    }
    shader_use_technique(sh, path,
                         core::int_format("TEXTURE=%d;TCC=%d;TFX=%d", u32(sh->extra_ptr) != 0 ? 1 : 0,
                                          s32(u32(sh->bit10)), s32(u32(sh->bit2))));
    shader_set_vertex_map(sh, u64(2) << 12 | u64(5) << 32, 0x109);
    switch (s32(u32(sh->pass_kind))) {
    case 0:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncAdd);
        blend_on(gCellGcmCurrentContext.get(), over_src, kOneMinusSrcAlpha);
        break;
    case 1:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncAdd);
        blend_on(gCellGcmCurrentContext.get(), add_src, add_dst);
        break;
    case 2:
        method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_BLEND_EQUATION, kFuncReverseSubtract);
        blend_on(gCellGcmCurrentContext.get(), add_src, add_dst);
        break;
    default:
        break;
    }
    method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_DEPTH_MASK, 0);
    method_or_skip(gCellGcmCurrentContext.get(), CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 1);
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + 3 && ctx->callback(ctx, 3) != 0) return;
    cellGcmSetAlphaFuncUnsafe(ctx, 0x204 , 0);
}

}

// @gow1 003b4a30
void gs_shader_bind(Shader* self, u32) {
    auto* sh = static_cast<GsPacketShader*>(self);
    switch (u32(sh->kind)) {
    case 0: {
        gow_shader_use_combination(0, u32(sh->extra_ptr) != 0 ? 1 : 0, 0, 1, 0, 1, 0, sh->flag_108, sh->flag_109,
                                   0, 0, u32(sh->pass_kind) == 3 ? 1 : 0, 0);
        shader_set_vertex_map(sh, u64(1) << 8 | u64(2) << 12 | u64(5) << 32, 0x10d);
        const u32 first = s32(u32(sh->slot)) == 0 ? 1 : 0;
        gcm_set_pass_state(sh->pass_kind, sh->pass, sh->slot, first, first, 0, -1);
        break;
    }
    case 1:
        particle_bind(sh, &g_particle_path, &g_particle_path_ready, "$/EngineSupport/Shaders/Particle.fx", kOne,
                      kOne, kOne);
        break;
    case 2:
        particle_bind(sh, &g_blur_particle_path, &g_blur_particle_path_ready,
                      "$/EngineSupport/Shaders/BlurParticle.fx", kSrcAlpha, kSrcAlpha, kOne);
        break;
    default:
        break;
    }
}

void gs_shader_destruct(Shader* self);

namespace {

u8* load_u8p(const u8* p, u32 off) { return ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(p + off))); }
u32 load_u32(const u8* p, u32 off) { return u32(*reinterpret_cast<const be<u32>*>(p + off)); }
u8 load_u8(const u8* p, u32 off) { return p[off]; }
u16 load_u16(const u8* p, u32 off) { return u16(*reinterpret_cast<const be<u16>*>(p + off)); }

u32 slot_kind(u32 slot) {
    if (slot > 6) return 0;
    const u32 bit = 1u << slot;
    if (bit & 0x43) return 0;
    if (bit & 0x14) return 2;
    if (bit & 8) return 1;
    return 0;
}

void set_identity4(be<f32>* m) {
    for (u32 i = 0; i < 16; ++i) m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

}

// @gow1 003b4778
be<f32>* gs_packet_transform(RenderNode* self) {
    return reinterpret_cast<GsDrawPacket*>(self)->transform;
}

// @gow1 003b4784
void gs_packet_set_transform(RenderNode* self, const be<f32>* m) {
    std::memcpy(reinterpret_cast<GsDrawPacket*>(self)->transform, m, 0x30);
}

void gs_index_nop();

void gs_index_construct(GsIndexBuffer* ib);

void gs_index_release(GsIndexBuffer* ib);

u8* gs_index_create(GsIndexBuffer* ib, u32 type, s32 count);

void gs_packet_node_construct(void* node);

void gs_packet_node_destruct(RenderNode* self);

void gs_packet_node_destroy(RenderNode* self);

u32 primitive_gcm(s32 kind);

// @gow1 001e54c4 @gow2-twin 002c5594 @gow2-twin 002c6978 @gow2-twin 002c85b4 @gow2-twin 002c85b8 @gow2-twin 002c85bc @gow2-twin 002c85c0 @gow2-twin 002c85c4 @gow2-twin 002de100
void frame_tables_nop() {}

// @gow1 001e6024
void gs_packet_build(u8* tables, u32 group, u32 kind, u32 slot) {
    auto* head = reinterpret_cast<be<u32>*>(tables + 0x118 + 8 * (kind * 7 + group * 0x23 + slot));
    u32 link = u32(*head);
    if (!link) return;
    mem::heap_push(mem::g_heaps.bp.get());
    u32 pass_kind = slot_kind(slot);
    while (link) {
        u8* node = ptr<u8>(link) - 8;
        u8* obj = load_u8p(node, 0x10);
        u8* cam = load_u8p(node, 0x14);
        auto* view = reinterpret_cast<View*>(load_u8p(node, 0x18));
        u8* def = load_u8p(obj, 0x1c);
        DrawXformPacket xform{};
        view_object_packet(&xform, view, reinterpret_cast<engine::WorldNode*>(obj));
        const u8 obj_152 = load_u8(obj, 0x152);
        u8* rec = load_u8p(def, 0x6c);
        const u32 def54 = load_u32(def, 0x54);
        const u32 handle = gs_packet_handle_create();
        auto* packet = static_cast<GsDrawPacket*>(static_cast<void*>(draw_context_node(g_draw_context.get(), handle)));
        if (packet) {
            be<u32> h;
            h = handle;
            g_gs_packet_handles.push_back(h);

            engine::Mat4 proj{};
            gs_draw_projection(cam, kind == 4 ? 1 : 0, &proj);
            u8* extra_obj = nullptr;
            if (def54 & 0x80) extra_obj = load_u8p(load_u8p(load_u8p(load_u8p(load_u8p(obj, 0xd0), 8), 0), 0x64), 0x38);
            if (def54 & 0x6040) {
                const u32 low = def54 & 3;
                if (low != 3) {
                    if (low == 1) pass_kind = 1;
                    else if (low == 0) pass_kind = 0;
                    else if (low == 2) pass_kind = 2;
                }
            }
            const u32 bit2 = def54 >> 2 & 3;
            const u32 bit10 = def54 >> 10 & 1;
            const u32 type = load_u32(rec, 4);
            if (type == 5) {
                gs_shader_fill_kind2(packet, &proj, pass_kind, bit10, bit2, kind, slot);
            } else {
                const u32 extra = extra_obj ? load_u32(extra_obj, 0x70) : 0;
                gs_shader_fill_kind1(packet, &proj, extra, pass_kind, bit10, bit2, kind, slot);
            }

            u32 attr = 0, vcount = 0, prim = 0;
            u32 skip = 0;
            const u32 n = load_u32(obj, 0x160);
            if (type < 10) {
                switch (type) {
                case 0:
                    attr = 5;
                    vcount = n;
                    prim = 4;
                    break;
                case 4:
                    attr = 5;
                    vcount = n * 60;
                    prim = 0;
                    break;
                case 5:
                    attr = 0x25;
                    vcount = n * 60;
                    prim = 0;
                    skip = g_gs_skip_type5;
                    break;
                case 7:
                    attr = 5;
                    vcount = n * 2;
                    prim = 3;
                    break;
                case 6:
                    break;
                default:
                    attr = 0x25;
                    vcount = n * 6;
                    prim = 0;
                    break;
                }
            }
            u32 vb_bytes = 0;
            if (type != 6 && type < 10) {
                packet->attr_flags = attr;
                vb_bytes = gs_packet_set_vertices(packet, s32(vcount), prim, 1);
            }
            if (!skip) {
                GsVuJob job{};
                job.type = 3;
                be<u32> scratch_size;
                GcmHeapBlock* block = gs_packet_scratch(g_gfx.get(), s32(vcount), &scratch_size);
                job.vram_addr = addr_of(block->address.get());
                cellGcmAddressToOffset(block->address.get(), &job.vram_offset);
                job.size = u32(scratch_size);
                job.primitive = primitive_gcm(s32(u32(packet->primitive)));
                gs_packet_set_scratch(packet, block);
                job.rec = addr_of(rec);
                job.rec_data = load_u32(rec, 8) + 0xf0;
                job.vb_data = u32(packet->vb_data);
                job.vb_bytes = vb_bytes;
                job.xform = xform;

                engine::Camera* cam0 = nullptr;
                ViewLink* ring = reinterpret_cast<ViewLink*>(&view->cameras);
                if (view->cameras.next.get() != ring) cam0 = view->cameras.next->camera.get();
                if (u32(view->dirty) != 0 ||
                    (cam0 && (u32(cam0->dirty) | u32(cam0->attached)) != 0))
                    view_update(view);
                job.view_proj_screen = view->view_proj_screen;
                job.step = f32(g_0052b750);
                job.obj_152 = obj_152;
                job.obj_15a = (load_u8(obj, 0x153) & 1) ? load_u16(obj, 0x15a) : 0;
                if (!extra_obj) {
                    job.tex_w = 0x40;
                    job.tex_h = 0x40;
                } else {
                    u8* tex = load_u8p(extra_obj, 0x10);
                    job.tex_w = load_u16(tex, 0x14);
                    job.tex_h = load_u16(tex, 0x16);
                }
                job.def_78 = f32(*reinterpret_cast<be<f32>*>(def + 0x78));
                const u32 spu = load_u32(obj, 0x17c);
                if (spu) {
                    job.obj_17c = spu;
                    gfx_push_particle_job(g_gfx.get(), &job);
                }
                gs_packet_bind_streams(packet);
                const s32 i = s32(u32(g_gs_draw_list.count) + 1);
                g_gs_draw_list.count = u32(i);
                DrawEntry& e = g_gs_draw_list.entries[i - 1];
                e.key = 0x8040000000000000ull;
                e._08 = 0xdeadbeefu;
                e.node = reinterpret_cast<RenderNode*>(packet);
            }
        }
        link = load_u32(ptr<u8>(link), 0);
    }
    mem::heap_pop();
}

// @gow1 001df754
void slot_lists_nop() {}
// @gow1 001df758
void slot_list_clear(u8* lists, s32 row, s32 slot) {
    auto* head = reinterpret_cast<be<u32>*>(lists + s32((row * 5 + slot) << 3));
    head[1] = 0;
    head[0] = 0;
}
// @gow1 001df780
void slot_lists_reset_tail(u8* lists) {
    *reinterpret_cast<be<u32>*>(lists + 0x78) = 0;
    for (u32 r = 0; r < 2; ++r) {
        auto* w = reinterpret_cast<be<u32>*>(lists + 0x50 + r * 0x14);
        for (u32 k = 0; k < 5; ++k) w[k] = 0;
    }
}
// @gow1 001df7c0
void slot_list_each(u8* lists, s32 row, s32 slot) {
    for (u32 n = *reinterpret_cast<be<u32>*>(lists + s32((row * 5 + slot) << 3)); n;
         n = *ptr<be<u32>>(n))
        engine::flash_slot_draw(ptr<void>(n), slot);
}

}
