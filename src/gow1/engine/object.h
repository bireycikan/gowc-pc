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
u32 pack_xform(const Mat4* m);
void unpack_xform(u32 packed, Mat4* out);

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

void objdef_clear_xform(ObjDef* d);
void objdef_init(ObjDef* d, u32 id, u32 b);
void objdef_init_from(ObjDef* d, const ObjDefSrc* src, u32 b);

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

extern be<u64> g_xform_stamp;

void node_touch(Node* n);

void node_init_identity(Node* n, const ObjDef* def);
void node_init(Node* n, const ObjDef* def);
void node_set_from_def(Node* n, const ObjDef* def);
void world_node_init(WorldNode* n, const ObjDef* def);
void world_node_init_identity(WorldNode* n, const ObjDef* def);
void objdef_get_xform(const ObjDef* d, Mat4* out);
bool node_update_world(WorldNode* n, u64 stamp);
void node_get_world(Node* n, Mat4* out);
u32 node_joint_visible(Node* n);
u8* node_find_channel(Node* n);
void model_obj_reset(Obj* o);
void c26_obj_bind_channel(Obj* o);
void c26_obj_set_follow(Obj* o, u32 mode);
void c26_obj_release(Obj* o);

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

extern const ObjClassVt g_obj_class_vt;
extern const ObjClassVt g_obj_class_root_vt;
mem::Pool* link_pool();
void set_link_pool(mem::Pool* p);
void link_free(void* l);
void pooled_register(ObjClass* c);
bool pooled_construct(ObjClass* c, ObjHdr* o, const ObjDef* def);
void obj_class_dtor(ObjClass* c);
void obj_class_destroy_self(ObjClass* c);
void obj_class_register(ObjClass* c);
void obj_class_update_all(ObjClass* c);
void obj_class_shutdown(ObjClass* c);
ObjHdr* obj_class_create(ObjClass* c, const ObjDef* def);
bool obj_class_activate(ObjClass* c, ObjHdr* o);
void obj_class_update(ObjClass* c, ObjHdr* o);
bool obj_class_deactivate(ObjClass* c, ObjHdr* o);
void obj_class_destroy(ObjClass* c, ObjHdr* o);
void obj_class_pause_all(ObjClass* c);
void obj_class_resume_all(ObjClass* c);
void obj_class_slot_28(ObjClass* c, ObjHdr* o);
void obj_class_slot_2c(ObjClass* c);
u32 obj_class_slot_38(ObjClass* c);
void obj_class_slot_3c(ObjClass* c);
void obj_class_slot_40(ObjClass* c, ObjHdr* o);
u32 obj_class_slot_44(ObjClass* c);
u32 obj_class_slot_48(ObjClass* c);
ObjHdr* obj_class_alloc(ObjClass* c, const ObjDef* def);
void* obj_class_slot_50(ObjClass* c, ObjHdr* o);
ObjClass* c4_obj_parent_level(ObjHdr* o);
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

void instance_add_child(Instance* owner, Obj* child);
void message_post(ObjClass* sys, void* instance, const void* msg);
void message_forget(ObjClass* sys, void* instance);
void message_handlers_drop(ObjClass* sys, void* instance);
void instance_remove_child(Instance* owner, Obj* child);
void obj_detach(Obj* o);
Obj* instance_find_child(Instance* owner, const ObjDef* def, u32 cls);
Obj* instance_find_child_any(Instance* owner, const ObjDef* def);
void instance_destroy_children(Instance* owner, u32 slot);
void instance_destroy_all_children(Instance* owner);
void instance_set_flags(Instance* in, u32 bits);
void instance_clear_flags(Instance* in, u32 bits);
void instance_def_release(void* def);
void instance_set_callback(Instance* in, void (*cb)(Instance*, u32, u32), u32 arg);
auto instance_get_callback(Instance* in, u32* arg) -> void (*)(Instance*, u32, u32);
struct InstanceEvent {
    be<u16> type;          // 0x00
    u8 _02[2];
    be<u32> a, b, c, d;    // 0x04
};
GOWC_SIZE(InstanceEvent, 0x14);
constexpr u16 kEventPlaced = 0x78;
constexpr u16 kEventActivate = 0x79;

