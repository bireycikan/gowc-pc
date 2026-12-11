#pragma once
#include "gow1/assets/asset_handle.h"
#include "gow1/assets/asset_manager.h"
#include "gow1/render/gcm_heap.h"
#include "sdk/gcm/gcm_inline.h"

namespace gowc::render {

struct ScreenLayout {
    be<u32> enabled;            // 0x00
    be<f32> aspect;             // 0x04
    be<u32> width;              // 0x08
    be<u32> safe_width;         // 0x0c
    be<u32> ui_width;           // 0x10
    be<u32> height;             // 0x14
    be<u32> safe_height;        // 0x18
    be<u32> ui_height;          // 0x1c
};
static_assert(sizeof(ScreenLayout) == 0x20);

struct ScreenLayouts {
    bep<ScreenLayout> modes;    // 0x00
    be<u32> count, capacity;    // 0x04
    be<u32> _0c;
    ScreenLayout mode[4];       // 0x10
};
static_assert(sizeof(ScreenLayouts) == 0x90);

struct Texture;
struct TextureVt {
    void (*dtor)(Texture* self);      // 0x00
    void (*destroy)(Texture* self);   // 0x04
    void (*bind)(Texture* self, u8 unit);                         // 0x08
    void (*lock)(Texture* self, bep<u8>* data, be<u32>* pitch);   // 0x0c
    void (*unlock)(Texture* self);                                // 0x10
};
struct Texture {
    bep<const TextureVt> vt;    // 0x00
    be<u32> format_index;       // 0x04
    be<u32> _08;
    be<u32> kind;               // 0x0c
    be<u32> flags;              // 0x10
    bep<GcmHeapBlock> block;    // 0x14
    ps3::CellGcmTexture tex;    // 0x18
    be<u32> target_flags;       // 0x30
};
static_assert(sizeof(Texture) == 0x34);

struct ZcullOptions {
    u8 enable, _01[3];
    be<s32> cull_start;
};
Texture* texture_create(s32 width, s32 height, u32 unused, u32 format_index, u32 kind, u32 aa, u32 location,
                        const ZcullOptions* zcull);
Texture* texture_create_linear(s32 width, s32 height, u32 unused, u32 format_index,
                               const ZcullOptions* zcull);
u32 texture_aa(const Texture* t);
s32 texture_surface_width(const Texture* t);
s32 texture_surface_height(const Texture* t);
u32 texture_color_format(const Texture* t);
u32 texture_depth_format(const Texture* t);
u16 texture_width(const Texture* t);
u16 texture_height(const Texture* t);
u16 texture_depth(const Texture* t);
Texture* texture_create_default(u32 which);
const char* texture_format_name(s32 format_index);
Texture* texture_load_ctxr(const u8* data, u32 size);

struct GfxReport {
    bep<GcmHeapBlock> block;    // 0x00
    be<u32> offset;             // 0x04
    bep<u8> report_area;        // 0x08
    be<u32> label_index;        // 0x0c
    bep<be<u32>> label;         // 0x10
    be<u32> label_value;        // 0x14
};
static_assert(sizeof(GfxReport) == 0x18);

struct GfxTransform {
    bep<const void> vt;         // 0x00
    be<u32> kind;               // 0x04
    be<u32> _08, _0c, _10;
    be<f32> matrix[12];         // 0x14
};
static_assert(sizeof(GfxTransform) == 0x44);
void transform_base_construct(GfxTransform* t, u32 kind);
void transform_mid_construct(GfxTransform* t, u32 kind);
void transform_base_destruct(GfxTransform* t);
void transform_mid_destruct(GfxTransform* t);

struct VertexBuffer;
void vertex_buffer_release(VertexBuffer* vb);
u8* vertex_buffer_alloc(VertexBuffer* vb, s32 stride, s32 count);
void skin_init(bep<GcmHeapBlock>* skin);
void skin_alloc(bep<GcmHeapBlock>* skin, u32 size);

struct Deletable;
struct DeletableVt {
    void (*dtor)(Deletable* self);
    void (*destroy)(Deletable* self);   // 0x04
};
struct Deletable {
    bep<const DeletableVt> vt;
};

struct RenderTargets {
    bep<Texture> color[4];   // 0x00
    bep<Texture> depth;      // 0x10
    be<f32> zmin, zmax;      // 0x14
    be<u32> viewport_mode;   // 0x1c
    be<u32> scissor_inset;   // 0x20
};
static_assert(sizeof(RenderTargets) == 0x24);

struct CompiledTechnique;
struct OutputState {
    u8 _00[0x10];
    bep<CompiledTechnique> technique;        // 0x10
    u8 _14[0x0c];
    u8 write_r, write_g, write_b, write_a;   // 0x20
    u8 alpha_to_coverage;                    // 0x24
    u8 no_antialiasing;                      // 0x25
    u8 _26[2];
    bep<ps3::CellCgbFragmentProgramConfiguration> fragment;   // 0x28
};
static_assert(sizeof(OutputState) == 0x2c);

struct Gfx {
    bep<assets::PackageLoader> loader;   // 0x000
    bep<ScreenLayout> layouts;           // 0x004
    be<u32> layout_count;                // 0x008
    be<u32> layout_flags;                // 0x00c
    be<u32> _010;
    ScreenLayout layout;                 // 0x014
    be<u32> _034;                        // 0x034
    be<f32> persp_znear, persp_zfar;  // 0x038
    be<s32> surface_width, surface_height;   // 0x040
    u8 _048, _049[3];
    be<f32> refresh_rate;                // 0x04c
    be<f32> matrix_050[16];              // 0x050
    be<f32> _090, _094;
    be<f32> color_098[4];                // 0x098
    be<u32> _0a8;                        // 0x0a8
    be<u32> _0ac, _0b0;
    SharedPtr<void> _0b4;                // 0x0b4
    bep<Deletable> _0bc;                 // 0x0bc
    assets::RawTree _0c0;                // 0x0c0
    bep<void> _0cc;                      // 0x0cc
    bep<Texture> default_textures[3];    // 0x0d0
    assets::AssetHandle default_texture; // 0x0dc
    be<u32> font_count;                  // 0x0e8
    assets::AssetHandle fonts[1];        // 0x0ec
    be<u64> frame_stats_0f8;             // 0x0f8
    be<u32> _100;                        // 0x100
    be<f32> flip_wait;                   // 0x104
    be<s32> const_ring_peak;             // 0x108
    be<u32> const_ring_wait_us;          // 0x10c
    be<u64> frame_stats_110;             // 0x110
    bep<GfxTransform> transform;         // 0x118
    be<u32> frame;                       // 0x11c
    be<f64> _120;                        // 0x120
    u8 _128, force_targets, _12a[2];     // 0x129
    be<u32> surface_aa;                  // 0x12c
    RenderTargets targets;               // 0x130
    be<u32> _154, _158, _15c;
    be<u64> _160, _168;
    be<u32> _170;
    bep<u8> gcm_memory;                  // 0x174
    bep<GcmHeap> main_heap;              // 0x178
    bep<GcmHeap> local_heap;             // 0x17c
    be<u32> flip_semaphore;              // 0x180
    bep<Texture> display[3];             // 0x184
    be<u32> display_index;               // 0x190
    bep<GcmHeapBlock> tiles[15];         // 0x194
    bep<GcmHeapBlock> zculls[15];        // 0x1d0
    bep<u8> frag_taskset;                // 0x20c
    bep<u8> frag_context;                // 0x210
    bep<u8> frag_queue;                  // 0x214
    bep<u8> frag_buffer;                 // 0x218
    bep<u8> particle_taskset;            // 0x21c
    bep<u8> particle_context;            // 0x220
    bep<u8> particle_queue;              // 0x224
    bep<u8> particle_buffer;             // 0x228
    bep<GfxReport> report;               // 0x22c
    be<u32> next_label;                  // 0x230
    be<u32> _234;                        // 0x234
    be<u32> _238;                        // 0x238
    u8 _23c, _23d[3];
    be<f32> clear_color[4];              // 0x240
    be<f32> matrix_250[16];              // 0x250
    be<f32> matrix_290[16];              // 0x290
    be<f32> matrix_2d0[16];              // 0x2d0
};
GOWC_SIZE(Gfx, 0x310);

extern bep<Gfx> g_gfx;

}
namespace gowc::assets { struct AssetFactoryParams; }
namespace gowc::render {
void texture_factory(const assets::AssetFactoryParams* p, bep<assets::AssetObject>* result);

Texture* gfx_render_target(Gfx* g, s32 width, s32 height, u32 aa, u32 format_index, u32 location);
void gfx_set_targets(Gfx* g, const RenderTargets* t);
void output_state_apply(OutputState* s);
void gfx_reset_frame_stats(Gfx* g);
void gfx_flip_handler(u32 head);
void gfx_end_draw(Gfx* g);
void gfx_end_frame_state(Gfx* g);
void gfx_flip(Gfx* g);
Texture* gfx_default_texture(Gfx* g);
Texture* gfx_fallback_texture(Gfx* g);
Texture* gfx_default_texture_2(Gfx* g);
f32 gfx_refresh_rate(const Gfx* g);
bool gfx_is_low_resolution(const Gfx* g);
bool gfx_is_narrow(const Gfx* g);
u8 gfx_flag_048(const Gfx* g);
void* gfx_chunk_context(const Gfx* g);
void* gfx_default_texture_asset(Gfx* g);
Texture* gfx_create_depth_target(Gfx* g, s32 width, s32 height, u32 aa, u32 location);
void gfx_font_handle(assets::AssetHandle* out, const Gfx* g, s32 index);
void gfx_frame_state(Gfx* g);
void gfx_forget_vertex_streams(Gfx* g);
u32 gfx_wait_particle_queue(Gfx* g);
void gfx_release_pending_frees(Gfx* g);
void gfx_vram_free(Gfx* g, GcmHeapBlock* b);
void gfx_apply_state(Gfx* g);
void gfx_count_draw(Gfx* g);
void gfx_draw_bound_arrays(Gfx* g, s32 primitive, u32 first, u32 count);
void gfx_call_block(Gfx* g, GcmHeapBlock* b);
void gfx_set_2d(Gfx* g);
void gfx_set_ndc(Gfx* g);
void gfx_draw_arrays(Gfx* g, u32 primitive, u64 streams, u16 attributes, const void* verts,
                     u32 count);
u32 rgba_to_argb(const be<u32>* rgba);
void gfx_set_matrix(Gfx* g, const be<f32>* m);
void gfx_set_perspective(Gfx* g, const be<f32>* fov, f32 aspect, f32 znear, f32 zfar);
void gfx_set_camera(Gfx* g, const be<f32>* affine);
void gfx_draw_text(Gfx* g, const char* text, f32 x, f32 y, u32 font, const be<u32>* color,
                   u32 flags);
be<f32>* gfx_measure_text(be<f32>* out, Gfx* g, const game::StdString* text, u32 font);
f32 gfx_font_size(Gfx* g, u32 font);
void gfx_fill_rect(Gfx* g, const be<f32>* corner0, const be<f32>* corner1, const be<u32>* color0,
                   u32 a, const be<u32>* color1, u32 b);
void gfx_draw_line(Gfx* g, const be<f32>* a, const be<f32>* b, const be<u32>* color);
Texture* gfx_named_target(OutputState* cache, const char* name);
bool gfx_named_target_share(Deletable* cache, const game::StdString* name, SharedPtr<Texture>* out);
void gfx_named_target_add(Deletable* cache, const game::StdString* name, const SharedPtr<Texture>* texture);
void gfx_clear(Gfx* g, u32 flags, u32 color, f32 depth, u32 unused, u8 stencil);
void create_screen_targets();
void init_render_passes();
void gfx_construct(Gfx* g, assets::PackageLoader* loader, const ScreenLayouts* layouts);
void gfx_destruct(Gfx* g);
void state_cache_clear_targets(Deletable* cache);
GcmHeapBlock* gfx_vram_alloc(Gfx* g, u32 size, u32 align, u32 kind, s32 fallback);
GcmHeapBlock* gfx_tile_alloc(Gfx* g, bool depth, u32 aa, u32 location, s32 width, be<u32>* height,
                             be<u32>* pitch, bool zcull, s32 cull_start);
void gfx_tile_free(Gfx* g, GcmHeapBlock* b);
void gfx_wait_idle(Gfx* g);
u32 gfx_wait_fragment_queue(Gfx* g);
void gfx_set_154(Gfx* g, u32 a, u32 b, u32 c);
u32 swap16(u32 v);
u32 gfx_take_label(Gfx* g);
Texture* gfx_current_display(Gfx* g);
Texture* gfx_previous_display(Gfx* g);
void gfx_set_fog(Gfx* g, s32 mode, f32 start, f32 end, const be<f32>* color);
u32 gfx_wait_back_end(Gfx* g);
u32 gfx_flip_and_wait(Gfx* g);
be<u32>* gfx_put_jump_hole();
struct GcmHeapStats;
void gfx_heap_stats(Gfx* g, u32 location, GcmHeapStats* s);
void gfx_flip_black(Gfx* g);
struct GfxReport;
void gfx_report_construct(GfxReport* r);
void gfx_report_destruct(GfxReport* r);
void texture_destruct(Texture* t);
void texture_destroy(Texture* t);

}
