#include <cmath>
#include "gowc/game.h"
#include "gow1/core/crc32.h"
#include "gow1/core/int_format.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/camera.h"
#include "gow1/render/gfx.h"
#include "gow1/render/shader_path.h"
#include "gow1/render/view.h"
#include "sdk/gcm_inline.h"
#include "gow1/render/compiled_shader.h"
#include "gow1/render/shader.h"
#include "gow1/render/mesh.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/draw_list.h"

extern "C" {
namespace gowc::render { void shader_cache_get(); }
extern gowc::u8 g_007d7298[];
extern gowc::be<gowc::f32> g_0052b220[2];
}

namespace gowc::engine { u32 view_packet_new(render::View* v); }   // 0x1a5afc

namespace gowc::render {

extern u8 g_renderer_state[0x134980];
void resolve_bind(u32, Shader* shader, u32);
void resolve_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w);
void fade_bind(u32, Shader* shader, u32);
void fade_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w);
#if GOWC_GAME == 2
void shadow_volume_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w);
#endif

namespace {

using Fn3 = void(u32, Shader*, u32);
using Fn5 = void(u32, const DrawEntry*, u32, u32, ConstWriter*);

struct Callback {
    be<u32> fn;        // +0x00
    be<u32> invoke;    // +0x04
    be<u32> _08;       // +0x08
};
static_assert(sizeof(Callback) == sizeof(MemberDelegate));

// @gow1 003827e0 @gow2 0041a2b8
void invoke3(void* fn, u32 a, Shader* b, u32 d) { reinterpret_cast<Fn3*>(fn)(a, b, d); }
// @gow1 00382824 @gow2 0041a2fc
void invoke5(void* fn, u32 a, const DrawEntry* b, u32 d, u32 e, ConstWriter* f) {
    reinterpret_cast<Fn5*>(fn)(a, b, d, e, f);
}
void (*const g_invoke3_cell)(void*, u32, Shader*, u32) = invoke3;
void (*const g_invoke5_cell)(void*, u32, const DrawEntry*, u32, u32, ConstWriter*) = invoke5;

u8* R(u32 off) { return g_renderer_state + 0x30000 + off; }

template <class F>
void set_callback(u32 off, F* fn, const void* cell) {
    auto* c = reinterpret_cast<Callback*>(R(off));
    c->fn = u32(reinterpret_cast<uintptr_t>(fn));
    c->invoke = u32(reinterpret_cast<uintptr_t>(cell));
    c->_08 = 0;
}
template <class F>
void set3(u32 off, F* fn) { set_callback(off, fn, &g_invoke3_cell); }
template <class F>
void set5(u32 off, F* fn) { set_callback(off, fn, &g_invoke5_cell); }

bool room(u32 words) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    if (ctx->end.get() < ctx->current.get() + words) return ctx->callback(ctx, words) == 0;
    return true;
}
void state(u32 method, u32 value) {
    if (room(2)) gcm::method1_unsafe(gCellGcmCurrentContext.get(), method, value);
}

ShaderPath* pass_path(u32 flag_off, u32 path_off, const char* fx) {
    auto* path = reinterpret_cast<ShaderPath*>(R(path_off));
    if (*R(flag_off) == 0) {
        shader_path_construct(path, fx);
        *R(flag_off) = 1;
    }
    return path;
}

u32 name_hash(u32 off, const char* name) {
    auto* h = reinterpret_cast<be<u32>*>(R(off + 8));
    if (*R(off) == 0) {
        *h = crc::crc32_name(name);
        *R(off) = 1;
    }
    return *h;
}

Texture* rs_texture(u32 off) { return reinterpret_cast<bep<Texture>*>(R(off))->get(); }
f32 rs_float(u32 off) { return *reinterpret_cast<be<f32>*>(R(off)); }
s32 rs_int(u32 off) { return s32(u32(*reinterpret_cast<be<u32>*>(R(off)))); }

void put2(ConstWriter* w, u32 hash, f32 x, f32 y) {
    be<f32> v[4];
    v[0] = x;
    v[1] = y;
    *reinterpret_cast<be<u32>*>(&v[2]) = 0;
    *reinterpret_cast<be<u32>*>(&v[3]) = 0;
    const_writer_put16(w, hash, v);
}

