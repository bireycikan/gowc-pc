#include <cmath>
#include <cstring>
#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/script_types.h"
#include "gow2/game/c4_handle2.h"
#include "gow2/game/follow_cam2.h"

extern "C" {
extern gowc::u8 g_0058d7e0[0x14];
extern gowc::be<gowc::u32> g_00821cbc;
extern gowc::u8 g_00578810[0x1c];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::u8 g_0058da44[0x3c];           // +0x24
}

namespace gowc::engine {
void instance_detach2(Instance* in, Instance* child, u32 keep);   // 0x24d574
void instance_attach2(Instance* in, Instance* child, s32 joint);   // 0x24caa0
struct C26Node;
void c26_node_construct(C26Node* n, u32 owner);              // 0x2a6108
Instance* instance_from_name2(const char* name);             // 0x24ee58
void instance_set_time_group2(Instance* in, s16 group);      // 0x24c484
void model_alloc_world_joints2(Model* m);                    // 0x257a44
ObjHdr* instance_make_named(const char* name);               // 0x252294
}

namespace gowc::render { u32 effect_find2(const char* name, engine::ObjClass* level); }   // 0x278508

namespace gowc::game {
void scr_state_free2(u8* o);   // 0x3a6b60

void camera_handle_run2(u8* o);   // 0x3b4490
void scr_camera_object_run2(engine::C4Obj* obj);   // 0x1003f0
void sound_group_handle_run2(u8* o);   // 0x3b6c54
void sound_group_mod_run2(u8* o);     // 0x13f1bc
void follow_handle_run2(u8* o);   // 0x61f78
void frame_register_current(const char* name, void* value);   // 0x2500cc

// @gow2 0010f5fc
void grapple_points_init2() {
    engine::Instance* in = engine::instance_from_name2("goGrapplePtActive");
    *reinterpret_cast<be<u32>*>(g_0058d7e0 + 8) = addr_of(in);
    engine::instance_set_time_group2(in, 2);
    auto* raw = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(g_0058d7e0 + 8)));
    auto& f = *reinterpret_cast<be<u16>*>(raw + 0xf0);
    f = u16(u16(f) & ~0x10u);
    auto* o = reinterpret_cast<engine::ObjHdr*>(raw);
    if (u16(o->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->deactivate(c, o);
    }
}

namespace {
engine::Instance* grapple_marker() { return ptr<engine::Instance>(u32(*reinterpret_cast<be<u32>*>(g_0058d7e0 + 8))); }
u32 gw(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }
}

// @gow2 0010f45c
engine::Mat4* grapple_point_matrix2(engine::Mat4* out, u32 pt) {
    auto* in = ptr<engine::Instance>(gw(pt, 0));
    const u32 model = gw(addr_of(in), 0xfc);
    if (!model) return engine::instance_model_matrix(out, in);
    const s32 joint = s32(gw(pt, 0xc));
    if (u64(*ptr<be<u64>>(model + 0x40)) == u64(engine::g_xform_stamp)) {
        std::memcpy(out, ptr<void>(gw(model, 0x54) + u32(joint) * 0x40), 0x40);
        return out;
    }
    return engine::model_joint_world(out, ptr<engine::Model>(model), joint);
}

// @gow2 0010f6a8
s32 grapple_point_side2(u32 pt, engine::Vec4 v, s32 mode) {
    engine::Mat4 m;
    grapple_point_matrix2(&m, pt);
    const bool use2 = mode != 1, use0 = mode != 2;
    auto row = [&](int r, f32 sign, bool on) {
        return on ? engine::Vec4{sign * f32(m.m[r * 4]), sign * f32(m.m[r * 4 + 1]), sign * f32(m.m[r * 4 + 2]),
                                 sign * f32(m.m[r * 4 + 3])}
                  : engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    };
    const engine::Vec4 side[4] = {row(2, 1.0f, use2), row(0, 1.0f, use0), row(2, -1.0f, use2), row(0, -1.0f, use0)};
    f32 most = -1.0f;
    s32 best = 0;
    for (s32 i = 0; i < 4; ++i) {
        const f32 d = std::fmaf(v.z, side[i].z, std::fmaf(v.x, side[i].x, v.y * side[i].y));
        if (!(most >= d)) {
            most = d;
            best = i;
        }
    }
    return best;
}

