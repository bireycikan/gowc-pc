#include <cstring>
#include <utility>

#include "engine/engine/c30_objects.h"
#include "gow1/engine/c30_factory.h"
#include "gow1/mem/heap.h"
#include "gow2/particle/emitter2.h"

extern "C" {

}

namespace gowc::engine {

void* trail_alloc2(void*, const ObjDef* def);   // 0x4319f0
void* trail_list_alloc2();
void* emitter_list_alloc2_bone();
void* emitter_list_alloc2_mesh();
void* emitter_list_alloc2_curve();
void* emitter_list_alloc2_cone();
void* emitter_list_alloc2_sphere();
void* emitter_list_alloc2_box();
void* emitter_list_alloc2_ball();
void* emitter_list_alloc2_cylinder();
void* emitter_list_alloc2_cone_solid();
void* emitter_list_alloc2_torus();
void trail_def_init2(u8* o, const u8* src, s32 n, u32 flags);   // 0x23c97c

namespace {
void swap16(u8* p) { std::swap(p[0], p[1]); }
void swap32(u8* p) {
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}
void swap32s(u8* p, u32 n) {
    for (u32 i = 0; i < n; ++i) swap32(p + i * 4);
}

void swap_header2(u8* p) {
    swap32(p);
    swap32(p + 4);
    swap16(p + 8);
    swap16(p + 0xa);
    swap32(p + 0xc);
    swap32s(p + 0x10, 16);
    swap32(p + 0x50);
}
}

// @gow2 00432f60 @gow2 00433590 @gow2 00433bc0 @gow2 004341f0 @gow2 00434820 @gow2 00434e50
// @gow2 00435480 @gow2 004311f8 @gow2 00431cd0 @gow2 00432300 @gow2 00432930
ObjHdr* c30_fact_load_a4_2(void*, u8* payload) {
    swap_header2(payload);
    swap_header2(payload);
    swap32s(payload + 0x84, 24);
    auto* o = static_cast<C30ObjA4*>(mem::heap_alloc(mem::heap_current(), sizeof(C30ObjA4), 0x10));
    c30_obj_a4_construct(o, payload);
    return reinterpret_cast<ObjHdr*>(o);
}

// @gow2 0023c874 @gow2 0023c8f8
void trail_def_from_payload2(u8* o, const u8* p) {
    trail_def_init2(o, p, s32(*reinterpret_cast<const be<s32>*>(p + 0x9c)), u32(*reinterpret_cast<const be<u32>*>(p + 0x70)));
}

// @gow2 0043058c
ObjHdr* c30_fact_load_trail2(void*, u8* payload) {
    swap_header2(payload);
    swap_header2(payload);
    swap32(payload + 0x6c);
    swap32(payload + 0x70);
    swap32s(payload + 0x74, 4);
    swap32(payload + 0x9c);
    auto* o = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), 0x8c, 0x10));
    trail_def_from_payload2(o, payload);
    return reinterpret_cast<ObjHdr*>(o);
}

template <class F> void (*slot(F* f))() { return reinterpret_cast<void (*)()>(f); }
using LoadFn = ObjHdr* (*)(void*, u8*);

// @gow2 00430b9c
ObjHdr* c30_fact_load_74_2(void*, u8* payload) {
    swap_header2(payload);
    swap_header2(payload);
    swap32s(payload + 0x54, 24);
    auto* o = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), 0x74, 0x10));
    objdef_init_from(reinterpret_cast<ObjDef*>(o), reinterpret_cast<const ObjDefSrc*>(payload), 0);
    *reinterpret_cast<be<u32>*>(o + 0x10) = *reinterpret_cast<be<u32>*>(payload + 4);
    *reinterpret_cast<be<u32>*>(o + 0x14) = *reinterpret_cast<be<u32>*>(payload + 0x54);
    std::memcpy(o + 0x18, payload + 0x58, 0x5c);
    return reinterpret_cast<ObjHdr*>(o);
}

// @gow2 004308dc
ObjHdr* c30_fact_load_34_2(void*, u8* payload) {
    swap_header2(payload);
    swap_header2(payload);
    swap32(payload + 0x54);
    auto* o = static_cast<C30Obj34*>(mem::heap_alloc(mem::heap_current(), sizeof(C30Obj34), 0x10));
    c30_obj_34_construct(o, payload);
    return reinterpret_cast<ObjHdr*>(o);
}