constexpr u64 kStripStreams = u64(5) << 32;
constexpr u16 kStripAttributes = 0x101;

// @gow1 00151a70 @gow2 00244428
void downsample_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x4810, 0x4818), GOWC_PICK(0x4818, 0x4820), "$/EngineSupport/Shaders/Downsample.fx"), "");
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 0014f5ec @gow2 0024354c
void downsample_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 source = name_hash(GOWC_PICK(0x4550, 0x4660), "g_SourceTexture");
    const u32 offsets0 = name_hash(GOWC_PICK(0x4560, 0x4670), "g_UVOffsets[0]");
    const u32 offsets1 = name_hash(GOWC_PICK(0x4570, 0x4680), "g_UVOffsets[1]");
    const u32 scale = name_hash(GOWC_PICK(0x4580, 0x4690), "g_ColorScale");
    put2(w, scale, rs_float(GOWC_PICK(0xc70, 0xc80)), rs_float(GOWC_PICK(0xc74, 0xc84)));
    const_writer_put_texture(w, source, rs_texture(GOWC_PICK(0xc78, 0xc88)), 1, 1, 0);
    const s32 w_px = s32(texture_width(rs_texture(GOWC_PICK(0xc78, 0xc88))));
    const f32 height = f32(s32(texture_height(rs_texture(GOWC_PICK(0xc78, 0xc88)))));
    const f32 width = f32(w_px);
    const f32 three_x = 3.0f / width, three_y = 3.0f / height;
    const f32 one_x = 1.0f / width, one_y = 1.0f / height;
    be<f32> o0[4];
    o0[0] = one_x;
    o0[1] = one_y;
    o0[2] = three_x;
    o0[3] = one_y;
    const_writer_put16(w, offsets0, o0);
    be<f32> o1[4];
    o1[0] = one_x;
    o1[1] = three_y;
    o1[2] = three_x;
    o1[3] = three_y;
    const_writer_put16(w, offsets1, o1);
}

// @gow1 00151924 @gow2 002442dc
void upsample_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    ShaderPath* path = pass_path(GOWC_PICK(0x47e8, 0x47f0), GOWC_PICK(0x47f0, 0x47f8), "$/EngineSupport/Shaders/Upsample.fx");
    shader_use_technique(shader, path, core::int_format("COLORMOD=%d", rs_int(GOWC_PICK(0xc68, 0x838))));
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 00150bd0 @gow2 0024385c
void upsample_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 source = name_hash(GOWC_PICK(0x4668, 0x46c0), "g_SourceTexture");
    const u32 uv_offset = name_hash(GOWC_PICK(0x4678, 0x46d0), "g_UVOffset");
    const u32 color_mod = name_hash(GOWC_PICK(0x4688, 0x46e0), "g_ColorMod");
    const_writer_put_texture(w, source, rs_texture(GOWC_PICK(0xc6c, 0x83c)), 1, 1, 0);
    const_writer_put16(w, color_mod, R(GOWC_PICK(0x458c, 0xc70)));
    const Texture* target = g_gfx->targets.color[0].get();
    const s32 width = s32(texture_width(target));
    const f32 height = f32(s32(texture_height(target)));
    put2(w, uv_offset, 0.5f / f32(width), 0.5f / height);
}

// @gow1 001517c0 @gow2 00244178
void blur_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x47c0, 0x47c8), GOWC_PICK(0x47c8, 0x47d0), "$/EngineSupport/Shaders/Blur.fx"), "");
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 00150f44 @gow2 0024376c
void blur_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 source = name_hash(GOWC_PICK(0x46c8, 0x46a0), "g_SourceTexture");
    const u32 offset = name_hash(GOWC_PICK(0x46d8, 0x46b0), "g_Offset");
    put2(w, offset, rs_float(GOWC_PICK(0x4630, 0xd10)), rs_float(GOWC_PICK(0x4634, 0xd14)));
    const_writer_put_texture(w, source, rs_texture(GOWC_PICK(0x462c, 0xd0c)), 1, 1, 0);
}

