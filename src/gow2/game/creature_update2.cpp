#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/engine/object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow1/render/view.h"
#include "gow1/game/actor.h"
#include "gow1/render/video.h"
#include "engine/game/watched_xform.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_00577500;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
}
namespace gowc::game {
gowc::f32 hv_take_hit2(gowc::f32 dmg, gowc::u8* hv, gowc::u32 r4, gowc::u32 attacker, gowc::s32 move, gowc::s32 cls,
                       gowc::u32 want, gowc::engine::Vec4 push, gowc::u32 team, gowc::u32 flags);   // 0xeeeac
}

namespace gowc::engine {
f32 obj_time_rate2(ObjHdr* o, s32 group);                            // 0x24be88
u32 level_find(u8* level, const char* name);                         // 0x2baed8
void c26_obj_play2(void* emitter, u32 sound);                        // 0x2a3f68
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::engine {
struct PhysActor;
struct Actor;
Vec4* actor_point(Vec4* out, Actor* a, Vec4 off, f32 t);                    // 0x68684
}
namespace gowc::foe { void phys_actor_follow_joint(engine::PhysActor* a); }   // 0x68504

namespace gowc::game {
engine::Vec4* creature_ride2(engine::Vec4* out, u8* c, engine::Vec4 v);      // 0x6eeb0
void actor_place_smooth2(f32 rate, u8* c, engine::Vec4 from, engine::Vec4 p, const engine::Mat4* X);   // 0x64b94
void creature_frame_done2(u8* c);                                            // 0x9d7e0
s32 creature_carried_move2(u8* c);                                           // 0x9da70
s32 creature_held_move2(u8* c);                                              // 0x3a2898
void hit_volumes_frame2(u8* hv);                                             // 0xef69c
u32 creature_body_test2(u8* c, engine::Vec4* p, u32 mask, s32 woken);       // 0x695e0
void move_events2(u8* m);                                // 0xea0ec
void player_box_update2(u8* c);                          // 0x9e2e4
void creature_health2(u8* c);                            // 0x9d328
void creature_take_hit2(f32 rate, u8* c);                // 0x9de08
void creature_move_step2(f32 rate, u8* c);               // 0x3a426c
void creature_frame_done2(u8* c);                        // 0x9d7e0
void creature_size_set2(u8* c);                          // 0x99760
void creature_land2(u8* c, f32 rate, u32 how);           // 0x99e68
void creature_drop_rope2(u8* c, u32 stand);              // 0xac2cc
void actor_untie2(u8* a);                                // 0x6226c
void shadow_set_ground2(u32 in, engine::Vec4 at, u8* extra, u8* actor);   // 0x1352a0
void actor_show_marker2(u8* a, u32 on, s32 which);       // 0x66874
s32 grid_column_of(const WatchedXform* w, engine::Vec4 p);   // 0xf27e8
s32 grid_row_of(const WatchedXform* w, engine::Vec4 p);      // 0xf28a0

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

void post_out(u8* c) {
    u8 msg[0x14] = {};
    at<be<u16>>(msg, 0) = 0x3f0;
    engine::message_post2(engine::obj_class_by_index(19), p8(u32(w(c, 4))), msg);
}

void nan_watch(u8* c, const char* where) {
    static const char* nw = std::getenv("GOWC_NANWATCH");
    static const char* cwn = std::getenv("GOWC_CRWATCH");
    static const u32 cw = [] { const char* e = std::getenv("GOWC_CRWATCH"); return e ? u32(std::strtoul(e, nullptr, 16)) : 0u; }();
    auto named = [&] {
        if (!cwn || cw || !*cwn) return false;
        const u32 in = u32(w(c, 4));
        const u32 d = in ? u32(w(p8(in), 0x1c)) : 0u;
        return d && std::strstr(ptr<const char>(d + 8), cwn) != nullptr;
    };
    if (((cw && u32(w(c, 4)) == cw) || named()) && std::strcmp(where, "entry") == 0) {
        static u32 who[16] = {}, cnt[16] = {};
        u32 slot = 0;
        while (slot < 15 && who[slot] && who[slot] != addr_of(c)) ++slot;
        who[slot] = addr_of(c);
        if (cnt[slot]++ % 60 == 0) {
            u8* nd = p8(u32(w(c, 4)));
            const u32 d = u32(w(nd, 0x1c));
            std::fprintf(stderr, "crwatch %08x [%s] pos %.1f %.1f %.1f node %.1f %.1f %.1f st168 %08x st16c %08x health %.1f\n", u32(w(c, 4)),
                         d ? ptr<const char>(d + 8) : "?",
                         f32(f(c, 0x80)), f32(f(c, 0x84)), f32(f(c, 0x88)), f32(f(nd, 0x50)), f32(f(nd, 0x54)), f32(f(nd, 0x58)),
                         u32(w(c, 0x168)), u32(w(c, 0x16c)), f32(f(c, 0x170)));
        }
    }
    static const f32 near_r = [] { const char* e = std::getenv("GOWC_NEARLOG"); return e ? f32(std::atof(e)) : 0.0f; }();
    if (near_r > 0.0f && std::strcmp(where, "entry") == 0 && u32(g_00577968) && u32(w(p8(u32(g_00577968)), 4)) &&
        u32(w(p8(u32(g_00577968)), 4)) != addr_of(c) && (u32(render::g_video.frame) % 60) == 0) {
        u8* h = p8(u32(w(p8(u32(g_00577968)), 4)));
        const f32 dx = f32(f(c, 0x80)) - f32(f(h, 0x80)), dy = f32(f(c, 0x84)) - f32(f(h, 0x84)),
                  dz = f32(f(c, 0x88)) - f32(f(h, 0x88));
        if (dx * dx + dy * dy + dz * dz < near_r * near_r) {
            u8* nd = p8(u32(w(c, 4)));
            const u32 d = u32(w(nd, 0x1c));
            const u32 mv = u32(w(c, 0x1c0)) ? u32(w(p8(u32(w(c, 0x1c0))), 0xb0)) : 0u;
            std::fprintf(stderr, "[near] %08x [%s] pos %.1f %.1f %.1f st168 %08x st16c %08x health %.1f move %08x/%02x size %.1f %.1f pt %.1f %.1f\n",
                         u32(w(c, 4)), d ? ptr<const char>(d + 8) : "?", f32(f(c, 0x80)), f32(f(c, 0x84)), f32(f(c, 0x88)),
                         u32(w(c, 0x168)), u32(w(c, 0x16c)), f32(f(c, 0x170)), mv,
                         mv ? u32(p8(u32(w(p8(mv), 0x6c)))[5]) : 0xffu, f32(f(c, 0x120)), f32(f(c, 0x124)),
                         f32(f(c, 0x130)), f32(f(c, 0x138)));
        }
    }
    const bool all = nw && std::strcmp(nw, "all") == 0;
    if (!nw || (!all && !(u32(w(c, 0x16c)) & 0x200000))) return;
    static u32 told[16] = {};
    bool fired = false;
    for (u32 t : told) fired = fired || t == addr_of(c);
    static char last[200] = "";
    u8* node = p8(u32(w(c, 4)));
    const f32 v[9] = {f(c, 0x80), f(c, 0x84), f(c, 0x88), f(c, 0xe0), f(c, 0xe4), f(c, 0xe8),
                      node ? f32(f(node, 0x50)) : 0.0f, node ? f32(f(node, 0x54)) : 0.0f, node ? f32(f(node, 0x58)) : 0.0f};
    bool bad = false;
    for (f32 x : v) bad = bad || !std::isfinite(x);
    if (!bad) {
        std::snprintf(last, sizeof last, "%s: pos %.1f %.1f %.1f vel %.1f %.1f %.1f node %.1f %.1f %.1f st %08x", where,
                      v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], u32(w(c, 0x168)));
        return;
    }
    if (fired) return;
    for (u32& t : told)
        if (!t) { t = addr_of(c); break; }
    std::fprintf(stderr, "nanwatch: inst %08x not finite after %s (pos %f %f %f vel %f %f %f node %f %f %f st %08x); last good %s\n",
                 u32(w(c, 4)), where, v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], u32(w(c, 0x168)), last);
}
}

