#pragma once
#include "gowc/types.h"

namespace gowc::mem { struct Pool; }

namespace gowc::engine {

struct Mat4 {
    be<f32> m[16];
};
GOWC_SIZE(Mat4, 0x40);

struct Vec4 {
    be<f32> x, y, z, w;
};
GOWC_SIZE(Vec4, 0x10);

enum : u32 { kXfIdentity = 0, kXfTranslation = 1, kXfRotation = 2, kXfFull = 3 };
u32 pack_xform(const Mat4* m);                    // 0x156d80
void unpack_xform(u32 packed, Mat4* out);         // 0x157a20

constexpr u32 kObjLive = 0x40000000;
inline u32 obj_type(u32 id) { return (id >> 16) & 0xfff; }
inline u32 obj_class(u32 id) { return id & 0xffff; }

enum : u16 {
    kObjStateActive = 0x0004,
    kObjStateNew = 0x0020,
};

struct ObjHdr {
    be<u32> id;            // 0x00
    be<u16> state;         // 0x04
    be<u16> slot;          // 0x06
    bep<ObjHdr> next;      // 0x08
    bep<ObjHdr> prev;      // 0x0c
    be<u32> guard;         // 0x10
};
GOWC_SIZE(ObjHdr, 0x14);

struct ObjDef {
    be<u32> id;            // 0x00
    be<u32> _04;
    be<s16> joint;         // 0x08
    be<s16> sub;           // 0x0a
    be<u32> xform;         // 0x0c
};
GOWC_SIZE(ObjDef, 0x10);

struct ObjDefSrc {
    be<u32> id;            // 0x00
    be<u32> _04;
    be<s16> joint;         // 0x08
    be<s16> sub;           // 0x0a
    be<u32> _0c;
    Mat4 local;            // 0x10
};

void objdef_clear_xform(ObjDef* d);                               // 0x156d54
void objdef_init(ObjDef* d, u32 id, u32 b);                       // 0x156d60
void objdef_init_from(ObjDef* d, const ObjDefSrc* src, u32 b);    // 0x157140

struct Instance;

struct Obj : ObjHdr {
    bep<Obj> sibling;      // 0x14
    bep<Instance> owner;   // 0x18
    bep<const ObjDef> def; // 0x1c
};
GOWC_SIZE(Obj, 0x20);

inline Obj* obj_from_link(void* link) { return reinterpret_cast<Obj*>(static_cast<u8*>(link) - 0x14); }

void obj_header_init(ObjHdr* o, const ObjDef* def);

constexpr s16 kJointNone = -1;
constexpr s16 kJointOwnerSkel = -2;
constexpr s16 kJointOwner = -3;

struct Node : Obj {
    Mat4 local;            // 0x20
    be<s16> joint;         // 0x60
    be<s16> attach;        // 0x62
    u8 _pad64[4];
    be<u64> stamp;         // 0x68
};
GOWC_SIZE(Node, 0x70);

struct WorldNode : Node {
    Mat4 world;            // 0x70
};
GOWC_SIZE(WorldNode, 0xb0);

extern be<u64> g_xform_stamp;   // 0x52b228

void node_touch(Node* n);

void node_init_identity(Node* n, const ObjDef* def);               // 0x15704c
void node_init(Node* n, const ObjDef* def);                        // 0x157c40
void node_set_from_def(Node* n, const ObjDef* def);                // 0x157bb0
void world_node_init(WorldNode* n, const ObjDef* def);             // 0x157d20
void world_node_init_identity(WorldNode* n, const ObjDef* def);    // 0x157e28
void objdef_get_xform(const ObjDef* d, Mat4* out);                 // 0x157ba8
bool node_update_world(WorldNode* n, u64 stamp);                   // 0x1572f4
void node_get_world(Node* n, Mat4* out);                           // 0x157770
u32 node_joint_visible(Node* n);                                   // 0x1571b4
u8* node_find_channel(Node* n);                                    // 0x157268
void model_obj_reset(Obj* o);                                      // 0x18e0bc
void c26_obj_bind_channel(Obj* o);                                 // 0x1af4f0
void c26_obj_set_follow(Obj* o, u32 mode);                         // 0x1b0c94
void c26_obj_release(Obj* o);                                      // 0x1b0f00

constexpr int kChildLists = 14;

enum : u32 {
    kClassInstance = 1,
    kClassAnim = 3,
    kClassScript = 4,
    kClassList23 = 23,
};

struct InstanceDef {
    be<u32> id;            // 0x00
    be<u32> _04;
    bep<const u8> model_def;   // 0x08
    u8 _unk_0c[0x18];
    be<u16> node_id;       // 0x24
    be<u16> flags;         // 0x26
    Vec4 pos;              // 0x28
    be<f32> angles[3];     // 0x38
    be<f32> scale;         // 0x44
    u8 _unk_48[0x10];
    be<f32> start_time;    // 0x58
    be<u16> start_clip;    // 0x5c
    u8 _pad5e[2];
    be<s16> attach_to;     // 0x60
    be<u16> attach_joint;  // 0x62
    bep<Instance> instance;    // 0x64
};
GOWC_OFFSET(InstanceDef, instance, 0x64);

struct Model;

struct Instance : WorldNode {
    be<u32> _b0;                       // 0xb0
    bep<void> scene_list;              // 0xb4
    bep<void> children[kChildLists];   // 0xb8
    be<u32> flags;                     // 0xf0
    bep<void> _f4;                     // 0xf4
    be<s32> _f8;                       // 0xf8
    bep<Model> model;                  // 0xfc
    bfn<void(Instance*, u32 event, u32 arg)> callback;   // 0x100
    be<u32> callback_arg;              // 0x104
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Instance, children, 0xb8);
GOWC_OFFSET(Instance, model, 0xfc);
#pragma clang diagnostic pop

struct ObjClass;

struct ObjClassVt {
    void (*dtor)(ObjClass* self);                                   // 0x00
    void (*destroy_self)(ObjClass* self);                           // 0x04
    void (*register_class)(ObjClass* self);                         // 0x08
    void (*update_all)(ObjClass* self);                             // 0x0c
    void (*shutdown)(ObjClass* self);                               // 0x10
    ObjHdr* (*create)(ObjClass* self, const ObjDef* def);           // 0x14
    bool (*activate)(ObjClass* self, ObjHdr* o);                    // 0x18
    void (*update)(ObjClass* self, ObjHdr* o);                      // 0x1c
    bool (*deactivate)(ObjClass* self, ObjHdr* o);                  // 0x20
    void (*destroy)(ObjClass* self, ObjHdr* o);                     // 0x24
    void (*slot_28)(ObjClass* self, ObjHdr* o);                     // 0x28
    void (*slot_2c)(ObjClass* self);                                // 0x2c
    void (*pause_all)(ObjClass* self);                              // 0x30
    void (*resume_all)(ObjClass* self);                             // 0x34
    u32 (*slot_38)(ObjClass* self);                                 // 0x38
    void (*slot_3c)(ObjClass* self);                                // 0x3c
    void (*slot_40)(ObjClass* self, ObjHdr* o);                     // 0x40
    u32 (*slot_44)(ObjClass* self);                                 // 0x44
    u32 (*slot_48)(ObjClass* self);                                 // 0x48
    ObjHdr* (*alloc)(ObjClass* self, const ObjDef* def);            // 0x4c
    void* (*slot_50)(ObjClass* self, ObjHdr* o);                    // 0x50
    void (*free)(ObjClass* self, ObjHdr* o);                        // 0x54
    bool (*construct)(ObjClass* self, ObjHdr* o, const ObjDef* d);  // 0x58
    bool (*can_free)(ObjClass* self);                               // 0x5c
    bool (*can_deactivate)(ObjClass* self, ObjHdr* o);              // 0x60
    bool (*can_activate)(ObjClass* self, ObjHdr* o);                // 0x64
    ObjHdr* (*find_existing)(ObjClass* self, const ObjDef* def);     // 0x68
};
static_assert(sizeof(ObjClassVt) == 27 * sizeof(void*), "ObjClassVt: 27 slots");

struct ObjLink {
    bep<ObjLink> next;
    bep<ObjLink> prev;
};
inline ObjLink* obj_link(ObjHdr* o) { return reinterpret_cast<ObjLink*>(&o->next); }
inline ObjHdr* obj_from_active_link(ObjLink* l) { return reinterpret_cast<ObjHdr*>(reinterpret_cast<u8*>(l) - 8); }

enum : u16 {
    kObjStateKill = 0x0001,
    kObjStateDestroy = 0x0002,
    kObjStatePaused = 0x0010,
};

struct ObjClass {
    bep<const ObjClassVt> vt;   // 0x00
    ObjHdr hdr;                 // 0x04
    be<u32> max_active;         // 0x18
    be<u32> _1c;                // 0x1c
    be<s32> _20;                // 0x20
    bep<ObjLink> active;        // 0x24
    bep<ObjLink> active_tail;   // 0x28
    be<u32> active_count;       // 0x2c
};
GOWC_SIZE(ObjClass, 0x30);

struct ClassRegistry : ObjClass {
    be<u32> pause_requested;    // 0x30
    be<u32> resume_requested;   // 0x34
};
GOWC_SIZE(ClassRegistry, 0x38);

extern const ObjClassVt g_obj_class_vt;                                // 0x4d16f8
extern const ObjClassVt g_obj_class_root_vt;                           // 0x4d1770
mem::Pool* link_pool();                                                 // 0x1bb960
void set_link_pool(mem::Pool* p);                                      // 0x1bb9dc
void link_free(void* l);                                               // 0x1bb9e8
void pooled_register(ObjClass* c);                                     // 0x37f770
bool pooled_construct(ObjClass* c, ObjHdr* o, const ObjDef* def);      // 0x37f5c0
void obj_class_dtor(ObjClass* c);                                      // 0x351920
void obj_class_destroy_self(ObjClass* c);                              // 0x35192c
void obj_class_register(ObjClass* c);                                  // 0x3502ac
void obj_class_update_all(ObjClass* c);                                // 0x350870
void obj_class_shutdown(ObjClass* c);                                  // 0x350740
ObjHdr* obj_class_create(ObjClass* c, const ObjDef* def);              // 0x34ff58
bool obj_class_activate(ObjClass* c, ObjHdr* o);                       // 0x35004c
void obj_class_update(ObjClass* c, ObjHdr* o);                         // 0x34fc88
bool obj_class_deactivate(ObjClass* c, ObjHdr* o);                     // 0x3509c0
void obj_class_destroy(ObjClass* c, ObjHdr* o);                        // 0x350208
void obj_class_pause_all(ObjClass* c);                                 // 0x3506fc
void obj_class_resume_all(ObjClass* c);                                // 0x35082c
void obj_class_slot_28(ObjClass* c, ObjHdr* o);
void obj_class_slot_2c(ObjClass* c);
u32 obj_class_slot_38(ObjClass* c);
void obj_class_slot_3c(ObjClass* c);
void obj_class_slot_40(ObjClass* c, ObjHdr* o);
u32 obj_class_slot_44(ObjClass* c);
u32 obj_class_slot_48(ObjClass* c);
ObjHdr* obj_class_alloc(ObjClass* c, const ObjDef* def);
void* obj_class_slot_50(ObjClass* c, ObjHdr* o);
ObjClass* c4_obj_parent_level(ObjHdr* o);   // 0x15ad84
void obj_class_free(ObjClass* c, ObjHdr* o);
bool obj_class_construct(ObjClass* c, ObjHdr* o, const ObjDef* def);
bool obj_class_can_free(ObjClass* c);
bool obj_class_can_deactivate(ObjClass* c, ObjHdr* o);
bool obj_class_can_activate(ObjClass* c, ObjHdr* o);
ObjHdr* obj_class_find_existing(ObjClass* c, const ObjDef* def);

}

