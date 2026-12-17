#include "gow1/engine/material_pages.h"
#include <cstring>

#include "gow2/engine/level_tables.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/world_level.h"
#include "gow1/core/behavior_types.h"
#include "gow1/engine/sphere_table.h"
#include "gow1/mem/heap.h"
#include "gow1/render/gs_layout.h"
#include "gow1/render/vif_packet.h"
#include "gow1/render/video.h"

extern "C" {
using gowc::engine::ObjClass;
using gowc::engine::ObjHdr;
using gowc::engine::ObjDef;
extern gowc::u8 g_006b9ad8[0x20c];

}

namespace gowc::render {
engine::ObjHdr* texture_server_make(engine::ObjClass*, const engine::ObjDef* def);
bool texture_level_can_deactivate2(engine::ObjClass*, engine::ObjHdr* o);   // 0x279e44
void c12_set_textures_relayout2(engine::ObjClass* c);                     // 0x422434
}

namespace gowc::engine {

ObjHdr* c8_server_make(ObjClass*, const ObjDef* def);
ObjHdr* lights_server_make2(ObjClass*, const ObjDef* def);
ObjHdr* class3_level_alloc2(ObjClass*, const ObjDef* def);
ObjHdr* c4_level_alloc2(ObjClass*, const ObjDef* def);
bool node_level_construct_obj2(ObjClass* c, ObjHdr* o, const ObjDef* def);
ObjHdr* hfsm_level_alloc2(ObjClass*, const ObjDef* def);
void instance_level_dtor(ObjClass* c);
void instance_level_destroy_self(ObjClass* c);
bool instance_level_can_free(ObjClass* c, ObjHdr* o);
bool instance_level_can_deactivate(ObjClass*, ObjHdr* o);
bool instance_level_can_activate(ObjClass*, ObjHdr* o);
void obj_class_slot_28(ObjClass*, ObjHdr*);
void instance_set_dtor(ObjClass* c);
void instance_set_destroy_self(ObjClass* c);
void instance_set_push(ObjClass* c, ObjHdr* level);
ObjHdr* instance_set_pop(ObjClass* c);

// @gow2 0039d4a0 @gow2 0042a024 @gow2 0041e418 @gow2 0041b8c8 @gow2 0042dd14
ObjHdr* level_base_make_def2(ObjClass*, void* level, const ObjDef* def) {
    auto* d = reinterpret_cast<const be<u32>*>(def);
    const u16 cls = *reinterpret_cast<const be<u16>*>(static_cast<const u8*>(level) + 2);
    auto* o = static_cast<be<u32>*>(mem::alloc(0x50));
    const u32 id = d[0];
    o[2] = u32(d[2]);
    o[3] = u32(d[3]);
    o[4] = u32(d[4]);
    o[1] = 0u;
    o[0] = ((((id >> 16) & 0xfff) | 0x8000) << 16) | (id & 0xffff);
    o[5] = u32(d[5]);
    o[6] = 0u;
    std::strcpy(reinterpret_cast<char*>(o + 7), reinterpret_cast<const char*>(d + 6));
    std::strcpy(reinterpret_cast<char*>(o + 0xd), static_cast<const char*>(level) + 8);
    o[0x13] = u32(cls & 0xfff);
    return reinterpret_cast<ObjHdr*>(o);
}

// @gow2 00422bec
ObjHdr* level_base_make_def0_2(ObjClass* c, void* level, const ObjDef* def) {
    auto* o = reinterpret_cast<be<u32>*>(level_base_make_def2(c, level, def));
    o[0x13] = 0u;
    return reinterpret_cast<ObjHdr*>(o);
}

ObjHdr* instance_level_alloc2(ObjClass*, const ObjDef* def);   // 0x41ef20
bool instance_level_construct_obj2(ObjClass* c, ObjHdr* o, const ObjDef* def);   // 0x256728
void instance_level_def_swap(ObjDef* def);   // 0x2520d4

// @gow2 00252ae4
ObjHdr* instance_level_make_def2(ObjClass*, void* rec, ObjDef* def) {
    instance_level_def_swap(def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    auto* o = static_cast<be<u32>*>(mem::alloc(0x54));
    const u32 id = d[0];
    o[2] = u32(d[2]);
    o[3] = u32(d[3]);
    o[4] = u32(d[4]);
    o[1] = 0u;
    o[0] = ((((id >> 16) & 0xfff) | 0x8000) << 16) | (id & 0xffff);
    o[5] = u32(d[5]);
    o[6] = 0u;
    std::strcpy(reinterpret_cast<char*>(o + 7), reinterpret_cast<const char*>(d + 6));
    std::strcpy(reinterpret_cast<char*>(o + 0xd), static_cast<const char*>(rec) + 8);
    o[0x13] = 0u;
    o[0x14] = u32(d[0xc]);
    return reinterpret_cast<ObjHdr*>(o);
}

const ObjClassVt g_instance_level_vt2 = {
    instance_level_dtor, instance_level_destroy_self, obj_class_slot_2c, instance_level_update_all, obj_class_shutdown,
    obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(instance_level_make_def2),
    obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c,
    obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, instance_level_alloc2,
    reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28), level_server_free, instance_level_construct_obj2,
    reinterpret_cast<bool (*)(ObjClass*)>(instance_level_can_free), instance_level_can_deactivate,
    instance_level_can_activate, instance_level_find_existing,
};

ObjClass* make_default_level2(ObjClass* c, u32 id, const ObjClassVt* vt) {
    auto* w = reinterpret_cast<LevelSet*>(c);
    auto* l = static_cast<LevelClass*>(mem::alloc(0x3c));
    l->hdr.state = kObjStateNew;
    l->hdr.id = id;
    l->hdr.prev = nullptr;
    l->hdr.next = nullptr;
    l->hdr.guard = 0xdeadbeef;
    l->max_active = u32(c->max_active);
    l->_1c = u32(c->_1c);
    l->_20 = -1;
    l->active_tail = nullptr;
    l->active = nullptr;
    l->active_count = 0;
    l->hdr.guard = 0;
    l->_34 = u32(w->_d0);
    l->_38 = u32(w->_cc);
    l->hdr.state = u16(l->hdr.state) & ~kObjStateNew;
    l->vt = vt;
    return l;
}

void level_base_construct2(LevelClass* l, const be<u32>* d) {
    l->hdr.state = kObjStateNew;
    l->hdr.id = (u32(d[0]) & 0x0fffffff) | 0x40000000;
    l->hdr.prev = nullptr;
    l->hdr.next = nullptr;
    l->hdr.guard = 0xdeadbeef;
    l->max_active = u32(d[3]);
    l->_1c = u32(d[2]);
    l->_20 = -1;
    l->active_tail = nullptr;
    l->active = nullptr;
    l->active_count = 0;
    l->hdr.guard = u32(d[4]);
    l->_34 = u32(d[6]);
    l->_38 = u32(d[5]);
    l->hdr.state = u16(l->hdr.state) & ~kObjStateNew;
}

#define GOWC_LEVEL_VT2(dtor, destroy, update_all, alloc, can_deactivate, can_activate, find)                           {dtor, destroy, obj_class_slot_2c, update_all, obj_class_shutdown, obj_class_create, obj_class_activate,           obj_class_update, obj_class_deactivate, obj_class_destroy, GOWC_LEVEL_MAKE_DEF2, obj_class_slot_2c,                        obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40,                     obj_class_slot_44, obj_class_slot_48, alloc, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),      level_server_free, level_base_construct_obj, reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free), can_deactivate,       can_activate, find}

// @gow2 0041e2d4
ObjClass* instance_set_make_default2(ObjClass* c) { return make_default_level2(c, 0x40010001, &g_instance_level_vt2); }

ObjHdr* level_base_find_existing(ObjClass*, const ObjDef* def);
bool level_base_can_free(ObjClass* c, ObjHdr* o);
bool level_base_can_deactivate(ObjClass* c, ObjHdr* o);
bool level_base_can_activate(ObjClass* c, ObjHdr* o);
const ObjClassVt g_class3_level_vt2 = {
    level_base_dtor, level_base_destroy_self, obj_class_slot_2c, level_base_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, GOWC_LEVEL_MAKE_DEF2, obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, class3_level_alloc2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    level_server_free, level_base_construct_obj, reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free),
    level_base_can_deactivate, level_base_can_activate, level_base_find_existing,
};