// @gow2 00063e38
void actor_grid_mark2(u8* a, u32 wx) {
    if (!wx) return;
    auto* w = ptr<WatchedXform>(wx);
    auto* node = ptr<engine::WorldNode>(u32(at<be<u32>>(a, 4)));
    u8* m = reinterpret_cast<u8*>(node) + 0x20;
    if (s16(at<be<u16>>(node, 0x60)) != -1) {
        if (u64(at<be<u64>>(node, 0x68)) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
        m = reinterpret_cast<u8*>(node) + 0x70;
    }
    f32 px = f(m, 0x30), pw = f(m, 0x3c), pz = f(m, 0x38), py = f(m, 0x34);
    if (u32(at<be<u32>>(a, 0x168)) & 0x20) {
        const f32 h = engine::vcall<f32>(a, 24);
        pw = pw + 0.0f;
        py = h * 8.0f + py;
        px = px + 0.0f;
        pz = pz + 0.0f;
    }
    const f32 radius = engine::vcall<f32>(a, 25);
    const engine::Vec4 p{px, py, pz, pw};
    const s32 row = grid_row_of(w, p);
    const s32 col = grid_column_of(w, p);
    u8* wb = ptr<u8>(wx);
    auto mark = [wb](s32 cell) {
        const s32 word = cell / 32;
        be<u32>& t = at<be<u32>>(wb, 0x44 + 4 * word);
        t = u32(t) | (1u << (cell - word * 32));
    };
    if (u32(row) < 11 && col >= 0 && col < 11) mark(col + row * 11);
    const f32 r = radius * 16.0f;
    s32 base = col + row * 11 - 0x18;
    for (s32 dr = -2; dr <= 2; ++dr, base += 11) {
        s32 cell = base;
        s32 cc = col - 2;
        for (s32 dc = -2; dc <= 2; ++dc, ++cell, ++cc) {
            if ((dc | dr) == 0) continue;
            if (u32(row + dr) >= 11 || cc < 0 || cc >= 11) continue;
            const f32 fr = f32(cell / 11 - 5) * 32.0f;
            const f32 fc = f32(cell % 11 - 5) * 32.0f;
            const f32 dy = (fc * f32(f(wb, 0x28)) + fr * f32(f(wb, 8)) + f32(f(wb, 0x38))) - py;
            const f32 dx = (fc * f32(f(wb, 0x24)) + fr * f32(f(wb, 4)) + f32(f(wb, 0x34))) - px;
            const f32 dz = (fc * f32(f(wb, 0x2c)) + fr * f32(f(wb, 0xc)) + f32(f(wb, 0x3c))) - pz;
            if (dz * dz + dx * dx + dy * dy <= r * r) mark(cell);
        }
    }
}

// @gow2 00066e34
void actor_minigame_tick2(u8* a) {
    if (!(u32(w(a, 0x1d8)) != 0 && f32(f(a, 0x1dc)) > 0.0f)) {
        f(a, 0x1dc) = -1.0f;
    } else {
        const f32 t = f32(f(a, 0x1dc)) - f32(g_0056bafc[0]) * f32(g_0056baf0);
        f(a, 0x1dc) = t;
        if (t <= 0.0f && u32(g_00577968) != 0) {
            engine::ObjClass* cls = engine::obj_class_by_index(1);
            const u32 hin = u32(w(p8(u32(w(p8(u32(g_00577968)), 4))), 4));
            u8* lvl = engine::vcall<u8*>(cls, 20, hin);
            if (const u32 s = engine::level_find(p8(u32(w(lvl, 0x88))), "SND_MINIGAME_AVAILABLE"))
                engine::c26_obj_play2(p8(u32(w(a, 0x1a0))), s);
        }
    }
    if (u32(w(a, 0x1d8)) != 0 && u32(g_00577968) != 0 && (u32(g_00577658) & 0x10000)) actor_show_marker2(a, 0, 0);
}

// @gow2 000a33e0
char g_b196_sethp_name[32];   // PC: the "sethp" warp command, player2.cpp
f32 g_b196_sethp = -1.0f;
s32 creature_update2(u8* c, u32 arg) {
    nan_watch(c, "entry");
    // PC: GOWC_FOELOG: every creature with a brain but the hero, as GOWC_EN1LOG's "en1 at" lines
    if (static const bool fl = std::getenv("GOWC_FOELOG") != nullptr; fl && (u32(render::g_video.frame) % 120) < 3 &&
        u32(w(c, 0x3c8)) && !(u32(w(c, 0x16c)) & 0x200000u)) {
        auto* n = reinterpret_cast<engine::WorldNode*>(p8(w(c, 4)));
        u8* hv = p8(w(c, 0x1c0));
        std::fprintf(stderr, "en1 at %s %.0f %.0f %.0f hp %.0f f%u st %08x %08x mv %x tie %08x\n",
                     reinterpret_cast<const char*>(p8(w(p8(w(c, 4)), 0x1c) + 8)), f32(n->local.m[12]),
                     f32(n->local.m[13]), f32(n->local.m[14]), f32(f(c, 0x170)),
                     u32(render::g_video.frame) - u32(render::g_video.frame) % 120, u32(w(c, 0x168)), u32(w(c, 0x16c)),
                     p8(w(c, 0x3b0)) ? u32(*reinterpret_cast<be<u16>*>(p8(w(c, 0x3b0)) + 0xd0)) : 0u,
                     hv ? u32(w(hv, 0x4c)) : 0u);
    }
    // PC: the warp command "sethp <name> <hp>" writes that creature's health once
    if (g_b196_sethp >= 0.0f && u32(w(c, 0x3c8)) &&
        std::strcmp(reinterpret_cast<const char*>(p8(w(p8(w(c, 4)), 0x1c) + 8)), g_b196_sethp_name) == 0) {
        std::fprintf(stderr, "[sethp] %s hp %.0f -> %.0f marks", g_b196_sethp_name, f32(f(c, 0x170)), g_b196_sethp);
        if (u8* rec = p8(w(c, 8))) {
            const u32 r8 = w(rec, 8);
            u8* lst = (r8 ? rec + 8 + r8 : nullptr);
            const s32 n = lst ? s32(w(lst + 0x2c, 0) & 0xfff) : 0;
            for (s32 i = 0; i < n && i < 16; ++i) {
                const s32 lv = s32(w(lst + 0x2c, 0));
                u8* list = lv ? lst + 0x2c + u32(lv >> 12) : nullptr;
                const u32 m = list ? u32(w(list + u32(i) * 4, 0)) : 0u;
                u8* mk = m ? list + u32(i) * 4 + m : nullptr;
                if (mk) std::fprintf(stderr, " %.0f/%d", f32(f(mk, 0)), s32(s8(mk[4])));
            }
        }
        std::fprintf(stderr, "\n");
        f(c, 0x170) = g_b196_sethp;
        g_b196_sethp = -1.0f;
    }
    const u8* cf = reinterpret_cast<const u8*>(&g_combat_files);
    for (u8 i = 0; i < cf[0]; ++i) actor_grid_mark2(c, u32(*reinterpret_cast<const be<u32>*>(cf + 4 + 4 * i)));
    actor_minigame_tick2(c);
    nan_watch(c, "minigame tick");
    if (u32(w(c, 0x16c)) & 0x200000) {
        player_box_update2(c);
        if (u32(w(c, 0x16c)) & 0x10000000) {
            u8* hv = p8(u32(w(c, 0x1c0)));
            u8* head = hv + 0xa8;
            if (!(u32(w(p8(u32(w(hv, 0x30))), 0x168)) & 0x2000)) {
                for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) {
                    u8* m = p8(u32(w(n, 8)));
                    const u32 frame = u32(render::g_video.frame);
                    if (u32(w(m, 0x50)) != frame) {
                        w(m, 0x50) = frame;
                        move_events2(m);
                    }
                }
            }
            u32 fl = u32(w(p8(u32(w(hv, 0x44))), 0x5c)) & 0x600000u;
            for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) fl |= u32(w(p8(u32(w(n, 8))), 0x2b0)) & 0x600000u;
            if (fl == 0) {
                w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x4000u;
                u8* ac = engine::vcall<u8*>(c, 13);
                engine::anim_player_restart(ptr<engine::Obj>(u32(w(ac, 0x90))));
            }
        }
    } else {
        creature_size_set2(c);
    }
    nan_watch(c, "player box / size");
    if (u32(w(c, 0x168)) & 0x2000) return creature_held_move2(c);
    if (arg == 2) return creature_carried_move2(c);
    auto* in_hdr = ptr<engine::ObjHdr>(u32(w(c, 4)));
    if (arg == 4) {
        const f32 rate = engine::obj_time_rate2(in_hdr, 0);
        if (u32(w(c, 0x168)) & 0x400) creature_drop_rope2(c, 0);
        actor_untie2(c);
        if (!(u32(w(c, 0x168)) & 1)) creature_land2(c, rate, 2);
        const u32 h = w(c, 0x3cc);
        u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
        if (u32(w(e, 0)) == h) {
            if (auto* node = ptr<engine::WorldNode>(u32(w(e, 4)))) {
                u8* m = reinterpret_cast<u8*>(node) + 0x20;
                if (s16(at<be<u16>>(node, 0x60)) != -1) {
                    if (u64(at<be<u64>>(node, 0x68)) != u64(engine::g_xform_stamp))
                        engine::node_update_world(node, engine::g_xform_stamp);
                    m = reinterpret_cast<u8*>(node) + 0x70;
                }
                u8 mat[0x40];
                for (u32 i = 0; i < 0x40; i += 4) w(mat, i) = u32(w(m, i));
                u8* in = p8(u32(w(c, 4)));
                for (u32 i = 0; i < 0x40; i += 4) w(in, 0x20 + i) = u32(w(mat, i));
                const u64 stamp = u64(engine::g_xform_stamp) + 1;
                engine::g_xform_stamp = stamp;
                at<be<u64>>(in, 0x68) = s16(at<be<u16>>(in, 0x60)) == -1 ? stamp : 0u;
                for (u32 i = 0; i < 0x40; i += 4) w(c, 0x50 + i) = u32(w(mat, i));
            }
        }
        creature_health2(c);
        creature_frame_done2(c);
        at<be<u16>>(p8(u32(w(c, 0x3b0))), 0xd0) = 0xffff;
        return 0;
    }
    if (u32(w(c, 0x16c)) & 0x8000) {
        u8* mi = c + 0x370;
        w(mi, 0x38) = u32(w(mi, 0x38)) & 0xfffe1200u;
        const f32 x = -f32(f(c, 0x70)), y = -f32(f(c, 0x74)), z = -f32(f(c, 0x78));
        w(mi, 0xc) = 0u;
        f(mi, 0) = x, f(mi, 4) = y, f(mi, 8) = z;
        f(c, 0x390) = x;
        w(c, 0x39c) = 0u;
        f(c, 0x394) = y, f(c, 0x398) = z;
    }
    creature_health2(c);
    nan_watch(c, "health");
    creature_take_hit2(engine::obj_time_rate2(in_hdr, 0), c);
    nan_watch(c, "take hit");
    creature_move_step2(engine::obj_time_rate2(in_hdr, 0), c);
    nan_watch(c, "move step");
    if (u32(g_00576758) == 0) {
        const f32 turn = f32(f(c, 0x180));
        const f32 r = turn * engine::obj_time_rate2(in_hdr, 0);
        if (r != 0.0f) engine::vcall<void>(c, 10, -r);
    }
    nan_watch(c, "turn");
    bool hit;
    if (u32(g_00577500) != 0) {
        hit = true;
    } else {
        hit = (u32(w(c, 0x168)) & 8) && f32(f(c, 0x33c)) >= 8.0f;
    }
    if (hit) {
        if (static const bool hl = std::getenv("GOWC_HITLOG") != nullptr; hl)   // PC: why the kill
            std::fprintf(stderr, "[hit] kill c %08x: 577500 %u st %08x fall %.2f hp %.1f\n", addr_of(c), u32(g_00577500),
                         u32(w(c, 0x168)), f32(f(c, 0x33c)), f32(f(c, 0x170)));
        if (!(u32(w(c, 0x168)) & 0x400)) {
            hv_take_hit2(f32(f(c, 0x174)) * 100.0f, p8(u32(w(c, 0x1c0))), 0, 0, -1, -1, 0,
                        engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f}, 0, 0xe);
            w(c, 0x16c) = u32(w(c, 0x16c)) | 0x10000u;
        }
        g_00577500 = 0u;
    }
    if ((u32(w(c, 0x364)) & 0x10000) || !(f32(f(c, 0x170)) <= 0.0f)) {
        w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x18000u;
    } else {
        const u32 st = w(c, 0x168);
        if (st & 0x380) {
            w(c, 0x16c) = u32(w(c, 0x16c)) | 0x8000u;
            post_out(c);
        } else if ((st & 1) || (st & 2)) {
            post_out(c);
        } else {
            if (st & 0x400) {
                for (u32 i = 0; i < 0x10; i += 4) f(c, 0xe0 + i) = 0.0f;
            } else if (st & 0x30) {
                for (u32 i = 0; i < 0x10; i += 4) f(c, 0xe0 + i) = f32(f(c, 0x240 + i)) * 32.0f;
            }
            w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x800u;
            creature_land2(c, engine::obj_time_rate2(in_hdr, 0), 2);
            creature_drop_rope2(c, 0);
            actor_untie2(c);
            w(c, 0x16c) = u32(w(c, 0x16c)) | 0x8000u;
        }
    }
    nan_watch(c, "alive / out");
    if (u8* b = p8(u32(w(c, 0x3c8))); b && (u32(w(c, 0x36c)) & 0x400000)) engine::vcall<void>(b, 4, c);
    nan_watch(c, "brain slot 4");
    if (u8* s = p8(u32(w(c, 0x1ac))); s && (u16(at<be<u16>>(s, 4)) & 4)) {
        const f32 h = engine::vcall<f32>(c, 24) * 0.5f * 16.0f;
        const engine::Vec4 pt{f32(f(c, 0x60)) * h + f32(f(c, 0x80)), h * f32(f(c, 0x64)) + f32(f(c, 0x84)),
                              h * f32(f(c, 0x68)) + f32(f(c, 0x88)), h * f32(f(c, 0x6c)) + f32(f(c, 0x8c))};
        shadow_set_ground2(u32(w(c, 4)), pt, p8(u32(w(c, 0x3c4))), c);
    }
    nan_watch(c, "shadow");
    return 0;
}

}

