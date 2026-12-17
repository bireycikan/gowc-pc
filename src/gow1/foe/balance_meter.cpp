#include "gow1/foe/actor_util.h"
#include "gow1/foe/combat_ctl.h"
#include <bit>
#include <cmath>
#include "gow1/foe/foe.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/vfs/vfs.h"

extern "C" {
extern gowc::u8 g_006d0754[];
extern gowc::be<gowc::f32> g_0052b750;

gowc::be<gowc::f32> g_balance;                          // @gow1 00561e98
gowc::be<gowc::f32> g_balance_speed;                          // @gow1 00561e9c
gowc::be<gowc::s32> g_balance_meters_running;                          // @gow1 00561ea0
gowc::bep<gowc::vfs::TweakTemplate> g_balance_meter_template;   // @gow1 00561ea4
}

namespace gowc::game {
extern mem::Pool* g_regen_bar_pool;   // 0x561e94
}

namespace gowc::foe {

using engine::C4Obj;
using engine::vcall;

namespace {
template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

struct BalanceMeter {
    u8 _00[0x14];
    be<f32> sensitivity;    // 0x14
    be<f32> fall_rate;      // 0x18
    be<f32> dead_zone;      // 0x1c
    be<f32> threshold;      // 0x20
};

// @gow1 000e2710
void set_weights(f32 a, f32 b, void* creature) {
    u8* ctl = vcall<u8*>(creature, 12);
    fld<be<f32>>(ctl, 0x20) = a;
    fld<be<f32>>(ctl, 0x24) = b;
    fld<be<u32>>(ctl, 0x28) = 1;
    combat_apply_blend(combat_ctl(ctl));
    void* other = handle_obj(fld<be<u32>>(ctl, 0x84));
    if (!other) return;
    u8* oc = vcall<u8*>(other, 12);
    if (!oc) return;
    fld<be<f32>>(oc, 0x20) = a;
    fld<be<f32>>(oc, 0x24) = b;
    fld<be<u32>>(oc, 0x28) = 1;
    combat_apply_blend(combat_ctl(oc));
}

// @gow1 000e2850
void balance_step(const BalanceMeter* t) {
    const f32 s = (f32(g_006d0754[0x20]) / 255.0f - 0.5f);
    const f32 stick = s + s;
    const f32 dz = t->dead_zone;
    f32 in;
    if (std::fabs(stick) < dz) {
        in = 0.0f / (1.0f - dz);
    } else {
        const f32 sign = stick < 0.0f ? -1.0f : f32(s32(stick > 0.0f));
        in = (stick - dz * sign) / (1.0f - dz);
    }
    const f32 x = g_balance;
    const f32 dt = g_0052b750;
    if (std::fabs(x) < 0.99f) {
        g_balance_speed = std::fmaf(x * f32(t->fall_rate), dt, g_balance_speed);
    } else if (in * x >= 0.0f) {
        in = 0.0f;
    }
    const f32 v = std::fmaf(in * f32(t->sensitivity), f32(g_0052b750), g_balance_speed);
    g_balance_speed = v;
    f32 nx = std::fmaf(f32(g_0052b750), v, x);
    if (nx <= -1.0f) nx = -1.0f;
    else if (!(nx < 1.0f)) nx = 1.0f;
    g_balance = nx;
}

// @gow1 000e2afc
void balance_meter_release(C4Obj* o) {
    g_balance_meters_running = s32(g_balance_meters_running) - 1;
    if (s32(g_balance_meters_running) != 0) return;
    if (u32(fld<be<u16>>(reinterpret_cast<gowc::u8*>(gowc::engine::c4_obj_parent_level(reinterpret_cast<gowc::engine::ObjHdr*>(o))), 8)) & 2) return;
    if (void* c = cmd_obj(o)) foe::actor_ctl_clear_400(reinterpret_cast<engine::Actor*>(c));
}
}

// @gow1 000e2634
void balance_meter_defaults(u8* t) {
    fld<be<f32>>(t, 0x20) = 0.5f;
    fld<be<f32>>(t, 0x14) = 8.0f;
    fld<be<f32>>(t, 0x18) = 4.0f;
    fld<be<f32>>(t, 0x1c) = 0.25f;
}

// @gow1 000e2a50
void balance_meter_free(void* p) { mem::pool_free(game::g_regen_bar_pool, p); }

// @gow1 000e2a80
void* balance_meter_alloc() {
    if (!game::g_regen_bar_pool) game::g_regen_bar_pool = vfs::pool_for(0x24);
    return mem::pool_alloc(game::g_regen_bar_pool);
}

// @gow1 000e2bb4
void scr_balance_meter_right(C4Obj* o) {
    g_balance_speed = std::fmaf(cmd_half(o, 6), f32(g_0052b750), g_balance_speed);
}

// @gow1 000e2c04
void scr_balance_meter(C4Obj* o) {
    void* c = cmd_obj(o);
    if (!(u16(o->flags) & 0x4000)) {
        o->flags = 0x4000;
        o->release = balance_meter_release;
        g_balance_meters_running = s32(g_balance_meters_running) + 1;
        if (s32(g_balance_meters_running) == 1) {
            g_balance_speed = 0.0f;
            g_balance = 0.0f;
        }
        set_weights(-1.0f, g_balance, c);
    }
    auto* t = reinterpret_cast<BalanceMeter*>(vfs::template_instance(g_balance_meter_template.get(), s32(fld<be<u32>>(o, 0x68)), true));
    balance_step(t);
    if (f32(t->threshold) <= std::fabs(f32(g_balance))) foe::actor_ctl_set_400(reinterpret_cast<engine::Actor*>(c));
    u8* e = fld<bep<u8>>(vcall<u8*>(c, 12), 0x5c).get();
    f32 len = 0.0f;
    if (u8* src = fld<bep<u8>>(e, 0x3c).get()) len = fld<be<f32>>(src, 0x1c);
    const f32 ph = f32(fld<be<f32>>(e, 0xc)) / len;
    f32 w = (ph + ph) - 1.0f;
    if (w <= -1.0f) w = -1.0f;
    else if (!(w < 1.0f)) w = 1.0f;
    set_weights(w, g_balance, c);
}

}
