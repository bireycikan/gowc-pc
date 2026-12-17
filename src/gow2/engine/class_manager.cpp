#include "gow1/platform/pad_state.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "engine/engine/server.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/world_level.h"
#include "gow1/engine/system_class.h"
#include "gow1/core/ps2clock.h"
#include "gow1/render/video.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/vif_packet.h"

extern "C" {
using gowc::engine::ObjClass;
using gowc::engine::ObjHdr;
using gowc::engine::ObjDef;
extern gowc::be<gowc::u32> g_008226c4;
extern gowc::be<gowc::u32> g_008226d0;
extern gowc::be<gowc::u32> g_007f2e54, g_007f2e58, g_007f2e64;
extern gowc::be<gowc::u32> g_0056bb14;
extern gowc::be<gowc::u32> g_00822658;
gowc::u32 level_slot_38_zero2(ObjClass*);
}

namespace gowc::boot {
void frame_end_hook();        // 0x2b6e68
void video_wait_hook();       // 0x2d5c80
u32 loading_frames_off2();    // 0xb34b8
void game_frame_start2();    // 0xb7bf8
void video_frame_begin();     // 0x2b6e84
void video_frame_counted();   // 0x2b6e6c
}

namespace gowc::render {
void draw_system_construct2(void* obj, const engine::ObjDef* def);
}

