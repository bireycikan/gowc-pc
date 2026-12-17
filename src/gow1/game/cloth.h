#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"

namespace gowc::vfs {
struct TemplateInstance;
}

namespace gowc::game {

struct ClothData {
    be<u32> version;          // 0x00
    be<s32> base_joint;       // 0x04
    be<s32> rows;             // 0x08
    be<s32> cols;             // 0x0c
    be<u32> tweaks;           // 0x10
    be<s32> pin_count;        // 0x14
    be<s32> sphere_count;     // 0x18
    be<u32> flags;            // 0x1c
};
GOWC_SIZE(ClothData, 0x20);

struct ClothPoint {
    engine::Vec4 pos;         // 0x00
    engine::Vec4 prev;        // 0x10
};
GOWC_SIZE(ClothPoint, 0x20);

struct ClothSphere {
    engine::Vec4 pos;         // 0x00
    engine::Vec4 pos0;        // 0x10
    be<f32> radius;           // 0x20
    be<f32> radius_now;       // 0x24
    be<f32> radius_now_sq;    // 0x28
    be<f32> grow;             // 0x2c
    be<u32> extra;            // 0x30
    engine::Vec4 local;       // 0x34
    be<s32> joint;            // 0x44
};
GOWC_SIZE(ClothSphere, 0x48);

struct ClothChain {
    engine::Vec4 world;       // 0x00
    engine::Vec4 center;      // 0x10
    be<f32> radius;           // 0x20
    be<f32> radius_now;       // 0x24
    be<f32> radius_now_sq;    // 0x28
    be<s32> joint;            // 0x2c
    be<s32> first;            // 0x30
    be<s32> count;            // 0x34
};
GOWC_SIZE(ClothChain, 0x38);

#if GOWC_GAME == 2
struct ClothParams {
    be<f32> mass_min;         // 0x00
    be<f32> mass_max;         // 0x04
    be<f32> damp;             // 0x08
    be<f32> bounce;           // 0x0c
    be<f32> sphere_scale;     // 0x10
    be<f32> response_ground;  // 0x14
    be<f32> response_air;     // 0x18
    be<f32> wind[6];          // 0x1c
    be<s32> strand_motion;    // 0x34
    be<s32> sphere_grow;      // 0x38
};
GOWC_SIZE(ClothParams, 0x3c);
#endif

struct Cloth {
    bep<ClothPoint> points;   // 0x000
    bep<engine::Vec4> rest;   // 0x004
    be<s32> count;            // 0x008
    be<s32> cols;             // 0x00c
    be<s32> rows;             // 0x010
    be<s32> pins[16];         // 0x014
    be<s32> pin_count;        // 0x054
    be<f32> damp;             // 0x058
    be<f32> bounce;           // 0x05c
    be<f32> response_ground;  // 0x060
    be<f32> response_air;     // 0x064
    be<f32> mass_min;         // 0x068
    be<f32> mass_max;         // 0x06c
    bep<engine::Model> model; // 0x070
    be<s32> base_joint;       // 0x074
#if GOWC_GAME == 2
    be<s32> placed;
#endif
    be<s32> parent_joint;     // 0x078
    bep<const ClothData> data; // 0x07c
    be<s32> sphere_count;     // 0x080
    ClothChain chains[24];    // 0x084
    be<s32> chain_count;      // 0x5c4
    be<u32> flags;            // 0x5c8
    ClothSphere spheres[24];  // 0x5cc
    engine::Vec4 pin_pos[16]; // 0xc8c
    engine::Mat4 frame;       // 0xd8c
    engine::Mat4 motion;      // 0xdcc
    bep<be<u32>> point_flags; // 0xe0c
    be<s32> _e10;             // 0xe10
    be<s32> subdiv;           // 0xe14
    be<s32> bind_cols;        // 0xe18
    be<s32> pin_cols;         // 0xe1c
    be<f32> _e20;             // 0xe20
    be<f32> sphere_scale;     // 0xe24
    be<f32> cell_area;        // 0xe28
    be<f32> mean_motion;      // 0xe2c
#if GOWC_GAME == 1
    be<f32> strand_motion[48]; // 0xe30
    bep<vfs::TemplateInstance> tweaks;   // 0xef0
    be<u32> render_grid;      // 0xef4
    be<u32> render_spheres;   // 0xef8
    be<u32> reset;            // 0xefc
    be<u32> show_collisions;  // 0xf00
#else
    be<f32> strand_motion[48];
    u8 _ef4[8];
    engine::Vec4 wind_low;
    engine::Vec4 wind_high;
    bep<const ClothParams> params;
    u8 _f20[0x14];
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Cloth, model, 0x70);
GOWC_OFFSET(Cloth, data, GOWC_PICK(0x7c, 0x80));
GOWC_OFFSET(Cloth, chains, GOWC_PICK(0x84, 0x88));
GOWC_OFFSET(Cloth, chain_count, GOWC_PICK(0x5c4, 0x5c8));
GOWC_OFFSET(Cloth, flags, GOWC_PICK(0x5c8, 0x5cc));
GOWC_OFFSET(Cloth, spheres, GOWC_PICK(0x5cc, 0x5d0));
GOWC_OFFSET(Cloth, pin_pos, GOWC_PICK(0xc8c, 0xc90));
GOWC_OFFSET(Cloth, frame, GOWC_PICK(0xd8c, 0xd90));
GOWC_OFFSET(Cloth, motion, GOWC_PICK(0xdcc, 0xdd0));
GOWC_OFFSET(Cloth, point_flags, GOWC_PICK(0xe0c, 0xe10));
GOWC_OFFSET(Cloth, bind_cols, GOWC_PICK(0xe18, 0xe1c));
GOWC_OFFSET(Cloth, sphere_scale, GOWC_PICK(0xe24, 0xe28));
GOWC_OFFSET(Cloth, mean_motion, GOWC_PICK(0xe2c, 0xe30));
GOWC_OFFSET(Cloth, strand_motion, GOWC_PICK(0xe30, 0xe34));
#if GOWC_GAME == 1
GOWC_OFFSET(Cloth, tweaks, 0xef0);
#else
GOWC_OFFSET(Cloth, wind_low, 0xefc);
GOWC_OFFSET(Cloth, params, 0xf1c);
#endif
#pragma clang diagnostic pop
GOWC_SIZE(Cloth, GOWC_PICK(0xf04, 0xf34));

void cloth_tweaks_changed(Cloth* c, vfs::TemplateInstance* inst);   // 0x11bb34

f32 cloth_rest_lengths(Cloth* c);
f32 cloth_place(Cloth* c, const engine::Mat4* bind);
void cloth_chain_build(f32 scale, ClothChain* ch, ClothSphere* s, s32 first, s32 end);
void cloth_subdivide_columns(Cloth* c);
void cloth_link(f32 rest, be<f32>* a, be<f32>* b, u32 fa, u32 fb, f32& sum);
s32 cloth_spheres_update(Cloth* c);
f32 cloth_constrain(Cloth* c);
void cloth_collide_spheres(Cloth* c, ClothPoint* points);
void cloth_collide_chains(Cloth* c, ClothPoint* points);
void cloth_write_joints(Cloth* c, engine::Mat4* out);
engine::Mat4 cloth_joint_world(engine::Model* m, s32 joint);

}