extern "C" gowc::bep<gowc::engine::ObjClass> g_006cffd0[];
extern "C" gowc::be<gowc::u32> g_00698648[];

namespace gowc::engine {

inline ObjClass* obj_class_of(const ObjHdr* o) { return g_006cffd0[obj_class(o->id)]; }
inline ObjClass* obj_class_by_index(u32 cls) { return g_006cffd0[cls]; }
inline ObjClass* class_by_type(u32 i) { return g_006cffd0[i]; }
inline u32 child_slot(u32 cls) { return g_00698648[cls]; }

template <class R, class... A>
R vcall(void* obj, u32 slot, A... args) {
    void* const* vt = static_cast<bep<void* const>*>(obj)->get();
    return reinterpret_cast<R (*)(void*, A...)>(vt[slot])(obj, args...);
}

void instance_add_child(Instance* owner, Obj* child);                 // 0x157fc8
void message_post(ObjClass* sys, void* instance, const void* msg);    // 0x1414b4
void message_forget(ObjClass* sys, void* instance);                   // 0x14137c
void message_handlers_drop(ObjClass* sys, void* instance);            // 0x1410b8
void instance_remove_child(Instance* owner, Obj* child);              // 0x157ffc
void obj_detach(Obj* o);                                              // 0x158040
Obj* instance_find_child(Instance* owner, const ObjDef* def, u32 cls); // 0x15839c
Obj* instance_find_child_any(Instance* owner, const ObjDef* def);     // 0x158934
void instance_destroy_children(Instance* owner, u32 slot);            // 0x157f30
void instance_destroy_all_children(Instance* owner);                  // 0x15840c
void instance_set_flags(Instance* in, u32 bits);                      // 0x1580cc
void instance_clear_flags(Instance* in, u32 bits);                    // 0x15814c
void instance_def_release(void* def);                                   // 0x15a774
void instance_set_callback(Instance* in, void (*cb)(Instance*, u32, u32), u32 arg);   // 0x158058
auto instance_get_callback(Instance* in, u32* arg) -> void (*)(Instance*, u32, u32);   // 0x158064
struct InstanceEvent {
    be<u16> type;          // 0x00
    u8 _02[2];
    be<u32> a, b, c, d;    // 0x04
};
GOWC_SIZE(InstanceEvent, 0x14);
constexpr u16 kEventPlaced = 0x78;
constexpr u16 kEventActivate = 0x79;

void instance_notify(Instance* in, u32 event);                        // 0x15807c
void instance_activate_anims(Instance* owner);                        // 0x158478
void mat_from_angles(f32 x, f32 y, f32 z, Mat4* out);                 // 0x1cce14
void mat_rotation(f32 x, f32 y, f32 z, Mat4* out);                    // 0x1ccf1c
void mat_rotate_z(Mat4* m, f32 a);                                     // 0x1cc748
void mat_look_at(Mat4* out, Vec4 eye, Vec4 at, Vec4 up, f32 roll, Mat4* inv);
void mat_rotate_xyz(Mat4* m, f32 x, f32 y, f32 z);                    // 0x1ccec4
void mat_rotate_x(Mat4* m, f32 a);                                    // 0x1ccd50
void mat_rotate_y(Mat4* m, f32 a);                                    // 0x1ccc8c
void instance_local_from_def(Instance* in);                           // 0x1581cc
void instance_reset(Instance* in, u32 quiet);                         // 0x158534
void anim_player_reset(Obj* anim, u32 a, u32 b);                       // 0x117590
void anim_player_notify_all(Obj* anim, s32 a);                         // 0x11703c
u32 anim_channel_flags(u8* ch);                                        // 0x12072c
u32 anim_player_flags(Obj* anim);                                      // 0x1177c0
void anim_player_restart(Obj* anim);                                   // 0x116d44
void anim_player_update(Obj* anim);                                    // 0x117178
u32 anim_play_clip(Obj* anim, u32 clip, bep<Obj>* out, u32 max, s32 a, s32 b);   // 0x117e28
s32 anim_player_clip_evals(Obj* anim, u32 idx, u32 layer, bep<u8>* out, s32 max);   // 0x117a58
void anim_player_clip_start_at(f32 t, Obj* anim, u32 idx);              // 0x117aec
s32 anim_channel_clip_evals(u8* ch, u32 idx, u32 unused, bep<u8>* out, s32 max);   // 0x1218a8
void anim_channel_clip_start_at(f32 t, u8* ch, u32 idx);               // 0x1235a0
f32 anim_player_length(Obj* anim);                                     // 0x117504
f32 anim_player_time(Obj* anim);                                       // 0x117d9c
u8* anim_player_channel(Obj* anim, u32 layer);                         // 0x116f64
u8* anim_first_busy(u8* channel);                                      // 0x11f638
bool sound_loops(const ObjDef* sound);                                 // 0x1b34fc
void anim_player_clear_eval_flags(Obj* anim, u32 mask);                // 0x11763c
void anim_player_set_eval_flags(Obj* anim, u32 mask);                  // 0x1178c4
void anim_player_seek(Obj* anim, f32 time);                            // 0x117c8c
void class3_channel_clear_eval_flags(u8* ch, u32 mask);               // 0x1207ec
void class3_channel_set_eval_flags(u8* ch, u32 mask);                 // 0x1208ac
f32 class3_channel_length(u8* ch);                                     // 0x12146c
f32 class3_channel_time(u8* ch);                                       // 0x120668
void class3_channel_seek(u8* ch, f32 time);                            // 0x1231b4
void flag_eval_advance(u8* e, f32 t0, f32 t1);                         // 0x378530
void float_eval_advance(u8* e, f32 t0, f32 t1);                        // 0x376f88
void fixed_eval_advance(u8* e, f32 t0, f32 t1);                        // 0x3799f8
void step_eval_advance(u8* e, f32 t0, f32 t1);                         // 0x375fc8
void pose_eval_advance(u8* e, f32 t0, f32 t1);  // 0x12f420
void pose_compose_pos(u8* out, u8* skel, u8* ch);  // 0x1265d4
void pose_compose_rot(u8* out, u8* skel, u8* ch);  // 0x127dd8
void pose_compose_rot_bind_scale(u8* out, u8* skel, u8* ch);  // 0x127690
void pose_compose_rot_pos(u8* out, u8* skel, u8* ch);  // 0x12cc34
void pose_compose_rot_pos_bind_scale(u8* out, u8* skel, u8* ch);  // 0x12c674
void pose_compose_scale(u8* out, u8* skel, u8* ch);  // 0x1281d0
void pose_compose_rot_scale(u8* out, u8* skel, u8* ch);  // 0x12d0a0
void pose_compose_pos_scale(u8* out, u8* skel, u8* ch);  // 0x12c04c
void pose_compose_all(u8* out, u8* skel, u8* ch);  // 0x12b874
void pose_compose_rot_parent(u8* out, u8* skel, u8* ch);  // 0x12b414
void pose_compose_rot_bind_scale_parent(u8* out, u8* skel, u8* ch);  // 0x12ae9c
void pose_compose_rot_pos_parent(u8* out, u8* skel, u8* ch);  // 0x1294fc
void pose_compose_rot_pos_bind_scale_parent(u8* out, u8* skel, u8* ch);  // 0x128eb0
void pose_compose_scale_parent(u8* out, u8* skel, u8* ch);  // 0x12a824
void pose_compose_rot_scale_parent(u8* out, u8* skel, u8* ch);  // 0x12a194
void pose_compose_pos_scale_parent(u8* out, u8* skel, u8* ch);  // 0x129a44
void pose_compose_all_parent(u8* out, u8* skel, u8* ch);  // 0x128750
f32 class3_eval_dt(u8* e);                                             // 0x133a14
void class3_pose_joint_matrix(Mat4* out, void* pose_eval, s32 joint);    // 0x12df3c

}
