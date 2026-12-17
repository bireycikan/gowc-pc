#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct CamVol2 {
    be<u32> obj;        // 0x00
    be<u32> mode;       // 0x04
    be<f32> weight;     // 0x08
    be<f32> a, b, c;    // 0x0c
    be<s32> priority;   // 0x18
};
GOWC_SIZE(CamVol2, 0x1c);

struct FollowVols2 {
    be<u32> state;          // 0x000
    be<s32> count;          // 0x004
    CamVol2 vols[32];       // 0x008
    be<u32> flags;          // 0x388
    be<s32> next_count;     // 0x38c
    be<s32> hold;           // 0x390
    be<u32> follow_obj;     // 0x394
    be<s32> kept_count;     // 0x398
    CamVol2 kept[32];       // 0x39c
    be<u32> handle;         // 0x71c
    be<u32> flags_last;     // 0x720
    be<u32> _724, _728;     // 0x724
    be<u32> water_fx;       // 0x72c
};
GOWC_SIZE(FollowVols2, 0x730);

struct CurveArgs2 {
    be<f32> pivot[4];      // 0x00
    be<u32> curve;         // 0x10
    be<f32> near_;         // 0x14
    be<f32> far_;          // 0x18
    be<f32> pitch_lo, pitch_hi;   // 0x1c
    be<f32> yaw_lo, yaw_hi;       // 0x24
    be<u32> tangent;       // 0x2c
};
GOWC_SIZE(CurveArgs2, 0x30);

struct CamCurveState2 {
    be<f32> pivot[4];      // 0x00
    be<u32> curve;         // 0x10
    be<u32> no_800000;     // 0x14
    be<u32> no_1000000;    // 0x18
    be<f32> d60;           // 0x1c
    be<u32> roll;          // 0x20
    be<u32> zero;          // 0x24
    be<u32> _28;           // 0x28
    be<f32> near_;         // 0x2c
    be<f32> inv[16];       // 0x30
    be<f32> yaw_span;      // 0x70
    be<f32> pitch_span;    // 0x74
    be<f32> p_hi, p_lo;    // 0x78
    be<f32> y_hi, y_lo;    // 0x80
    be<f32> dir[4];        // 0x88
    be<f32> hd;            // 0x98
    be<f32> point[4];      // 0x9c
    be<u32> mode;          // 0xac
    u8 _b0[0x98];          // 0xb0
};
GOWC_SIZE(CamCurveState2, 0x148);

}

extern "C" gowc::game::FollowVols2 g_follow_vols2;   // 0x576c6c
extern "C" gowc::game::CamCurveState2 g_cam_curve2;  // 0x5773a4

namespace gowc::game {
void follow_cam_handle_run2(u8* o);   // 0x39f628
void pc_photo_camera_frame2();        // PC: photo mode's camera (platform/pc_camera.h)
}
