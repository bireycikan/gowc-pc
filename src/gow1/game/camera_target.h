#pragma once
#include "gowc/types.h"

namespace gowc::game {

struct CamTarget {
    u8 used;               // 0x00
    u8 _01;                // 0x01
    u8 _02[2];
    be<u32> handle;        // 0x04
    be<s32> joint;         // 0x08
    be<f32> offset[4];     // 0x0c
    be<f32> local[4];      // 0x1c
    be<f32> pos[4];        // 0x2c
    be<f32> _3c, _40, _44; // 0x3c
    be<u32> _48;           // 0x48
};
GOWC_SIZE(CamTarget, 0x4c);

struct CamTargets {
    CamTarget slots[10];   // 0x000
    be<s32> count;         // 0x2f8
};
GOWC_SIZE(CamTargets, 0x2fc);

extern CamTargets g_cam_targets;   // 0x53a360

struct CamFocus {
    be<f32> point[4];      // 0x00
    bep<u8> instance;      // 0x10
    be<f32> blend;         // 0x14
    be<f32> dist;          // 0x18
    be<u16> aim;           // 0x1c
    be<u16> campos;        // 0x1e
    be<u16> width;         // 0x20
    u8 _22[2];
};
GOWC_SIZE(CamFocus, 0x24);
extern CamFocus g_cam_focus;   // 0x53a65c
extern bep<CamTarget> g_player_cam_target;   // 0x53ad3c

CamTarget* cam_target_create(void* instance, s32 joint);   // 0x5dee8
void cam_targets_clear();                                  // 0x5e00c
be<f32>* cam_target_pos(be<f32>* out, const CamTarget* t);   // 0x5dafc
void cam_target_free(CamTarget* t);                          // 0x5d984
be<f32>* cam_target_rest(be<f32>* out, const CamTarget* t);  // 0x5da10
bool cam_target_live(CamTarget* t);                          // 0x5e048
void cam_targets_drop(void* instance);                       // 0x5e0e8
void cam_targets_frame();                                    // 0x5e58c
bool cam_focus_on(const CamFocus* f);                        // 0x5da3c
be<f32>* cam_focus_point(be<f32>* out, const CamFocus* f);   // 0x5da80
be<f32>* cam_focus_campos_local(be<f32>* out, const CamFocus* f);   // 0x5e1b0
f32 cam_focus_width(CamFocus* f);                            // 0x5e1fc
be<f32>* cam_focus_campos_up(be<f32>* out, const CamFocus* f);      // 0x5e2bc
be<f32>* cam_focus_campos(be<f32>* out, const CamFocus* f);  // 0x5e6e4
void cam_focus_frame(CamFocus* f);                           // 0x5e35c
void cam_focus_set(CamFocus* f, void* instance);             // 0x5e784

}
