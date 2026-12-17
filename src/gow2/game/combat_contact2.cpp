#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>

#include "gow1/engine/collision.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "gow2/engine/coll2.h"
#include "platform/harness/harness.h"

namespace {
// PC: runtime variable form of GOWC_PLAYER_DMG (in percent, as GOW1's: 100 = normal
gowc::harness::Var g_var_player_dmg("player_dmg", "GOWC_PLAYER_DMG", "player hit damage scale in percent (100 = normal)", 100);
const bool g_var_player_dmg_env = [] {
    if (const char* s = std::getenv("GOWC_PLAYER_DMG"); s && *s) {
        const double v = std::atof(s) * 100.0;
        if (std::isfinite(v) && v >= -2147483647.0 && v <= 2147483647.0)
            g_var_player_dmg.set(int(std::lround(v)));
        else
            g_var_player_dmg.set(100);
    }
    return true;
}();
}

#ifdef _WIN32
extern "C" __declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long, unsigned long, void**, unsigned long*);
#else
#include <execinfo.h>
static inline unsigned short RtlCaptureStackBackTrace(unsigned long, unsigned long max_n, void** bt, unsigned long*) {
    int n = ::backtrace(bt, int(max_n));
    return n > 0 ? static_cast<unsigned short>(n) : 0;
}
#endif
extern "C" {
extern gowc::be<gowc::u32> g_00576848;
extern gowc::be<gowc::u32> g_0057683c;
extern gowc::be<gowc::u32> g_0057685c;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_00576778;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::u8 g_005775b8[0x3b4];

}

namespace gowc::game { gowc::u32 breakable_attacked2(gowc::u8* r, gowc::u8* attacker, gowc::s32 kind); }   // 0x54ca0
namespace gowc::game { gowc::u32 chest_attacked2(gowc::u8* c, gowc::u8* attacker, gowc::s32 kind); }   // 0x783e4
namespace gowc::engine {
void* find_named_hash2(u32 hash, u8* level);                                  // 0x232f44
void message_post2(ObjClass* sys, void* instance, const void* msg);           // 0x2347b4
}

namespace gowc::game {
void mfx_contact_effect2(f32 rate, u8* entry, engine::Vec4 pos, engine::Vec4 up, u32 set, engine::Instance* parent,
                         s32 joint);   // 0xba128
void mfx_blood2(u8* entry, u32 handle, s32 joint, engine::Vec4 dir, engine::Vec4 pos, s32 world_dir);   // 0xb9b60
}
namespace gowc::game {
u8* move_event_pick2(u8* m, s32 kind, u32 tgt, s32 tmove, s32 tcls, s32 thp, u32 want);   // 0xe6a78
void hv_move_event2(u8* hv, s32 kind, u32 tgt, s32 tmove, s32 tcls, s32 thp, u32 want);  // 0xec504
}

namespace gowc::game {
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);     // 0x1fc8c
void move_events2(u8* m);                                                     // 0xea0ec
s32 move_entry_hit2(const u8* entry, f32 t, s32 kind, s32 tied);              // 0xe600c
f32 hv_anim_rate2(u8* hv);                                                    // 0xe3b80
s32 obj_def_class2(u8* o);                                                    // 0x63e08
u8* screen_obj2();                                                            // 0x11f528
void stat_add2(u32 which, s32 n);                                             // 0xce150
void player_hits_add2(f32 n, u32 player, u8* victim);                         // 0x8a4d4
void creature_stun2(f32 t, u8* c, u8* by, u32 unused, u32 hold);              // 0x633cc

