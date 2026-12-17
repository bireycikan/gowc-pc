#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct JointDef {
    be<u32> flags;      // 0x00
    be<s16> child;      // 0x04
    be<s16> sibling;    // 0x06
    be<s16> parent;     // 0x08
    u8 _unk_0a[2];
    be<f32> lod;        // 0x0c
};
GOWC_SIZE(JointDef, 0x10);

enum : u32 {
    kJointFixOrtho = 0x2000,
    kJointFixUniform = 0x4000,
};

struct ModelDef {
    be<u32> id;                     // 0x00
#if GOWC_GAME == 1
    u8 _unk_04[0x24];
#else
    u8 _unk_04[0x20];
#endif
    be<u32> num_joints;             // 0x28
    bep<JointDef> joints;           // 0x2c
    u8 _unk_30[4];
    bep<be<u32>> joint_ids;         // 0x34
    bep<u8> skel;                   // 0x38
    be<u32> root_joint;             // 0x3c
    be<u32> flags;                  // 0x40
};
GOWC_OFFSET(ModelDef, joint_ids, GOWC_PICK(0x34, 0x30));
GOWC_OFFSET(ModelDef, flags, GOWC_PICK(0x40, 0x3c));

struct Model {
    Mat4 root;                      // 0x00
    be<u64> stamp;                  // 0x40
    bep<Instance> owner;            // 0x48
    bep<const ModelDef> def;        // 0x4c
    bep<Mat4> local_joints;         // 0x50
#if GOWC_GAME == 2
    bep<Mat4> world_joints;
#endif
    bep<be<u32>> joint_flags;       // 0x54
    bep<JointDef> joints;           // 0x58
    be<u16> num_joints;             // 0x5c
    be<u16> flags;                  // 0x5e
    bep<u8> skel;                   // 0x60
    be<u32> joint_visible[8];       // 0x64
    be<u16> num_visible_words;      // 0x84
    be<u16> root_joint;             // 0x86
    bep<Obj> anim;                  // 0x88
#if GOWC_GAME == 1
    bep<Mat4> world_joints;         // 0x8c
#endif
    bep<Vec4> angles;               // 0x90
    bep<Vec4> pos;                  // 0x94
    bep<Vec4> scale;                // 0x98
    bep<u8> _9c;                    // 0x9c
};
GOWC_SIZE(Model, 0xa0);
GOWC_OFFSET(Model, owner, 0x48);
GOWC_OFFSET(Model, joint_visible, GOWC_PICK(0x64, 0x68));
GOWC_OFFSET(Model, root_joint, GOWC_PICK(0x86, 0x8a));
GOWC_OFFSET(Model, world_joints, GOWC_PICK(0x8c, 0x54));
GOWC_OFFSET(Model, angles, 0x90);

inline s32 skel_root_mode(const Model* m) { return reinterpret_cast<const be<s32>*>(m->skel.get())[0x18 / 4]; }
inline const Mat4* model_root_matrix(const Model* m) {
    if (skel_root_mode(m) < 0) return &m->local_joints.get()[u16(m->root_joint)];
    return &m->root;
}
inline bool model_joint_is_visible(const Model* m, u32 j) {
    return (1u << (j & 31)) & u32(m->joint_visible[j >> 5]);
}

u8* anim_first_frame(u8* res);
void model_construct(Model* m, Instance* owner, const ModelDef* def);         // 0x1622bc
void model_alloc_joint_flags(Model* m);                                  // 0x1621dc
void model_update(Model* m, u64 stamp);                                  // 0x163d48
void model_skin(Model* m, Mat4* out, const Mat4* root);                  // 0x16376c
void model_world_joints_from(Model* m, s32 joint, s32 to);               // 0x162cd4
void joint_fix_scale(Vec4* r0, Vec4* r1, Vec4* r2, Vec4* r3, u32 flags); // 0x161f58
void joint_mul(Mat4& w, const Mat4& L, const Mat4& P);
void model_draw_joints(f32 depth, Model* m, Mat4* out, const Mat4* mv);                 // 0x1631bc
void model_draw_joints_flagged(f32 depth, Model* m, Mat4* out, const Mat4* mv);         // 0x1626fc
void model_draw_joints_blend(f32 depth, Model* m, Mat4* out, Mat4* blend, const Mat4* mv);           // 0x164e40
void model_draw_joints_blend_flagged(f32 depth, Model* m, Mat4* out, Mat4* blend, const Mat4* mv);   // 0x164010
void model_free(Model* m);                                               // 0x161580
s32 model_find_joint(Model* m, u32 id);                                  // 0x161660
void model_reset_pose(Model* m);                                         // 0x1616c0
void model_set_joint_flag(Model* m, u32 joint, u32 value);               // 0x161ab0
void model_bind_anim(Model* m, Obj* anim);                               // 0x161ac8
Mat4* model_joint_world(Mat4* out, Model* m, s32 joint);                 // 0x161d3c
bool model_bone_closest(Model* m, Vec4 p, u32 joint, u32 parent, Vec4* best, Vec4* dir);   // 0x161230
s32 model_bones_closest_down(Model* m, Vec4 p, u32 joint, s32 depth, Vec4* best, Vec4* dir);   // 0x1613e0
s32 model_bones_closest(Model* m, Vec4 p, u32 joint, s32 depth, Vec4* best, Vec4* dir);   // 0x1618f0

void instance_joint_matrix(Instance* in, s32 joint, Mat4* out);          // 0x159708
Mat4* instance_model_matrix(Mat4* out, Instance* in);                    // 0x1589a4

}