// @gow2 00410fb8
ObjClass* class3_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_class3_level_vt2);
}

void class3_update_all(ObjClass* c);
extern const ObjClassVt g_class3_set_vt2;
const ObjClassVt g_class3_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, class3_update_all, class3_make_default2);

const ObjClassVt g_instance_set_vt2 = {
    instance_set_dtor, instance_set_destroy_self, world_register, world_update_all, set_shutdown, set_create,
    set_activate, set_update, set_deactivate, set_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(set_slot_28),
    reinterpret_cast<void (*)(ObjClass*)>(set_slot_2c), world_pause_all, world_resume_all,
    reinterpret_cast<u32 (*)(ObjClass*)>(world_slot_38), obj_class_slot_3c, instance_set_push,
    reinterpret_cast<u32 (*)(ObjClass*)>(instance_set_pop), world_current,
    reinterpret_cast<ObjHdr* (*)(ObjClass*, const ObjDef*)>(world_pick), set_slot_50, set_free,
    reinterpret_cast<bool (*)(ObjClass*, ObjHdr*, const ObjDef*)>(instance_set_make_default2), nullptr, nullptr,
    nullptr, nullptr,
};

bool hfsm_level_can_deactivate(ObjClass* c, ObjHdr* o);
// @gow2 0022f004
void hfsm_levels_update_all2(ObjClass* c) {
    render::vif::push_arena(render::g_video.small_arena.get());
    levels_update_all(c, 0x2c, 0x44);
    render::vif::align16();
    render::vif::pop_arena();
}
const ObjClassVt g_hfsm_level_vt2 = {
    level_base_dtor, level_base_destroy_self, obj_class_slot_2c, hfsm_levels_update_all2, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, GOWC_LEVEL_MAKE_DEF2, obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, hfsm_level_alloc2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    level_server_free, level_base_construct_obj, reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free),
    hfsm_level_can_deactivate, level_base_can_activate, level_base_find_existing,
};
// @gow2 0041215c
ObjClass* hfsm_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_hfsm_level_vt2);
}
const ObjClassVt g_hfsm_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, hfsm_make_default2);