namespace {
using engine::Instance;
using engine::Mat4;
using engine::Vec4;

template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u32 inst_flags(u8* in) { return w(in, 0xec); }
u8* creature_of(u8* hv) { return p8(w(hv, 0x30)); }
bool is_player_set(u8* hv) { return (u32(w(creature_of(hv), 0x16c)) & 0x200000) != 0; }

f32 half(u16 h) {
    const u32 bits = (u32(h & 0x8000) << 16) | (u32(h & 0x7fff) << 13);
    return std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u);
}
s32 to_int(f32 v) {
    if (!(v == v) || v <= -2147483648.0f) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    return s32(v);
}
u32 to_s64_low(f32 v) {
    if (!(v == v) || v <= -9.2233720e18f) return 0u;
    if (v >= 9.2233720e18f) return 0xffffffffu;
    return u32(u64(s64(v)));
}
u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
u32 first_handle(u8* in, u32 top) {
    u8* head = p8(w(in, 0xf4));
    if (!head) return 0;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0)))
        if ((u32(w(n, 8)) & 0xe0000000u) == top) return w(n, 8);
    return 0;
}
template <class F>
void each_move(u8* hv, F fn) {
    u8* head = hv + 0xa8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) fn(p8(w(n, 8)));
}
bool no_moves(u8* hv) { return u32(w(hv, 0xa8)) == addr_of(hv + 0xa8); }
u32 moves_or(u8* hv, u32 off, u32 moff, u32 mask) {
    u32 v = u32(w(p8(w(hv, 0x44)), off)) & mask;
    each_move(hv, [&](u8* m) { v |= u32(w(m, moff)) & mask; });
    return v;
}
s32 hv_move_no(u8* hv) {
    u8* head = hv + 0xa8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0)))
        if (const s32 v = s32(u32(w(p8(w(n, 8)), 0xc)))) return v;
    return s8(p8(w(hv, 0x44))[0xd]);
}
const be<f32>* inst_matrix(u8* in) {
    auto* n = reinterpret_cast<Instance*>(in);
    if (s16(n->joint) == -1) return n->local.m;
    if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
    return n->world.m;
}
Vec4 v4(f32 x, f32 y, f32 z, f32 ww) {
    Vec4 r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = ww;
    return r;
}
Vec4 neg(const Vec4& a) { return v4(-f32(a.x), -f32(a.y), -f32(a.z), -f32(a.w)); }
Vec4 row_times(const Vec4& v, const Mat4& m) {
    f32 o[4];
    for (int c = 0; c < 4; ++c)
        o[c] = std::fmaf(f32(v.w), f32(m.m[12 + c]),
                         std::fmaf(f32(v.z), f32(m.m[8 + c]),
                                   std::fmaf(f32(v.x), f32(m.m[c]), f32(v.y) * f32(m.m[4 + c]))));
    return v4(o[0], o[1], o[2], o[3]);
}
engine::ObjClass* msg_sys() { return engine::obj_class_by_index(19); }
void post(u8* in, u16 type, u32 a, u32 d) {
    engine::InstanceEvent m{};
    m.type = type;
    m.a = a;
    m.b = 0;
    m.c = 0;
    m.d = d;
    engine::message_post2(msg_sys(), in, &m);
}
}

// @gow2 000e33c8
void move_note_hit2(u8* m, u32 vh, const u8* e, s32 r) {
    u8* slot = m + 0x70 + 12 * s32(s8(m[0x57]));
    w(slot, 8) = u32(r);
    w(slot, 0) = vh;
    w(slot, 4) = addr_of(e);
    m[0x57] = u8(m[0x57] + 1);
}

// @gow2 000e342c
void move_count_blocked2(u8* m) {
    m[0x56] = u8(m[0x56] + 1);
    w(m, 0x60) = u32(render::g_video.frame);
}
// @gow2 000e3448
void move_count_hit2(u8* m) {
    m[0x55] = u8(m[0x55] + 1);
    w(m, 0x5c) = u32(render::g_video.frame);
}
// @gow2 000e3464
void move_count_kill2(u8* m) {
    m[0x54] = u8(m[0x54] + 1);
    w(m, 0x58) = u32(render::g_video.frame);
}

// @gow2 000e6188
u8* move_hit_event2(u8* m, u32 vh, s32 kind, s32* out, s32 tied) {
    const s32 n = s8(m[0x57]);
    if (n > 0x2f) return nullptr;
    u8* ev = p8(w(m, 4));
    f32 len = 0.0f;
    if (const u32 clip = w(ev, 0x3c)) len = f(p8(clip), 0x14);
    f32 t = f32(f(ev, 0xc)) / len;
    if (!(t > 0.0f)) t = 0.0f;
    else if (!(t < 1.0f)) t = 1.0f;
    u8* data = p8(w(m, 0x6c));
    const s32 cnt = s32(u32(w(data, 0x14)) & 0xfff);
    const u32 lw = addr_of(data) + 0x14;
    for (s32 i = 0; i < cnt; ++i) {
        const s32 packed = s32(u32(w(p8(lw), 0)));
        const u32 list = packed != 0 ? u32(packed >> 12) + lw : 0u;
        const u32 slot = list + u32(i) * 4;
        const u32 r = w(p8(slot), 0);
        u8* e = p8(r != 0 ? r + slot : 0u);
        const s32 step = move_entry_hit2(e, t, kind, tied);
        if (step == 0) continue;
        const u8 fl = e[0x19];
        if ((fl & 1) && u32(w(p8(w(m, 0)), 0x48)) != vh) continue;
        if ((fl & 0x80) && u32(g_00577968) != 0 && (u32(g_00577658) & 0x10000)) continue;
        bool seen = false;
        for (s32 k = 0; k < n && !seen; ++k) {
            u8* s = m + 0x70 + 12 * k;
            seen = u32(w(s, 0)) == vh && u32(w(s, 4)) == addr_of(e) && s32(u32(w(s, 8))) == step;
        }
        if (seen) continue;
        *out = step;
        return e;
    }
    return nullptr;
}

