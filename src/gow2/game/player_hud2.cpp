#include <climits>
#include <cmath>

#include "gow1/engine/object.h"

extern "C" {
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_00576770;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::s32> g_0058d770;
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::u8 g_00577c30[0x278];
}
namespace gowc::platform { void trophy_unlock(s32 id); }   // 0x148340

namespace gowc::game {
void game_prompts_redraw2(u32 g);                                          // 0x31bc0
void game_hit_counter2(u8* g, u32 mode, s32 value, s32 amount, s32 msg);   // 0x31c20
void game_set_prompt2(void* gv, u32 hash);                                 // 0x2fdd4
void hero_hud_sync2(u8* p);                                                // 0x89168
s32 hero_all_upgraded2(u32 p);                                             // 0x89d8c
u8 hero_item_byte2(u32 item);                                              // 0x89a50
u8* screen_obj2();                                                         // 0x11f528

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* H() { return g_005775b8; }
u8* gbl() { return p8(u32(g_00576790)); }
u8* game() { return p8(u32(g_005761f4)); }
void redraw(u8* g) { game_prompts_redraw2(addr_of(g)); }

u32 rel12(u32 a) {
    const u32 off = *ptr<be<u32>>(a);
    return off ? u32(s32(off) >> 12) + a : 0u;
}

s32 trunc_s32(f32 v) {
    if (v != v) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    if (v < -2147483648.0f) return INT32_MIN;
    return s32(v);
}

void set_value(u32 off, s32 v, u32 ev) {
    u8* g = game();
    if (s32(w(g, off)) == v) return;
    w(g, off) = u32(v);
    w(g, ev) = 2u;
    redraw(g);
}

void meter_bar_hide(u8* g) {
    w(g, 0x308) = 0u;
    w(g, 0x1ff0) = 0u;
    redraw(g);
    w(g, 0x1ff8) = 0u;
    w(g, 0x1ff4) = 0u;
}
}

// @gow2 000b3e38
void hud_slot_set2(u32 slot, s32 v) { w(g_00577c30, 0x7c + 4 * slot) = u32(v); }

// @gow2 0008a308
s32 hero_hud_changed2(u8*) { return s32(u32(w(H(), 0xa0)) & 0x20u); }

// @gow2 0008a270
s32 magic_affordable2(u8* p, f32 cost) {
    const u32 row = rel12(addr_of(gbl()) + 0xc4) + u32(s32(s16(u16(g_005434a0))) * 0x38);
    if (cost * f32(*ptr<be<f32>>(row + 8)) <= f32(f(H(), 0x60))) return 1;
    if (u32(g_00576770) == 0) return 0;
    return ((u32(w(p8(u32(w(p, 4))), 0x168)) >> 14) & 1) ^ 1;
}

// @gow2 000904ec
s32 magic_ready2(u8* p, be<u32>* ready) {
    *ready = 0u;
    const u32 m = H()[0x93];
    auto in_4000 = [] { return (u32(w(p8(u32(w(p8(u32(w(H(), 0x3b0))), 4))), 0x168)) & 0x4000u) != 0; };
    auto cost3 = [&]() -> f32 {
        if (in_4000()) return f(gbl(), 0x118);
        return *ptr<be<f32>>(rel12(addr_of(gbl()) + 0x114) + u32(hero_item_byte2(3)) * 0xb8);
    };
    auto yes = [&] {
        *ready = 1u;
        return 1;
    };
    if ((u32(w(p8(u32(w(p, 4))), 0x168)) & 0x4000u) && m == 3 && (u32(w(screen_obj2(), 0x68c)) & 0x400u)) {
        const s32 r = magic_affordable2(p, cost3());
        *ready = u32(r);
        return r;
    }
    const u32 st = w(p8(u32(w(p, 4))), 0x168);
    if (!(st & 1) && !(st & 2) && !(st & 0x104c)) return 0;
    switch (m) {
    case 1: {
        const u32 i = hero_item_byte2(1);
        return magic_affordable2(p, *ptr<be<f32>>(rel12(addr_of(gbl()) + 0x110) + i * 0x60 + 0xc)) ? yes() : 0;
    }
    case 2: {
        const u32 i = hero_item_byte2(2);
        const u32 e = rel12(addr_of(gbl()) + 0xf4) + i * 0x5c;
        if (!magic_affordable2(p, *ptr<be<f32>>(e + 4))) return 0;
        return s32(s8(*ptr<u8>(e))) > s32(g_0058d770) ? yes() : 0;
    }
    case 3:
        return magic_affordable2(p, cost3()) ? yes() : 0;
    case 6: {
        const u32 i = hero_item_byte2(6);
        return magic_affordable2(p, *ptr<be<f32>>(rel12(addr_of(gbl()) + 0xf0) + i * 0x68)) ? yes() : 0;
    }
    case 16:
        return magic_affordable2(p, 0.01f) ? yes() : 0;
    default:
        return yes();
    }
}