// @gow2 0022e2b4 @gow2 0022ea38
void hfsm_set_construct2(void* obj, const ObjDef* def) {
    auto* w = static_cast<LevelSet*>(obj);
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->vt = &g_hfsm_set_vt2;
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->_cc = u32(d[5]);
    w->base_slot = 0;
    w->hdr.guard = u32(d[4]);
    child_slot_assign(0x14);
    behavior::register_type(reinterpret_cast<behavior::BehaviorType*>(g_006b9ad8 + 4));
}

void default_collision_level_set(ObjClass* l);
ObjClass* levels_make_default2(ObjClass* c);
const ObjClassVt g_levels_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, levels_make_default2);

// @gow2 0022f960 @gow2 00230f2c
void levels_set_construct2(void* obj, const ObjDef* def) {
    auto* w = static_cast<LevelSet*>(obj);
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->vt = &g_levels_set_vt2;
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->_cc = u32(d[5]);
    w->base_slot = 0;
    w->hdr.guard = u32(d[4]);
    child_slot_assign(0x10);
    default_collision_level_set(nullptr);
}

void level_set_construct2(LevelSet* w, const ObjDef* def, const ObjClassVt* vt) {
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->vt = vt;
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->_cc = u32(d[5]);
    w->base_slot = 0;
    w->hdr.guard = u32(d[4]);
}

void engine_empty_slot();
void obj_class_deactivate_pending(ObjClass* c);
bool c4_level_can_free(ObjClass* c, ObjHdr* o);
bool c4_level_can_deactivate2(ObjClass*, ObjHdr* o);   // 0x251c08
bool c4_level_can_activate2(ObjClass*, ObjHdr* o);   // 0x251fa8
ObjHdr* c20_server_make(ObjClass*, const ObjDef* def);
ObjHdr* c30_level_alloc2(ObjClass*, const ObjDef* def);
bool c30_level_construct_obj2(ObjClass* c, ObjHdr* o, const ObjDef* def);
void c30_set_update_all(ObjClass* c);   // 0x2d0d08

const ObjClassVt g_c4_level_vt2 = {
    level_base_dtor, level_base_destroy_self, reinterpret_cast<void (*)(ObjClass*)>(engine_empty_slot), c4_levels_update_all,
    obj_class_shutdown, obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate,
    obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(level_base_make_def2), obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_base_slot_38,
    obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, c4_level_alloc2,
    reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28), level_server_free, node_level_construct_obj2,
    reinterpret_cast<bool (*)(ObjClass*)>(c4_level_can_free), c4_level_can_deactivate2, c4_level_can_activate2,
    instance_level_find_existing,
};
// @gow2 0024fdb4
ObjClass* c4_make_default2(ObjClass* c) { return make_default_level2(c, 0x40040004, &g_c4_level_vt2); }
const ObjClassVt g_c4_set_vt2 = GOWC_LEVEL_SET_VT(instance_set_dtor, instance_set_destroy_self, world_update_all, c4_make_default2);
// @gow2 00250ae4 @gow2 0025011c
void c4_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c4_set_vt2);
    child_slot_assign(4);
}