// @gow2 000e34dc
s32 hv_try_block2(u8* hv, u8* attacker, u32 data, s32 move, u32 mask) {
    u8* c = creature_of(hv);
    if (!no_moves(hv)) {
        u32 v = 0;
        each_move(hv, [&](u8* m) { v |= u32(w(m, 0x14)); });
        if (v & mask) return 0;
    }
    if (u32(w(c, 0x168)) & 0x2000) return 0;
    return engine::vcall<s32>(p8(w(c, 0x1b0)), 4, addr_of(attacker), data, move, mask);
}

namespace {
void contact_fx(u32 fxh, u8* A, CollHit2* hit, u8* vactor, u8* victim, u16 joint) {
    void* fx = engine::find_named_hash2(fxh, nullptr);
    if (!fx) return;
    Vec4 pt = hit->point;
    const bool on_target = handle_obj(w(A, 0x48)) == vactor;
    const f32 rate = on_target ? 1.0f : 0.125f;
    const s16 j0 = s16(joint);
    if (!victim || j0 == -1) {
        const u32 shape = hit->shape;
        mfx_contact_effect2(rate, static_cast<u8*>(fx), pt, hit->normal, shape ? u32(w(p8(shape), 0x48)) : 0u, reinterpret_cast<engine::Instance*>(victim), j0);
        return;
    }
    void* model = p8(w(victim, 0xfc));
    if (!model) return;
    Vec4 dir;
    const s16 j = s16(engine::model_bones_closest(static_cast<engine::Model*>(model), pt, u32(s32(j0)), 4, &pt, &dir));
    Mat4 jm, inv;
    engine::instance_joint_matrix(reinterpret_cast<Instance*>(victim), j, &jm);
    render::mat4_inverse_affine(&inv, &jm);
    pt.w = 1.0f;
    const Vec4 n = neg(hit->normal);
    engine::ObjClass* c1 = engine::obj_class_by_index(1);
    u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(victim)));
    mfx_contact_effect2(rate, static_cast<u8*>(fx), pt, n, w(lvl, 0x88), reinterpret_cast<engine::Instance*>(victim), j);
    if (!on_target) return;
    u32 h = 0;
    if (u8* head = p8(w(victim, 0xf4)); head && u32(w(head, 0)) != addr_of(head)) h = w(p8(w(head, 0)), 8);
    u8* o = handle_obj(first_handle(victim, 0));
    if (o && (u32(w(o, 0x168)) & 0x30))
        mfx_blood2(static_cast<u8*>(fx), h, j, neg(at<Vec4>(o, 0x70)), row_times(pt, inv), 1);
    else
        mfx_blood2(static_cast<u8*>(fx), h, j, row_times(n, inv), row_times(pt, inv), 0);
}
}

// @gow2 000e885c
Vec4* combat_push2(Vec4* out, u8* hv, Vec4 line, const be<u16>* push) {
    u32 hold = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x80;
    u8* head = hv + 0xa8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) hold |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x80;
    if (hold) {
        *out = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        return out;
    }
    const f32 x = line.x, z = line.z, lw = line.w;
    f32 nx = x, ny = 0.0f, nz = z, ny0 = 0.0f;
    f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, 0.0f)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        ny = inv * 0.0f;
        nx = x * inv;
        nz = z * inv;
        ny0 = ny * 0.0f;
    }
    const f32 nx0 = nx * 0.0f;
    f32 sx = ny0 - nz;
    f32 sz = nx - ny0;
    f32 sy = std::fmaf(nz, 0.0f, -nx0);
    len = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        sz = sz * inv;
        sx = sx * inv;
        sy = sy * inv;
    }
    u8* sc = p8(w(hv, 0x44));
    const f32 px = half(push[0]) * f32(f(sc, 0x30));
    const f32 pz = half(push[2]) * f32(f(sc, 0x38));
    const f32 py = half(push[1]) * f32(f(sc, 0x34));
    const f32 py0 = py * 0.0f;
    f32 oy = std::fmaf(sy, pz, std::fmaf(px, ny, py));
    f32 ow = std::fmaf(pz, 0.0f, std::fmaf(px, lw, py0));
    f32 ox = std::fmaf(sx, pz, std::fmaf(px, nx, py0));
    f32 oz = std::fmaf(sz, pz, std::fmaf(px, nz, py0));
    if ((u32(w(p8(w(hv, 0x30)), 0x16c)) & 0x200000) && (u32(g_00577658) & 0x200)) {
        u8* gbl = p8(u32(g_00576790)) + 0xbc;
        const s32 lv = s32(u32(w(gbl, 0)));
        u8* rows = lv ? ptr<u8>(addr_of(gbl) + u32(lv >> 12)) : nullptr;
        const f32 k = f(rows + u32(g_005775b8[0x8a]) * 0x50, 0x38);
        ow = ow * k;
        ox = ox * k;
        oy = oy * k;
        oz = oz * k;
    }
    *out = Vec4{ox, oy, oz, ow};
    return out;
}

