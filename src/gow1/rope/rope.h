#pragma once
#include "gow1/engine/object.h"
#include "gow1/vfs/tweak_template.h"

namespace gowc::rope {

using engine::Mat4;
using engine::Vec4;

struct RopePoint {
    Vec4 pos;                 // 0x00
    Vec4 vel;                 // 0x10
    Vec4 force;               // 0x20
    be<f32> mass;             // 0x30
    bep<Mat4> joint;          // 0x34
    u8 _38[8];
};
GOWC_SIZE(RopePoint, 0x40);

struct RopeAnchor {
    Vec4 force;               // 0x00
    be<f32> dist;             // 0x10
    be<f32> strength;         // 0x14
    be<f32> weight;           // 0x18
    be<f32> width;            // 0x1c
    be<u32> used;             // 0x20
};
GOWC_SIZE(RopeAnchor, 0x24);

struct RopeTweaks : vfs::TemplateInstance {
    be<f32> segment_mass;     // 0x14
    be<f32> spring_k;         // 0x18
    be<f32> spring_d;         // 0x1c
    be<f32> spring_k2;        // 0x20
    be<f32> spring_d2;        // 0x24
    be<f32> brace_k;          // 0x28
    be<f32> brace_d;          // 0x2c
    be<f32> global_damping;   // 0x30
    be<f32> gravity;          // 0x34
    be<s32> over_sample;      // 0x38
    char slide_sound[0x18];   // 0x3c
    char grab_sound[0x18];    // 0x54
    char initial_grab_sound[0x18];   // 0x6c
    char grab_effect[0x18];   // 0x84
    char swing_sound[0x18];   // 0x9c
    be<u16> dir_type;         // 0xb4
    u8 _b6[2];
    be<u32> frame;            // 0xb8
};
GOWC_SIZE(RopeTweaks, 0xbc);

struct RopeScript {
    be<s32> tweaks;           // 0x00
    be<f32> length;           // 0x04
    be<u32> _08;
    be<u32> pinned;           // 0x0c
    be<u32> pin_hold;         // 0x10
    be<u32> frozen;           // 0x14
    be<f32> pin[3];           // 0x18
};
GOWC_SIZE(RopeScript, 0x24);

struct RopeBounds {
    u8 _00[4];
    be<f32> radius;           // 0x04
    be<f32> centre[3];        // 0x08
};

enum : u32 {
    kRopePinned = 1,
    kRopePinHold = 2,
    kRopeFrozen = 4,
};

struct SkinnedRope {
    bep<const void> vt;       // 0x000
    bep<engine::Instance> instance;   // 0x004
    Vec4 pin;                 // 0x008
    Vec4 _18;                 // 0x018
    Vec4 root;                // 0x028
    be<s32> pin_point;        // 0x038
    bep<RopePoint> points;    // 0x03c
    be<u32> joint;            // 0x040
    bep<RopeBounds> bounds;   // 0x044
    be<u32> _48;              // 0x048
    be<s32> count;            // 0x04c
    be<f32> seg_rest;         // 0x050
    be<f32> seg;              // 0x054
    be<f32> length;           // 0x058
    RopeAnchor anchors[16];   // 0x05c
    be<s32> anchor_count;     // 0x29c
    be<u32> flags;            // 0x2a0
    be<f32> settle;           // 0x2a4
    be<f32> damping;          // 0x2a8
    be<u32> frame;            // 0x2ac
    bep<RopeScript> script;   // 0x2b0
    bep<RopeTweaks> tweaks;   // 0x2b4
};
GOWC_OFFSET(SkinnedRope, points, 0x3c);
GOWC_OFFSET(SkinnedRope, anchors, 0x5c);
GOWC_OFFSET(SkinnedRope, anchor_count, 0x29c);
GOWC_OFFSET(SkinnedRope, tweaks, 0x2b4);
GOWC_SIZE(SkinnedRope, 0x2b8);

void rope_point_at(Vec4* out, const SkinnedRope* r, f32 dist);                            // 0x7c878
Vec4* rope_anchor_point(Vec4* out, const SkinnedRope* r, s32 n);                          // 0x7c98c
s32 rope_anchor_add(SkinnedRope* r, f32 dist, f32 width);                                // 0x7c7ac
void rope_anchor_remove(SkinnedRope* r, s32 n);                                          // 0x7c820
f32 rope_anchor_dist(const SkinnedRope* r, s32 n);                                       // 0x7c858
f32 rope_closest(SkinnedRope* r, Vec4 target, f32* dist_out);                            // 0x7cdac
f32 rope_anchor_move(SkinnedRope* r, s32 n, f32 dist);                                   // 0x7cfec
void rope_set_anchor(SkinnedRope* r, u32 n, Vec4 force);                                 // 0x7cd60
bool rope_anchor_can_move(SkinnedRope* r, s32 n, Vec4 delta);                            // 0x7d724
f32 rope_pin(SkinnedRope* r, f32 dist, Vec4 pos);                                        // 0x7d8cc
void rope_skinned_construct(SkinnedRope* r, engine::Obj* script_obj, RopeScript* s);     // 0x7ddd4
void rope_simulate(SkinnedRope* r);                                                      // 0x7ee58
void rope_tweaks_defaults(RopeTweaks* t);                                                // 0x7c6ec
void rope_tweaks_touch(RopeTweaks* t);                                                   // 0x7c75c

}