void instance_notify(Instance* in, u32 event);
void instance_activate_anims(Instance* owner);
void mat_from_angles(f32 x, f32 y, f32 z, Mat4* out);
void mat_rotation(f32 x, f32 y, f32 z, Mat4* out);
void mat_rotate_z(Mat4* m, f32 a);
void mat_look_at(Mat4* out, Vec4 eye, Vec4 at, Vec4 up, f32 roll, Mat4* inv);
void mat_rotate_xyz(Mat4* m, f32 x, f32 y, f32 z);
void mat_rotate_x(Mat4* m, f32 a);
void mat_rotate_y(Mat4* m, f32 a);
void instance_local_from_def(Instance* in);
void instance_reset(Instance* in, u32 quiet);
void anim_player_reset(Obj* anim, u32 a, u32 b);
void anim_player_notify_all(Obj* anim, s32 a);
u32 anim_channel_flags(u8* ch);
u32 anim_player_flags(Obj* anim);
void anim_player_restart(Obj* anim);
void anim_player_update(Obj* anim);
u32 anim_play_clip(Obj* anim, u32 clip, bep<Obj>* out, u32 max, s32 a, s32 b);
s32 anim_player_clip_evals(Obj* anim, u32 idx, u32 layer, bep<u8>* out, s32 max);
void anim_player_clip_start_at(f32 t, Obj* anim, u32 idx);
s32 anim_channel_clip_evals(u8* ch, u32 idx, u32 unused, bep<u8>* out, s32 max);
void anim_channel_clip_start_at(f32 t, u8* ch, u32 idx);
f32 anim_player_length(Obj* anim);
f32 anim_player_time(Obj* anim);
u8* anim_player_channel(Obj* anim, u32 layer);
u8* anim_first_busy(u8* channel);
bool sound_loops(const ObjDef* sound);
void anim_player_clear_eval_flags(Obj* anim, u32 mask);
void anim_player_set_eval_flags(Obj* anim, u32 mask);
void anim_player_seek(Obj* anim, f32 time);
void class3_channel_clear_eval_flags(u8* ch, u32 mask);
void class3_channel_set_eval_flags(u8* ch, u32 mask);
f32 class3_channel_length(u8* ch);
f32 class3_channel_time(u8* ch);
void class3_channel_seek(u8* ch, f32 time);
void flag_eval_advance(u8* e, f32 t0, f32 t1);
void float_eval_advance(u8* e, f32 t0, f32 t1);
void fixed_eval_advance(u8* e, f32 t0, f32 t1);
void step_eval_advance(u8* e, f32 t0, f32 t1);
void pose_eval_advance(u8* e, f32 t0, f32 t1);
void pose_compose_pos(u8* out, u8* skel, u8* ch);
void pose_compose_rot(u8* out, u8* skel, u8* ch);
void pose_compose_rot_bind_scale(u8* out, u8* skel, u8* ch);
void pose_compose_rot_pos(u8* out, u8* skel, u8* ch);
void pose_compose_rot_pos_bind_scale(u8* out, u8* skel, u8* ch);
void pose_compose_scale(u8* out, u8* skel, u8* ch);
void pose_compose_rot_scale(u8* out, u8* skel, u8* ch);
void pose_compose_pos_scale(u8* out, u8* skel, u8* ch);
void pose_compose_all(u8* out, u8* skel, u8* ch);
void pose_compose_rot_parent(u8* out, u8* skel, u8* ch);
void pose_compose_rot_bind_scale_parent(u8* out, u8* skel, u8* ch);
void pose_compose_rot_pos_parent(u8* out, u8* skel, u8* ch);
void pose_compose_rot_pos_bind_scale_parent(u8* out, u8* skel, u8* ch);
void pose_compose_scale_parent(u8* out, u8* skel, u8* ch);
void pose_compose_rot_scale_parent(u8* out, u8* skel, u8* ch);
void pose_compose_pos_scale_parent(u8* out, u8* skel, u8* ch);
void pose_compose_all_parent(u8* out, u8* skel, u8* ch);
f32 class3_eval_dt(u8* e);
void class3_pose_joint_matrix(Mat4* out, void* pose_eval, s32 joint);

}