// @gow2 000e8b14
void combat_push_apply2(u8* hv, Vec4 line, const be<u16>* push) {
    Vec4 v;
    combat_push2(&v, hv, line, push);
    u8* c = p8(w(hv, 0x30));
    const f32 mass = engine::vcall<f32>(c, 23);
    engine::vcall<void>(p8(w(hv, 0x30)), 11,
                        Vec4{f32(v.x) / mass * 16.0f, f32(v.y) / mass * 16.0f, f32(v.z) / mass * 16.0f, 0.0f}, 1u);
    w(hv, 0x3c) = 0u;
    f(hv, 0x34) = 1.0f;
    f(hv, 0x38) = 1.0f;
}

// @gow2 000ecbbc
void combat_react2(u8* hv, u32 flags, u8* attacker, s32 move, s32 cls, s32 health, const u8* entry, Vec4 line) {
    s32 kind;
    if (flags & 8) kind = (flags & 1) ? 0xc : 0x11;
    else if (flags & 1) kind = 0xd;
    else if (flags & 4) kind = 0x13;
    else kind = (entry[0x19] & 0x80) ? 0x14 : 0x10;
    hv_move_event2(hv, kind, addr_of(attacker), move, cls, health, 0);
    const u32 st = w(p8(w(hv, 0x30)), 0x168);
    if (st & 3) {
        combat_push_apply2(hv, line, reinterpret_cast<const be<u16>*>(entry + 4));
    } else if (st & 0x104c) {
        combat_push_apply2(hv, line, reinterpret_cast<const be<u16>*>(entry + 0xa));
    }
}

// @gow2 000e913c
u32 combat_deal_hit2(s32 mkind, u8* attacker, u8* A, u16 , u8* victim, u8* vactor, u8* V, u32 material,
                     u16 joint, CollHit2* hit, u8* e) {
    u8* vc = creature_of(V);
    if (e[0x19] & 8) {
        if (u32(w(vc, 0x16c)) & 0x200000) return 0;
        if (screen_obj2() && u32(w(screen_obj2(), 4)) == addr_of(vc)) return 0;
    }
    const f32 health = f(vactor, 0x170);
    f32 dmg = 0.0f;
    if (!moves_or(V, 0x5c, 0x2b0, 0x100) && !engine::vcall<s32>(vc, 28))
        dmg = half(at<be<u16>>(e, 0x16)) * hv_anim_rate2(A);
    be<f32> limit_back = 0.0f;
    if (u8* o = p8(w(vc, 0x1c8)))
        dmg = engine::vcall<f32>(o, 3, dmg, addr_of(attacker), hv_move_no(A), at<Vec4>(attacker, 0x50), &limit_back);
    // PC: GOWC_PLAYER_DMG=k / harness var player_dmg, not PS3 behaviour: the player's hits do k times the damage
    if (const int pd = g_var_player_dmg.get(); pd != 100 && is_player_set(A)) dmg = dmg * (f32(pd) * 0.01f);
    if (static const bool fh = std::getenv("GOWC_FOEHIT") != nullptr; fh && is_player_set(A))
        std::fprintf(stderr, "[foehit] dmg %.1f base %.1f hp %.1f\n", dmg, f32(half(at<be<u16>>(e, 0x16))), f32(health));
    if (u32(g_00576778) != 0 && is_player_set(A) && dmg != 0.0f && dmg < health)
        creature_stun2(f(p8(u32(g_00576790)), 0xcc), vactor, victim, 0, 0);
    if (hit && (e[0x19] & 2) && material)
        if (const u32 fxh = w(p8(material + u32(g_0057685c)), 0)) contact_fx(fxh, A, hit, vactor, victim, joint);

    const bool friendly = (inst_flags(victim) & 3 & inst_flags(attacker)) != 0;
    u32 r = 0;
    bool take;
    if (friendly && !moves_or(V, 0x5c, 0x2b0, 0x100000) && !(e[0x19] & 8)) {
        r = 0;
        take = moves_or(V, 0x5c, 0x2b0, 0x80000) || (e[0x19] & 8);
    } else {
        each_move(A, [](u8* m) { move_count_hit2(m); });
        u8* evm = nullptr;
        u8* head = A + 0xa8;
        for (u8* n = p8(w(head, 0)); n != head && !evm; n = p8(w(n, 0)))
            if (u32(w(p8(w(n, 8)), 8))) evm = p8(w(p8(w(n, 8)), 8));
        if (evm) {
            const u32 ms = to_s64_low(half(at<be<u16>>(evm, 8)) * 1000.0f);
            post(attacker, 0x414, ms, 0);
            post(victim, 0x414, ms, 0);
        }
        if (is_player_set(A) && dmg > 0.0f && (inst_flags(victim) & 2)) player_hits_add2(1.0f, u32(g_00577968), victim);
        r = 2;
        take = !friendly || moves_or(V, 0x5c, 0x2b0, 0x80000) || (e[0x19] & 8);
    }
    if (take) {
        if (health > 0.0f && (dmg > health || dmg == health)) {
            r |= 3;
            each_move(A, [](u8* m) { move_count_kill2(m); });
        }
        f(V, 0x50) = f32(f(V, 0x50)) + dmg;
        if (is_player_set(A) && dmg > 0.0f) stat_add2(2, to_int(dmg));
        script_event_post2(0x40f, to_s64_low(dmg), to_s64_low(f(vactor, 0x170)), 0, addr_of(victim));
        post(victim, 0x3f1, u32(mkind), first_handle(attacker, 0));
        if (engine::vcall<s32>(vactor, 10, dmg)) r |= 6;
    }

    if (u32(w(creature_of(V), 0x168)) & 0x2000) return r;
    if (no_moves(V) || (r & 5) || (e[0x19] & 0x30)) return r;
    u8* head = V + 0xa8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
        const f32 lim = f(p8(w(n, 8)), 0x64);
        if (lim == 0.0f) continue;
        const f32 acc = f(V, 0x50);
        const f32 x = lim - f32(limit_back);
        if (acc < x || acc == x || !(lim >= 0.0f)) r &= ~2u;
        return r;
    }
    return r;
}

