#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

constexpr s32 kCollContinue = 11;
constexpr s32 kCollStop = 12;

enum : u32 {
    kCollQueryDepth = 0x8,
    kCollQuerySkipMesh = 0x4,
};

struct CollQuery {
    be<u32> _00;
    be<u32> mask;              // 0x04
    bfn<s32()> report;         // 0x08
    be<u32> flags;             // 0x0c
    be<u32> _10[6];            // 0x10
};
GOWC_SIZE(CollQuery, 0x28);

struct CollHit {
    Vec4 point;                // 0x00
    Vec4 normal;               // 0x10
    be<f32> t;                 // 0x20
    bep<void> instance;        // 0x24
    be<u32> group;             // 0x28
    be<u32> material;          // 0x2c
    be<u32> _30;               // 0x30
    be<u16> joint;             // 0x34
    be<u16> joint2;            // 0x36
    be<u32> part;              // 0x38
};
GOWC_SIZE(CollHit, 0x3c);

struct CollMaterial {
    u8 _unk_00[0x20];
    u8 directional;            // 0x20
    s8 dir[3];                 // 0x21
};

struct CollResource {
    be<u32> type;              // 0x00
    be<u32> _04;
    be<u32> _08;
    bep<u8> data;              // 0x0c
    bep<u8> data2;             // 0x10
};
GOWC_SIZE(CollResource, 0x14);

struct CollShape;

struct CollShapeVt {
    void (*dtor)(CollShape* self);                                          // 0x00
    void (*destroy)(CollShape* self);                                       // 0x04
    u32 (*type)(CollShape* self);                                           // 0x08
    bool (*bounds)(CollShape* self, Vec4* sphere);                          // 0x0c
    u32 (*joint)(CollShape* self);                                          // 0x10
    s32 (*hit_segment)(CollShape* self, Vec4 from, Vec4 to);                // 0x14
    s32 (*hit_sphere)(CollShape* self, Vec4 center, f32 radius);            // 0x18
    s32 (*hit_sphere2)(CollShape* self, Vec4 center, Vec4 extra);           // 0x1c
    s32 (*hit_point)(CollShape* self, Vec4 point);                          // 0x20
    s32 (*collide)(CollShape* self, CollShape* other, CollQuery* qa, CollQuery* qb);   // 0x24
    s32 (*touch_spheres)(CollShape* self, Vec4 center, f32 radius);         // 0x28
    void (*query_begin)(CollShape* self, Vec4 at, f32 radius);              // 0x2c
    void (*query_end)(CollShape* self);                                     // 0x30
    void (*_slots_34[6])(CollShape* self);                                  // 0x34
    void (*view_begin)(CollShape* self);                                    // 0x4c
    void (*view_pass)(CollShape* self, u32 view_bits);                      // 0x50
    void (*view_no_camera)(CollShape* self, u32 view_bits);                 // 0x54
    void (*view_at)(CollShape* self, Vec4 eye, u32 view_bits);              // 0x58
};

struct CollisionObj;

struct CollShape {
    bep<const CollShapeVt> vt;     // 0x00
    bep<CollisionObj> owner;       // 0x04
};

struct CollisionMesh : CollShape {
    Vec4 local_sphere;             // 0x08
    Vec4 sphere;                   // 0x18
    be<u32> joint_index;           // 0x28
    be<u32> _2c;                   // 0x2c
    be<u32> kind;                  // 0x30
    be<u32> num_spheres;           // 0x34
    be<u32> num_groups;            // 0x38
    be<u32> num_materials;         // 0x3c
    be<u32> material_stride;       // 0x40
    bep<u8> materials;             // 0x44
    bep<u8> sphere_joint;          // 0x48
    bep<u8> sphere_part;           // 0x4c
    bep<u8> sphere_material;       // 0x50
    bep<Vec4> spheres;             // 0x54
    bep<u8> group_count;           // 0x58
    bep<u8> group_joint;           // 0x5c
    bep<u8> group_part;            // 0x60
    bep<u8> _64;
    bep<u8> group_material;        // 0x68
    bep<Vec4> planes;              // 0x6c
    be<u32> has;                   // 0x70
    u8 _pad74[4];
    be<u64> stamp;                 // 0x78
    bep<Vec4> world_spheres;       // 0x80
    bep<Vec4> world_planes;        // 0x84
    be<s32> frame;                 // 0x88
    u8 _pad8c[4];
};
GOWC_SIZE(CollisionMesh, 0x90);