// @gow1 00153154 @gow2 002452a4
void skybox_bloom_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, 0, 1);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x4860, 0x48a0), GOWC_PICK(0x4868, 0x4880), "$/EngineSupport/Shaders/SkyboxBloom.fx"), "");
    state(CELL_GCM_NV4097_SET_BLEND_EQUATION, 0x80068006);
    state(CELL_GCM_NV4097_SET_BLEND_ENABLE, 0);
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 0014d434 @gow2 0023fbd4 @gow1 0014d690 @gow2 0023fe30
void no_constants(u32, const DrawEntry*, u32, u32, ConstWriter*) {}

// @gow1 0014fba8 @gow2 002426a4
void lensflare_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    ShaderPath* path = pass_path(GOWC_PICK(0x45f8, 0x45e0), GOWC_PICK(0x4600, 0x45e8), "$/EngineSupport/Shaders/Lensflare.fx");
    shader_use_technique(shader, path, core::int_format("MODE=%d", rs_int(GOWC_PICK(0x4620, 0x4608))));
}

// @gow1 0014eaa0 @gow2 002419d4
void lensflare_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 texture = name_hash(GOWC_PICK(0xce0, 0xd18), "g_Texture");
    const u32 brightness = name_hash(GOWC_PICK(0xcf0, 0xd28), "g_BrightnessTexture");
    const Texture* t = rs_texture(GOWC_PICK(0xcfc, 0xd34));
    if (!t) t = gfx_default_texture(g_gfx.get());
    const_writer_put_texture(w, texture, t, 1, 1, 0);
    if (const Texture* b = rs_texture(GOWC_PICK(0xd00, 0xd38))) const_writer_put_texture(w, brightness, b, 1, 1, 0);
}

// @gow1 0015141c @gow2 00244014
void fog_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x4770, 0x47a0), GOWC_PICK(0x4778, 0x47a8), "$/EngineSupport/Shaders/Fog.fx"), "");
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 00150d60 @gow2 00242b00
void fog_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 texture = name_hash(GOWC_PICK(0x4698, 0x4618), "g_Texture");
    const u32 fog = name_hash(GOWC_PICK(0x46a8, 0x4628), "g_FogTexture");
    const u32 offset = name_hash(GOWC_PICK(0x46b8, 0x4638), "gFogScreenOffset");
    const Texture* t = rs_texture(GOWC_PICK(0x46c4, 0x4644));
    if (!t) t = gfx_default_texture(g_gfx.get());
    const_writer_put_texture(w, texture, t, 0, 0, 0);
    const_writer_put_texture(w, fog, rs_texture(0x774), 1, 1, 0);
    const s32 width = s32(texture_width(rs_texture(0x774)));
    const f32 height = f32(s32(texture_height(rs_texture(0x774))));
    put2(w, offset, 0.5f / f32(width), 0.5f / height);
}

// @gow1 001512b8 @gow2 00243eb0
void fswarp_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, kStripStreams, kStripAttributes);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x4748, 0x4778), GOWC_PICK(0x4750, 0x4780), "$/EngineSupport/Shaders/FSWarp.fx"), "");
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 0014f4b8 @gow2 002423ec
void fswarp_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    const u32 texture = name_hash(GOWC_PICK(0x4530, 0x4568), "g_Texture");
    const u32 params = name_hash(GOWC_PICK(0x4540, 0x4578), "g_Parameters");
    const Texture* t = rs_texture(GOWC_PICK(0x454c, 0x4584));
    if (!t) t = gfx_default_texture(g_gfx.get());
    const_writer_put_texture(w, texture, t, 1, 1, 0);
    be<f32> v[4];
    v[0] = f32(g_0052b220[1]);
    *reinterpret_cast<be<u32>*>(&v[1]) = 0;
    *reinterpret_cast<be<u32>*>(&v[2]) = 0;
    *reinterpret_cast<be<u32>*>(&v[3]) = 0;
    const_writer_put16(w, params, v);
}

