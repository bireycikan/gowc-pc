#include "gow2/engine/level_tables.h"
#include "gow1/engine/level_set.h"
#include "gow1/mem/heap.h"
#include "gow1/render/view.h"

extern "C" {
using gowc::engine::ObjClass;
using gowc::engine::ObjHdr;
using gowc::engine::ObjDef;
extern gowc::be<gowc::u32> g_0056ba44;
extern gowc::be<gowc::u32> g_008226d0;
extern gowc::u8 g_007f0e38[0x24];
extern gowc::u8 g_007f2e3c[8];
extern gowc::be<gowc::f32> g_007f43b8[3];
}

namespace gowc::engine {

void level_set_construct2(LevelSet* w, const ObjDef* def, const ObjClassVt* vt);
ObjClass* make_default_level2(ObjClass* c, u32 id, const ObjClassVt* vt);
void level_base_destroy_self(ObjClass* c);
bool level_base_can_free(ObjClass* c, ObjHdr* o);
bool level_base_can_activate(ObjClass* c, ObjHdr* o);
ObjHdr* level_base_find_existing(ObjClass*, const ObjDef* def);
void render_set_frame_end(ObjClass* c);
void render_level_frame_begin(ObjClass* level);
void c13_set_frame_begin2(ObjClass* c);
ObjHdr* c0f_server_make2(ObjClass*, const ObjDef* def);
ObjHdr* c13_server_make2(ObjClass*, const ObjDef* def);
ObjHdr* c1c_server_make2(ObjClass*, const ObjDef* def);
ObjHdr* c27_server_make2(ObjClass*, const ObjDef* def);
ObjHdr* flash_server_make2(ObjClass*, const ObjDef* def);
bool c13_level_can_deactivate(ObjClass* c, ObjHdr* o);
void c0f_set_update_all(ObjClass* c);

namespace {
ObjClassVt render_level_vt2(ObjHdr* (*alloc)(ObjClass*, const ObjDef*),
                                      bool (*can_deactivate)(ObjClass*, ObjHdr*)) {
    return {level_base_dtor, level_base_destroy_self, obj_class_slot_2c, render_level_update_all, obj_class_shutdown,
            obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
            GOWC_LEVEL_MAKE_DEF2, obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_base_slot_38,
            obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, alloc,
            reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28), level_server_free, level_base_construct_obj,
            reinterpret_cast<bool (*)(ObjClass*)>(level_base_can_free), can_deactivate, level_base_can_activate,
            level_base_find_existing};
}
}

const ObjClassVt g_c0f_level_vt2 = render_level_vt2(c0f_server_make2, level_base_can_deactivate);
extern const ObjClassVt g_c13_level_vt;
extern const ObjClassVt g_c21_level_vt;
const ObjClassVt g_c13_level_vt = render_level_vt2(c13_server_make2, c13_level_can_deactivate);
const ObjClassVt g_c1c_level_vt2 = render_level_vt2(c1c_server_make2, level_base_can_deactivate);
const ObjClassVt g_c21_level_vt = render_level_vt2(flash_server_make2, level_base_can_deactivate);
const ObjClassVt g_c27_level_vt2 = render_level_vt2(c27_server_make2, level_base_can_deactivate);

static ObjClass* render_make_default2(ObjClass* c, const ObjClassVt* vt) {
    const u32 type = obj_type(c->hdr.id);
    return make_default_level2(c, (type << 16) | type | 0x40000000, vt);
}
// @gow2 00425164
ObjClass* c0f_make_default2(ObjClass* c) { return render_make_default2(c, &g_c0f_level_vt2); }
// @gow2 0028ec04
ObjClass* c13_make_default2(ObjClass* c) { return render_make_default2(c, &g_c13_level_vt); }
// @gow2 002d74a8
ObjClass* c1c_make_default2(ObjClass* c) { return render_make_default2(c, &g_c1c_level_vt2); }
// @gow2 00276f08
ObjClass* c21_make_default2(ObjClass* c) {
    ObjClass* l = render_make_default2(c, &g_c21_level_vt);
    *reinterpret_cast<be<u32>*>(g_007f0e38 + 0x1c) = addr_of(l);
    return l;
}
// @gow2 00295068
ObjClass* c27_make_default2(ObjClass* c) { return render_make_default2(c, &g_c27_level_vt2); }

