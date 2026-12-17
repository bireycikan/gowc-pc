#include "gow1/engine/frame_registry.h"
#include "gow1/engine/light.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {
void pooled_register(ObjClass*);
bool pooled_construct(ObjClass* c, ObjHdr* o, const ObjDef*);
void lights_server_dtor(ObjClass* c);   // 0x422ef4
void lights_server_destroy(ObjClass* c);   // 0x422e2c
ObjHdr* lights_server_alloc(ObjClass* c, const ObjDef* def);   // 0x422b98
void* record_material_keep(const void* data, u32 size);       // 0x2b9904
void record_material_done();                                   // 0x2b96fc

u8* anim_first_frame2(u8* res);
void* class3_channel_open_track(u8* ch, u8* data, u32 mode);      // 0x210ae4

// @gow2 0027d098 @gow2 0027d2c0
void light_bind_target2(void* o) {
    auto* l = static_cast<Light*>(o);
    if (!l->target || u32(l->_e8)) return;
    ObjHdr* def = l->target.get();
    ObjClass* c = obj_class_of(def);
    ObjHdr* inst = c->vt->create(c, reinterpret_cast<const ObjDef*>(def));
    l->_e8 = addr_of(inst);
    ObjClass* ic = obj_class_of(inst);
    ic->vt->activate(ic, inst);
    const u32 head = u32(l->_e8) + 0x20;
    for (u32 link = *ptr<be<u32>>(head); link != head; link = *ptr<be<u32>>(link)) {
        u8* ch = link ? ptr<u8>(link - 4) : nullptr;
        **reinterpret_cast<bep<be<u32>>*>(ch + 0x60) = addr_of(l->pos);
        **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = 0xc;
        u8* data = anim_first_frame2(*reinterpret_cast<bep<u8>*>(ch + 0xc));
        void* track = class3_channel_open_track(ch, data, 2);
        vcall<void>(track, 3);
    }
}

namespace {
u32 bswap(u32 v) { return (v >> 24) | ((v >> 8) & 0xff00u) | ((v << 8) & 0xff0000u) | (v << 24); }

// @gow2 0027e0fc
void* lights_server_load2(ObjClass*, ObjHdr* rec, const void* data) {
    const u32 size = *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(rec) + 4);
    void* kept = record_material_keep(data, size);
    auto* words = static_cast<u32*>(kept);
    for (int i = 2; i <= 0x14; ++i) words[i] = bswap(words[i]);
    return kept;
}

// @gow2 0027dd84
void lights_server_made2(ObjClass* c, ObjHdr* rec, const ObjDef* data) {
    ObjHdr* o = c->vt->alloc(c, data);
    c->vt->construct(c, o, nullptr);
    c->vt->activate(c, o);
    frame_set(current_frame(), reinterpret_cast<const char*>(rec) + 8, addr_of(o));
    record_material_done();
}
}

}

namespace gowc::engine {

// @gow2 00422b70
void lights_server_free2(ObjClass* c, ObjHdr* o) {
    mem::pool_free(ptr<mem::Pool>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x48))), o);
}

const ObjClassVt g_lights_server_vt2 = {
    lights_server_dtor, lights_server_destroy, pooled_register, obj_class_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(lights_server_load2),
    reinterpret_cast<decltype(ObjClassVt::slot_2c)>(lights_server_made2),
    obj_class_pause_all, obj_class_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40,
    obj_class_slot_44, obj_class_slot_48, lights_server_alloc, obj_class_slot_50, lights_server_free2, pooled_construct,
    obj_class_can_free, lights_can_activate, lights_can_activate,
    obj_class_find_existing,
};

// @gow2 00422cd0
ObjHdr* lights_server_make2(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<PooledServer*>(mem::alloc(sizeof(PooledServer)));
    pooled_server_init(s, def, &g_lights_server_vt2, 0xf0, 0x10);
    return &s->hdr;
}

}
