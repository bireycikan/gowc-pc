#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct CameraCurve {
    be<u32> count;             // 0x00
    be<u32> _04;
    bep<Mat4> segments;        // 0x08
    bep<be<f32>> knots;        // 0x0c
};
GOWC_SIZE(CameraCurve, 0x10);

void camera_curve_swap(CameraCurve* c);                       // 0x16e020
CameraCurve* camera_curve_find(const char* name);             // 0x16e10c
void camera_curve_closest(Vec4* out, const CameraCurve* c, Vec4 p);   // 0x16e1b0

struct CameraParams {
    be<f32> fov;               // 0x00
    be<u32> flags;             // 0x04
    be<u16> pitch_mode;        // 0x08
    be<u16> yaw_mode;          // 0x0a
    be<f32> follow;            // 0x0c
    be<f32> range0_max;        // 0x10
    be<f32> range0_min;        // 0x14
    be<f32> range1_max;        // 0x18
    be<f32> range1_min;        // 0x1c
    be<f32> pitch_range;       // 0x20
    be<f32> yaw_range;         // 0x24
    be<f32> range2_max;        // 0x28
    be<f32> range2_min;        // 0x2c
    be<f32> range3_min;        // 0x30
    be<f32> range3_max;        // 0x34
    be<f32> damping;           // 0x38
    be<f32> dist_blend;        // 0x3c
    be<s32> filter;            // 0x40
    be<u32> _44;
    be<u32> blend;             // 0x48
    be<s32> priority;          // 0x4c
    be<f32> offset[3];         // 0x50
};
GOWC_SIZE(CameraParams, 0x5c);

struct CameraKey {
    char name[0x18];           // 0x00
    be<u32> blend;             // 0x18
    be<u32> sticky;            // 0x1c
};
GOWC_SIZE(CameraKey, 0x20);

constexpr int kCameraKeys = 12;

struct CameraDefData {
    ObjDef hdr;                // 0x000
    be<u32> _10[16];           // 0x010
    char curve_name[0x20];     // 0x050
    CameraParams params;       // 0x070
    CameraKey keys[kCameraKeys];   // 0x0cc
};
GOWC_OFFSET(CameraDefData, params, 0x70);
GOWC_SIZE(CameraDefData, 0x24c);

struct CameraDef : ObjDef {
    CameraParams params;       // 0x10
    be<s32> key_count;         // 0x6c
    bep<CameraKey> keys;       // 0x70
    bep<CameraCurve> curve;    // 0x74
    char name[0x18];           // 0x78
    char curve_name[0x18];     // 0x90
};
GOWC_SIZE(CameraDef, 0xa8);

extern CameraDef g_camera_def_null;   // 0x69e10c

void camera_def_init(CameraDef* def, const char* name);                               // 0x16ea1c
void camera_def_construct(CameraDef* def, const u8* nameholder, const CameraDefData* src);   // 0x16ecbc
void camera_def_static_init();                                                        // 0x16eae0

struct Camera : WorldNode {
    Mat4 projection;           // 0x0b0
    be<u64> _f0;               // 0x0f0
    be<f32> fov;               // 0x0f8
    be<f32> fov_ref;           // 0x0fc
    be<u32> dirty;             // 0x100
    be<u32> attached;          // 0x104
    be<u32> _108;
    be<f32> near_plane;        // 0x10c
    be<f32> far_plane;         // 0x110
    be<u32> _114;              // 0x114
    be<u32> _118;
    u8 _pad11c[4];
};
GOWC_SIZE(Camera, 0x120);

void camera_construct(Camera* cam, const CameraDef* def);   // 0x16eb78
void camera_destruct(Camera* cam);                          // 0x16eaf0
f32 camera_focal_scale(const Camera* cam);                  // 0x16e8f8
Obj* camera_owner_anim(const Obj* o);                     // 0x16e864
Camera* camera_alloc();                                     // 0x16e89c
void camera_attach(Camera* cam);                            // 0x16e96c

struct CameraServer : ObjClass {
    be<u32> _30;               // 0x30
    be<u32> _34;               // 0x34
    u8 _38[4];
    bep<void> nodes_next;      // 0x3c
    bep<void> nodes_prev;      // 0x40
    u8 _44[4];
    bep<mem::Pool> pool;       // 0x48
};
GOWC_SIZE(CameraServer, 0x4c);

struct ObjClassDef {
    be<u32> id;                // 0x00
    be<u32> _04;
    be<u32> _08;               // 0x08
    be<u32> max_active;        // 0x0c
    be<u32> _10;               // 0x10
};

extern const ObjClassVt g_camera_server_vt;   // 0x4d5210

void camera_server_construct(CameraServer* s, const ObjClassDef* def);   // 0x16fa70
ObjHdr* camera_server_make(ObjClass* c, const ObjDef* def);              // 0x350350
void camera_server_destruct(CameraServer* s);                            // 0x16fdd8
void camera_server_destroy(CameraServer* s);                             // 0x16fe78
const char* camera_server_name(CameraServer* s);                         // 0x16f3b8
CameraDef* camera_server_load_def(CameraServer* s, const u8* nameholder, CameraDefData* data);   // 0x16f510
ObjHdr* camera_server_alloc(CameraServer* s, const ObjDef* def);         // 0x16f410
void camera_server_free(CameraServer* s, ObjHdr* o);                     // 0x16f3c0
void camera_server_static_init();                                        // 0x16fff8

void obj_class_deactivate_pending(ObjClass* c);                          // 0x16f464

}