// @gow1 00151580 @gow2 00243c70
void camera_filter_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, 0x2000, 9);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x4798, 0x4750), GOWC_PICK(0x47a0, 0x4758), "$/EngineSupport/Shaders/CameraFilter.fx"), "");
    state(CELL_GCM_NV4097_SET_DEPTH_TEST_ENABLE, 0);
    state(CELL_GCM_NV4097_SET_DEPTH_MASK, 0);
    state(CELL_GCM_NV4097_SET_ALPHA_TEST_ENABLE, 0);
}

// @gow1 0014fad8 @gow2 002425d4
void apply_shadow_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, 0, 1);
    ShaderPath* path = pass_path(GOWC_PICK(0x45c8, 0x45b0), GOWC_PICK(0x45d0, 0x45b8), "$/EngineSupport/Shaders/ApplyShadow.fx");
    shader_use_technique(shader, path, core::int_format("MODE=%d", rs_int(GOWC_PICK(0x45f0, 0x45d8))));
}

// @gow1 0014fa24 @gow2 00242520
void shadow_volume_bind(u32, Shader* shader, u32) {
    shader_set_vertex_map(shader, 0, 1);
    shader_use_technique(shader, pass_path(GOWC_PICK(0x45a0, 0x4588), GOWC_PICK(0x45a8, 0x4590), "$/EngineSupport/Shaders/ShadowVolume.fx"), "");
}

