#pragma once
#include "gow1/assets/asset_handle.h"
#include "gow1/assets/asset_manager.h"
#include "gow1/render/gcm_heap.h"
#include "sdk/gcm_inline.h"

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
                        const ZcullOptions* zcull);   // 0x1fc38c
Texture* texture_create_linear(s32 width, s32 height, u32 unused, u32 format_index,
                               const ZcullOptions* zcull);   // 0x1f4754
u32 texture_aa(const Texture* t);              // 0x1fbe6c
s32 texture_surface_width(const Texture* t);   // 0x1fbe10
s32 texture_surface_height(const Texture* t);  // 0x1fbe40
u32 texture_color_format(const Texture* t);    // 0x1fbdc4
u32 texture_depth_format(const Texture* t);    // 0x1fbddc
u16 texture_width(const Texture* t);    // 0x1fbdf8
u16 texture_height(const Texture* t);   // 0x1fbe00
u16 texture_depth(const Texture* t);    // 0x1fbe08
Texture* texture_create_default(u32 which);   // 0x1fc038
const char* texture_format_name(s32 format_index);  // 0x1f46a8
Texture* texture_load_ctxr(const u8* data, u32 size);   // 0x1fc894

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
void transform_base_construct(GfxTransform* t, u32 kind);   // 0x2024a8
void transform_mid_construct(GfxTransform* t, u32 kind);    // 0x200148
void transform_base_destruct(GfxTransform* t);              // 0x202514
void transform_mid_destruct(GfxTransform* t);               // 0x2000d4

struct VertexBuffer;
void vertex_buffer_release(VertexBuffer* vb);   // 0x21682c
u8* vertex_buffer_alloc(VertexBuffer* vb, s32 stride, s32 count);
void skin_init(bep<GcmHeapBlock>* skin);        // 0x216900
void skin_alloc(bep<GcmHeapBlock>* skin, u32 size);   // 0x21690c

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