const ObjClassVt g_c20_level_vt2 = {
    level_base_dtor, level_base_destroy_self, obj_class_slot_2c, obj_class_deactivate_pending, obj_class_shutdown,
    obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, GOWC_LEVEL_MAKE_DEF2,
    obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40,
    obj_class_slot_44, obj_class_slot_48, c20_server_make, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    level_server_free, level_base_construct_obj, reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free),
    level_base_can_deactivate, level_base_can_activate, level_base_find_existing,
};
// @gow2 002be01c
ObjClass* c20_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c20_level_vt2);
}
const ObjClassVt g_c20_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, c20_make_default2);
// @gow2 002be34c @gow2 002bdc18
void c20_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c20_set_vt2);
    child_slot_assign(0x12);
}

const ObjClassVt g_c30_level_vt2 = {
    level_base_dtor, level_base_destroy_self, obj_class_slot_2c, c30_level_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(level_base_make_def2), obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, c30_level_alloc2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    level_server_free, c30_level_construct_obj2, reinterpret_cast<bool (*)(ObjClass*)>(c30_level_can_free),
    c30_level_can_deactivate, c30_level_can_activate, c30_level_find_existing,
};
// @gow2 002d029c
ObjClass* c30_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c30_level_vt2);
}
const ObjClassVt g_c30_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, c30_set_update_all, c30_make_default2);
// @gow2 002d0824 @gow2 002d0034
void c30_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c30_set_vt2);
    child_slot_assign(0x19);
}

ObjHdr* c4_server_make(ObjClass*, const ObjDef* def);
ObjHdr* camera_server_make2(ObjClass*, const ObjDef* def);
const ObjClassVt g_c7_level_vt2 = GOWC_LEVEL_VT2(level_base_dtor, level_base_destroy_self, obj_class_deactivate_pending,
                                                 c4_server_make, level_base_can_deactivate, level_base_can_activate,
                                                 level_base_find_existing);
// @gow2 00428e98
ObjClass* c7_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c7_level_vt2);
}
const ObjClassVt g_c7_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, c7_make_default2);

const ObjClassVt g_c9_level_vt2 = GOWC_LEVEL_VT2(level_base_dtor, level_base_destroy_self, obj_class_deactivate_pending,
                                                 camera_server_make2, level_base_can_deactivate, level_base_can_activate,
                                                 level_base_find_existing);
// @gow2 0039d6b0
ObjClass* c9_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c9_level_vt2);
}
const ObjClassVt g_c9_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, c9_make_default2);

void lights_level_dtor(ObjClass* c);
void lights_level_destroy_self(ObjClass* c);
bool lights_level_can_deactivate(ObjClass* c, ObjHdr* o);
bool lights_level_can_activate(ObjClass* c, ObjHdr* o);
void lights_set_destroy_self(ObjClass* c);
void lights_default_level_set(ObjClass* l);
const ObjClassVt g_lights_level_vt2 = {
    lights_level_dtor, lights_level_destroy_self, obj_class_slot_2c, obj_class_deactivate_pending, obj_class_shutdown,
    obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(level_base_make_def0_2),
    obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_base_slot_38, obj_class_slot_3c, obj_class_slot_40,
    obj_class_slot_44, obj_class_slot_48, lights_server_make2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28),
    level_server_free, level_base_construct_obj, reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free),
    lights_level_can_deactivate, lights_level_can_activate, level_base_find_existing,
};
// @gow2 0027dfc8 @gow2 0027de94
void lights_level_construct2(LevelClass* l, const be<u32>* d) {
    level_base_construct2(l, d);
    l->vt = &g_lights_level_vt2;
    auto* t = static_cast<SphereTable*>(mem::alloc(0xc));
    sphere_table_init(t, "Lights", 200);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(l) + 0x3c) = addr_of(t);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(l) + 0x40) = 1;
}
// @gow2 00428dac
ObjClass* lights_make_default2(ObjClass* c) {
    auto* w = reinterpret_cast<LevelSet*>(c);
    const u32 type = obj_type(c->hdr.id);
    const be<u32> d[7] = {(type << 16) | type, 0u, u32(c->_1c), u32(c->max_active), 0u, u32(w->_cc), u32(w->_d0)};
    auto* l = static_cast<LevelClass*>(mem::alloc(0x78));
    lights_level_construct2(l, d);
    lights_default_level_set(l);
    return l;
}
const ObjClassVt g_lights_set_vt2 = GOWC_LEVEL_SET_VT(set_dtor, lights_set_destroy_self, world_update_all, lights_make_default2);