#if GOWC_GAME == 1
// @gow1 0015046c
void shadow_volume_constants(u32, const DrawEntry*, u32, u32, ConstWriter* w) {
    auto* viewport = static_cast<View*>(engine::find_named("The_Viewport"));
    const u32 packet = engine::view_packet_new(viewport);
    engine::Mat4 projection;
    gs_draw_projection(ptr<u8>(packet), 0, &projection);
    ViewLink* first = viewport->cameras.next.get();
    engine::Camera* cam = nullptr;
    if (reinterpret_cast<ViewRing*>(first) != &viewport->cameras) cam = first->camera.get();
    const engine::Mat4* m = &cam->local;
    if (s16(cam->joint) != engine::kJointNone) {
        if (u64(cam->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(cam, engine::g_xform_stamp);
        m = &cam->world;
    }
    const u64 stamp = cam->stamp;
    if (u64(cam->_f0) < stamp) {
        cam->_f0 = stamp;
        engine::Mat4 inv;
        mat4_inverse_rigid(&inv, m);
        cam->projection = inv;
        cam->dirty = 1;
    }
    const u32 proj_hash = name_hash(0x4638, "g_Projection");
    const_writer_put64(w, proj_hash, &projection);
    const u32 xform_hash = name_hash(0x4648, "g_Transform");
    const_writer_put64(w, xform_hash, &cam->projection);
}
#endif

// @gow1 0014d3fc @gow2 0023fb9c
void init_passes_0() {
    set3(0x080, resolve_bind);
    set5(0x098, resolve_constants);
}

// @gow1 0014d438 @gow2 0023fbd8
void init_passes_1() {
    set3(0x128, downsample_bind);
    set5(0x140, downsample_constants);
    set3(0x1d0, upsample_bind);
    set5(0x1e8, upsample_constants);
    set3(0x278, blur_bind);
    set5(0x290, blur_constants);
    set3(0x320, skybox_bloom_bind);
    set5(0x338, no_constants);
}

const u32 kPassTextureSizes[4] = {0x40, 0x10, 4, 1};   // @gow1 004781a0 @gow2 004be630

// @gow1 0014da44 @gow2 002401e4
void init_passes_2() {
    set3(0x7f8, lensflare_bind);
    set5(0x810, lensflare_constants);
    for (u32 i = 0; i < 4; ++i) {
        const s32 s = s32(kPassTextureSizes[i]);
        *reinterpret_cast<bep<Texture>*>(R(0x828 + i * 4)) = texture_create(s, s, 1, 0, 1, 0, 0, nullptr);
    }
}

// @gow1 0014d5c4 @gow2 0023fd64
void init_passes_3() {
    set3(0x3e8, fog_bind);
    set5(0x400, fog_constants);
}

// @gow1 0014d5fc @gow2 0023fd9c
void init_passes_4() {
    set3(0x490, fswarp_bind);
    set5(0x4a8, fswarp_constants);
}

// @gow1 0014d634 @gow2 0023fdd4
void init_passes_5() { set3(0x538, camera_filter_bind); }

// @gow1 0014d658 @gow2 0023fdf8
void init_passes_6() {
    set3(0x5e0, fade_bind);
    set5(0x5f8, fade_constants);
}

// @gow1 0014d694 @gow2 0023fe34
void init_passes_7() {
    set3(0x688, apply_shadow_bind);
    set5(0x6a0, no_constants);
    set3(0x730, shadow_volume_bind);
    set5(0x748, shadow_volume_constants);
}

}

// @gow1 0021349c @gow2 0017fb28
void* flash_ui_shader(u32 correct_uv, u32 clamp_u, u32 clamp_v) {
    u8* tables = g_007d7298;
    auto* path = reinterpret_cast<ShaderPath*>(tables + 0x2060);
    if (!tables[0x2058]) {
        shader_path_construct(path, "$/EngineSupport/Shaders/FlashUI.fx");
        tables[0x2058] = 1;
    }
    const u32 hash = *reinterpret_cast<be<u32>*>(tables + 0x2028 + ((correct_uv * 2 + clamp_u) * 2 + clamp_v) * 4);
    return shader_cache_get(g_gfx->_0bc.get(), path, hash,
        "[Unknown combination string, disable USE_PRECALCULATED_SHADER_CRCS in CGOWShader.cpp]");
}

// @gow1 0014e5e4 @gow2 00240e7c
void init_render_passes() {
    init_passes_0();
    init_passes_1();
    init_passes_2();
    init_passes_3();
    init_passes_4();
    init_passes_5();
    init_passes_6();
    init_passes_7();
    for (u32 a = 0; a < 2; ++a)
        for (u32 b = 0; b < 2; ++b)
            for (u32 c = 0; c < 2; ++c)
                *reinterpret_cast<bep<void>*>(R(GOWC_PICK(0x8e0, 0x8e8) + ((a * 4 + b * 2 + c) << 7))) = flash_ui_shader(a, b, c);
}

void vertex_format_init(VertexFormat* f, u32 base_vertex);   // 0x216c04

namespace {

struct PassVertex {
    be<f32> pos[3];     // 0x00
    be<f32> color[4];   // 0x0c
    be<f32> uv[2];      // 0x1c
};
static_assert(sizeof(PassVertex) == 0x24);

void pass_vertex(PassVertex* v, f32 x, f32 y, f32 z, const be<f32>* color, f32 u, f32 t) {
    v->pos[0] = x; v->pos[1] = y; v->pos[2] = z;
    for (int i = 0; i < 4; ++i) v->color[i] = f32(color[i]);
    v->uv[0] = u; v->uv[1] = t;
}
}

// @gow1 0014ebc0 @gow2 00241af4
void pass_quad(const be<f32>* lo, const be<f32>* hi, const be<f32>* uv, const be<f32>* color) {
    VertexBuffer vb;
    skin_init(&vb.block);
    auto* p = reinterpret_cast<PassVertex*>(vertex_buffer_alloc(&vb, 0x24, 4));
    const f32 z = lo[2];
    pass_vertex(&p[0], lo[0], hi[1], z, color, uv[0], uv[1]);
    pass_vertex(&p[1], hi[0], hi[1], z, color, uv[2], uv[1]);
    pass_vertex(&p[2], lo[0], lo[1], z, color, uv[0], uv[3]);
    pass_vertex(&p[3], hi[0], lo[1], z, color, uv[2], uv[3]);
    VertexFormat format;
    vertex_format_init(&format, 0);
    vertex_format_set_stream(&format, 0, 0, 0x24, 1, &vb);
    vertex_format_set_stream(&format, 2, 0xc, 0x24, 2, &vb);
    vertex_format_set_stream(&format, 5, 0x1c, 0x24, 0, &vb);
    auto* shader = reinterpret_cast<Shader*>(R(0x780));
    shader->vt->slot_1c(shader, 0);
    shader_begin_draw(shader);
    u8 map[0x0c];
    *reinterpret_cast<be<u64>*>(map) = 0x500002000ull;
    *reinterpret_cast<be<u16>*>(map + 8) = 0x109;
    gfx_bind_vertex_streams(g_gfx.get(), map, &format, 0x500002000ull, 0);
    gfx_forget_vertex_streams(g_gfx.get());
    gfx_draw_bound_arrays(g_gfx.get(), 1, 0, 4);
    shader_end_draw(shader);
    vertex_buffer_release(&vb);
}

// @gow1 0014e764 @gow2 0024112c
void pass_downsample(f32 sx, f32 sy, u32 src, u32 dst) {
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc78, 0xc88))) = src;
    *reinterpret_cast<be<f32>*>(R(GOWC_PICK(0xc74, 0xc84))) = sy;
    *reinterpret_cast<be<f32>*>(R(GOWC_PICK(0xc70, 0xc80))) = sx;
    RenderTargets t{};
    t.color[0] = ptr<Texture>(dst);
    t.zmin = 0.0f;
    t.zmax = 1.0f;
    gfx_set_targets(g_gfx.get(), &t);
    draw_with_shader(g_draw_context.get(), reinterpret_cast<Shader*>(R(0xb0)));
}