// @gow2 0028e0a8
void c13_level_pools_trim2(ObjClass* level) {
    u32 seen[17] = {};
    for (ObjLink* l = level->active.get(); l; l = l->next.get()) {
        auto* sub = reinterpret_cast<u8*>(l) - 0xc;
        const u32 pool = *reinterpret_cast<be<u32>*>(sub + 0x54);
        if (!pool) continue;
        s32 at = -1;
        for (s32 i = 0; i < 16; ++i) {
            if (seen[i] == 0) {
                at = i;
                break;
            }
            if (seen[i] == pool) break;
        }
        if (at < 0) {
            bool found = false;
            for (s32 i = 0; i < 16; ++i) found = found || seen[i] == pool;
            if (found || seen[16] != 0) continue;
            at = 16;
        }
        seen[at] = pool;
        auto* p = ptr<mem::Pool>(pool);
        if (u16(p->grow) != 0) mem::pool_trim(p);
    }
}

// @gow2 002900a0
void c13_set_frame_begin2(ObjClass* c) {
    ObjClass* level = sub_at(set(c), lset(c)->base_slot);
    render_level_frame_begin(level);
    g_0056ba44 = u32(g_008226d0);
    c13_level_pools_trim2(sub_at(set(c), lset(c)->base_slot));
}

const ObjClassVt g_c0f_set_vt2 =
    GOWC_RENDER_SET_VT(set_dtor, set_destroy_self, c0f_set_update_all, c0f_make_default2);
const ObjClassVt g_c13_set_vt2 = [] {
    ObjClassVt vt = GOWC_RENDER_SET_VT(set_dtor, set_destroy_self, world_update_all, c13_make_default2);
    vt.can_free = reinterpret_cast<bool (*)(ObjClass*)>(c13_set_frame_begin2);
    return vt;
}();
const ObjClassVt g_c1c_set_vt2 =
    GOWC_RENDER_SET_VT(set_dtor, set_destroy_self, world_update_all, c1c_make_default2);
const ObjClassVt g_c21_set_vt2 =
    GOWC_RENDER_SET_VT(set_dtor, set_destroy_self, world_update_all, c21_make_default2);
const ObjClassVt g_c27_set_vt2 =
    GOWC_RENDER_SET_VT(set_dtor, set_destroy_self, world_update_all, c27_make_default2);

// @gow2 002875c8 @gow2 00287260
void c0f_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c0f_set_vt2);
    child_slot_assign(0xf);
}
// @gow2 0028ec90 @gow2 0028ef10
void c13_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c13_set_vt2);
    child_slot_assign(0x11);
}
// @gow2 002d711c @gow2 002d76ac
void c1c_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c1c_set_vt2);
    child_slot_assign(0x17);
}
// @gow2 00295584 @gow2 0029581c
void c27_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c27_set_vt2);
    child_slot_assign(0x20);
    g_007f43b8[0] = 0.0f;
    g_007f43b8[1] = 16.0f;
    g_007f43b8[2] = 30.0f;
}
// @gow2 00276fa8 @gow2 00277da0
void c21_set_construct2(void* obj, const ObjDef* def) {
    level_set_construct2(static_cast<LevelSet*>(obj), def, &g_c21_set_vt2);
    auto* st = reinterpret_cast<be<u32>*>(g_007f0e38);
    st[7] = 0u;   // +0x1c
    auto* view = static_cast<render::View*>(mem::heap_alloc(mem::heap_current(), 0x3c0, 0x10));
    render::view_construct(view);
    st[8] = addr_of(view);   // +0x20
    view->_3b0 = 0x40000000u;
    render::View* v = ptr<render::View>(u32(st[8]));
    v->dirty = 1u;
    v->aspect = 4.0f / 3.0f;
    auto* node = static_cast<be<u32>*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    auto* head = reinterpret_cast<be<u32>*>(g_007f2e3c);
    node[2] = u32(st[8]);
    node[0] = 0u;
    node[1] = addr_of(head);
    const u32 old = head[0];
    head[0] = addr_of(node);
    node[0] = old;
    ptr<be<u32>>(old)[1] = addr_of(node);
}

}