// @gow2 0011050c
engine::Vec4* grapple_point_side_dir2(engine::Vec4* out, u32 pt, s32 side) {
    engine::Mat4 m;
    grapple_point_matrix2(&m, pt);
    if (side < 0 || side > 3) {
        *out = engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        return out;
    }
    const int r = (side == 0 || side == 2) ? 2 : 0;
    const f32 k = side >= 2 ? -1.0f : 1.0f;
    f32 x = k * f32(m.m[r * 4]), y = k * f32(m.m[r * 4 + 1]), z = k * f32(m.m[r * 4 + 2]);
    const f32 wv = k * f32(m.m[r * 4 + 3]);
    if (const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y))); len != 0.0f) {
        const f32 inv = 1.0f / len;
        x = x * inv, y = y * inv, z = z * inv;
    }
    *out = engine::Vec4{x, y, z, wv};
    return out;
}

// @gow2 0010f5c0
u32 grapple_point_active2(u32 pt) {
    const u32 head = addr_of(g_0058d7e0);
    for (u32 n = gw(head, 0); n != head; n = gw(n, 0))
        if (gw(n, 8) == pt) return 1;
    return 0;
}

// @gow2 0010fcf4
void grapple_marker_off2(u32) {
    engine::Instance* mk = grapple_marker();
    if (const u32 parent = gw(addr_of(mk), 0x18)) engine::instance_detach2(ptr<engine::Instance>(parent), mk, 0);
    auto* o = reinterpret_cast<engine::ObjHdr*>(grapple_marker());
    if (u16(o->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->deactivate(c, o);
    }
}

// @gow2 0010faa8
void grapple_marker_on2(u32 pt) {
    engine::Instance* mk = grapple_marker();
    if (const u32 parent = gw(addr_of(mk), 0x18)) engine::instance_detach2(ptr<engine::Instance>(parent), mk, 0);
    engine::instance_attach2(ptr<engine::Instance>(gw(pt, 0)), grapple_marker(), s32(gw(pt, 0xc)));
    auto* o = reinterpret_cast<engine::ObjHdr*>(grapple_marker());
    if (!(u16(o->state) & engine::kObjStateActive)) {
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->activate(c, o);
    }
}

// @gow2 002a621c
void c26_root_node_init2() {
    auto* n = static_cast<engine::C26Node*>(mem::heap_alloc(mem::heap_current(), 0xd0, 0x10));
    engine::c26_node_construct(n, 0);
    g_00821cbc = addr_of(n);
}

// @gow2 0013ef0c
void sound_group_init2() {
    c4_handle_spawn2(1, reinterpret_cast<void*>(sound_group_handle_run2));
    engine::script_type_register_run("SCR_SoundGroupMod", reinterpret_cast<engine::C4Fn*>(sound_group_mod_run2));
}

// @gow2 000fefd8
void camera_object_init2() {
    c4_handle_spawn2(0x1001, reinterpret_cast<void*>(camera_handle_run2));
    engine::script_type_register_run("SCR_CameraObject", scr_camera_object_run2);
}

namespace {
const char* const k_go_names[] = {"goFollow", nullptr};   // @gow2 00510448
}

// @gow2 000582f8
void follow_init2() {
    for (u32 i = 0; k_go_names[i]; ++i) {
        auto* in = reinterpret_cast<engine::Instance*>(engine::instance_make_named(k_go_names[i]));
        const u32 w = addr_of(in->children[engine::child_slot(9)].get());
        (&g_follow_vols2.follow_obj)[i] = w ? w - 0x14 : 0;
    }
    engine::ObjHdr* h = c4_handle_create2(0x3e7, reinterpret_cast<void*>(follow_cam_handle_run2));
    g_follow_vols2.handle = addr_of(h);
    engine::ObjClass* m = engine::obj_class_of(h);
    m->vt->activate(m, h);
    c4_handle_spawn2(0x1001, reinterpret_cast<void*>(follow_handle_run2));
    camera_object_init2();
}

// @gow2 000ca448
void save_stream_reset2() {
    auto* w = reinterpret_cast<be<u32>*>(g_00578810);
    w[6] = 0;   // +0x18
    for (int i = 0; i < 6; ++i) w[i] = 0;
}

// @gow2 00112cd8
void hermes_effects_init2() {
    static const char* const names[6] = {"FSE_Hermes0", "FSE_Hermes1", "FSE_Hermes2",
                                         "FSE_Hermes0B", "FSE_Hermes1B", "FSE_Hermes2B"};
    auto* w = reinterpret_cast<be<u32>*>(g_0058da44 + 0x24);
    for (int i = 0; i < 6; ++i) w[i] = render::effect_find2(names[i], nullptr);
}

void scr_fullscreen_effect_first_run2(engine::C4Obj* obj);   // 0x3b5264
void scr_fullscreen_effect_run2(u8* o);                      // 0x3b5258

// @gow2 0010c038
void fullscreen_effect_register2() {
    engine::ScriptTypeDesc* d = engine::script_type_alloc();
    d->_14 = 0;
    d->_00 = nullptr;
    d->_08 = 0;
    d->_10 = 0;
    d->first = scr_fullscreen_effect_first_run2;
    d->run = reinterpret_cast<engine::C4Fn*>(scr_fullscreen_effect_run2);
    d->release = reinterpret_cast<engine::C4Fn*>(scr_state_free2);   // 0x3b521c
    frame_register_current("SCR_FullScreenEffect", d);
}

}

