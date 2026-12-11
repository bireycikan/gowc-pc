#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/core/ps2clock.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/system_class.h"
#include "gow1/engine/system21.h"
#include "gow1/game/hfsm.h"
#include "gow1/engine/touch_slots.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/statics.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/mem/heap.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/video.h"
#include "gow1/render/vif_packet.h"

extern "C" {
extern gowc::be<gowc::u32> g_006a0fcc;
extern gowc::be<gowc::u32> g_006a0fd0;
extern gowc::be<gowc::u32> g_006a0fdc;
extern gowc::be<gowc::u32> g_006d0864;
extern gowc::be<gowc::u32> g_0052b878;
extern gowc::be<gowc::u32> g_006d0a18;
extern gowc::be<gowc::u32> g_006d0a24;
extern gowc::be<gowc::u32> g_006d002c;
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::game { void trophy_watch_message(void* instance, const void* msg); }
namespace gowc::media { void pads_update(); }
namespace gowc::boot {
u32 loading_frames_off();
void game_frame_start();
void video_frame_begin();
void video_frame_counted();
void frame_end_hook();
void video_wait_hook();
}

namespace gowc::engine {

namespace {

HfsmMsg msg21(u16 type) {
    HfsmMsg m;
    m.type = type;
    m._02[0] = m._02[1] = 0;
    m.a = 0;
    m.b = 0;
    m.c = 0;
    m.d = 0;
    return m;
}

s64 trunc_s64(f32 v) {
    if (v != v) return INT64_MIN;
    if (v >= 9223372036854775808.0f) return INT64_MAX;
    if (v < -9223372036854775808.0f) return INT64_MIN;
    return s64(v);
}


System* sys(ObjClass* c) { return reinterpret_cast<System*>(c); }
void set_root(ObjClass* c) { c->vt = &g_obj_class_root_vt; }

#define SYSTEM_VT(reg, update)                                                                          \
    {system_dtor, system_destroy_self, reg, update, system_shutdown, system_create, system_activate,    \
     obj_class_update, system_deactivate, system_destroy, system_slot_28, system_slot_2c,               \
     system_pause_all, system_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40,      \
     obj_class_slot_44, obj_class_slot_48, system_alloc, system_slot_50, system_free, system_construct, \
     system_can_free, system_can_deactivate, system_can_activate, system_find_existing}

u32 clock_ticks() {
    const u32 t = u32(ps2clock::cycles() >> 9);
    auto& c = ps2clock::g_clock;
    if (u32(c.counters.a) > t) c.total_a = u64(c.total_a) + 0x10000;
    c.counters.a = t;
    return t;
}

// @gow1 001bd3f0
void clock_update_all(ObjClass*) {
    auto& c = ps2clock::g_clock;
    u32 t = clock_ticks();
    gowc::render::g_video.frame_start_clock = t + u32(u64(c.total_a));
    clock_ticks();
    if (u32(c.counters.b) != 0) c.total_b = u64(c.total_b) + 0x10000;
    c.counters.b = 0;
    render::vif::frame_arena_swap();
    const u32 n = g_006a0fdc;
    g_006a0fcc = n;
    if (n > u32(g_006a0fd0)) g_006a0fd0 = n;
    g_006a0fdc = 0;
    media::pads_update();
}

}

be<u32> g_frame_end_clock;      // @gow1 006d0a10

namespace {

// @gow1 001bd574
void frame_end() {
    auto& v = gowc::render::g_video;
    v.mode = u32(v.mode) & ~4u;
    if (u32(v._50) != 0) boot::video_wait_hook();
    v.mode = u32(v.mode) | 4u;
    g_006d0a18 = 1;
    boot::frame_end_hook();
    v.mode = u32(v.mode) & ~8u;
    if (g_frame_end_hook) g_frame_end_hook.get()();
    render::vif::kick_first_ready();
    const u32 t = clock_ticks();
    g_frame_end_clock = t + u32(u64(ps2clock::g_clock.total_a));
    if (boot::loading_frames_off() != 0) render::draw_context_flip(render::g_draw_context.get());
    g_006d0a24 = u32(g_006d0a24) ^ 1;
}

// @gow1 001bd6ac @gow2-open 002b21c0
void frame_start_update_all(ObjClass*) {
    boot::video_frame_begin();
    render::vif::frame_arena_callbacks();
    boot::game_frame_start();
    const u32 t = clock_ticks();
    g_0052b878 = 1;
    g_006d0864 = t + u32(u64(ps2clock::g_clock.total_a)) - u32(gowc::render::g_video.frame_start_clock);
    boot::video_frame_counted();
    frame_end();
}


}

const ObjClassVt g_clock_vt = SYSTEM_VT(clock_register, clock_update_all);            // @gow1 004d67b0 @gow2-twin 00517280
const ObjClassVt g_frame_start_vt = SYSTEM_VT(system_register, frame_start_update_all);   // @gow1 004d6738 @gow2-twin 00517208

// @gow1 001414b4
void message_post(ObjClass* sys, void* instance, const void* msg) {
    auto* s = reinterpret_cast<System21*>(sys);
    {
        static const bool msg_log = std::getenv("GOWC_MSGLOG") != nullptr;
        const u16 id = u16(*static_cast<const be<u16>*>(msg));
        if (msg_log && instance && (id == 0x3fc || id == 0x40f || id == 0x3f1 || id == 0x40c || id == 0x7c)) {
            const u8* def = *reinterpret_cast<const bep<u8>*>(static_cast<const u8*>(instance) + 0x1c);
            std::fprintf(stderr, "msglog f%u id %x amt %d target %08x %s\n", u32(render::g_video.frame), id,
                         s32(*reinterpret_cast<const be<s32>*>(static_cast<const u8*>(msg) + 4)), addr_of(instance),
                         def ? reinterpret_cast<const char*>(def + 0xc) : "-");
        }
        static const bool crate_god = std::getenv("GOWC_CRATEGOD") != nullptr;
        if (crate_god && instance && (id == 0x3fc || id == 0x40f || id == 0x3f1 || id == 0x40c)) {
            const u8* def = *reinterpret_cast<const bep<u8>*>(static_cast<const u8*>(instance) + 0x1c);
            if (def && std::strstr(reinterpret_cast<const char*>(def + 0xc), "pushpull")) return;
        }
    }
    game::trophy_watch_message(instance, msg);
    Queued21& q = s->queue[u16(s->queued)];
    q.target = static_cast<Instance*>(instance);
    std::memcpy(q.msg, msg, sizeof(q.msg));
    s->queued = u16(u16(s->queued) + 1);
}

namespace {

}

// @gow1 001410b8
void message_handlers_drop(ObjClass* sys, void* instance) {
    auto* s = reinterpret_cast<System21*>(sys);
    if (u16(s->_4630) == 0) return;
    bool found = false;
    for (s32 i = 0; i < s32(u16(s->_4630)); ++i) {
        Handler21& h = s->handlers[i];
        if (!found) {
            if (u32(h.id) != addr_of(instance)) continue;
            *reinterpret_cast<be<u32>*>(h.owner.get() + 0x44) = 0;
            found = true;
        }
        if (i < s32(u16(s->_4630)) - 1 && i < 0xff) {
            h.id = u32(s->handlers[i + 1].id);
            h.owner = s->handlers[i + 1].owner.get();
            if (h.owner) *reinterpret_cast<be<u32>*>(h.owner.get() + 0x44) = addr_of(&h);
        }
    }
    if (!found) return;
    const u32 n = u16(s->_4630);
    s->handlers[n - 1].owner = nullptr;
    s->handlers[n - 1].id = 0;
    s->_4630 = u16(n - 1);
}

// @gow1 0014137c
void message_forget(ObjClass* sys, void* instance) {
    auto* s = reinterpret_cast<System21*>(sys);
    Queued21* q = s->queue;
    Queued21* end = q + u16(s->queued);
    while (q != end) {
        if (q->target.get() == instance) {
            std::memmove(q, q + 1, size_t(reinterpret_cast<u8*>(end) - reinterpret_cast<u8*>(q)));
            --end;
            s->queued = u16(u16(s->queued) - 1);
        } else {
            ++q;
        }
    }
    const u32 count = u16(s->timed_count);
    if (count != 0) {
        u32 seen = 0;
        for (int i = 0; i < 0x100; ++i) {
            if (seen >= count) break;
            Timed21& t = s->timed[i];
            if (!u32(t.id)) continue;
            ++seen;
            if (u32(t.id) != addr_of(instance)) continue;
            t.id = 0;
            s->timed_count = u16(u16(s->timed_count) - 1);
        }
    }
    message_handlers_drop(sys, instance);
}

namespace {

// @gow1 001419d0
void handler21_fire(Handler21* h, void* msg) {
    if (*reinterpret_cast<be<u32>*>(static_cast<u8*>(msg) + 0x30) & 1u) {
        HfsmMsg m = msg21(0x76);
        m.a = addr_of(msg);
        message_post(g_006cffd0[21].get(), ptr<void>(u32(h->id)), &m);
    }
    HfsmMsg m = msg21(0x75);
    m.a = addr_of(msg);
    message_post(g_006cffd0[21].get(), ptr<void>(u32(h->id)), &m);
}
const Handler21Vt k_handler21_vt = {handler21_fire};   // @gow1 004d4800

// @gow1 001417f8
void system21_run_slots(System21* s) {
    u32 seen = 0;
    for (u32 i = 0; i < 16; ++i) {
        if (s32(seen) >= s32(u16(s->slots_running))) return;
        if (s->slots[i].flags & 8) {
            touch_slot_frame(&s->slots[i]);
            ++seen;
        }
    }
}

// @gow1 00141d1c
void system21_update_all(ObjClass* c) {
    auto* s = reinterpret_cast<System21*>(c);
    const u32 arg = g_006d002c;
    if (u32(s->paused)) return;
    const u16 n = s->timed_count;
    if (n) {
        const f32 step = g_0052b750;
        u16 seen = 0;
        for (int i = 0; i < 0x100 && seen < n; ++i) {
            Timed21& t = s->timed[i];
            if (!u32(t.id)) continue;
            ++seen;
            const f32 left = f32(t.timer) - step;
            t.timer = left;
            if (left <= 0.0f) {
                HfsmMsg out = msg21(0x74);
                out.a = u32(i);
                out.b = u32(s32(trunc_s64(left * -1000.0f)));
                message_post(c, ptr<void>(u32(t.id)), &out);
                t.id = 0;
                s->timed_count = u16(u16(s->timed_count) - 1);
            }
        }
    }
    system21_run_slots(s);
    system21_deliver(s);
    HfsmMsg frame = msg21(0x64);
    set_listeners_call(ptr<LevelSet>(arg), &frame);
}

const ObjClassVt g_system21_vt = {   // @gow1 004d4810 @gow2-twin 00515508
    system21_dtor, system21_destroy_self, system_register, system21_update_all, system_shutdown,
    system_create, system_activate, obj_class_update, system_deactivate, system_destroy, system_slot_28,
    system_slot_2c, system21_pause_all, system21_resume_all, obj_class_slot_38, obj_class_slot_3c,
    obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, system_alloc, system_slot_50, system_free,
    system_construct, system_can_free, system_can_deactivate, system_can_activate, system_find_existing};

}

const ObjClassVt g_system_vt = SYSTEM_VT(system_register, system_update_all);   // @gow1 004d48c0

namespace {
// @gow1 003971e4 @gow2-twin 0042bb44
void world_level_register(ObjClass*) {}
// @gow1 003971d4 @gow2-twin 0042e150 @gow2-twin 0042bb34
bool world_level_construct(ObjClass* c, ObjHdr* o, const ObjDef*) {
    o->slot = u16(u32(s32(c->_20)));
    return true;
}
}

#define WORLD_LEVEL_VT(dtor, destroy)                                                                           {dtor, destroy, world_level_register, system_update_all, system_shutdown, system_create, system_activate,      obj_class_update, system_deactivate, system_destroy, system_slot_28, system_slot_2c, system_pause_all,        system_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,                obj_class_slot_48, system_alloc, system_slot_50, system_free, world_level_construct, system_can_free,          system_can_deactivate, system_can_activate, system_find_existing}
const ObjClassVt g_world_level_base_vt = WORLD_LEVEL_VT(world_level_base_dtor, world_level_base_destroy_self);   // @gow1 004d6fa8 @gow2-twin 005175b0
const ObjClassVt g_world_level_vt = WORLD_LEVEL_VT(world_level_dtor, world_level_destroy_self);        // @gow1 004d6f30
void system_init(System* s, const ObjDef* def) { system_construct_hdr(s, def); }

// @gow1 00141ebc @gow1 00141890
void system21_construct(void* obj, const ObjDef* def) {
    auto* s = static_cast<System21*>(obj);
    system_construct_hdr(s, def);
    s->vt = &g_system21_vt;
    for (auto& h : s->handlers) h.vt = &k_handler21_vt;
    std::memset(s->timed, 0, sizeof(s->timed));
    std::memset(s->queue, 0, sizeof(s->queue));
    std::memset(s->slots, 0, sizeof(s->slots));
    s->slots_running = 0;
    s->paused = 0;
    s->_4630 = 0;
    s->timed_count = 0;
    s->queued = 0;
}

}