// @gow2 000ecdb4
void combat_pair_link2(u8* A, u8* V) {
    w(A, 0x4c) = first_handle(p8(w(p8(w(V, 0x30)), 4)), 0);
    if (!(u32(w(p8(w(A, 0x30)), 0x168)) & 0x2000)) {
        each_move(A, [](u8* m) {
            const u32 now = u32(render::g_video.frame);
            if (u32(w(m, 0x50)) != now) {
                w(m, 0x50) = now;
                move_events2(m);
            }
        });
    }
    if (moves_or(A, 0x5c, 0x2b0, 0x40000u) && u32(w(A, 0x48)) == u32(w(A, 0x4c))) {
        w(A, 0x48) = 0u;
        if (u8* o = handle_obj(0)) {
            Vec4 v;
            void* const* vt = reinterpret_cast<bep<void* const>*>(o)->get();
            reinterpret_cast<Vec4* (*)(Vec4*, void*, u32)>(vt[32])(&v, o, 0u);
            f(A, 0x20) = f32(v.x);
            f(A, 0x24) = f32(v.y);
            f(A, 0x28) = f32(v.z);
            f(A, 0x2c) = f32(v.w);
            f(A, 0x5c) = -1.0f;
        }
    }
    w(V, 0x4c) = first_handle(p8(w(p8(w(A, 0x30)), 4)), 0);
    f(A, 0x70) = f32(f(p8(w(A, 0x44)), 0x4c));
    f(V, 0x70) = f32(f(p8(w(V, 0x44)), 0x4c));
    const u32 now = u32(render::g_video.frame);
    w(A, 0x74) = now;
    w(V, 0x74) = now;
}