namespace gowc::game {
u32 object_level2(u32 obj);
void handle_release2(u32 t, u32 handle);    // 0x7240c

namespace {
bool ring_drop_value(u32 head, u32 v) {
    u32 n = gw(head, 0);
    while (n != head && gw(n, 8) != v) n = gw(n, 0);
    if (n == head) return false;
    u8* nd = ptr<u8>(n);
    const u32 prev = gw(n, 4);
    const u32 next = gw(n, 0);
    *ptr<be<u32>>(prev) = next;
    *reinterpret_cast<be<u32>*>(nd) = 0u;
    *ptr<be<u32>>(next + 4) = prev;
    *reinterpret_cast<be<u32>*>(nd + 4) = 0u;
    mem::pool_free(mem::g_heaps.pool_12.get(), nd);
    return true;
}
}

// @gow2 001100c0
void grapple_point_forget2(u32 pt) {
    ring_drop_value(addr_of(g_0058d7e0), pt);
    ring_drop_value(addr_of(g_0058d7e0) + 0xc, pt);
}

// @gow2 00110250
void grapple_points_level_gone2(engine::ObjClass* level) {
    const u32 head = addr_of(g_0058d7e0);
    for (u32 n = gw(head, 0); n != head;) {
        const u32 pt = gw(n, 8);
        n = gw(n, 0);
        if (object_level2(gw(pt, 0)) == addr_of(level)) grapple_point_forget2(pt);
    }
}

// @gow2 00112fa8
void hermes_list_level_gone2(engine::ObjClass* level) {
    const u32 head = addr_of(g_0058da44) + 8;
    for (u32 n = gw(head, 0); n != head;) {
        const u32 e = gw(n, 8);
        n = gw(n, 0);
        const u32 obj = gw(e, 0);
        if (object_level2(obj) != addr_of(level)) continue;
        ring_drop_value(head, e);
        u32 handle = 0;
        if (const u32 r = gw(obj, 0xf4)) {
            for (u32 k = gw(r, 0); k != r; k = gw(k, 0)) {
                if ((gw(k, 8) & 0xe0000000u) == 0x80000000u) {
                    handle = gw(k, 8);
                    break;
                }
            }
        }
        handle_release2(u32(g_00577518), handle);
    }
}

u8* visited_record_of2(u32 level);                                  // 0xf4648
struct VisitedRecord;
u32 record_mark_instance(VisitedRecord* r, engine::Instance* in);   // 0xf517c
void* saved_k17_alloc2(u32);                                        // 0x19794
u32 saved_k17_table2();
void saved_obj_dtor2(void* o);                                      // 0x3a7260
void rumble_handle_release2(u8* o);                                 // 0x3b5d44

namespace {
template <class T> T& gfld(u32 a, u32 off) { return *ptr<T>(a + off); }
u8* record_of_instance(u32 in) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(in)));
    return visited_record_of2(u32(*reinterpret_cast<be<u32>*>(lvl + 0x88)));
}
u16 node_id_of(u32 in) { return gfld<be<u16>>(gw(in, 0x1c), 0x20); }
u32 grapple_saved_entry(u8* r, u32 in) {
    const u32 head = addr_of(r + 0x40);
    const u16 id = node_id_of(in);
    for (u32 n = gw(head, 0); n != head; n = gw(n, 0)) {
        const u32 o = n ? n - 4 : 0u;
        if (gfld<be<u16>>(o, 0xc) == id) return o;
    }
    return 0;
}
void obj_activate(u32 o) {
    auto* h = ptr<engine::ObjHdr>(o);
    if (!(u16(h->state) & engine::kObjStateActive)) {
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->activate(c, h);
    }
}
void obj_deactivate(u32 o) {
    auto* h = ptr<engine::ObjHdr>(o);
    if (u16(h->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->deactivate(c, h);
    }
}
void ring_append_value(u32 head, u32 v) {
    const u32 nd = addr_of(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    gfld<be<u32>>(nd, 4) = 0u;
    gfld<be<u32>>(nd, 8) = v;
    const u32 tail = gw(head, 4);
    gfld<be<u32>>(nd, 0) = head;
    gfld<be<u32>>(head, 4) = nd;
    gfld<be<u32>>(nd, 4) = tail;
    gfld<be<u32>>(tail, 0) = nd;
}
bool ring_has_value(u32 head, u32 v) {
    for (u32 n = gw(head, 0); n != head; n = gw(n, 0))
        if (gw(n, 8) == v) return true;
    return false;
}
}

// @gow2 000f651c
u32 grapple_saved_has2(u32 in) {
    u8* r = record_of_instance(in);
    return r && grapple_saved_entry(r, in) ? 1u : 0u;
}

// @gow2 000f5804
void grapple_saved_set2(u32 in, u32 on) {
    u8* r = record_of_instance(in);
    if (!r) return;
    if (const u32 o = grapple_saved_entry(r, in)) {
        if (!on) return;
        const u32 prev = gw(o, 8);
        const u32 next = gw(o, 4);
        gfld<be<u32>>(prev, 0) = next;
        gfld<be<u32>>(o, 4) = 0u;
        gfld<be<u32>>(next, 4) = prev;
        gfld<be<u32>>(o, 8) = 0u;
        using VFn = void (*)();
        const VFn* vt = static_cast<const VFn*>(ptr<void>(gw(o, 0)));
        reinterpret_cast<void (*)(void*)>(vt[1])(ptr<void>(o));
        return;
    }
    if (on) return;
    const u16 id = node_id_of(in);
    const u32 o = addr_of(saved_k17_alloc2(0x10));
    gfld<be<u32>>(o, 8) = 0u;
    gfld<be<u32>>(o, 4) = 0u;
    saved_obj_dtor2(ptr<void>(o));
    gfld<be<u16>>(o, 0xc) = id;
    gfld<be<u32>>(o, 0) = saved_k17_table2();
    const u32 head = addr_of(r + 0x40);
    const u32 tail = gw(head, 4);
    gfld<be<u32>>(o, 4) = head;
    gfld<be<u32>>(head, 4) = o + 4;
    gfld<be<u32>>(o, 8) = tail;
    gfld<be<u32>>(tail, 0) = o + 4;
}

// @gow2 00110314 @gow2 00110410
void grapple_point_construct2(u32 pt, u8* o, u32 data) {
    gfld<be<u32>>(pt, 0) = u32(*reinterpret_cast<be<u32>*>(o + 0x18));
    gfld<be<u32>>(pt, 0x10) = 0u;
    gfld<be<u32>>(pt, 0xc) = u32(u16(*reinterpret_cast<be<u16>*>(o + 0x2e)));
    gfld<be<u32>>(pt, 8) = data;
    if (gw(data, 0x14) != 0) gfld<be<u32>>(pt, 0x10) = 1u;
    engine::Instance* in = engine::instance_from_name2("goGrapplePtInactive");
    gfld<be<u32>>(pt, 4) = addr_of(in);
    if (in) {
        engine::model_alloc_world_joints2(ptr<engine::Model>(gw(gw(pt, 0), 0xfc)));
        engine::instance_attach2(ptr<engine::Instance>(gw(pt, 0)), ptr<engine::Instance>(gw(pt, 4)), s32(gw(pt, 0xc)));
        engine::instance_set_time_group2(ptr<engine::Instance>(gw(pt, 4)), 2);
        auto& f = gfld<be<u16>>(gw(pt, 4), 0xf0);
        f = u16(u16(f) & ~0x10u);
    }
    ring_append_value(addr_of(g_0058d7e0), pt);
}

// @gow2 0010fb6c
void grapple_point_on2(u32 pt) {
    obj_activate(gw(pt, 0));
    if (const u32 in = gw(pt, 4)) {
        if (!(u16(ptr<engine::ObjHdr>(in)->state) & engine::kObjStateActive)) {
            obj_activate(in);
            engine::instance_attach2(ptr<engine::Instance>(gw(pt, 0)), ptr<engine::Instance>(gw(pt, 4)),
                                     s32(gw(pt, 0xc)));
        }
    }
    const u32 head = addr_of(g_0058d7e0) + 0xc;
    if (!ring_has_value(head, pt)) ring_append_value(head, pt);
    grapple_saved_set2(gw(pt, 0), 1);
}

// @gow2 0010fd94
void grapple_point_off2(u32 pt) {
    engine::Instance* mk = grapple_marker();
    if (gw(addr_of(mk), 0x18) == gw(pt, 0)) engine::instance_detach2(ptr<engine::Instance>(gw(pt, 0)), mk, 0);
    obj_deactivate(gw(pt, 0));
    if (const u32 in = gw(pt, 4)) obj_deactivate(in);
    ring_drop_value(addr_of(g_0058d7e0) + 0xc, pt);
    grapple_saved_set2(gw(pt, 0), 0);
}

// @gow2 0010ffa0
void grapple_point_run2(u32 pt, u8* o) {
    u32 on = gw(gw(pt, 8), 0x10);
    if (u8* r = record_of_instance(gw(pt, 0))) {
        if (record_mark_instance(reinterpret_cast<VisitedRecord*>(r), ptr<engine::Instance>(gw(pt, 0))) == 0)
            on = grapple_saved_has2(gw(pt, 0)) == 0 ? 1u : 0u;
        if (on)
            grapple_point_on2(pt);
        else
            grapple_point_off2(pt);
    }
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}

// @gow2 003b5d8c @gow2 003b5d98
void scr_grapple_point_run2(u8* o) { grapple_point_run2(u32(*reinterpret_cast<be<u32>*>(o + 0x50)), o); }

// @gow2 003b5da4
void scr_grapple_point_first_run2(u8* o) {
    auto& st = *reinterpret_cast<be<u32>*>(o + 0x50);
    if (u32(st) == 0) {
        const u32 data = u32(*reinterpret_cast<be<u32>*>(o + 0x54)) + u32(*reinterpret_cast<be<u32>*>(o + 0x5c));
        const u32 pt = addr_of(mem::alloc(0x14));
        grapple_point_construct2(pt, o, data);
        st = pt;
    }
    *reinterpret_cast<bfn<void(u8*)>*>(o + 0x48) = rumble_handle_release2;
    if (!(u16(*reinterpret_cast<be<u16>*>(o + 4)) & 4)) return;
    const u32 owner = u32(*reinterpret_cast<be<u32>*>(o + 0x18));
    if (owner != 0 && (u16(*ptr<be<u16>>(owner + 4)) & 1)) return;
    *reinterpret_cast<bfn<void(u8*)>*>(o + 0x3c) = scr_grapple_point_run2;
    if (s16(u16(*reinterpret_cast<be<u16>*>(o + 0x2a))) < 0) return;
    grapple_point_run2(u32(st), o);
}

}
