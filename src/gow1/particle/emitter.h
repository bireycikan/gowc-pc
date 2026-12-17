#pragma once
#include "gowc/types.h"
#include "gowc/game.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/object.h"
#include "gow1/particle/emitter_motion.h"

namespace gowc::particle {

struct EmitterParams {
    be<f32> dir[3];      // 0x00
    be<f32> cone;        // 0x0c
    be<f32> speed;       // 0x10
    be<f32> speed_var;   // 0x14
    be<f32> radius_min;  // 0x18
    be<f32> radius_max;  // 0x1c
    be<f32> rate;        // 0x20
    u8 _24[0x34];
};
GOWC_SIZE(EmitterParams, 0x58);

using EmitterXform = void (*)(engine::Vec4 vel, engine::Mat4* basis, be<f32>* dst);

struct Emitter;
struct EmitterVt {
    void (*dtor)(Emitter* o);          // 0x00
    void (*destroy)(Emitter* o);       // 0x04
    void (*on_activate)(Emitter* o);   // 0x08
    void (*slot_0c)(Emitter* o);       // 0x0c
    void (*reset)(Emitter* o);         // 0x10
};

enum : u32 {
    kEmitterOwnsParams = 1,
    kEmitterRestart = 2,
    kEmitterFade = 4,
};

struct Emitter {
    bep<const EmitterVt> vt;       // 0x00
    be<u32> _04;
    engine::Node node;             // 0x08
#if GOWC_GAME == 1
    be<u32> list;                  // 0x78
    be<u32> kind;                  // 0x7c
#endif
    engine::Vec4 offset;           // 0x80
    engine::Vec4 vel_offset;       // 0x90
    bep<EmitterParams> params;     // 0xa0
    bep<EmitterMotion> motion;     // 0xa4
    bep<engine::C13Part> system;   // 0xa8
    bep<u8> sibling;               // 0xac
    be<u32> type;                  // 0xb0
    be<f32> scale;                 // 0xb4
    be<f32> carry;                 // 0xb8
    be<u32> flags;                 // 0xbc
    be<s32> xform_field;           // 0xc0
    bep<void> xform;               // 0xc4
    be<u32> xform_kind;            // 0xc8
#if GOWC_GAME == 1
    u8 _cc[4];
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Emitter, node, 0x08);
GOWC_OFFSET(Emitter, offset, GOWC_PICK(0x80, 0x78));
GOWC_OFFSET(Emitter, params, GOWC_PICK(0xa0, 0x98));
GOWC_OFFSET(Emitter, motion, GOWC_PICK(0xa4, 0x9c));
GOWC_OFFSET(Emitter, system, GOWC_PICK(0xa8, 0xa0));
GOWC_OFFSET(Emitter, sibling, GOWC_PICK(0xac, 0xa4));
GOWC_OFFSET(Emitter, type, GOWC_PICK(0xb0, 0xa8));
GOWC_OFFSET(Emitter, flags, GOWC_PICK(0xbc, 0xb4));
GOWC_OFFSET(Emitter, xform_field, GOWC_PICK(0xc0, 0xb8));
GOWC_OFFSET(Emitter, xform_kind, GOWC_PICK(0xc8, 0xc0));
#pragma clang diagnostic pop
GOWC_SIZE(Emitter, GOWC_PICK(0xd0, 0xc8));

inline engine::Instance* emitter_owner(Emitter* o) { return o->node.owner.get(); }
inline const u8* emitter_def(Emitter* o) { return reinterpret_cast<const u8*>(o->node.def.get()); }

struct EmitterList {
    bep<void> vt;                 // 0x00
    bep<engine::ObjLink> head;    // 0x04
    bep<engine::ObjLink> tail;    // 0x08
};

void emitter_list_update(EmitterList* l, engine::ObjClass* c);   // 0x3a8be8
void emitter_sphere_list_update(EmitterList* l, engine::ObjClass* c);   // 0x3a9560
void emitter_mesh_list_update(EmitterList* l, engine::ObjClass* c);     // 0x3a8270
void emitter_list_update_6f80(EmitterList* l, engine::ObjClass* c);     // 0x3a6f80
void emitter_list_update_bb44(EmitterList* l, engine::ObjClass* c);     // 0x3abb44
void emitter_list_update_b1cc(EmitterList* l, engine::ObjClass* c);     // 0x3ab1cc
void emitter_list_update_a854(EmitterList* l, engine::ObjClass* c);     // 0x3aa854
void emitter_list_update_9edc(EmitterList* l, engine::ObjClass* c);     // 0x3a9edc
void emitter_curve_list_update(EmitterList* l, engine::ObjClass* c);   // 0x3a78f8
void emitter_bone_list_update(EmitterList* l, engine::ObjClass* c);    // 0x3a5dc8
void emitter_bone_emit(Emitter* o, be<f32>* pos, be<f32>* vel, be<f32>* basis);   // 0x1d80d4
void emitter_curve_matrix(Emitter* o);                           // 0x1ec3a4
void emitter_curve_emit(Emitter* o, be<f32>* pos, be<f32>* vel); // 0x1eb87c
void emitter_sphere_emit(Emitter* o, be<f32>* pos, be<f32>* vel);      // 0x1e9e50
void emitter_bind(Emitter* o, engine::C13Part* system);         // 0x1ed07c
s32 emitter_count(Emitter* o);                                   // 0x1ed954
f32 emitter_camera_fade(Emitter* o);                             // 0x1ed280
void emitter_system_matrix(Emitter* o);                          // 0x1ee05c
void emitter_mesh_matrix(Emitter* o);                            // 0x1e9328
void emitter_mesh_emit(Emitter* o, be<f32>* pos, be<f32>* vel, be<f32>* orient);   // 0x1eb13c
void emitter_box_emit(Emitter* o, be<f32>* pos, be<f32>* vel);   // 0x1ea9ac
void emitter_cylinder_emit(Emitter* o, be<f32>* pos, be<f32>* vel);   // 0x1ea06c
void emitter_torus_emit(Emitter* o, be<f32>* pos, be<f32>* vel);   // 0x1ec700
void emitter_ball_emit(Emitter* o, be<f32>* pos, be<f32>* vel);   // 0x1ea4e0
void emitter_cone_solid_emit(Emitter* o, be<f32>* pos, be<f32>* vel);   // 0x1ecbec
void emitter_scaled_matrix(Emitter* o);                          // 0x1e97cc
void emitter_cone_matrix(Emitter* o);                            // 0x1e9548
void emitter_cone_emit(Emitter* o, be<f32>* pos, be<f32>* vel);  // 0x1eadf0

extern const EmitterXform g_emitter_xforms[36];                  // 0x531798

}
