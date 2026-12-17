#include <bit>
#include <cmath>
#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/engine/rumble.h"
#include "gow1/mem/heap.h"
#include "gow1/scream/plugin.h"
#include "gow1/sound/sound_init.h"

extern "C" {
extern gowc::u8 g_005786c4[0x140];

extern gowc::be<gowc::u32> g_0054ecf8[3];
extern gowc::u8 g_00822544[];
extern gowc::be<gowc::f32> g_0056baec;
}

namespace gowc::engine {
void* find_named2(const char* name, u8* level);    // 0x23301c
}

namespace gowc::render {
u32 effect_find2(const char* name, engine::ObjClass* level);   // 0x278508
}

namespace gowc::game {

bool cam_shake_frame2(u8* slot, engine::Mat4* out, f32 k);   // 0x57f44
void cam_shake_add2(const engine::Mat4* m);                    // 0x58c60
void cam_shake_start2(u8* slot, u32 def);                      // 0x56784

namespace {
u32 w32(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }
void set32(u32 a, u32 off, u32 v) { *ptr<be<u32>>(a + off) = v; }
f32 scale(u32 i) { return std::bit_cast<f32>(u32(g_0054ecf8[i])); }
u32 fn_addr(void (*f)(u8*)) { return static_cast<u32>(reinterpret_cast<uintptr_t>(f)); }

// @gow2 002b4aa0
void rumble_player_release2(u32 player) { *ptr<u8>(player + 0x20) = 0; }

void stop_sound(u32 ch) { snd::plugin_call5(0x534d5044, 0xc, u32(s32(w32(ch, 0))), 0, 0, 0, 0); }
}

namespace {
f32 rf(u32 a, u32 off) { return *ptr<be<f32>>(a + off); }
void set_rf(u32 a, u32 off, f32 v) { *ptr<be<f32>>(a + off) = v; }

// @gow2 002b4aac
f32 rumble_wave2(u32 shape, f32 phase) {
    switch (shape) {
    case 1: return 1.0f;
    case 2: {
        const f32 a = phase * 3.14159274f;
        return math::sin_cos(a + a, 0);
    }
    case 3: return phase < 0.5f ? 1.0f : 0.0f;
    case 4: return phase < 0.5f ? phase : 1.0f - phase;
    case 5: return phase;
    case 6: return 1.0f - phase;
    default: return 0.0f;
    }
}

f32 advance_phase2(u32 p, u32 off, f32 rate) {
    f32 v = std::fmaf(rate, f32(g_0056baec), rf(p, off));
    set_rf(p, off, v);
    if (v >= 1.0f) {
        do v -= 1.0f;
        while (v >= 1.0f);
        set_rf(p, off, v);
    }
    if (v < 0.0f) {
        do v += 1.0f;
        while (v < 0.0f);
        set_rf(p, off, v);
    }
    return v;
}
}

// @gow2 002b4a58
void rumble_player_start2(u32 p, u32 e) {
    set32(p, 0, e);
    set32(p, 4, 0);
    set_rf(p, 8, rf(e, 0x14));
    set_rf(p, 0xc, rf(e, 0x28));
    *ptr<u8>(p + 0x20) = 1;
    set32(p, 0x30, 1);
    set_rf(p, 0x24, rf(e, 8));
}

// @gow2 002b4a8c
void rumble_player_set_param2(u32 p, f32 v, u32 index) { set_rf(p, 0x10 + index * 4, v); }

// @gow2 002b4b80 @gow2 002b4ebc
void rumble_player_update2(u32 p) {
    s32 state = s32(w32(p, 0x30));
    if (state == 0) return;
    const f32 dt = f32(g_0056baec);
    if (rf(p, 0x24) >= 0.0f) {
        const f32 left = rf(p, 0x24) - dt;
        set_rf(p, 0x24, left);
        if (left < 0.0f) rumble_player_release2(p);
        state = s32(w32(p, 0x30));
    }
    const f32 t = rf(p, 4) + dt;
    set_rf(p, 4, t);
    const u32 e = w32(p, 0);
    const f32 attack = rf(e, 0x34), decay = rf(e, 0x38), sustain = rf(e, 0x3c), release = rf(e, 0x40);
    f32 env = 0.0f;
    switch (state) {
    case 1:
        if (t < attack) {
            env = t / attack;
            break;
        }
        set32(p, 0x30, 2);
        [[fallthrough]];
    case 2:
        if (attack + decay > t) {
            env = std::fmaf(sustain - 1.0f, (t - attack) / decay, 1.0f);
        } else {
            set32(p, 0x30, 3);
            env = 0.0f;
        }
        break;
    case 3:
        if (*ptr<u8>(p + 0x20)) {
            set_rf(p, 4, attack + decay);
            env = sustain;
            break;
        }
        set32(p, 0x30, 4);
        [[fallthrough]];
    case 4: {
        const f32 end_decay = attack + decay;
        if (end_decay + release > t) {
            env = std::fmaf(0.0f - sustain, (t - end_decay) / release, sustain);
        } else {
            set32(p, 0x30, 0);
            env = 0.0f;
        }
        break;
    }
    default:
        break;
    }
    f32 rate1 = rf(e, 0xc), amp1 = rf(e, 0x10), off1 = rf(e, 0x18);
    f32 rate2 = rf(e, 0x20), level2 = env * rf(e, 0x24), off2 = rf(e, 0x2c);
    const u32 mw = w32(e, 0x44);
    const u32 count = mw & 0xfff;
    const u32 mods = mw ? u32(s32(mw) >> 12) + e + 0x44 : 0u;
    for (u32 i = 0; i < count; ++i) {
        const u32 m = mods + i * 0xc;
        const s32 param = s8(*ptr<u8>(m + 0xa));
        if (param < 0) continue;
        f32 mul = 0.0f, add = 0.0f;
        if (w32(p, 0x30) != 0) {
            const f32 v = (rf(p, 0x10 + u32(param) * 4) + rf(m, 0)) * rf(m, 4);
            mul = 1.0f;
            add = v;
            if (*ptr<u8>(m + 9)) {
                mul = v;
                add = 0.0f;
            }
        }
        const u32 bits = *ptr<u8>(m + 8);
        if (bits & 0x01) rate1 = std::fmaf(mul, rate1, add);
        if (bits & 0x02) amp1 = std::fmaf(mul, amp1, add);
        if (bits & 0x04) off1 = std::fmaf(mul, off1, add);
        if (bits & 0x08) rate2 = std::fmaf(mul, rate2, add);
        if (bits & 0x10) level2 = std::fmaf(mul, level2, add);
        if (bits & 0x20) off2 = std::fmaf(mul, off2, add);
    }
    const f32 ph1 = advance_phase2(p, 8, rate1);
    const f32 small = std::fmaf(rumble_wave2(*ptr<u8>(e + 0x1c), ph1), amp1, off1);
    set32(p, 0x28, u32(u64(s64(small))));
    const f32 ph2 = advance_phase2(p, 0xc, rate2);
    const f32 large = std::fmaf(rumble_wave2(*ptr<u8>(e + 0x30), ph2), level2, off2);
    set32(p, 0x2c, u32(s32(large)) & 0xff);
}

// @gow2 000c9de0
void rumble_play_effect2(u8* def) {
    if (!def) return;
    const u32 player = addr_of(g_005786c4) + 0xf0;
    rumble_player_start2(player, addr_of(def));
    rumble_player_set_param2(player, 100.0f, 0);
}

// @gow2 000c9cec @gow2 000c9cc4
void rumble_manager_construct2(u8*) {
    const u32 m = addr_of(g_005786c4);
    for (u32 i = 0; i < 4; ++i) {
        set32(m + i * 8, 4, 0);
        set32(m + i * 8, 0, 0);
    }
}

// @gow2 000ca0b4
void rumble_manager_frame2(u8*) {
    const u32 m = addr_of(g_005786c4);
    engine::Mat4 out;
    for (u32 i = 0; i < 4; ++i) {
        const u32 ch = m + i * 8;
        const u32 req = addr_of(sound::g_smpd_shared.state_ptr.get()) + 0x514 + i * 0x20;
        const u32 slot = m + 0x124 + i * 8;
        const u32 player = m + 0x20 + i * 0x34;
        if (w32(req, 0) != w32(ch, 0)) {
            if (w32(ch, 0) != 0) {
                const u32 kind = w32(w32(ch, 4), 4);
                if (kind == 0) *ptr<be<u32>>(slot) = 0;   // 0x567b0
                else if (kind == 1) rumble_player_release2(player);
                set32(ch, 0, 0);
                set32(ch, 4, 0);
            }
            if (w32(req, 0) != 0) {
                const u32 d = render::effect_find2(ptr<const char>(req + 4), nullptr);
                if (!d) continue;
                if (*ptr<be<u16>>(d + 2) == 0) {
                    set32(ch, 4, d);
                    set32(ch, 0, w32(req, 0));
                    const u32 kind = w32(d, 4);
                    if (kind == 0) game::cam_shake_start2(ptr<u8>(slot), d);
                    else if (kind == 1) rumble_player_start2(player, d);
                }
                set32(ch, 0, w32(req, 0));
            }
        }
        if (w32(ch, 0) == 0) continue;
        const u32 kind = w32(w32(ch, 4), 4);
        const f32 strength = f32(f64(w32(req, 0x1c)));
        if (kind == 0) {
            if (game::cam_shake_frame2(ptr<u8>(slot), &out, strength * scale(1))) game::cam_shake_add2(&out);
            else stop_sound(ch);
        } else if (kind == 1) {
            rumble_player_set_param2(player, strength * scale(2), 0);
            if (w32(player, 0x30) == 0) stop_sound(ch);
        }
    }
    u32 small = 0, large = 0;
    for (u32 k = 0; k < 5; ++k) {
        const u32 player = m + 0x20 + k * 0x34;
        if (w32(player, 0x30) == 0) continue;
        rumble_player_update2(player);
        if (u32(g_0054ecf8[0]) == 0) continue;
        if (small < w32(player, 0x28)) small = w32(player, 0x28);
        if (large < w32(player, 0x2c)) large = w32(player, 0x2c);
    }
    engine::pad_set_actuator(g_00822544, 0x14, small & 0xff);
    engine::pad_set_actuator(g_00822544, 0x15, large & 0xff);
}

// @gow2 003a665c @gow2 003b6e58 @gow2 003b6310 @gow2 003b5ee8 @gow2 003b5d44 @gow2 003b50cc @gow2 003b5cfc @gow2 003b5ea0
void rumble_handle_release2(u8* o) {
    if (const u32 st = w32(addr_of(o), 0x50)) mem::free_checked(ptr<void>(st));
    set32(addr_of(o), 0x50, 0);
}
namespace {

// @gow2 003a66a4
void rumble_handle_run2(u8* o) { rumble_manager_frame2(ptr<u8>(w32(addr_of(o), 0x50))); }
}

// @gow2 003a66b0
void rumble_handle_first_run2(u8* o) {
    const u32 a = addr_of(o);
    if (!w32(a, 0x50)) {
        auto* st = static_cast<u8*>(mem::alloc(1));
        rumble_manager_construct2(st);
        set32(a, 0x50, addr_of(st));
    }
    set32(a, 0x48, fn_addr(rumble_handle_release2));
    if (!(*ptr<be<u16>>(a + 4) & 4)) return;
    if (const u32 owner = w32(a, 0x18); owner && (*ptr<be<u16>>(owner + 4) & 1)) return;
    set32(a, 0x3c, fn_addr(rumble_handle_run2));
    if (s16(*ptr<be<s16>>(a + 0x2a)) < 0) return;
    rumble_manager_frame2(ptr<u8>(w32(a, 0x50)));
}

namespace {
// @gow2 000c9e3c
u8* rumble_effect_find2(const char* name) {
    if (void* e = engine::find_named2(name, nullptr)) return static_cast<u8*>(e);
    return static_cast<u8*>(engine::find_named2("FFB_Default", nullptr));
}
}

// @gow2 000c9e9c
void rumble_named_play2(const char* name) { rumble_play_effect2(rumble_effect_find2(name)); }

// @gow2 000c9fd4
u32 rumble_named_hold2(const char* name) {
    const u32 mgr = addr_of(g_005786c4);
    const u32 player = mgr + 0xf0;
    if (!w32(mgr, 0x120)) {
        u8* e = rumble_effect_find2(name);
        rumble_player_set_param2(player, 100.0f, 0);
        rumble_player_start2(player, addr_of(e));
        rumble_player_release2(player);
    }
    rumble_player_update2(player);
    engine::pad_set_actuator(g_00822544, 0x14, *ptr<u8>(mgr + 0x11b));
    engine::pad_set_actuator(g_00822544, 0x15, *ptr<u8>(mgr + 0x11f));
    return w32(mgr, 0x120) != 0 ? 1u : 0u;
}

}