namespace gowc::game {
void actor_sleep_tree2(u8* a);   // 0x65c4c
void actor_wake_tree2(u8* a);    // 0x65eac

// @gow2 003a0d90
u32 phys_actor_ret0_7_2(u8*) { return 0; }
// @gow2 003a0d9c
void phys_actor_nop_9_2(u8*) {}
// @gow2 003a0da0
void phys_actor_nop_17_2(u8*) {}
// @gow2 003a0da4
void phys_actor_nop_18_2(u8*) {}
// @gow2 003a0dac
u32 phys_actor_ret0_20_2(u8*) { return 0; }
// @gow2 003a0dec
f32 phys_actor_zero_26_2(u8*) { return 0.0f; }
// @gow2 003a0df4
f32 phys_actor_one_27_2(u8*) { return 1.0f; }
// @gow2 003a0d98
void phys_actor_none_a2(u8*) {}
// @gow2 003a0da8
void phys_actor_none_b2(u8*) {}
// @gow2 003a0dfc
u32 phys_actor_ret0_a2(u8*) { return 0; }
// @gow2 003a0e04
u32 phys_actor_ret0_b2(u8*) { return 0; }
// @gow2 003a0e0c
u32 phys_actor_ret0_c2(u8*) { return 0; }
// @gow2 003a0e14
u32 phys_actor_ret0_d2(u8*) { return 0; }
// @gow2 003a0e1c
u32 phys_actor_ret0_e2(u8*) { return 0; }
// @gow2 003a0e24
u32 phys_actor_ret0_f2(u8*) { return 0; }
// @gow2 003a0e2c
u32 phys_actor_ret0_g2(u8*) { return 0; }
// @gow2 003a0e34
u32 phys_actor_ret0_h2(u8*) { return 0; }
// @gow2 003a2328
f32 creature_308_over2(u8* c, f32 v) { return f32(f(c, 0x308)) / v; }
// @gow2 003a2530
f32 creature_radius2(u8* c) { return f(p8(u32(w(c, 0x3ac))), 0x24); }
// @gow2 003a253c
f32 creature_tmpl_28_2(u8* c) { return f(p8(u32(w(c, 0x3ac))), 0x28); }
// @gow2 003a250c
u32 creature_tmpl_rel2(u8* c) {
    const u32 t = w(c, 0x3ac);
    const u32 rel = *ptr<be<u32>>(t);
    return rel ? u32(rel + t) : 0u;
}
// @gow2 003a0db4
s32 phys_actor_can_act2(u8* c) {
    const u32 st = w(c, 0x168);
    if ((st & 0x30) || (st & 0x400)) return 0;
    return s32(((st >> 13) & 1) ^ 1);
}
// @gow2 0009a558
void creature_sleep2(u8* c) {
    w(c, 0x16c) = u32(w(c, 0x16c)) | 0x20000u;
    actor_sleep_tree2(c);
}
// @gow2 0009a51c
void creature_wake2(u8* c) {
    w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x20000u;
    actor_wake_tree2(c);
}
}

