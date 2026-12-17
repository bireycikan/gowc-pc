#include "gow1/engine/camera.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/mem/heap.h"

extern "C" {
using gowc::engine::ObjClass;
using gowc::engine::ObjHdr;
using gowc::engine::ObjDef;
}
namespace gowc::render { u32 effect_find2(const char* name, engine::ObjClass* level); }   // 0x278508

namespace gowc::engine {

ObjHdr* camera_record_load2(ObjClass*, void* rec, void* payload);   // 0x265100

void pooled_register(ObjClass*);
bool pooled_construct(ObjClass* c, ObjHdr* o, const ObjDef*);
void obj_class_update_all(ObjClass*);
void obj_class_slot_2c(ObjClass*);
void obj_class_slot_28(ObjClass*, ObjHdr*);
bool obj_class_construct(ObjClass*, ObjHdr*, const ObjDef*);
bool obj_class_can_deactivate(ObjClass*, ObjHdr*);
ObjHdr* obj_class_find_existing(ObjClass*, const ObjDef*);
mem::Pool* world_shared_pool2(u32 cls, u32 size, u32 count, u16 grow, u32 align);

namespace {
struct Camera2 : WorldNode {
    Mat4 projection;      // 0x0b0
    be<u64> _f0;          // 0x0f0
    be<f32> fov;          // 0x0f8
    be<f32> fov_ref;      // 0x0fc
    be<u32> dirty;        // 0x100
    be<f32> near_plane;   // 0x104
    be<f32> far_plane;    // 0x108
    be<u32> _10c;         // 0x10c
    be<u32> _110;         // 0x110
    be<u32> target;       // 0x114
};
GOWC_SIZE(Camera2, 0x118);

const char* def_name(const Camera2* cam) { return ptr<const char>(addr_of(cam->def.get()) + 0x74); }
}

// @gow2 00264594 @gow2 00264e10
void camera_construct2(void* p, const ObjDef* def) {
    auto* cam = static_cast<Camera2*>(p);
    world_node_init(cam, def);
    const u8* d = reinterpret_cast<const u8*>(def);
    cam->fov = f32(*reinterpret_cast<const be<f32>*>(d + 0x10));
    cam->dirty = u32(cam->dirty) | 1;
    if (!find_named(def_name(cam))) frame_register(current_frame(), def_name(cam), addr_of(cam));
    cam->fov_ref = 0.95002f;
    for (int i = 0; i < 16; ++i) cam->projection.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    cam->dirty = 0x19;
    cam->near_plane = -100.0f;
    cam->far_plane = -200.0f;
    cam->_10c = 0x40;
    cam->_f0 = 0;
    cam->_110 = 0;
    cam->target = d[0x98] ? render::effect_find2(reinterpret_cast<const char*>(d + 0x98), nullptr) : 0;
}

// @gow2 0026446c @gow2 0026472c
void camera_destruct2(void* p) {
    auto* cam = static_cast<Camera2*>(p);
    if (cam->def && find_named(def_name(cam)) == cam) frame_remove(current_frame(), def_name(cam));
    obj_detach(cam);
}

// @gow2 00264228
Obj* camera_owner_anim2(const void* o) {
    const u32 owner = *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(o) + 0x18);
    if (owner) {
        if (const u32 model = *ptr<be<u32>>(owner + 0xfc)) return ptr<Obj>(u32(*ptr<be<u32>>(model + 0x8c)));
    }
    return nullptr;
}

// @gow2 002642d4
void camera_attach2(Obj* o) {
    auto* cam = reinterpret_cast<Camera2*>(o);
    u8* a = node_find_channel(reinterpret_cast<Node*>(o));
    if (a) {
        *ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(a + 0x60))) = addr_of(&cam->fov);
        *ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(a + 0x64))) = 1;
    }
    if ((camera_owner_anim2(o) && s16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<u8*>(o) + 0x60)) >= 0) || a)
        cam->dirty = u32(cam->dirty) | 2;
}

// @gow2 00265000
ObjHdr* camera_server_alloc2(ObjClass* c, const ObjDef* def) {
    auto* cam = static_cast<Camera2*>(mem::pool_alloc(static_cast<PooledServer*>(c)->pool));
    camera_construct2(cam, def);
    return cam;
}

// @gow2 00264fb0
void camera_server_free2(ObjClass* c, ObjHdr* o) {
    camera_destruct2(static_cast<Camera2*>(o));
    mem::pool_free(static_cast<PooledServer*>(c)->pool, o);
}

const ObjClassVt g_camera_server_vt2 = {
    reinterpret_cast<void (*)(ObjClass*)>(camera_server_destruct), reinterpret_cast<void (*)(ObjClass*)>(camera_server_destroy),
    pooled_register, obj_class_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(camera_record_load2), obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40,
    obj_class_slot_44, obj_class_slot_48, camera_server_alloc2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    camera_server_free2, pooled_construct, reinterpret_cast<bool (*)(ObjClass*)>(obj_class_construct), obj_class_can_deactivate,
    reinterpret_cast<bool (*)(ObjClass*, ObjHdr*)>(obj_class_construct), obj_class_find_existing,
};

// @gow2 00265950 @gow2 00265794
void camera_server_construct2(PooledServer* s, const ObjDef* def) {
    pooled_server_init(s, def, &g_camera_server_vt2, 0);
    s->pool = world_shared_pool2(9, 0x118, 0, 4, 0x10);
}

// @gow2 0039d43c
ObjHdr* camera_server_make2(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<PooledServer*>(mem::alloc(sizeof(PooledServer)));
    camera_server_construct2(s, def);
    return s ? &s->hdr : nullptr;
}

}