// @gow2 000edd40
s32 combat_contact2(u8* victim, u32 material, u16 joint, u8* attacker, s32 kind, u16 attacker_joint, CollHit2* hit,
                    s32 tied) {
    const s32 mkind = s32(u32(w(p8(material + u32(g_00576848)), 0)));
    if (inst_flags(victim) & 0x300) victim = p8(w(victim, 0x18));
    if (inst_flags(attacker) & 0x300) attacker = p8(w(attacker, 0x18));
    if (victim == attacker) return 0;
    const u32 vf = inst_flags(victim);
    if ((vf & 0x100000) && (inst_flags(attacker) & 3)) {
        const u32 h = first_handle(victim, 0x40000000u);
        if ((h & 0xe0000000u) != 0x40000000u) return 0;
        u8* ent = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
        if (u32(w(ent, 0)) != h) return 0;
        u8* owner = p8(w(ent, 8));
        if (!owner) return 0;
        breakable_attacked2(owner, handle_obj(first_handle(attacker, 0)), kind);
        return 0;
    }
    if ((vf & 0x400000) && (inst_flags(attacker) & 3)) {
        u8* chest = handle_obj(first_handle(victim, 0));
        if (!chest) return 0;
        chest_attacked2(chest, handle_obj(first_handle(attacker, 0)), kind);
        return 0;
    }
    if (!(vf & 3) || !(inst_flags(attacker) & 3)) return 0;

    u8* aactor = handle_obj(first_handle(attacker, 0));
    if (u8* rider = handle_obj(w(aactor, 0x1b4))) {
        u8* other = p8(w(rider, 4));
        if (other == victim) return 0;
        return combat_contact2(victim, material, joint, other, kind, 0xffff, hit, 1);
    }
    const u32 vh = first_handle(victim, 0);
    u8* vactor = handle_obj(vh);
    u8* A = p8(w(aactor, 0x1c0));
    if (u32(w(creature_of(A), 0x168)) & 0x2000) return 0;
    if (no_moves(A)) return 0;
    if (screen_obj2() && (u32(w(vactor, 0x16c)) & 0x200000) && (u32(w(vactor, 0x168)) & 0x4000))
        vactor = p8(w(screen_obj2(), 4));
    u8* V = p8(w(vactor, 0x1c0));

    u8* m = nullptr;
    u8* e = nullptr;
    s32 step = 0;
    {
        u8* head = A + 0xa8;
        for (u8* n = p8(w(head, 0)); n != head && !e; n = p8(w(n, 0))) {
            m = p8(w(n, 8));
            e = move_hit_event2(m, vh, kind, &step, tied);
        }
    }
    if (!e) return 0;
    // PC: GOWC_FOEHIT=1: the hero's hits on others, where each one ends
    static const bool foe_hit = std::getenv("GOWC_FOEHIT") != nullptr;
    const bool fh = foe_hit && u32(g_00577968) && addr_of(aactor) == u32(w(p8(u32(g_00577968)), 4));
    if (!(u32(w(creature_of(V), 0x168)) & 0x2000)) {
        const u32 frame = u32(render::g_video.frame);
        each_move(V, [&](u8* vm) {
            if (u32(w(vm, 0x50)) != frame) {
                w(vm, 0x50) = frame;
                move_events2(vm);
            }
        });
    }
    if ((moves_or(V, 0x5c, 0x2b0, 0x01000000) || u32(g_00576758) != 0) && !(e[0x19] & 0x40)) {
        if (fh) std::fprintf(stderr, "[foehit] v %08x hp %.1f: no-hit move\n", addr_of(vactor), f32(f(vactor, 0x170)));
        return 0;
    }

    const be<f32>* vm4 = inst_matrix(p8(w(vactor, 4)));
    const f32 vx = vm4[12], vy = vm4[13], vz = vm4[14], vw = vm4[15];
    const be<f32>* am4 = inst_matrix(p8(w(aactor, 4)));
    f32 lx = vx - f32(am4[12]);
    f32 ly = vy - f32(am4[13]);
    f32 lz = vz - f32(am4[14]);
    f32 lw = vw - f32(am4[15]);
    if (e[0x19] & 4) {
        const be<f32>* a2 = inst_matrix(p8(w(aactor, 4)));
        f32 x = lx, y = ly, z = lz;
        const f32 len = std::sqrt(std::fmaf(lz, lz, std::fmaf(lx, lx, ly * ly)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            z = lz * inv;
            x = lx * inv;
            y = ly * inv;
        }
        lx = std::fmaf(-x, 0.3f, -f32(a2[8]));
        ly = std::fmaf(-y, 0.3f, -f32(a2[9]));
        lz = std::fmaf(-z, 0.3f, -f32(a2[10]));
        lw = std::fmaf(-lw, 0.3f, -f32(a2[11]));
    }
    const Vec4 line = v4(lx, ly, lz, lw);
    if (!(u32(w(p8(material + u32(g_0057683c)), 0)) & 1)) return 0;
    move_note_hit2(m, vh, e, step);

    u8 fl = e[0x19];
    u32 guard = moves_or(V, 0x10, 0x10, (fl & 0x80) ? 2u : 1u);
    if (!guard) {
        const u32 owning = w(A, 0xb0);
        const u32 data = owning ? u32(w(p8(owning), 0x6c)) : 0u;
        const s32 ok = hv_try_block2(V, attacker, data, hv_move_no(A), 1);
        fl = e[0x19];
        if (ok) guard = moves_or(V, 0x10, 0x10, (fl & 0x80) ? 2u : 1u);
    }
    if (fh) std::fprintf(stderr, "[foehit] v %08x hp %.1f: guard %u fl %02x\n", addr_of(vactor), f32(f(vactor, 0x170)), guard, fl);
    if (!(fl & 0x10) && guard) {
        combat_push_apply2(V, line, reinterpret_cast<const be<u16>*>(e + 0x10));
        hv_move_event2(V, 0x12, addr_of(aactor), hv_move_no(A), obj_def_class2(aactor), to_int(f(aactor, 0x170)), 0);
        each_move(A, [](u8* am) { move_count_blocked2(am); });
        hv_move_event2(A, 0xf, addr_of(vactor), hv_move_no(V), obj_def_class2(vactor), to_int(f(vactor, 0x170)), 0);
        return 0;
    }

    const u32 r = combat_deal_hit2(mkind, attacker, A, attacker_joint, victim, vactor, V, material, joint, hit, e);
    if (fh) std::fprintf(stderr, "[foehit] v %08x hp %.1f: dealt r %x\n", addr_of(vactor), f32(f(vactor, 0x170)), r);
    if (r & 2) {
        if (u8* held = handle_obj(w(vactor, 0x1b4))) {
            combat_react2(p8(w(held, 0x1c0)), r | 8, aactor, hv_move_no(A), obj_def_class2(aactor),
                        to_int(f(aactor, 0x170)), e, line);
        } else {
            combat_react2(V, r, aactor, hv_move_no(A), obj_def_class2(aactor), to_int(f(aactor, 0x170)), e, line);
            if (e[0x19] & 0x80) combat_pair_link2(A, V);
        }
    }
    hv_move_event2(A, 0xe, addr_of(vactor), hv_move_no(V), obj_def_class2(vactor), to_int(f(vactor, 0x170)), 0);
    return 1;
}

// @gow2 000eed64
s32 combat_collision_report2() {
    CollHit2& hit = coll_hit2();
    u8* other = nullptr;
    if (const u32 shape = hit.shape) other = ptr<u8>(u32(*ptr<be<u32>>(shape + 0x18)));
    const u32 mat_b = hit.material;
    const u16 joint_b = hit._30;
    s32 kind_b = s32(u32(*ptr<be<u32>>(mat_b + u32(g_00576848))));
    if (kind_b == 2 && (inst_flags(other) & 0x200)) kind_b = 3;
    const u32 mat_a = hit._2c;
    const u16 joint_a = hit._32;
    u8* self = ptr<u8>(u32(coll_query2()._10[1]));
    s32 kind_a = s32(u32(*ptr<be<u32>>(mat_a + u32(g_00576848))));
    if (kind_a == 2 && (inst_flags(self) & 0x200)) kind_a = 3;
    combat_contact2(other, mat_b, joint_b, self, kind_a, joint_a, &hit, 0);
    combat_contact2(self, mat_a, joint_a, other, kind_b, joint_b, &hit, 0);
    return engine::kCollContinue;
}

// @gow2 000633cc
void creature_stun2(f32 t, u8* c, u8* by, u32 , u32 hold) {
    if (t > 0.0f) f(c, 0x198) = 0.0f;
    const u32 base = w(c, 8);
    const u32 r = w(p8(base), 0);
    if (at<be<u16>>(p8(r ? r + base : 0u), 0xe) & 0x80) t = 0.0f;
    const u32 fl = w(c, 0x16c);
    if (!((fl & 0x200000) && u32(g_00577968) && (u32(g_00577658) & 0x200))) {
        w(c, 0x16c) = fl | 0x1000;
        if (u8* hv = p8(w(c, 0x1c0))) hv_move_event2(hv, 0x15, 0, -1, -1, -1, 0);
    }
    f(c, 0x178) = t;
    u32 h = 0;
    if (by) {
        u8* head = p8(w(by, 0xf4));
        if (head && u32(w(head, 0)) != addr_of(head)) h = w(p8(w(head, 0)), 8);
    }
    w(c, 0x17c) = h;
    if (hold) w(c, 0x16c) = u32(w(c, 0x16c)) | 0x2000;
    else w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x2000u;
}

// @gow2 000eeeac
f32 hv_take_hit2(f32 dmg, u8* hv, u32 r4, u32 attacker, s32 move, s32 cls, u32 want, Vec4 push, u32 team, u32 flags) {
    if (!(flags & 2)) {
        if (!(u32(w(creature_of(hv), 0x168)) & 0x2000)) {
            each_move(hv, [](u8* m) {
                if (u32(w(m, 0x50)) != u32(::gowc::render::g_video.frame)) {
                    w(m, 0x50) = u32(::gowc::render::g_video.frame);
                    move_events2(m);
                }
            });
        }
        if (moves_or(hv, 0x5c, 0x2b0, 0x1000000)) return 0.0f;
        if (u32(g_00576758) != 0) return 0.0f;
    }
    u8* c = creature_of(hv);
    // PC: GOWC_FOEHIT=1, b189: what a non-hero creature does with a hit
    static const bool foe_take = std::getenv("GOWC_FOEHIT") != nullptr;
    const bool ft = foe_take && u32(g_00577968) && addr_of(c) != u32(w(p8(u32(g_00577968)), 4));
    if (ft) std::fprintf(stderr, "[foehit] take c %08x hp %.1f dmg %.1f flags %x slot28 %d m100 %u\n", addr_of(c),
                         f32(f(c, 0x170)), dmg, flags, engine::vcall<s32>(c, 28), moves_or(hv, 0x5c, 0x2b0, 0x100));
    if (f32(f(c, 0x170)) <= 0.0f) return 0.0f;
    if (engine::vcall<s32>(c, 28)) return 0.0f;
    if (!(flags & 4) && moves_or(hv, 0x5c, 0x2b0, 0x100)) dmg = 0.0f;
    const u32 friends = inst_flags(p8(w(c, 4))) & 3 & team;
    if (u8* o = p8(w(c, 0x1c8)))
        dmg = engine::vcall<f32>(o, 3, dmg, r4, move, at<Vec4>(c, 0x80), static_cast<be<f32>*>(nullptr));
    bool took = false;
    s32 hurt = 0;
    bool take = true;
    if (friends && !moves_or(hv, 0x5c, 0x2b0, 0x80000)) take = (flags & 8) != 0;
    if (take) {
        hurt = engine::vcall<s32>(c, 10, dmg);
        f(hv, 0x50) = dmg + f32(f(hv, 0x50));
        script_event_post2(0x40f, to_s64_low(dmg), to_s64_low(f(c, 0x170)), 0, w(c, 4));
        took = true;
    }
    static const bool hit_log = std::getenv("GOWC_HITLOG") != nullptr;   // PC: test aid
    if (hit_log && u32(g_00577968) && addr_of(c) == u32(w(p8(u32(g_00577968)), 4))) {
        std::fprintf(stderr, "[hit] hero dmg %.1f took %d health %.1f attacker %08x move %d cls %d flags %x\n", dmg,
                     int(took), f32(f(c, 0x170)), attacker, move, cls, flags);
        if (dmg >= 999.0f) {
            void* bt[12];
            const unsigned short n = RtlCaptureStackBackTrace(0, 12, bt, nullptr);
            std::fprintf(stderr, "[hit] bt");
            for (unsigned short i = 0; i < n; i++) std::fprintf(stderr, " %p", bt[i]);
            std::fprintf(stderr, "\n");
        }
    }
    if (friends && !moves_or(hv, 0x5c, 0x2b0, 0x100000) && !(flags & 8)) return took ? dmg : 0.0f;

    s32 kind;
    u8* to = hv;
    u8* rider = handle_obj(w(c, 0x1b4));
    if (rider) {
        to = p8(w(rider, 0x1c0));
        kind = 0xc;
        if (!(f32(f(c, 0x170)) <= 0.0f)) kind = (flags & 1) ? 0 : 0x11;
    } else {
        const u32 ie = inst_flags(p8(w(c, 4)));
        bool stagger;
        if (ie & 0x80000) stagger = (u32(w(c, 0x364)) & 0x10000) != 0;
        else if (ie & 0x800000) stagger = (u32(w(c, 0x2e8)) & 1) != 0;
        else stagger = false;
        kind = 0xd;
        if (stagger || !(f32(f(c, 0x170)) <= 0.0f)) kind = hurt ? 0x13 : s32(((flags & 1) ^ 1) << 4);
        const f32 mass = engine::vcall<f32>(c, 23);
        engine::vcall<void>(c, 11, Vec4{f32(push.x) / mass * 16.0f, f32(push.y) / mass * 16.0f,
                                        f32(push.z) / mass * 16.0f, 0.0f}, 1u);
        w(hv, 0x3c) = 0u;
        f(hv, 0x34) = 1.0f;
        f(hv, 0x38) = 1.0f;
    }
    bool fire = true;
    if (!(u32(w(creature_of(hv), 0x168)) & 0x2000) && !no_moves(hv) && kind != 0x13 &&
        !(f32(f(c, 0x170)) <= 0.0f)) {
        u8* head = hv + 0xa8;
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            const f32 lim = f(p8(w(n, 8)), 0x64);
            if (lim == 0.0f) continue;
            const f32 acc = f(hv, 0x50);
            fire = !(acc < lim || acc == lim) && lim >= 0.0f;
            break;
        }
    }
    if (fire && kind != 0 && to)
        hv_move_event2(to, kind, attacker, move, cls, -1, want);
    return took ? dmg : 0.0f;
}

// @gow2 000ef520
f32 hv_hit_pushed2(f32 dmg, u8* hv, u32 attacker, s32 move, s32 cls, const u8* entry, Vec4 n, u32 team, u32 flags) {
    const u32 cf = w(creature_of(hv), 0x168);
    Vec4 push{0.0f, 0.0f, 0.0f, 0.0f};
    if (cf & 3) combat_push2(&push, hv, n, reinterpret_cast<const be<u16>*>(entry + 4));
    else if (cf & 0x104c) combat_push2(&push, hv, n, reinterpret_cast<const be<u16>*>(entry + 0xa));
    return hv_take_hit2(dmg, hv, addr_of(hv), attacker, move, cls, 0, push, team, flags);
}

}