void resolve_strip(Shader* shader, u32 split, const be<f32>* u, const be<f32>* v, void* split_arg,
                   const be<f32>* color, f32 z);   // 0x14ddbc
#if GOWC_GAME == 2
void resolve_strip2(Shader* shader, u32 split, const be<f32>* u, const be<f32>* v, const be<f32>* split_arg,
                    const be<f32>* color, f32 z);
#endif

// @gow1 0014e6d4 @gow2 00240fec
void pass_copy(u32 src, u32 dst) {
    RenderTargets t{};
    t.color[0] = ptr<Texture>(dst);
    t.zmax = 1.0f;
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc6c, 0x83c))) = src;
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc68, 0x838))) = 0;
    t.zmin = 0.0f;
    gfx_set_targets(g_gfx.get(), &t);
    draw_with_shader(g_draw_context.get(), reinterpret_cast<Shader*>(R(0x158)));
}

// @gow1 0014f80c @gow2 00240f6c
void pass_draw_2a8(u32 color, u32 depth) {
    RenderTargets t{};
    t.color[0] = ptr<Texture>(color);
    t.zmax = 1.0f;
    t.depth = ptr<Texture>(depth);
    t.zmin = 0.0f;
    gfx_set_targets(g_gfx.get(), &t);
    draw_with_shader(g_draw_context.get(), reinterpret_cast<Shader*>(R(0x2a8)));
}

// @gow1 0014f88c @gow2 00240a74
void pass_copy_strip(u32 src, u32 dst, void* split_arg, const be<f32>* color) {
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc6c, 0x83c))) = src;
    RenderTargets t{};
    t.color[0] = ptr<Texture>(dst);
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc68, 0x838))) = 2;
    t.zmin = 0.0f;
    t.zmax = 1.0f;
    gfx_set_targets(g_gfx.get(), &t);
    const be<f32> u[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    const be<f32> v[4] = {0.0f, 1.0f, 0.0f, 1.0f};
#if GOWC_GAME == 2
    resolve_strip2(reinterpret_cast<Shader*>(R(0x158)), 1, u, v, static_cast<const be<f32>*>(split_arg), color, 0.0f);
#else
    resolve_strip(reinterpret_cast<Shader*>(R(0x158)), 1, u, v, split_arg, color, 0.0f);
#endif
}

// @gow1 0014f974 @gow2 0024107c
void pass_copy_modulated(u32 src, u32 dst, u32 mode, const be<f32>* mod) {
    RenderTargets t{};
    t.color[0] = ptr<Texture>(dst);
    t.zmax = 1.0f;
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc68, 0x838))) = mode;
    auto* m = reinterpret_cast<be<f32>*>(R(GOWC_PICK(0x458c, 0xc70)));
    m[0] = f32(mod[0]);
    m[1] = f32(mod[1]);
    m[2] = f32(mod[2]);
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xc6c, 0x83c))) = src;
    m[3] = f32(mod[3]);
    t.zmin = 0.0f;
    gfx_set_targets(g_gfx.get(), &t);
    draw_with_shader(g_draw_context.get(), reinterpret_cast<Shader*>(R(0x158)));
}