// @gow2 0010dca0
s32 table_level2(u8* t, s32 v, be<s32>* pct) {
    const s32 n = s32(u32(w(t, 0x3c)) & 0xfff);
    const u32 base = rel12(addr_of(t) + 0x3c);
    auto thr = [base](s32 i) { return s32(s16(*ptr<be<u16>>(base + u32(i) * 0x24))); };
    for (s32 i = 0; i < n; ++i) {
        if (thr(i) <= v) continue;
        if (!pct) return i - 1;
        *pct = 0;
        if (i <= 0) return i - 1;
        *pct = (v - thr(i - 1)) * 100 / (thr(i) - thr(i - 1));
        return i - 1;
    }
    if (pct) *pct = 0;
    return n - 1;
}

// @gow2 0003c3b8
void game_hud_off2(u8* g, u32 all) {
    if (all) {
        if (u32(w(g, 0x1ff8)) == 0 && u32(w(g, 0x1ff0)) != 0) meter_bar_hide(g);
        if (u32(w(g, 0x424)) != 0) {
            const u32 v = w(g, 0x38);
            w(g, 0x424) = 0u;
            w(g, 0x348) = 0u;
            w(g, 0x38) = v;
            redraw(g);
        }
        game_hit_counter2(g, 0, 0, 0, 0);
        if (u32(w(g, 0x2014)) != 0 || u32(w(g, 0x44)) != 0 || u32(w(g, 0x48)) != 0) {
            w(g, 0x2014) = 0u;
            w(g, 0x358) = 0u;
            w(g, 0x44) = 0u;
            w(g, 0x48) = 0u;
            redraw(g);
        }
    }
    game_set_prompt2(g, 0);
    w(g, 0x344) = 0u;
    redraw(g);
    for (u32 i = 0; i < 6; ++i) {
        const u32 v = w(g, 0x20 + 4 * i);
        if (u32(w(g, 0x1ffc + 4 * i)) != 0) {
            w(g, 0x32c + 4 * i) = 0u;
            w(g, 0x1ffc + 4 * i) = 0u;
            redraw(g);
        }
        w(g, 0x20 + 4 * i) = v;
    }
}