namespace gowc::engine {

ObjHdr* world_level_make_def2(ObjClass*, void* rec, const ObjDef* def);   // 0x42bb48
ObjHdr* world_level_alloc2(ObjClass*, const ObjDef* def);                // 0x2bbcf4
bool world_level_construct_obj2(ObjClass* c, ObjHdr* o, const ObjDef* def);   // 0x42c1d8
bool world_level_can_free2(ObjClass* c, ObjHdr* o);                       // 0x42bf04
void world_level_free2(ObjClass*, ObjHdr* o);
bool world_level_can_activate2(ObjClass*, ObjHdr* o);                   // 0x2bc654
bool world_level_can_deactivate2(ObjClass*, ObjHdr*);   // 0x2bbd68
void world_push2(ObjClass* c, ObjHdr* level);   // 0x42a408
ObjHdr* world_pop2(ObjClass* c);                  // 0x4295b8

const ObjClassVt g_world_vt2 = {
    world_dtor, world_destroy_self, world_register, world_update_all, set_shutdown, set_create,
    set_activate, set_update, set_deactivate, set_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(set_slot_28),
    reinterpret_cast<void (*)(ObjClass*)>(set_slot_2c), world_pause_all, world_resume_all,
    reinterpret_cast<u32 (*)(ObjClass*)>(world_slot_38), obj_class_slot_3c, world_push2, reinterpret_cast<u32 (*)(ObjClass*)>(world_pop2), world_current,
    reinterpret_cast<ObjHdr* (*)(ObjClass*, const ObjDef*)>(world_pick), set_slot_50, set_free,
    reinterpret_cast<bool (*)(ObjClass*, ObjHdr*, const ObjDef*)>(world_make_default), nullptr, nullptr, nullptr, nullptr,
};

const ObjClassVt g_default_level_vt2 = {
    level_base_dtor, level_base_destroy_self, level_register, level_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(world_level_make_def2),
    obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, level_slot_38_zero2, obj_class_slot_3c,
    obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, world_level_alloc2, obj_class_slot_50, world_level_free2,
    world_level_construct_obj2, reinterpret_cast<bool (*)(ObjClass*)>(world_level_can_free2), world_level_can_deactivate2, world_level_can_activate2, level_find_existing,
};

#define GOWC_SYSTEM_VT2(reg, update)                                                                        {system_dtor, system_destroy_self, reg, update, system_shutdown, system_create, system_activate,         obj_class_update, system_deactivate, system_destroy, system_slot_28, system_slot_2c,                    system_pause_all, system_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40,           obj_class_slot_44, obj_class_slot_48, system_alloc, system_slot_50, system_free, system_construct,      system_can_free, system_can_deactivate, system_can_activate, system_find_existing}
void gs_copies_flip2();   // 0x2802ec

namespace {

u32 clock_ticks2() {
    const u32 t = u32(ps2clock::cycles() >> 9);
    auto& c = ps2clock::g_clock;
    if (u32(c.counters.a) > t) c.total_a = u64(c.total_a) + 0x10000;
    c.counters.a = t;
    return t;
}

// @gow2 002b20a8
void clock_update_all2(ObjClass*) {
    auto& c = ps2clock::g_clock;
    const u32 t = clock_ticks2();
    render::g_video.frame_start_clock = t + u32(u64(c.total_a));
    clock_ticks2();
    if (u32(c.counters.b) != 0) c.total_b = u64(c.total_b) + 0x10000;
    c.counters.b = 0;
    render::vif::frame_arena_swap();
    const u32 n = g_007f2e64;
    g_007f2e54 = n;
    if (n > u32(g_007f2e58)) g_007f2e58 = n;
    g_007f2e64 = 0;
    gs_copies_flip2();
    media::pads_update();
}

// @gow2 002b1dd8
void frame_end2() {
    auto& v = render::g_video;
    const u32 wait = u32(v.mode) & 0x20;
    v.mode = u32(v.mode) & ~4u;
    if (wait != 0) boot::video_wait_hook();
    v.mode = u32(v.mode) | 4u;
    g_008226c4 = 1;
    boot::frame_end_hook();
    v.mode = u32(v.mode) & ~8u;
    if (g_frame_end_hook) g_frame_end_hook.get()();
    render::vif::kick_first_ready();
    const u32 t = clock_ticks2();
    v._68 = t + u32(u64(ps2clock::g_clock.total_a));   // 0x8226b4
    if (boot::loading_frames_off2() != 0) render::draw_context_flip(render::g_draw_context.get());
    g_008226d0 = u32(g_008226d0) ^ 1;
}

// @gow2 002b21c0
void frame_start_update_all2(ObjClass*) {
    boot::video_frame_begin();
    render::vif::frame_arena_callbacks();
    boot::game_frame_start2();
    const u32 t = clock_ticks2();
    g_0056bb14 = 1;
    g_00822658 = t + u32(u64(ps2clock::g_clock.total_a)) - u32(render::g_video.frame_start_clock);
    boot::video_frame_counted();
    frame_end2();
}

}

const ObjClassVt g_clock_vt2 = GOWC_SYSTEM_VT2(clock_register, clock_update_all2);
const ObjClassVt g_frame_start_vt2 = GOWC_SYSTEM_VT2(system_register, frame_start_update_all2);
#undef GOWC_SYSTEM_VT2

void instance_set_construct2(void* obj, const ObjDef* def);
void hfsm_set_construct2(void* obj, const ObjDef* def);
void levels_set_construct2(void* obj, const ObjDef* def);
void c4_set_construct2(void* obj, const ObjDef* def);
void c8_set_construct2(void* obj, const ObjDef* def);
void c12_set_construct2(void* obj, const ObjDef* def);
void sound_set_construct2(void* obj, const ObjDef* def);
void c21_set_construct2(void* obj, const ObjDef* def);
void render_server_construct2(void* obj, const ObjDef* def);
void c20_set_construct2(void* obj, const ObjDef* def);
void c30_set_construct2(void* obj, const ObjDef* def);
ObjHdr* lights_set_alloc2(const ObjDef* def);
ObjHdr* c7_set_alloc2(const ObjDef* def);
ObjHdr* c9_set_alloc2(const ObjDef* def);
void system21_construct2(void* obj, const ObjDef* def);
extern const ObjClassVt g_class3_set_vt2;

namespace {
ObjHdr* world_alloc2(const ObjDef* def) {
    auto* w = static_cast<World*>(mem::alloc(sizeof(World)));
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->vt = &g_world_vt2;
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->base_slot = 0;
    w->_cc = u32(d[5]);
    w->hdr.guard = u32(d[4]);
    w->pool = mem::pool_create(mem::heap_current(), 0x10, 4, 0, 8);
    w->_dc = 0;
    return &w->hdr;
}

ObjHdr* class3_set_alloc2(const ObjDef* def) {
    auto* w = static_cast<Class3Set*>(mem::alloc(sizeof(Class3Set)));
    class_set_construct(w, def);
    auto* d = reinterpret_cast<const be<u32>*>(def);
    w->vt = &g_class3_set_vt2;
    w->top = -1;
    w->_d0 = u32(d[6]);
    w->base_slot = 0;
    w->_cc = u32(d[5]);
    w->hdr.guard = u32(d[4]);
    child_slot_assign(3);
    return &w->hdr;
}

ObjHdr* make(u32 size, void (*ctor)(void*, const ObjDef*), const ObjDef* def) {
    void* o = mem::alloc(size);
    ctor(o, def);
    return o ? reinterpret_cast<ObjHdr*>(static_cast<u8*>(o) + 4) : nullptr;
}
}

// @gow2 002b0dcc
ObjHdr* class_manager_alloc2(ObjClass*, const ObjDef* def) {
    const u32 cls = (u32(*reinterpret_cast<const be<u32>*>(def)) >> 16) & 0xfff;
    switch (cls) {
    case 1: return make(0x11c, instance_set_construct2, def);
    case 2: return make(0x16c, render::draw_system_construct2, def);
    case 3: return class3_set_alloc2(def);
    case 4: return make(0xd8, c4_set_construct2, def);
    case 5: return server_alloc(nullptr, def);
    case 6: return lights_set_alloc2(def);
    case 7: return c7_set_alloc2(def);
    case 8: return make(0xd8, c8_set_construct2, def);
    case 9: return c9_set_alloc2(def);
    case 10: return clock_system_alloc(def);
    case 11: return frame_start_system_alloc(def);
    case 12: return make(0xd8, c12_set_construct2, def);
    case 13: return make(0x4c, render_server_construct2, def);
    case 16: return make(0xd8, levels_set_construct2, def);
    case 18: return make(0xd8, c20_set_construct2, def);
    case 19: return make(0x3834, system21_construct2, def);
    case 20: return make(0xd8, hfsm_set_construct2, def);
    case 21: return make(0xd8, sound_set_construct2, def);
    case 22: return world_alloc2(def);
    case 25: return make(0xd8, c30_set_construct2, def);
    case 27: return make(0xd8, c21_set_construct2, def);
    default: return nullptr;
    }
}

}
