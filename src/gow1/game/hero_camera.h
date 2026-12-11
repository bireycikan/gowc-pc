#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {
struct Camera;
struct CameraCurve;
struct CameraParams;
struct C4Obj;
}

namespace gowc::game {

struct V4 {
    f32 x, y, z, w;
};

struct CamLook {
    be<f32> point[4];      // 0x00
    be<f32> yaw;           // 0x10
    be<f32> pitch;         // 0x14
    be<f32> tyaw;          // 0x18
    be<f32> tpitch;        // 0x1c
    be<f32> dist;          // 0x20
    be<f32> roll;          // 0x24
    be<f32> _28[2];        // 0x28
    be<f32> filter[12];    // 0x30
    be<f32> fov;           // 0x60
    be<f32> damping;       // 0x64
    be<f32> filter2[3];    // 0x68
    be<f32> reach;         // 0x74
    be<f32> _78;           // 0x78
    be<f32> _7c;           // 0x7c
};
GOWC_SIZE(CamLook, 0x80);

struct CamMode {
    engine::Mat4 xform;            // 0x000
    bep<engine::Camera> volume;    // 0x040
    bep<engine::CameraCurve> curve;   // 0x044
    be<f32> curve_t;               // 0x048
    be<f32> blend;                 // 0x04c
    be<f32> blend_t;               // 0x050
    u8 anim;                       // 0x054
    u8 _55[3];
    be<u32> jump;                  // 0x058
    be<f32> drop;                  // 0x05c
    be<f32> base_y;                // 0x060
    CamLook look;                  // 0x064
    CamLook last;                  // 0x0e4
};
GOWC_SIZE(CamMode, 0x164);
GOWC_OFFSET(CamMode, look, 0x64);

const engine::CameraParams& cam_params(const engine::Camera* vol);
const engine::Mat4& cam_node_world(engine::WorldNode* n);

void cam_mode_reset(u8* m);
void cam_mode_release(u8* m);
void cam_mode_start(u8* m, u8* def, u8* prev, f32 blend);
void cam_mode_push(u8* cam, u8* def, f32 blend);
void hero_cam_set_fade(f32 v);
void hero_cam_set_fade_now(f32 v);
void hero_cam_set_volumes(u32 on);
void hero_cam_viewport_flag(u32 on);
u32 cam_hero_state();
void cam_water_sound(u8* cam);
void cam_modes_frame(u8* cam);
void cam_volume_update(u8* cam);
void cam_keep_local(u8* cam);
void cam_follow_frame(u8* cam);
void cam_shake_frame(u8* cam);
void cam_restore_local(u8* cam);
void hero_cam_frame(u8* cam);

f32 cam_angle_clamp(f32 a, f32 lo, f32 hi);
f32 cam_angle_excess(f32 a, f32 lo, f32 hi);
void cam_mat_from_angles(f32 pitch, f32 yaw, f32 roll, engine::Mat4* m);
void cam_angles_dir(f32 yaw, f32 pitch, V4* out);
void cam_dir_angles_up(const V4& dir, const V4& up, f32& yaw, f32& pitch);
void cam_mat_angles(const engine::Mat4* m, f32& pitch, f32& yaw, f32& roll);
void cam_dir_angles(const V4& dir, f32& yaw, f32& pitch);
void cam_angles_axes(f32 yaw, f32 pitch, V4* dir, V4* up);
void cam_look_from_mat(const engine::Mat4* m, CamLook* l);
void cam_look_to_mat(engine::Mat4* m, const CamLook* l);
using CurveScore = f32 (*)(f32 t, const V4& p, const V4& pt);
f32 curve_score_range(f32 t, const V4& p, const V4& pt);
f32 curve_score_targets(f32 t, const V4& p, const V4& pt);
f32 curve_score_clamped(f32 t, const V4& p, const V4& pt);
f32 curve_score_limits(f32 t, const V4& p, const V4& pt);
CurveScore curve_search_begin(engine::Camera* vol, const engine::CameraCurve* curve, CurveScore score);
f32 curve_search_near(f32 t0, engine::Camera* vol, const engine::CameraCurve* curve, const V4& p,
                      CurveScore score);
f32 curve_search_first(engine::Camera* vol, const engine::CameraCurve* curve, const V4& p, const V4& cam,
                       const V4& dir, u32 blended, CurveScore score);
V4 cam_jump_follow(CamMode* m, const V4& p, const V4& prev, u32 flags);
V4 cam_targets_point(CamMode* m, u32 flags);
void cam_mode_follow(CamMode* m);
void cam_mode_frame(CamMode* m, u32 keep);
void cam_hermite(f32 a, f32 da, f32 b, f32 db, f32 t, be<f32>* value, be<f32>* slope);
void cam_mode_blend(f32 t, CamMode* a, CamMode* b, CamMode* out);

}