struct CollisionObj : Obj {
    be<u32> _20[3];                // 0x20
    be<u32> _2c;                   // 0x2c
    be<u32> _30[5];                // 0x30
    be<u32> _44;                   // 0x44
    bep<CollShape> shape;          // 0x48
    be<u32> group;                 // 0x4c
    CollQuery* query() { return reinterpret_cast<CollQuery*>(_20); }
};
GOWC_SIZE(CollisionObj, 0x50);

struct CollHeapEntry {
    be<f32> key;
    Vec4 point;
    Vec4 normal;
    be<u32> material;
    be<u16> a, b;
};
GOWC_SIZE(CollHeapEntry, 0x2c);
struct CollHeapEntry2 {
    be<f32> key;
    be<u16> index;
    be<u16> sphere;
    be<u16> _08;
    u8 _pad[2];
};
GOWC_SIZE(CollHeapEntry2, 0xc);
struct CollSpherePair {
    be<f32> key;
    be<u16> joint_a;
    be<u16> joint_b;
    be<u16> sphere_a;
    be<u16> sphere_b;
};
GOWC_SIZE(CollSpherePair, 0xc);
struct CollHullContact {
    be<f32> key;
    be<u16> joint_a;
    be<u16> hull;
    be<u16> sphere_a;
    be<u16> plane;
    be<u16> _0c;
    be<u16> first_plane;
};
GOWC_SIZE(CollHullContact, 0x10);
struct CollScratch {
    be<s32> count;                 // 0x0000
    CollHeapEntry e[256];          // 0x0004
    bep<u8> buffer;                // 0x2c04
    be<s32> count2;                // 0x2c08
    CollHeapEntry2 e2[256];        // 0x2c0c
    be<s32> count3;                // 0x380c
    CollHullContact e3[256];       // 0x3810
};
GOWC_SIZE(CollScratch, 0x4810);
GOWC_OFFSET(CollScratch, buffer, 0x2c04);
GOWC_OFFSET(CollScratch, e2, 0x2c0c);

extern CollQuery g_coll_query;     // 0x563988
extern CollHit g_coll_hit;         // 0x5639b0
extern be<u32> g_coll_material_flags;   // 0x5639f0
extern CollScratch g_coll_scratch; // 0x699544

extern const CollShapeVt g_coll_shape_vt;   // 0x4d51a8
extern const CollShapeVt g_coll_mesh_vt;    // 0x4d5100

void shape_destruct(CollShape* s);              // 0x388f30
void shape_destroy(CollShape* s);               // 0x388f00
bool shape_no_bounds(CollShape* s, Vec4* sphere);   // 0x388e9c
u32 shape_no_joint(CollShape* s);               // 0x388ea4
u32 collision_mesh_kind(CollShape* s);          // 0x388ef0
u32 collision_mesh_joint(CollShape* s);         // 0x388ef8
void shape_nop(CollShape* s);                   // 0x388eac

using CollPairFn = s32 (*)(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);
extern const CollPairFn g_coll_pair[4][4];

CollisionObj* collision_obj_create(const ObjDef* def);                                 // 0x168a64
struct CollHandler {
    be<u32> flags;              // 0x00
    be<u32> _04;
    be<u32> callback;           // 0x08
    be<u32> _0c, _10;
    bep<u8> object;             // 0x14
    be<u32> _18, _1c, _20, _24;
};
static_assert(sizeof(CollHandler) == 0x28);
s32 coll_handler_set(void* level, const CollHandler* h);   // 0x13d360