namespace {
using particle::Emitter;
using particle::EmitterVt;

void* alloc_emitter(const ObjDef* def, u32 size, const EmitterVt* vt, const EmitterVt* mid = nullptr) {
    auto* o = static_cast<Emitter*>(mem::heap_alloc(mem::heap_current(), size, 0x10));
    particle::emitter_init2(o, def);
    if (mid) o->vt = mid;
    o->vt = vt;
    return o;
}
}

// @gow2 0042f6d4
void* c30_fact_alloc2_7b50(void*, const ObjDef* def) { return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7b50); }
// @gow2 00431a54
void* c30_fact_alloc2_7b88(void*, const ObjDef* def) { return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7b88); }
// @gow2 00431b4c
void* c30_fact_alloc2_7b18(void*, const ObjDef* def) { return alloc_emitter(def, 0x118, &particle::g_emitter_vt2_7b18); }
// @gow2 00435ab0
void* c30_fact_alloc2_7ae0(void*, const ObjDef* def) { return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7ae0); }
// @gow2 0043188c
void* c30_fact_alloc2_7d40(void*, const ObjDef* def) { return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7d40); }
// @gow2 0042f74c
void* c30_fact_alloc2_7c50(void*, const ObjDef* def) {
    return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7c50, &particle::g_emitter_vt2_7be0);
}
// @gow2 00435b30
void* c30_fact_alloc2_7bc0(void*, const ObjDef* def) {
    return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7bc0, &particle::g_emitter_vt2_7be0);
}
// @gow2 00431c50
void* c30_fact_alloc2_7c18(void*, const ObjDef* def) {
    return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7c18, &particle::g_emitter_vt2_7be0);
}
// @gow2 0043190c
void* c30_fact_alloc2_7c88(void*, const ObjDef* def) {
    return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7c88, &particle::g_emitter_vt2_7be0);
}
// @gow2 00431acc
void* c30_fact_alloc2_7cc0(void*, const ObjDef* def) {
    return alloc_emitter(def, 0xc8, &particle::g_emitter_vt2_7cc0, &particle::g_emitter_vt2_7be0);
}
// @gow2 0043198c
void* c30_fact_alloc2_7890(void*, const ObjDef* def) {
    auto* o = static_cast<Emitter*>(mem::heap_alloc(mem::heap_current(), 0xc8, 0x10));
    particle::emitter_init2(o, def);
    return o;
}

