#pragma once
#include "gowc/types.h"
#include "gow1/engine/camera.h"
#include "gowc/game.h"

namespace gowc::render {

struct Gfx;

struct ViewLink {
    bep<ViewLink> next;                // 0x00
    bep<ViewLink> prev;                // 0x04
    bep<engine::Camera> camera;        // 0x08
};
GOWC_SIZE(ViewLink, 0xc);

struct ViewRing {
    bep<ViewLink> next;                // 0x00
    bep<ViewLink> prev;                // 0x04
};
GOWC_SIZE(ViewRing, 0x8);

struct View {
    engine::Mat4 view;                 // 0x000
    engine::Mat4 view_proj;            // 0x040
    engine::Mat4 view_gs_proj;         // 0x080
    engine::Mat4 view_proj_screen;     // 0x0c0
    engine::Mat4 proj;                 // 0x100
    engine::Mat4 gs_proj;              // 0x140
    engine::Mat4 proj_screen;          // 0x180
    engine::Mat4 screen;               // 0x1c0
    engine::Mat4 gs_screen;            // 0x200
    engine::Mat4 camera_world;         // 0x240
    engine::Mat4 inv_proj;             // 0x280
    engine::Vec4 planes[4];            // 0x2c0
    engine::Vec4 screen_scale;         // 0x300
    engine::Vec4 gs_scale;             // 0x310
    engine::Vec4 screen_offset;        // 0x320
    engine::Vec4 _330;                 // 0x330
    engine::Vec4 _340;                 // 0x340
    engine::Vec4 _350;                 // 0x350
    ViewRing cameras;                  // 0x360
    be<f32> vp_y0;                     // 0x368
    be<f32> vp_y1;                     // 0x36c
    be<f32> vp_x0;                     // 0x370
    be<f32> vp_x1;                     // 0x374
    be<f32> fov_scale;                 // 0x378
    be<f32> aspect_scale;              // 0x37c
    be<f32> tan_x;                     // 0x380
    be<f32> tan_y;                     // 0x384
    be<f32> near_plane;                // 0x388
    be<f32> far_plane;                 // 0x38c
    be<f32> gs_tan_x;                  // 0x390
    be<f32> gs_tan_y;                  // 0x394
    be<f32> gs_near;                   // 0x398
    be<f32> gs_far;                    // 0x39c
    be<u32> dirty;                     // 0x3a0
    be<u32> _3a4;                      // 0x3a4
    be<u32> _3a8;                      // 0x3a8
    be<f32> zscale;                    // 0x3ac
#if GOWC_GAME == 2
    be<f32> aspect;                    // 0x3b0
#endif
    be<u32> _3b0;                      // 0x3b0
    be<u32> _3b4;                      // 0x3b4
#if GOWC_GAME == 2
    be<u32> _3bc;                      // 0x3bc
#endif
};
GOWC_OFFSET(View, planes, 0x2c0);
GOWC_OFFSET(View, cameras, 0x360);
GOWC_OFFSET(View, tan_x, 0x380);
GOWC_OFFSET(View, zscale, 0x3ac);
GOWC_SIZE(View, GOWC_PICK(0x3b8, 0x3c0));

void view_construct(void* view);                                              // 0x1a336c
void view_update(View* v);                                                    // 0x1a2980
engine::Vec4* view_to_camera(engine::Vec4* out, View* v, engine::Vec4 p);   // 0x1a3120
engine::Vec4* view_project(engine::Vec4* out, View* v, engine::Vec4 p);     // 0x1a46bc
engine::Vec4* view_camera_to_world(engine::Vec4* out, View* v, engine::Vec4 p);   // 0x1a40dc
engine::Vec4* view_unproject(engine::Vec4* out, View* v, engine::Vec4 p);         // 0x1a423c
engine::Vec4* view_clip_to_gs_screen(engine::Vec4* out, View* v, engine::Vec4 p); // 0x1a439c
engine::Vec4* view_clip_to_screen(engine::Vec4* out, View* v, engine::Vec4 p);    // 0x1a452c
engine::Vec4* view_gs_clip(engine::Vec4* out, View* v, engine::Vec4 p);           // 0x1a484c
engine::Vec4* view_clip(engine::Vec4* out, View* v, engine::Vec4 p);              // 0x1a49ac
engine::Vec4* view_world_to_screen(engine::Vec4* out, View* v, engine::Vec4 p);   // 0x1a4b0c
engine::Vec4* view_world_to_gs_clip(engine::Vec4* out, View* v, engine::Vec4 p);  // 0x1a4c9c
engine::Vec4* view_world_to_clip(engine::Vec4* out, View* v, engine::Vec4 p);     // 0x1a4dfc
#if GOWC_GAME == 2
void view_set_viewport(f32 x0, f32 y0, f32 x1, f32 y1, f32 fov_scale, f32 aspect_scale, View* v);
#else
void view_set_viewport(f32 x0, f32 y0, f32 x1, f32 y1, f32 aspect_scale, View* v);   // 0x1a1eac
#endif
void view_set_projection(View* v);                                            // 0x1a2774
void view_set_screen(View* v);                                                // 0x1a2590
void view_set_gs_projection(View* v);                                         // 0x1a24cc
void view_set_planes(View* v);                                                // 0x1a1dec

f32 gfx_aspect(const Gfx* g);                                                 // 0x1f000c
void gs_draw_projection(const u8* cam, u32 use_4_3, engine::Mat4* out);        // 0x1a20d0
void gs_packet_build(u8* tables, u32 group, u32 kind, u32 slot);               // 0x1e6024

void mat4_mul(engine::Mat4* out, const engine::Mat4* a, const engine::Mat4* b);   // 0x1cbe10
void mat4_inverse_affine(engine::Mat4* out, const engine::Mat4* in);             // 0x1cc278
void mat4_inverse_rigid(engine::Mat4* out, const engine::Mat4* in);              // 0x1cc3d8
void mat4_axis_rotation(f32 angle, engine::Mat4* out, engine::Vec4 axis);       // 0x1cc638
f32 cube_root(f32 x);                                                            // 0x1cb504

struct DrawXformPacket {
    engine::Mat4 matrix;       // 0x00
    engine::Vec4 plane1;       // 0x40
    engine::Vec4 plane0;       // 0x50
    be<f32> near_plane;        // 0x60
    be<f32> far_plane;         // 0x64
};
GOWC_SIZE(DrawXformPacket, 0x68);
void view_object_packet(DrawXformPacket* out, View* view, engine::WorldNode* node);   // 0x1e56ac

}