extern bep<Gfx> g_gfx;   // 0x6d3150

}
namespace gowc::assets { struct AssetFactoryParams; }
namespace gowc::render {
void texture_factory(const assets::AssetFactoryParams* p, bep<assets::AssetObject>* result);   // 0x1f478c

Texture* gfx_render_target(Gfx* g, s32 width, s32 height, u32 aa, u32 format_index, u32 location);   // 0x1f00f0
void gfx_set_targets(Gfx* g, const RenderTargets* t);   // 0x1f4f90
void output_state_apply(OutputState* s);                // 0x20c580
void gfx_reset_frame_stats(Gfx* g);                     // 0x1f01c4
void gfx_flip_handler(u32 head);                        // 0x1f4958
void gfx_end_draw(Gfx* g);                              // 0x1f48b8
void gfx_end_frame_state(Gfx* g);                       // 0x1f1910
void gfx_flip(Gfx* g);                                  // 0x1f6838
Texture* gfx_default_texture(Gfx* g);                   // 0x1f0048
Texture* gfx_fallback_texture(Gfx* g);                  // 0x1f019c
Texture* gfx_default_texture_2(Gfx* g);                 // 0x1f0194
f32 gfx_refresh_rate(const Gfx* g);                     // 0x1f0014
bool gfx_is_low_resolution(const Gfx* g);               // 0x1f001c
bool gfx_is_narrow(const Gfx* g);                       // 0x1f01a4
u8 gfx_flag_048(const Gfx* g);                          // 0x1f0038
void* gfx_chunk_context(const Gfx* g);                  // 0x1f0040
void* gfx_default_texture_asset(Gfx* g);                // 0x1f0050
Texture* gfx_create_depth_target(Gfx* g, s32 width, s32 height, u32 aa, u32 location);   // 0x1f00a8
void gfx_font_handle(assets::AssetHandle* out, const Gfx* g, s32 index);                 // 0x1f0204
void gfx_frame_state(Gfx* g);                           // 0x1f5a40
void gfx_forget_vertex_streams(Gfx* g);                 // 0x1f48cc
u32 gfx_wait_particle_queue(Gfx* g);                    // 0x1f6230
void gfx_release_pending_frees(Gfx* g);                 // 0x1f74e4
void gfx_vram_free(Gfx* g, GcmHeapBlock* b);            // 0x1f4c24
void gfx_apply_state(Gfx* g);                           // 0x1f4d48
void gfx_count_draw(Gfx* g);                            // 0x1f48f8
void gfx_draw_bound_arrays(Gfx* g, s32 primitive, u32 first, u32 count);   // 0x1f5af4
void gfx_call_block(Gfx* g, GcmHeapBlock* b);            // 0x1f6118
void gfx_set_2d(Gfx* g);                                // 0x1fab84
void gfx_set_ndc(Gfx* g);                               // 0x1fb5a0
void gfx_draw_arrays(Gfx* g, u32 primitive, u64 streams, u16 attributes, const void* verts,
                     u32 count);                        // 0x1f5c48
u32 rgba_to_argb(const be<u32>* rgba);                  // 0x2670fc
void gfx_set_matrix(Gfx* g, const be<f32>* m);          // 0x1fa8c8
void gfx_set_perspective(Gfx* g, const be<f32>* fov, f32 aspect, f32 znear, f32 zfar);   // 0x1fae8c
void gfx_set_camera(Gfx* g, const be<f32>* affine);     // 0x1f97e4
void gfx_draw_text(Gfx* g, const char* text, f32 x, f32 y, u32 font, const be<u32>* color,
                   u32 flags);   // 0x1f0530
be<f32>* gfx_measure_text(be<f32>* out, Gfx* g, const game::StdString* text, u32 font);   // 0x1f03cc
f32 gfx_font_size(Gfx* g, u32 font);   // 0x1f04b0
void gfx_fill_rect(Gfx* g, const be<f32>* corner0, const be<f32>* corner1, const be<u32>* color0,
                   u32 a, const be<u32>* color1, u32 b);   // 0x1fa374
void gfx_draw_line(Gfx* g, const be<f32>* a, const be<f32>* b, const be<u32>* color);   // 0x1fb86c
Texture* gfx_named_target(OutputState* cache, const char* name);   // 0x203530
bool gfx_named_target_share(Deletable* cache, const game::StdString* name, SharedPtr<Texture>* out);
void gfx_named_target_add(Deletable* cache, const game::StdString* name, const SharedPtr<Texture>* texture);
void gfx_clear(Gfx* g, u32 flags, u32 color, f32 depth, u32 unused, u8 stencil);   // 0x1f585c
void create_screen_targets();   // 0x14db1c
void init_render_passes();      // 0x14e5e4
void gfx_construct(Gfx* g, assets::PackageLoader* loader, const ScreenLayouts* layouts);   // 0x1f7c68
void gfx_destruct(Gfx* g);   // 0x1f94f4
void state_cache_clear_targets(Deletable* cache);   // 0x202608
GcmHeapBlock* gfx_vram_alloc(Gfx* g, u32 size, u32 align, u32 kind, s32 fallback);   // 0x1f6a2c
GcmHeapBlock* gfx_tile_alloc(Gfx* g, bool depth, u32 aa, u32 location, s32 width, be<u32>* height,
                             be<u32>* pitch, bool zcull, s32 cull_start);   // 0x1f6e6c
void gfx_tile_free(Gfx* g, GcmHeapBlock* b);   // 0x1f76e0
void gfx_wait_idle(Gfx* g);                    // 0x1f7590
u32 gfx_wait_fragment_queue(Gfx* g);           // 0x1f5ee4
void gfx_set_154(Gfx* g, u32 a, u32 b, u32 c); // 0x1f48bc
u32 swap16(u32 v);                             // 0x1f4908
u32 gfx_take_label(Gfx* g);                    // 0x1f4984
Texture* gfx_current_display(Gfx* g);          // 0x1f499c
Texture* gfx_previous_display(Gfx* g);         // 0x1f60dc
void gfx_set_fog(Gfx* g, s32 mode, f32 start, f32 end, const be<f32>* color);   // 0x1f49b8
u32 gfx_wait_back_end(Gfx* g);                 // 0x1f4a60
u32 gfx_flip_and_wait(Gfx* g);                 // 0x1f7650
be<u32>* gfx_put_jump_hole();                  // 0x1f4bb8
struct GcmHeapStats;
void gfx_heap_stats(Gfx* g, u32 location, GcmHeapStats* s);   // 0x1f4cd8
void gfx_flip_black(Gfx* g);                   // 0x1f6988
struct GfxReport;
void gfx_report_construct(GfxReport* r);       // 0x1f737c
void gfx_report_destruct(GfxReport* r);        // 0x1f7ae8
void texture_destruct(Texture* t);             // 0x1fbfa4
void texture_destroy(Texture* t);              // 0x1fc2d0

}