void collision_mesh_construct(CollisionMesh* m, const ObjDef* def, CollisionObj* owner);   // 0x16840c
void collision_mesh_destruct(CollisionMesh* m);                                        // 0x166e60
void collision_mesh_destroy(CollisionMesh* m);                                         // 0x166ec8
bool collision_mesh_bounds(CollisionMesh* m, Vec4* sphere);                            // 0x1676d4
void collision_mesh_refresh(CollisionMesh* m);                                         // 0x168088
void collision_mesh_transform(CollisionMesh* m);                                       // 0x1678d8
s32 collision_mesh_collide(CollisionMesh* m, CollShape* other, CollQuery* qa, CollQuery* qb);   // 0x16814c
s32 collision_mesh_hit_sphere(CollisionMesh* m, Vec4 c, f32 r);                        // 0x16af80
s32 collision_mesh_hit_point(CollisionMesh* m, Vec4 p);                                // 0x16ab10
s32 collision_mesh_touch_spheres(CollisionMesh* m, Vec4 c, f32 r);                     // 0x16a6b4
s32 collision_mesh_hit_segment(CollisionMesh* m, Vec4 from, Vec4 to);                  // 0x168bb8
s32 collision_mesh_hit_sphere2(CollShape* s, Vec4 c, Vec4 extra);                      // 0x166798
f32 coll_hull_depth(Vec4 p, const CollMaterial* mat, const Vec4* planes, u32 n);       // 0x16a924

s32 collide_bounds_vs_sphere_set(CollisionMesh* m, CollShape* other, CollQuery* qa, CollQuery* qb);   // 0x1667b0
s32 collide_sphere_set(CollisionMesh* m, CollShape* other, CollQuery* qa, CollQuery* qb);             // 0x166fb0
s32 collide_bounds_bounds(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);          // 0x1669c8
s32 collide_spheres_spheres(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);        // 0x16a4b8
s32 collide_meshes(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);                 // 0x16c02c
s32 collide_meshes_swapped(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);         // 0x16c868
s32 collide_meshes_ordered(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb);         // 0x16c824

void collision_shape_skin_owner(CollShape* s);                                         // 0x1686d8
s32 coll_segment_sphere(Vec4 p, Vec4 d, Vec4 c, f32 r, s32 fill_hit);                  // 0x169768
s32 coll_plane_plane(Vec4 a, Vec4 b, Vec4* point, Vec4* dir);                          // 0x1698e4
s32 coll_three_planes(Vec4 a, Vec4 b, Vec4 c, Vec4* out);                              // 0x169af4
s32 coll_segment_cylinder(Vec4 p, Vec4 d, Vec4 c, Vec4 axis, f32 r, s32 fill_hit);     // 0x16b5c4
s32 coll_report_sphere_pair(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb, const CollSpherePair* e);   // 0x16a11c
s32 coll_report_sphere_hull(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb, const CollSpherePair* e);   // 0x169c54
s32 coll_report_sphere_face(CollisionMesh* a, CollisionMesh* b, CollQuery* qa, CollQuery* qb, const CollHullContact* e);  // 0x16b848

void coll_resource_copy(CollResource* r, const u8* data);                              // 0x1682ac
void coll_resource_copy2(CollResource* r, const u8* data);                             // 0x168664
void coll_resource_free(CollResource* r);                                              // 0x166930

void level_push_entered(void* level, u32 value);                                       // 0x13d1a4
void level_pop_entered(void* level, u32 value);                                        // 0x13d1d4
void level_entered_notify(void* level, void* of);                                      // 0x13d544
void level_note_resource(void* level, u32 tag);                                        // 0x13d2b0
u32 level_bitfield_offset(void* level, const char* name);                              // 0x13d9d0
void level_bind_coll_fields();                                                         // 0x13e948
ObjHdr* collision_record_load(ObjClass* c, void* record, void* payload);               // 0x140624

}