// @gow2 000908cc
void player_hud2(u8* p) {
    u8* g = game();
    if (s32(w(g, 0x304)) != -1) return;
    if (u32(w(g, 0x1fe8)) != 2) return;
    u8* c = p8(u32(w(p, 4)));
    const f32 health = f(c, 0x170);
    if (u32(g_00576758) != 0 || (u32(w(H(), 0xa0)) & 8) || health <= 0.0f) {
        game_hud_off2(g, 1);
        return;
    }
    const f32 health_top = f(c, 0x174);
    const f32 magic = f(H(), 0x60);
    const f32 magic_top = f32(s16(*ptr<be<u16>>(rel12(addr_of(gbl()) + 4) + u32(H()[0x87]) * 2)));
    const f32 rage = f(H(), 0x64);
    const f32 rage_top = f32(s16(*ptr<be<u16>>(rel12(addr_of(gbl()) + 8) + u32(H()[0x88]) * 2)));
    const u32 orbs = w(H(), 0x70);

    bool quiet = true;
    {
        u8* head = p8(u32(w(c, 0x1c0)) + 0xa8);
        u32 bits = 8;
        for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0))))
            bits &= p8(u32(w(p8(u32(w(n, 8))), 0x6c)))[4];
        if (p8(u32(w(head, 0))) != head) quiet = bits != 0;
    }
    const bool same = quiet && f32(f(H(), 0x6c)) == 0.0f && !(u32(w(H(), 0xa0)) & 0x20) &&
                      s32(H()[0x93]) == s32(w(H(), 0x4b4)) && health == f32(f(H(), 0x4b8)) &&
                      health_top == f32(f(H(), 0x4bc)) && magic == f32(f(H(), 0x4c0)) &&
                      magic_top == f32(f(H(), 0x4c4)) && rage == f32(f(H(), 0x4c8)) &&
                      rage_top == f32(f(H(), 0x4cc)) && s32(orbs) == s32(w(H(), 0x4d0));
    if (!same) {
        w(H(), 0x4b4) = u32(H()[0x93]);
        f(H(), 0x4bc) = health_top;
        f(H(), 0x4c4) = magic_top;
        f(H(), 0x4cc) = rage_top;
        f(H(), 0x4b8) = health;
        f(H(), 0x4c0) = magic;
        f(H(), 0x4c8) = rage;
        w(H(), 0x4d0) = orbs;
        f(p, 0x180) = f(gbl(), 0x20);
        w(H(), 0xa0) = u32(w(H(), 0xa0)) | 0x20u;
    } else if (u32(w(game(), 0x1ff0)) == 0) {
        f(p, 0x180) = 0.0f;
    } else if (const f32 t = f(p, 0x180); t > 0.0f) {
        const f32 left = t - f32(g_0056bafc[0]) * f32(g_0056baf0);
        f(p, 0x180) = left;
        if (left <= 0.0f && u32(w(game(), 0x1ff0)) != 0) meter_bar_hide(game());
    }

    bool raised = false;
    if (u32(w(H(), 0xa0)) & 0x40) {
        g = game();
        if (hero_hud_changed2(p) && u32(w(g, 0x1ff0)) == 0 && u32(w(g, 0x1fa4)) == 0) {
            w(g, 0x1ff0) = 1u;
            w(g, 0x308) = 1u;
            raised = true;
            redraw(g);
            w(g, 0x1ff8) = 0u;
            w(g, 0x1ff4) = 0u;
        }
    } else if (u32(w(game(), 0x1ff0)) != 0) {
        meter_bar_hide(game());
    }
    w(H(), 0xa0) = u32(w(H(), 0xa0)) & ~0x20u;

    set_value(0x14, trunc_s32(health), 0x30c);
    set_value(0x18, trunc_s32(magic), 0x310);
    set_value(0x1c, trunc_s32(rage), 0x314);
    set_value(0x234, s32(orbs), 0x318);
    g = game();
    const u32 lit = f32(f(H(), 0x6c)) != 0.0f ? 1u : 0u;
    if (u32(w(g, 0x1ff4)) != lit) {
        w(g, 0x310) = lit;
        w(g, 0x1ff4) = lit;
        redraw(g);
    }

    const s32 rage_now = trunc_s32(f(H(), 0x68));
    u8* row = p8(rel12(addr_of(gbl()) + 0xbc) + u32(H()[0x8a]) * 0x50);
    be<s32> pct;
    pct = 0;
    const s32 level = table_level2(row, trunc_s32(f(p, 0x28)), &pct);
    if (level >= 0) {
        const s32 n = s32(u32(w(row, 0x3c)) & 0xfff);
        if (n > 1) pct = (level * 100 + s32(pct)) / (n - 1);
    }
    g = game();
    u32 show, icon, maxed = 0;
    const bool menu = u32(w(g, 0x1fa0)) != 0 || u32(w(g, 0x1f9c)) != 0;
    if (u32(w(H(), 0xa0)) & 0x200) {
        show = menu ? 0u : 1u;
        maxed = 1;
        icon = f32(f(row, 0x24)) > f32(rage_now) ? 2u : 0u;
    } else {
        show = 0;
        if (!menu && u32(w(g, 0x1ff0)) != 0 && rage_now > 0 && (u32(w(H(), 0x54)) & 0x200)) show = 1;
        icon = f32(f(row, 0x24)) > f32(rage_now) ? 1u : 0u;
    }
    if (u32(w(g, 0x424)) != show || s32(w(g, 0x38)) != rage_now) {
        w(g, 0x38) = u32(rage_now);
        w(g, 0x424) = show;
        w(g, 0x348) = show;
        redraw(g);
    }
    g = game();
    if (u32(w(g, 0x428)) != icon) {
        w(g, 0x428) = icon;
        w(g, 0x34c) = icon;
        redraw(g);
    }
    g = game();
    if (u32(w(g, 0x42c)) != maxed) {
        w(g, 0x42c) = maxed;
        w(g, 0x350) = maxed;
        redraw(g);
    }
    g = game();
    if (!(u32(w(g, 0x430)) == 2 && s32(w(g, 0x3c)) == level + 1 && s32(w(g, 0x40)) == s32(pct))) {
        w(g, 0x3c) = u32(level + 1);
        w(g, 0x40) = u32(s32(pct));
        w(g, 0x430) = 2u;
        w(g, 0x354) = 2u;
        redraw(g);
    }

    s32 pick = 0;
    if (const u32 m = H()[0x93]; m != 0) {
        pick = s32(m + 2);
        be<u32> ready;
        magic_ready2(p, &ready);
        pick = pick * 2 - (u32(ready) != 0 ? 1 : 0);
    }
    g = game();
    if (raised || s32(w(g, 0x1fe4)) != pick) {
        w(g, 0x320) = u32(pick);
        w(g, 0x1fe4) = u32(pick);
        redraw(g);
    }
    g = game();
    if (u32(w(g, 0x1ff0)) != 0) {
        const u32 a0 = w(H(), 0xa0);
        const u32 on = ((a0 & 0x7c00u) != 0) != ((a0 & 0x8000u) != 0) ? 1u : 0u;
        if (u32(w(H(), 0x4d4)) != on) {
            w(H(), 0x4d4) = on;
            w(g, 0x328) = on;
            redraw(g);
        }
    }
    if (const f32 t = f(p, 0x14); t > 0.0f) {
        const f32 left = t - f32(g_0056baec);
        f(p, 0x14) = left;
        if (left <= 0.0f) hud_slot_set2(3, 0);
    }
    hero_hud_sync2(p);
    if (hero_all_upgraded2(addr_of(p))) platform::trophy_unlock(0x1d);
}

}