namespace {
struct C30Obj80 {
    bep<const C30ObjVt> vt;   // 0x00
    be<u32> _04;
    Node node;                // 0x08
    be<u32> flags;            // 0x78
    bep<u8> data;             // 0x7c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C30Obj80, flags, 0x78);
#pragma clang diagnostic pop
GOWC_SIZE(C30Obj80, 0x80);
}

extern const C30ObjVt g_c30_obj80_vt2;

// @gow2 002358b4 @gow2 00235940
void c30_obj80_dtor2(u8* p) {
    auto* o = reinterpret_cast<C30Obj80*>(p);
    o->vt = &g_c30_obj80_vt2;
    if (s32(u32(o->flags)) < 0) mem::free_checked(o->data.get());
    o->vt = &g_c30_obj_base_vt;
    obj_detach(reinterpret_cast<Obj*>(&o->node));
}

// @gow2 002359cc
void c30_obj80_destroy2(u8* p) {
    c30_obj80_dtor2(p);
    mem::free(p);
}

// @gow2 002354dc
// @lib gow2 0036ade0 memcpy
void c30_obj80_reset2(u8* p) {
    auto* o = reinterpret_cast<C30Obj80*>(p);
    if (s32(u32(o->flags)) < 0) return;
    u8* ch = node_find_channel(&o->node);
    if (!ch) return;
    auto* copy = static_cast<u8*>(mem::alloc(0x5c));
    std::memcpy(copy, o->data.get(), 0x5c);
    o->data = copy;
    **reinterpret_cast<bep<bep<u8>>*>(ch + 0x60) = copy;
    **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = 0x17;
    o->flags = u32(o->flags) | 0x80000000u;
}

const C30ObjVt g_c30_obj80_vt2 = {   // @gow2 00515628
    c30_obj80_dtor2, c30_obj80_destroy2, c30_obj_nop, c30_obj_nop, c30_obj80_reset2,
};

// @gow2 00431bc4
void* c30_fact_alloc2_80(void*, const ObjDef* def) {
    auto* o = static_cast<C30Obj80*>(mem::heap_alloc(mem::heap_current(), sizeof(C30Obj80), 0x10));
    node_init(&o->node, def);
    o->vt = &g_c30_obj_base_vt;
    const auto* d = reinterpret_cast<const u8*>(def);
    o->vt = &g_c30_obj80_vt2;
    o->data = const_cast<u8*>(d + 0x18);
    o->flags = *reinterpret_cast<const be<u32>*>(d + 0x14);
    return o;
}

namespace {
struct C30Obj88b {
    bep<const C30ObjVt> vt;   // 0x00
    be<u32> _04;
    Node node;                // 0x08
    bep<const u8> def;        // 0x78
    be<u32> flags;            // 0x7c
    be<u32> extra;            // 0x80
    u8 _84[4];
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C30Obj88b, def, 0x78);
GOWC_OFFSET(C30Obj88b, extra, 0x80);
#pragma clang diagnostic pop
GOWC_SIZE(C30Obj88b, 0x88);
}

const C30ObjVt g_c30_obj88b_vt2 = {
    c30_obj90_dtor, c30_obj90_destroy, c30_obj_nop, c30_obj_nop, c30_obj_nop,
};

// @gow2 002e7c28 @gow2 002e79b8
void c30_obj88b_construct2(C30Obj88b* o, const ObjDef* def) {
    node_init(&o->node, def);
    o->vt = &g_c30_obj_base_vt;
    const auto* d = reinterpret_cast<const u8*>(def);
    o->vt = &g_c30_obj88b_vt2;
    o->flags = *reinterpret_cast<const be<u32>*>(d + 0x2c);
    o->def = d;
    o->extra = *reinterpret_cast<const be<u32>*>(d + 0x30);
}

// @gow2 00431828
void* c30_fact_alloc2_88(void*, const ObjDef* def) {
    auto* o = static_cast<C30Obj88b*>(mem::heap_alloc(mem::heap_current(), sizeof(C30Obj88b), 0x10));
    c30_obj88b_construct2(o, def);
    return o;
}

const C30FactVt g_c30_fact_vt_7388 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7890), slot(c30_list_alloc_7ca8)};
const C30FactVt g_c30_fact_vt_73b8 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7ae0), slot(emitter_list_alloc2_mesh)};
const C30FactVt g_c30_fact_vt_73f0 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7b18), slot(emitter_list_alloc2_curve)};
const C30FactVt g_c30_fact_vt_7428 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7b50), slot(emitter_list_alloc2_cone)};
const C30FactVt g_c30_fact_vt_7460 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7b88), slot(emitter_list_alloc2_sphere)};
const C30FactVt g_c30_fact_vt_7498 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7bc0), slot(emitter_list_alloc2_box)};
const C30FactVt g_c30_fact_vt_74f0 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7c18), slot(emitter_list_alloc2_ball)};
const C30FactVt g_c30_fact_vt_7528 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7c50), slot(emitter_list_alloc2_cylinder)};
const C30FactVt g_c30_fact_vt_7560 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7c88), slot(emitter_list_alloc2_cone_solid)};
const C30FactVt g_c30_fact_vt_7598 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7cc0), slot(emitter_list_alloc2_torus)};
const C30FactVt g_c30_fact_vt_75d0 = {c30_fact_load_trail2, slot(trail_alloc2), slot(trail_list_alloc2)};
const C30FactVt g_c30_fact_vt_75e8 = {c30_fact_load_74_2, slot(c30_fact_alloc2_80), slot(c30_list_alloc_7650)};
const C30FactVt g_c30_fact_vt_7600 = {c30_fact_load_34_2, slot(c30_fact_alloc2_88), slot(c30_list_alloc_7650)};
const C30FactVt g_c30_fact_vt_7618 = {c30_fact_load_a4_2, slot(c30_fact_alloc2_7d40), slot(emitter_list_alloc2_bone)};

}