// @gow1 0015289c @gow2 00246680
void flare_occlusion(const be<f32>* lo, const be<f32>* hi) {
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    cellGcmSetAlphaTestEnable(ctx, 0);
    cellGcmSetBlendEquation(ctx, 0x8006, 0x8006);
    cellGcmSetBlendEnable(gCellGcmCurrentContext.get(), 0);
    cellGcmSetDepthMask(gCellGcmCurrentContext.get(), 0);
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0x4620, 0x4608))) = 0;
    cellGcmSetDepthTestEnable(gCellGcmCurrentContext.get(), 0);
    be<f32> uv[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    be<f32> black[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    pass_quad(lo, hi, uv, black);
    cellGcmSetDepthTestEnable(gCellGcmCurrentContext.get(), 1);
    be<f32> white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    pass_quad(lo, hi, uv, white);
    cellGcmSetDepthTestEnable(gCellGcmCurrentContext.get(), 0);

    RenderTargets t{};
    t.color[0] = reinterpret_cast<bep<Texture>*>(R(0x828))->get();
    t.zmin = 0.0f;
    t.zmax = 1.0f;
    gfx_set_targets(g_gfx.get(), &t);
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xcfc, 0xd34))) = u32(*reinterpret_cast<be<u32>*>(R(0x768)));
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0x4620, 0x4608))) = 1;
    const be<f32> screen_lo[4] = {-1.0f, 1.0f, 0.0f, 1.0f};
    const be<f32> screen_hi[4] = {1.0f, -1.0f, 0.0f, 1.0f};
    const be<f32> rect_uv[4] = {std::fmaf(lo[0], 0.5f, 0.5f), std::fmaf(lo[1], -0.5f, 0.5f),
                                std::fmaf(hi[0], 0.5f, 0.5f), std::fmaf(hi[1], -0.5f, 0.5f)};
    pass_quad(screen_lo, screen_hi, rect_uv, white);
    const auto* chain = reinterpret_cast<const be<u32>*>(R(0x828));
    for (int i = 0; i < 3; ++i) pass_downsample(1.0f, 1.0f, chain[i], chain[i + 1]);
}

// @gow1 00152de0 @gow2 00246bc4
void flare_draw(const u8* flare, const be<f32>* lo, const be<f32>* hi, f32 alpha, const be<f32>* centre,
                f32 hw, f32 hh) {
    flare_occlusion(lo, hi);
    RenderTargets t{};
    t.color[0] = reinterpret_cast<bep<Texture>*>(R(0x768))->get();
    t.depth = reinterpret_cast<bep<Texture>*>(R(0x76c))->get();
    t.zmin = 0.0f;
    t.zmax = 1.0f;
    gfx_set_targets(g_gfx.get(), &t);
    cellGcmSetDepthTestEnable(gCellGcmCurrentContext.get(), 0);
    cellGcmSetDepthMask(gCellGcmCurrentContext.get(), 0);
    cellGcmSetBlendEquation(gCellGcmCurrentContext.get(), 0x8006, 0x8006);
    CellGcmContextData* ctx = gCellGcmCurrentContext.get();
    cellGcmReserveMethodSize(ctx, 5);
    cellGcmSetBlendEnableUnsafe(ctx, 1);
    cellGcmSetBlendFuncUnsafe(gCellGcmCurrentContext.get(), 1, 1, 1, 1);
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0x4620, 0x4608))) = 2;
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xcfc, 0xd34))) = u32(*reinterpret_cast<const be<u32>*>(flare + 0x70));
    *reinterpret_cast<be<u32>*>(R(GOWC_PICK(0xd00, 0xd38))) = u32(*reinterpret_cast<be<u32>*>(R(0x834)));
    const f32 cx = centre[0], cy = centre[1], cz = centre[2];
    const be<f32> qlo[4] = {cx - hw, cy - hh, cz, 1.0f};
    const be<f32> qhi[4] = {cx + hw, cy + hh, cz, 1.0f};
    const be<f32> uv[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    const be<f32> color[4] = {1.0f, 1.0f, 1.0f, alpha};
    pass_quad(qlo, qhi, uv, color);
}

}