ObjHdr* lights_set_alloc2(const ObjDef* def) {
    auto* w = static_cast<LevelSet*>(mem::alloc(sizeof(LevelSet)));
    level_set_construct2(w, def, &g_lights_set_vt2);
    return &w->hdr;
}
ObjHdr* c7_set_alloc2(const ObjDef* def) {
    auto* w = static_cast<LevelSet*>(mem::alloc(sizeof(LevelSet)));
    level_set_construct2(w, def, &g_c7_set_vt2);
    return &w->hdr;
}
ObjHdr* c9_set_alloc2(const ObjDef* def) {
    auto* w = static_cast<LevelSet*>(mem::alloc(sizeof(LevelSet)));
    level_set_construct2(w, def, &g_c9_set_vt2);
    child_slot_assign(9);
    return &w->hdr;
}

void c8_level_update_all(ObjClass* c);
void c8_set_update_all(ObjClass* set);
void gs_copies_init2();
const ObjClassVt g_c8_level_vt2 = GOWC_LEVEL_VT2(level_base_dtor, level_base_destroy_self, c8_level_update_all,
                                                 c8_server_make, level_base_can_deactivate, level_base_can_activate,
                                                 level_base_find_existing);
// @gow2 00423da0
ObjClass* c8_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c8_level_vt2);
}
// @gow2 00423d54
void c8_set_layout2(ObjClass* set) { material_pages_layout(set); }

const ObjClassVt g_c8_set_vt2 = {set_dtor, set_destroy_self, world_register, c8_set_update_all, set_shutdown,
    set_create, set_activate, set_update, set_deactivate, set_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(set_slot_28), reinterpret_cast<void (*)(ObjClass*)>(set_slot_2c),
    world_pause_all, world_resume_all, reinterpret_cast<u32 (*)(ObjClass*)>(world_slot_38), c8_set_layout2,
    levelset_push, reinterpret_cast<u32 (*)(ObjClass*)>(levelset_pop), world_current,
    reinterpret_cast<ObjHdr* (*)(ObjClass*, const ObjDef*)>(world_pick), set_slot_50, set_free,
    reinterpret_cast<bool (*)(ObjClass*, ObjHdr*, const ObjDef*)>(c8_make_default2), nullptr, nullptr, nullptr, nullptr};
// @gow2 002829d4 @gow2 00282518
void c8_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c8_set_vt2);
    gs_copies_init2();
}

void child_slots_reset();

// @gow2 002530f4 @gow2 00252328
void instance_set_construct2(void* obj, const ObjDef* def) {
    auto* w = static_cast<InstanceSet*>(obj);
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->base_slot = 0;
    w->_cc = u32(d[5]);
    w->hdr.guard = u32(d[4]);
    w->vt = &g_instance_set_vt2;
    w->_118 = -1;
    child_slots_reset();
    child_slot_assign(1);
    w->_118 = -1;
}

const ObjClassVt g_c12_level_vt2 = GOWC_LEVEL_VT2(level_base_dtor, level_base_destroy_self, obj_class_deactivate_pending,
                                                  render::texture_server_make, render::texture_level_can_deactivate2, level_base_can_activate,
                                                  level_base_find_existing);
// @gow2 004224a0
ObjClass* c12_make_default2(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, &g_c12_level_vt2);
}
static ObjClassVt c12_set_vt2_make() {
    ObjClassVt v = GOWC_LEVEL_SET_VT(set_dtor, set_destroy_self, world_update_all, c12_make_default2);
    v.slot_3c = render::c12_set_textures_relayout2;
    return v;
}
const ObjClassVt g_c12_set_vt2 = c12_set_vt2_make();

// @gow2 0027bc48 @gow2 0027bf70
void c12_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c12_set_vt2);
    render::g_gs_vram.kind_of_bpp[4] = 0;
    render::g_gs_vram.kind_of_bpp[8] = 1;
    render::g_gs_vram.kind_of_bpp[16] = 2;
    render::g_gs_vram.kind_of_bpp[32] = 3;
    render::g_gs_vram.kind_of_bpp[24] = 3;
    render::gs_layout_init();
    render::g_gs_vram.slot_pool = addr_of(mem::pool_create(mem::heap_current(), 0xc, 100, 0x14, 8));
    render::g_gs_vram.pool_pool = addr_of(mem::pool_create(mem::heap_current(), 0x94, 0x28, 10, 8));
    for (int i = 0; i < 0x40; ++i) {
        render::g_gs_vram.table_pools[i] = 0u;
        render::g_gs_vram.table_users[i] = 0u;
    }
    render::g_gs_vram.heap = addr_of(mem::heap_current());
    render::gs_block_tables_init();
    render::g_gs_vram.ring_start = 0;
    render::g_gs_vram.ring_oldest = 0;
    render::g_gs_vram.ring_newest = 0;
}

}