extern "C" {
extern gowc::u8 g_00577ac4[0x48];
}
namespace gowc::engine {
void model_update(Model* m, u64 stamp);                      // 0x25881c
Mat4* model_joint_world(Mat4* out, Model* m, s32 joint);     // 0x258024
}

namespace gowc::game {
namespace {
void box_set(u8* c, f32 width, f32 height, f32 cx, f32 cy, f32 cz, f32 top) {
    f(c, 0x120) = width;
    f(c, 0x124) = height;
    f(c, 0x128) = width;
    f(c, 0x12c) = 0.0f;
    f(c, 0x130) = cx;
    f(c, 0x13c) = 0.0f;
    f(c, 0x138) = cz;
    f(c, 0x134) = cy;
    f(c, 0x140) = f32(f(c, 0x124)) - cy;
    f(c, 0x144) = top;
}
void box_push_reset(u8* c) {
    w(c, 0x158) = 0u;
    f(c, 0x150) = 0.1f;
    f(c, 0x154) = 1.111f;
    w(c, 0x16c) = u32(w(c, 0x16c)) | 0x100000u;
}
void joint_offset(u8* c, f32 jx, f32 jz, f32 k, f32* a, f32* b) {
    u8* m = c + 0x50;
    const f32 dx = (jx - f32(f(m, 0x30))) * k, dz = (jz - f32(f(m, 0x38))) * k;
    *a = dz * f32(f(m, 8)) + (dx * f32(f(m, 0)) + f32(f(m, 4)) * 0.0f);
    *b = dz * f32(f(m, 0x28)) + (dx * f32(f(m, 0x20)) + f32(f(m, 0x24)) * 0.0f);
}
}

// @gow2 0009e2e4
void player_box_update2(u8* c) {
    u8* g = g_00577ac4;
    u8* t = p8(u32(w(c, 0x3ac)));
    u8* hv = p8(u32(w(c, 0x1c0)));
    u8* head = hv + 0xa8;
    const f32 scale = f(c, 0x160);
    const f32 top = scale * (f32(f(t, 0x34)) * 16.0f);
    const f32 height = scale * (f32(f(t, 0x28)) * 16.0f);
    const f32 cy = scale * (f32(f(t, 0x30)) * 16.0f);
    f32 radius = f(t, 0x24);
    bool free_moves = false, held = false;
    if (p8(u32(w(head, 0))) != head) {
        u32 b = 8;
        for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) b &= p8(u32(w(p8(u32(w(n, 8))), 0x6c)))[4];
        free_moves = b == 0;
        if (free_moves) {
            if (!(u32(w(p8(u32(w(hv, 0x30))), 0x168)) & 0x2000)) {
                for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) {
                    u8* m = p8(u32(w(n, 8)));
                    const u32 frame = u32(render::g_video.frame);
                    if (u32(w(m, 0x50)) != frame) {
                        w(m, 0x50) = frame;
                        move_events2(m);
                    }
                }
            }
            u32 fl = u32(w(p8(u32(w(hv, 0x44))), 0x5c)) & 0x600000u;
            for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) fl |= u32(w(p8(u32(w(n, 8))), 0x2b0)) & 0x600000u;
            held = fl != 0;
        }
    }
    hv = p8(u32(w(c, 0x1c0)));
    const u32 st = w(c, 0x168);
    const bool standing = (st & 1) ? true : ((st >> 1) & 1) != 0;
    auto* model = ptr<engine::Model>(u32(w(p8(u32(w(c, 4))), 0xfc)));
    const s32 joint = s16(at<be<u16>>(c, 0x27c));
    u8* cur = p8(u32(w(hv, 0xb0)));
    if (!(cur && (p8(u32(w(cur, 0x6c)))[4] & 0x10))) {
        radius = scale * (radius * 16.0f);
        if (held) {
            if (u64(at<be<u64>>(model, 0x40)) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
            u8* jm = p8(u32(w(model, 0x54)) + u32(joint) * 0x40);
            f32 a, b;
            joint_offset(c, f(jm, 0x30), f(jm, 0x38), 1.0f, &a, &b);
            const f32 big = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
            f32 v = big + 6.4f;
            const f32 lim = height * 0.5f;
            if (!(v < lim)) v = lim;
            if (v > radius) radius = v;
            box_set(c, radius + radius, height, 0.0f, cy, 0.0f, top);
            w(g, 0x44) = 0u;
            w(g, 0x40) = 1u;
            return;
        }
        bool joint_box;
        if (standing && !(u32(w(c, 0x16c)) & 4)) {
            joint_box = !(u32(w(c, 0x364)) & 0x4000);
        } else {
            const u32 s3 = w(c, 0x364);
            joint_box = (st & 0x104c) && free_moves && !(s3 & 0x2000) && !(s3 & 0x78) && !(s3 & 0x4000);
        }
        if (joint_box) {
            f32 jx, jz;
            if (u64(at<be<u64>>(model, 0x40)) == u64(engine::g_xform_stamp)) {
                u8* jm = p8(u32(w(model, 0x54)) + u32(joint) * 0x40);
                jx = f(jm, 0x30), jz = f(jm, 0x38);
            } else {
                engine::Mat4 jw;
                engine::model_joint_world(&jw, model, joint);
                jx = jw.m[12], jz = jw.m[14];
            }
            f32 a, b;
            joint_offset(c, jx, jz, 0.5f, &a, &b);
            const f32 big = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
            f32 v = big + 6.4f;
            const f32 lim = height * 0.5f;
            if (!(v < lim)) v = lim;
            if (v > radius) radius = v;
            box_set(c, radius + radius, height, a, cy, b, top);
            if (u32(w(g, 0x40)) == 0) box_push_reset(c);
            w(g, 0x40) = 1u;
            w(g, 0x44) = 0u;
            return;
        }
    }
    if (!(st & 0x380)) {
        bool plain = true;
        if (st & 0x104c) {
            if (s32(u32(w(g, 0x44))) <= 4) {
                w(g, 0x44) = u32(w(g, 0x44)) + 1;
                plain = false;
            }
        }
        if (plain) {
            const f32 r16 = f32(f(t, 0x24)) * 16.0f;
            box_set(c, scale * (r16 + r16), height, 0.0f, cy, 0.0f, top);
        }
    }
    if (u32(w(g, 0x40)) != 0 && !held && !(u32(w(c, 0x168)) & 0x8000)) box_push_reset(c);
    w(g, 0x40) = 0u;
    if (standing || !(u32(w(c, 0x168)) & 0x104c)) w(g, 0x44) = 0u;
}

// @gow2 0009da70
s32 creature_carried_move2(u8* c) {
    using engine::Vec4;
    Vec4 ridden;
    creature_ride2(&ridden, c, Vec4{0.0f, 0.0f, 0.0f, 0.0f});
    const Vec4 from = *reinterpret_cast<const Vec4*>(c + 0x80);
    auto* inh = reinterpret_cast<engine::ObjHdr*>(p8(w(c, 4)));
    const f32 t = engine::obj_time_rate2(inh, 0);
    Vec4 pt;
    engine::actor_point(&pt, reinterpret_cast<engine::Actor*>(c), Vec4{0.0f, 0.0f, 0.0f, 0.0f}, t);
    const engine::Mat4 X = *reinterpret_cast<const engine::Mat4*>(c + 0x50);
    actor_place_smooth2(engine::obj_time_rate2(inh, 0), c, from, pt, &X);
    foe::phys_actor_follow_joint(reinterpret_cast<engine::PhysActor*>(c));
    s32 r = 0;
    nan_watch(c, "carried: placed");
    if (u8* o = p8(w(c, 0x3c8))) r = engine::vcall<s32>(o, 5, c);
    creature_frame_done2(c);
    nan_watch(c, "carried: done");
    return r;
}

// @gow2 003a2898
s32 creature_held_move2(u8* c) {
    using engine::Mat4;
    using engine::Vec4;
    const u32 h = w(c, 0x1b4);
    u32 ha = 0;
    if (!(h & 0xe0000000u)) {
        u8* e = p8(u32(g_00577518) + (h & 0x1ff) * 12 + 8);
        if (u32(w(e, 0)) == h) ha = w(e, 8);
    }
    if (ha) {
        u8* holder = p8(ha);
        u8* hb = engine::vcall<u8*>(holder, 13);
        u8* cb = engine::vcall<u8*>(c, 13);
        u8* cin = p8(w(c, 4));
        const s32 ja = s16(at<be<u16>>(hb, 0xea));
        auto* hm = ptr<engine::Model>(u32(w(p8(w(holder, 4)), 0xfc)));
        const s32 jb = s16(at<be<u16>>(cb, 0xea));
        if (u64(hm->stamp) != u64(engine::g_xform_stamp)) engine::model_update(hm, engine::g_xform_stamp);
        Mat4 m1 = hm->world_joints.get()[ja];
        Mat4 m2 = ptr<engine::Model>(u32(w(cin, 0xfc)))->local_joints.get()[jb];
        const f32 sc = f(c, 0x160);
        const f32 k = f(cb, 0xf0);
        m2.m[12] = sc * f32(m2.m[12]) * k;
        m2.m[13] = sc * f32(m2.m[13]) * k;
        m2.m[14] = sc * f32(m2.m[14]) * k;
        m2.m[15] = 1.0f;
        Mat4 t;
        engine::mat4_orthonormalize(&t, &m1);
        m1 = t;
        Mat4 inv;
        render::mat4_inverse_affine(&inv, &m2);
        Mat4 r;
        render::mat4_mul(&r, &inv, &m1);
        if (u8* hv = p8(w(c, 0x1c0))) {
            const Vec4 p = *reinterpret_cast<const Vec4*>(&r.m[12]);
            Vec4 v = p;
            Vec4 d{0.0f, 0.0f, 0.0f, 0.0f};
            if (creature_body_test2(c, &v, 0x28000000u, 0)) {
                d = Vec4{f32(v.x) - f32(p.x), f32(v.y) - f32(p.y), f32(v.z) - f32(p.z), f32(v.w) - f32(p.w)};
                *reinterpret_cast<Vec4*>(&r.m[12]) = v;
            }
            *reinterpret_cast<Vec4*>(p8(w(c, 0x1c0)) + 0x10) = d;
            (void)hv;
        }
        Mat4 o;
        engine::mat4_orthonormalize(&o, &r);
        r = o;
        for (u32 i = 0; i < 4; i++)
            r.m[12 + i] = f32(o.m[12 + i]) + (((f32(f(c, 0x60 + 4 * i)) * f32(f(c, 0x134)) +
                                                f32(f(c, 0x50 + 4 * i)) * f32(f(c, 0x130))) +
                                               f32(f(c, 0x70 + 4 * i)) * f32(f(c, 0x138))) +
                                              f32(f(c, 0x80 + 4 * i)) * f32(f(c, 0x13c)));
        engine::actor_set_xform(reinterpret_cast<engine::Actor*>(c), &r);
        const Vec4 pos = *reinterpret_cast<const Vec4*>(&r.m[12]);
        const Mat4 X = r;
        const f32 rate = engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(c, 4))), 0);
        actor_place_smooth2(rate, c, pos, pos, &X);
        if (const u32 sh = w(c, 0x1ac)) {
            if (u16(at<be<u16>>(p8(sh), 4)) & 4) {
                const f32 lift = engine::vcall<f32>(c, 24) * 0.5f * 16.0f;
                const Vec4 a{lift * f32(f(holder, 0x60)) + f32(f(holder, 0x80)), lift * f32(f(holder, 0x64)) + f32(f(holder, 0x84)),
                             lift * f32(f(holder, 0x68)) + f32(f(holder, 0x88)), lift * f32(f(holder, 0x6c)) + f32(f(holder, 0x8c))};
                shadow_set_ground2(w(c, 4), a, p8(w(c, 0x3c4)), c);
            }
        }
    }
    hit_volumes_frame2(p8(w(c, 0x1c0)));
    return 0;
}

}
