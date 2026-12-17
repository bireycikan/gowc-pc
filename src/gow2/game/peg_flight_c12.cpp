#include <cmath>
#include <cstring>

#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"
#include "gow1/render/view.h"

extern "C" {
extern gowc::u8 g_00576ae8[];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00578694;
}

namespace gowc::game {

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

void flight_frame(engine::Mat4* m, u8* so) {
    const f32 ax = f(so, 0x468), ay = f(so, 0x46c), az = f(so, 0x470), aw = f(so, 0x474);
    const f32 bx = -f32(f(so, 0x478)), by = -f32(f(so, 0x47c)), bz = -f32(f(so, 0x480)), bw = -f32(f(so, 0x484));
    m->m[0] = std::fmaf(bz, ay, -(by * az));
    m->m[1] = std::fmaf(bx, az, -(bz * ax));
    m->m[2] = std::fmaf(by, ax, -(bx * ay));
    m->m[3] = 0.0f;
    m->m[4] = ax;
    m->m[5] = ay;
    m->m[6] = az;
    m->m[7] = aw;
    m->m[8] = bx;
    m->m[9] = by;
    m->m[10] = bz;
    m->m[11] = bw;
    for (u32 i = 0; i < 4; ++i) m->m[12 + i] = f32(f(so, 0x488 + i * 4));
}
void xy_through(const engine::Mat4& m, u8* p, f32& x, f32& y) {
    const f32 px = f(p, 0), py = f(p, 4), pz = f(p, 8), pw = f(p, 0xc);
    y = std::fmaf(m.m[13], pw, std::fmaf(m.m[9], pz, std::fmaf(m.m[1], px, f32(m.m[5]) * py)));
    x = std::fmaf(m.m[12], pw, std::fmaf(m.m[8], pz, std::fmaf(m.m[0], px, f32(m.m[4]) * py)));
}
void slow(u8* so, u32 off, f32 d, u8* def, f32 t) {
    f(so, off) = f32(f(so, off)) * (1.0f - std::fabs(d) * (1.0f - f32(f(def, 0xc))) * (1.0f - t));
}
}

// @gow2 00124dc0
void peg_screen_slow_near_c12(u8* so, u8* o) {
    u8* oo = p8(u32(w(o, 0x44)));
    const f32 ro = engine::vcall<f32>(oo, 17);
    const f32 rs = engine::vcall<f32>(so, 17);
    engine::Mat4 fr, inv;
    flight_frame(&fr, so);
    render::mat4_inverse_affine(&inv, &fr);
    f32 px, py, qx, qy;
    xy_through(inv, so + 0xb8, px, py);
    xy_through(inv, p8(u32(w(o, 0x44))) + 0xb8, qx, qy);
    const f32 dy = qy - py, dx = qx - px;
    const f32 dist = std::sqrt(std::fmaf(dx, dx, dy * dy) + 0.0f);
    if (u32(w(so, 0x68c)) & 4) return;
    const f32 rs16 = rs * 16.0f, ro16 = ro * 16.0f;
    u8* def = p8(u32(w(o, 0x40)));
    if (std::fmaf(ro16, f32(f(def, 0x14)), rs16) <= dist) return;
    const f32 nx = dx / dist, ny = dy / dist, nz = 0.0f / dist;
    const f32 vx = f(o, 0x10);
    if (std::fmaf(nz, f32(f(o, 0x18)), std::fmaf(nx, vx, ny * f32(f(o, 0x14)))) <= 0.0f) return;
    const f32 in = f(def, 0x10);
    f32 t = (dist - rs16) - ro16 * in;
    if (t < 0.0f) t = 0.0f;
    t = t / (ro16 * (f32(f(def, 0x14)) - in));
    if ((nx > 0.0f && !(vx <= 0.0f)) || (!(nx >= 0.0f) && !(vx >= 0.0f))) slow(so, 0x668, nx, def, t);
    const f32 vy = f(o, 0x14);
    if ((ny > 0.0f && !(vy <= 0.0f)) || (!(ny >= 0.0f) && vy < 0.0f)) slow(so, 0x664, ny, p8(u32(w(o, 0x40))), t);
}

u8* screen_obj2();   // 0x11f528

// @gow2 00125750
void peg_world_follow_c12(const engine::Mat4* from, const engine::Mat4* to) {
    engine::Mat4 t;
    for (u32 i = 0; i < 16; ++i) t.m[i] = 0.0f;
    t.m[0] = t.m[5] = t.m[10] = 1.0f;
    t.m[12] = f32(to->m[12]) - f32(from->m[12]);
    t.m[13] = f32(to->m[13]) - f32(from->m[13]);
    t.m[14] = f32(to->m[14]) - f32(from->m[14]);
    t.m[15] = 1.0f;
    u8* head = g_00576ae8;
    for (u8* n = p8(u32(w(head, 0))); n != head;) {
        u8* next = p8(u32(w(n, 0)));
        if (u8* holder = p8(u32(w(n, 8)))) {
            u8* a = p8(u32(w(holder, 4)));
            engine::Mat4 m;
            render::mat4_mul(&m, reinterpret_cast<const engine::Mat4*>(a + 0x50), &t);
            engine::vcall<void>(a, 5, &m);
        }
        n = next;
    }
    auto* map = ptr<engine::SkipNode>(u32(w(p8(u32(g_00578694)), 0xc)));
    for (engine::SkipNode* sn = map ? map->next[0].get() : nullptr; sn;) {
        u8* set = static_cast<u8*>(sn->value.get());
        sn = sn->next[0].get();
        for (u32 k = 0; k < 12; k += 4) {
            u8* lh = p8(u32(w(set, k)));
            if (!lh) continue;
            for (u8* n = p8(u32(w(lh, 0))); n != lh; n = p8(u32(w(n, 0)))) {
                const u32 h = w(p8(u32(w(n, 8))), 8);
                u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
                if (u32(w(e, 0)) != h) continue;
                u8* node = p8(u32(w(e, 4)));
                if (!node) continue;
                engine::Mat4 m;
                render::mat4_mul(&m, reinterpret_cast<const engine::Mat4*>(node + 0x20), &t);
                std::memcpy(node + 0x20, &m, 0x40);
                engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
                const bool loose = s16(u16(*reinterpret_cast<be<u16>*>(node + 0x60))) == -1;
                *reinterpret_cast<be<u64>*>(node + 0x68) = loose ? u64(engine::g_xform_stamp) : u64(0);
            }
        }
    }
    flight_frame(reinterpret_cast<engine::Mat4*>(screen_obj2() + 0x600), screen_obj2());
}

}

namespace gowc::engine { f32 obj_time_rate2(ObjHdr* o, s32 group); }   // 0x24be88
extern "C" {
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_005775b8[0x3b4];
}

namespace gowc::game {
void player_magic_spend2(f32 v);   // 0x11fa14

namespace {
f32 node_rate(u8* so) {
    return engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(p8(u32(w(p8(u32(w(so, 4))), 4)))), 0);
}
f32 boost_curve(f32 u, f32 end, f32 m1, f32 m0) {
    const f32 u2 = u * u, u3 = u * u2;
    const f32 h = std::fmaf(u3, -2.0f, u2 * 3.0f);
    const f32 a = std::fmaf(u2, -2.0f, u3);
    const f32 v = std::fmaf(h, end - 1.0f, 1.0f);
    return std::fmaf(u + a, m0, std::fmaf(u3 - u2, m1, v));
}
}

// @gow2 00121698
void peg_boost_frame_c12(u8* so) {
    const u32 fl = w(so, 0x68c);
    if (fl & 1) {
        const f32 t = f32(f(so, 0x69c)) + node_rate(so);
        f(so, 0x69c) = t;
        u8* d = p8(u32(w(so, 0x660)));
        const f32 dur = f(d, 0x1c);
        if (t >= dur) {
            f(so, 0x69c) = f(d, 0x20);
            f(so, 0x698) = f(d, 0x18);
            const f32 k = f(d, 0x34);
            player_magic_spend2(k * node_rate(so));
            return;
        }
        f(so, 0x698) = boost_curve(t / dur, f(d, 0x18), f(d, 0x24), f(d, 0x28));
        return;
    }
    if (fl & 0x40) {
        const f32 t = f32(f(so, 0x69c)) - node_rate(so);
        f(so, 0x69c) = t;
        if (t <= 0.0f) {
            f(so, 0x69c) = 0.0f;
            f(so, 0x698) = 1.0f;
            if (u32(w(so, 0x68c)) & 1) return;
            w(so, 0x660) = 0u;
            w(so, 0x68c) = u32(w(so, 0x68c)) & ~0x40u;
            return;
        }
        w(so, 0x68c) = u32(w(so, 0x68c)) | 0x40u;
        u8* d = p8(u32(w(so, 0x660)));
        f(so, 0x698) = boost_curve(t / f32(f(d, 0x20)), f(d, 0x18), f(d, 0x2c), f(d, 0x30));
        return;
    }
    auto& magic = *reinterpret_cast<be<f32>*>(g_005775b8 + 0x60);
    const f32 m0 = magic;
    u8* g = p8(u32(g_00576790));
    f32 v = std::fmaf(node_rate(so), f32(f(g, 0x224)), m0);
    const s32 rel = s32(u32(w(g, 4)));
    const u32 tab = rel ? addr_of(g + 4) + u32(rel >> 12) : 0u;
    const f32 most = f32(s16(u16(*ptr<be<u16>>(tab + u32(g_005775b8[0x87]) * 2))));
    if (v <= 0.0f) v = 0.0f;
    if (v >= most) v = most;
    magic = v;
    if (u32(w(so, 0x68c)) & 1) return;
    w(so, 0x660) = 0u;
    w(so, 0x68c) = u32(w(so, 0x68c)) & ~0x40u;
}

}

#include "gow2/engine/coll2.h"

extern "C" {
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::be<gowc::u32> g_00576850;
extern gowc::be<gowc::u32> g_0057685c;
extern gowc::be<gowc::u32> g_00577968;
}

namespace gowc::engine { void* find_named_hash2(u32 hash, u8* level); }   // 0x232f44

namespace gowc::game {
void hv_move_event2(u8* hv, s32 kind, u32 tgt, s32 tmove, s32 tcls, s32 thp, u32 want);   // 0xec504

// @gow2 00123410
void peg_flight_keep_off_c12(engine::Mat4* out, u8* flyer, const engine::Mat4* a, const engine::Mat4* b,
                             const engine::Mat4* c) {
    u8* o = p8(u32(w(flyer, 4)));
    const f32 rad = engine::vcall<f32>(o, 25);
    const f32 az = a->m[14], ay = a->m[13], ax = a->m[12];
    const f32 uz = a->m[6], uy = a->m[5], ux = a->m[4];
    engine::Mat4 m;
    render::mat4_mul(&m, b, c);
    const f32 dy = f32(m.m[13]) - ay, dx = f32(m.m[12]) - ax, dz = f32(m.m[14]) - az;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (len <= 0.0f) {
        std::memmove(out, b, 0x40);   // @lib gow2 0036b3a4 memmove
        return;
    }
    const f32 dw = f32(m.m[15]) - f32(a->m[15]);
    engine::Mat4 r = *b;
    CollQuery2& q = coll_query2();
    q._00 = 0x80000000u;
    q.report = nullptr;
    q.mask = 0x00500000u;
    q.flags = 2u;
    q._10[1] = u32(w(o, 4));
    q._10[0] = 0u;
    q._10[2] = 0u;
    q.data = 0u;
    q._20 = 0u;
    const f32 nw = dw / len, ny = dy / len, nx = dx / len, nz = dz / len;
    const f32 k = rad * 16.0f;
    const f32 sy = std::fmaf(k, uy, ay), sx = std::fmaf(k, ux, ax), sz = std::fmaf(k, uz, az);
    const f32 reach = k + len;
    const engine::Vec4 from{sx, sy, sz, 0.0f};
    const engine::Vec4 to{std::fmaf(nx, reach, sx), std::fmaf(ny, reach, sy), std::fmaf(nz, reach, sz),
                          std::fmaf(nw, reach, 0.0f)};
    if (level_hit_segment2(u32(g_006b9ce8), from, to)) {
        CollHit2& h = coll_hit2();
        const f32 hx = h.normal.x, hy = h.normal.y, hz = h.normal.z;
        const f32 q1 = std::fmaf(hz, f32(c->m[6]), std::fmaf(hx, f32(c->m[4]), hy * f32(c->m[5])));
        const f32 q0 = std::fmaf(f32(c->m[2]), hz, std::fmaf(f32(c->m[0]), hx, f32(c->m[1]) * hy));
        const u32 mat = h.material;
        const s32 dmg = s32(u32(w(p8(mat + u32(g_00576850)), 0)));
        const f32 vw = std::fmaf(q0, c->m[3], q1 * f32(c->m[7]));
        const f32 vx = std::fmaf(q0, c->m[0], q1 * f32(c->m[4]));
        const f32 vy = std::fmaf(q0, c->m[1], q1 * f32(c->m[5]));
        const f32 vz = std::fmaf(q0, c->m[2], q1 * f32(c->m[6]));
        r.m[15] = std::fmaf(vw, 16.0f, f32(b->m[15]));
        r.m[12] = std::fmaf(vx, 16.0f, f32(b->m[12]));
        r.m[13] = std::fmaf(vy, 16.0f, f32(b->m[13]));
        r.m[14] = std::fmaf(vz, 16.0f, f32(b->m[14]));
        if (dmg > 0) {
            auto* fx = static_cast<u8*>(engine::find_named_hash2(w(p8(mat + u32(g_0057685c)), 0), nullptr));
            u8* pa = p8(u32(w(p8(u32(g_00577968)), 4)));
            engine::vcall<void>(pa, 10, f32(f64(dmg)));
            const bool dead = f32(*reinterpret_cast<be<f32>*>(pa + 0x170)) <= 0.0f;
            hv_move_event2(p8(u32(w(flyer, 0x1f8))), dead ? 0xd : 0x10, 0, -1, -1, 0, addr_of(fx));
        }
    }
    *out = r;
}

}

extern "C" {
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_0054ed2c;
}

namespace gowc::game {
u32 held_target2();                                     // 0x11f430
s32 target_in_screen_reach2(u8* t);                     // 0x816f8
void screen_joint_xy_c9(u8* out, u8* o);                // 0x11f494
void screen_rider_stance_c9(engine::Vec4* out, u8* o);  // 0x1212a8
void peg_flight_edge_push_c11(u8* so, u8* st);          // 0x12392c

namespace {
bool moves_200(u8* a) {
    u8* hv = p8(u32(w(a, 0x1c0)));
    u32 bits = u32(w(p8(u32(w(hv, 0x44))), 0x5c)) & 0x200;
    u8* head = hv + 0xa8;
    for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) bits |= u32(w(p8(u32(w(n, 8))), 0x2b0)) & 0x200;
    return bits != 0;
}
}

// @gow2 00128204
void peg_flight_steer_c12(engine::Mat4* out, u8* so, u8* ctl, engine::Vec4 v) {
    alignas(16) u8 st[0x60] = {};
    u8* g = p8(u32(g_00576790) + 0x1d0);
    for (u32 i = 0; i < 16; i += 4) f(st, i) = f(so, 0x640 + i);
    f(st, 0x1c) = 1.0f;
    f(st, 0x3c) = 1.0f;
    w(st, 0x40) = addr_of(g);
    f(st, 0x48) = f(ctl, 0x50);
    f(st, 0x4c) = f(ctl, 0x54);
    f(st, 0x20) = v.x;
    f(st, 0x24) = v.y;
    f(st, 0x28) = v.z;
    f(st, 0x2c) = v.w;
    screen_joint_xy_c9(st, p8(u32(w(so, 4))));
    const u32 held = held_target2();
    for (u32 i = 0; i < 16; ++i) out->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    w(st, 0x44) = held;
    f(st, 0x10) = -f32(f(so, 0x668));
    f(st, 0x14) = f(so, 0x664);
    f(st, 0x50) = f(so, 0x4e0);
    w(st, 0x18) = 0u;
    w(st, 0x1c) = 0u;
    if (!u32(w(p8(u32(g_005761f4)), 0x3b0))) f(st, 0x4c) = -f32(f(st, 0x4c));
    if (moves_200(p8(u32(w(p8(u32(g_00577968)), 4)))) || moves_200(p8(u32(w(so, 4)))) || u32(g_00576758)) {
        w(st, 0x48) = 0u;
        w(st, 0x4c) = 0u;
    }
    const f32 g0 = f(g, 0);
    for (u32 i = 0x20; i < 0x30; i += 4) f(st, i) = f32(f(st, i)) * g0;
    const u32 fl = w(so, 0x68c);
    if (!(fl & 4)) {
        const f32 edge = f(st, 0x50);
        const f32 kx = (f32(f(st, 0x20)) / edge + f32(f(st, 0x48))) * -0.05f;
        const f32 ky = (f32(f(st, 0x24)) / edge + f32(f(st, 0x4c))) * -0.05f;
        f(so, 0x668) = std::fmaf(f32(f(so, 0x668)), 0.95f, kx);
        f(so, 0x664) = std::fmaf(f32(f(so, 0x664)), 0.95f, ky);
    } else {
        const f32 kx = f32(f(st, 0x48)) * -0.02f, ky = f32(f(st, 0x4c)) * -0.02f;
        f(so, 0x668) = std::fmaf(f32(f(so, 0x668)), 0.98f, kx);
        f(so, 0x664) = std::fmaf(f32(f(so, 0x664)), 0.98f, ky);
    }
    f(st, 0x14) = f(so, 0x664);
    w(st, 0x1c) = 0u;
    w(st, 0x18) = 0u;
    f(st, 0x10) = -f32(f(so, 0x668));
    f32 k = 1.0f;
    if (((fl & 1) || (fl & 0x40)) && u32(w(so, 0x660))) k = f(p8(u32(w(so, 0x660))), 0x38);
    if (const u32 b = so[0x6c0]) {
        f32 share = 1.0f;
        const s32 steps = s8(g[0x78]);
        if (s32(b) < steps) share = f32(s32(b)) / f32(steps);
        k = k * (1.0f - share * (1.0f - f32(f(g, 0x74))));
    }
    if (k < 1.0f) {
        f(so, 0x684) = k;
    } else {
        const f32 cur = f(so, 0x684);
        if (cur < 1.0f)
            f(so, 0x684) = cur + engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(p8(u32(w(so, 0x3c)))), 0);
        else
            f(so, 0x684) = 1.0f;
    }
    if (!(k <= 1.0f)) f(so, 0x684) = k * f32(f(so, 0x684));
    const f32 s = f(so, 0x684);
    for (u32 i = 0x10; i < 0x20; i += 4) f(st, i) = f32(f(st, i)) * s;
    const f32 sy = f32(f(g, 0x2c)) * 16.0f, sx = f32(f(g, 0x28)) * 16.0f;
    const f32 rate = node_rate(so);
    const f32 r0 = rate * 0.0f;
    f(st, 0x1c) = f32(f(st, 0x1c)) * r0;
    f(st, 0x14) = f32(f(st, 0x14)) * (sy * rate);
    f(st, 0x10) = f32(f(st, 0x10)) * (sx * rate);
    f(st, 0x18) = f32(f(st, 0x18)) * r0;
    peg_flight_edge_push_c11(so, st);
    if (const u32 h = w(st, 0x44); h && target_in_screen_reach2(p8(h))) peg_screen_slow_near_c12(so, st);
    if (u32(g_0054ed2c)) {
        u8* gg = p8(u32(w(st, 0x40)));
        const u32 f2 = w(so, 0x68c);
        f32 tz = f32(f(gg, 0x30)) / 360.0f * 6.2831855f;
        f32 tx = f32(f(gg, 0x34)) / 360.0f * 6.2831855f;
        u8* d = p8(u32(w(so, 0x660)));
        if ((f2 & 1) && d) {
            const f32 t = f(so, 0x69c), dur = f(d, 0x1c), sp = f(so, 0x684);
            if (t < dur) {
                const f32 e = std::fmaf(t / dur, sp - 1.0f, 1.0f);
                tx = tx * e;
                tz = tz * e;
            } else {
                tz = tz * sp;
                tx = tx * sp;
            }
        } else if ((f2 & 0x40) && d) {
            const f32 e = std::fmaf(f32(f(so, 0x69c)) / f32(f(d, 0x1c)), f32(f(so, 0x684)) - 1.0f, 1.0f);
            tx = tx * e;
            tz = tz * e;
        }
        engine::mat_rotate_x(out, tx * f32(f(so, 0x664)));
        engine::mat_rotate_z(out, tz * f32(f(so, 0x668)));
    }
    u8* a = p8(u32(w(so, 4)));
    if (u32(w(a, 0x16c)) & 0x02000000) {
        const f32 py = f(a, 0xf4), px = f(a, 0xf0), pz = f(a, 0xf8);
        const f32 bx = -f32(f(so, 0x478)), bz = -f32(f(so, 0x480)), by = -f32(f(so, 0x47c));
        const f32 ax = f(so, 0x468), az = f(so, 0x470), ay = f(so, 0x46c);
        const f32 d0 = f(so, 0x650), d1 = f(so, 0x654);
        f(so, 0x658) = f32(f(so, 0x658)) + 0.0f;
        f(so, 0x65c) = f32(f(so, 0x65c)) + 0.0f;
        const f32 cz = std::fmaf(by, ax, -(bx * ay));
        const f32 cy = std::fmaf(bx, az, -(bz * ax));
        const f32 cx = std::fmaf(bz, ay, -(by * az));
        f(so, 0x654) = std::fmaf(pz, az, std::fmaf(px, ax, py * ay)) + d1;
        f(so, 0x650) = std::fmaf(cz, pz, std::fmaf(cx, px, cy * py)) + d0;
        u8* a2 = p8(u32(w(so, 4)));
        for (u32 i = 0; i < 16; i += 4) f(a2, 0xf0 + i) = 0.0f;
        w(a2, 0x16c) = u32(w(a2, 0x16c)) & ~0x06000000u;
    }
    if (!(u32(w(so, 0x68c)) & 4)) {
        const f32 bx = f32(f(st, 0x10)) + f32(f(st, 0)), by = f32(f(st, 0x14)) + f32(f(st, 4));
        const f32 bz = f32(f(st, 0x18)) + f32(f(st, 8)), bw = f32(f(st, 0x1c)) + f32(f(st, 0xc));
        const f32 r = node_rate(so);
        const f32 y = std::fmaf(r, f32(f(so, 0x654)), by), x = std::fmaf(r, f32(f(so, 0x650)), bx);
        const f32 z = std::fmaf(r, f32(f(so, 0x658)), bz), ww = std::fmaf(r, f32(f(so, 0x65c)), bw);
        out->m[13] = y + f32(f(st, 0x24));
        out->m[12] = f32(f(st, 0x20)) + x;
        out->m[14] = z + f32(f(st, 0x28));
        out->m[15] = ww + f32(f(st, 0x2c));
    } else {
        out->m[13] = f(st, 4);
        out->m[12] = f(st, 0);
        out->m[14] = f(st, 8);
        out->m[15] = f(st, 0xc);
    }
    for (u32 i = 0; i < 16; i += 4) f(so, 0x650 + i) = f32(f(so, 0x650 + i)) * 0.95f;
    engine::Vec4 sp;
    screen_rider_stance_c9(&sp, so);
    const f32 oy = f32(sp.y) + f32(out->m[13]), ox = f32(out->m[12]) + f32(sp.x), oz = f32(sp.z) + f32(out->m[14]);
    const f32 edge = f(st, 0x50);
    out->m[15] = 1.0f;
    out->m[13] = oy;
    out->m[12] = ox;
    out->m[14] = oz;
    const f32 jy = f32(f(st, 0x34)) + oy, jx = f32(f(st, 0x30)) + ox, jz = f32(f(st, 0x38)) + oz;
    const f32 len = std::sqrt(std::fmaf(jz, jz, std::fmaf(jx, jx, jy * jy)));
    if (!(len <= edge)) {
        f32 nz = jz, ny = jy, nx = jx;
        if (len != 0.0f) {
            const f32 q = 1.0f / len;
            nz = jz * q;
            nx = jx * q;
            ny = jy * q;
        }
        out->m[15] = 1.0f;
        out->m[14] = std::fmaf(edge, nz, -f32(f(st, 0x38)));
        out->m[12] = std::fmaf(nx, edge, -f32(f(st, 0x30)));
        out->m[13] = std::fmaf(edge, ny, -f32(f(st, 0x34)));
    }
}

}

namespace gowc::game {
namespace {
void damped_tilt(engine::Mat4* m, u8* so) {
    u8* g = p8(u32(g_00576790) + 0x1d0);
    const f32 sy = f32(f(so, 0x664)) * 0.95f;
    const f32 sx = f32(f(so, 0x668)) * 0.95f;
    const f32 ax = f(g, 0x34), az = f(g, 0x30);
    f(so, 0x664) = sy;
    f(so, 0x668) = sx;
    for (u32 i = 0; i < 16; ++i) m->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    const f32 tz = az / 360.0f * 6.2831855f;
    engine::mat_rotate_x(m, ax / 360.0f * 6.2831855f * sy);
    engine::mat_rotate_z(m, tz * f32(f(so, 0x668)));
}
f32 own_rate(u8* so) {
    return engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(p8(u32(w(so, 0x3c)))), 0);
}
}

// @gow2 00128b58
void peg_flight_frame_c12(engine::Mat4* out, u8* so, u8* ctl) {
    const u32 fl = w(so, 0x68c);
    u8* tgt = nullptr;
    if (!(fl & 0x100)) {
        const u32 h = w(so, 0x694);
        if (!(h & 0xe0000000u)) {
            u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
            if (u32(w(e, 0)) == h) {
                u8* o = p8(u32(w(e, 8)));
                if (o && !(u32(w(o, 0x16c)) & 0x8000)) tgt = o;
            }
        }
        if (!tgt) {
            w(so, 0x68c) = u32(fl) & ~0x80u;
            peg_flight_steer_c12(out, so, ctl, engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f});
            return;
        }
    }
    engine::Mat4 m;
    damped_tilt(&m, so);
    const f32 px = f(so, 0x640), py = f(so, 0x644);
    f32 tx, ty, tz;
    if (!tgt) {
        tx = px;
        ty = py;
        tz = 0.0f;
        const f32 l = std::sqrt(std::fmaf(px, px, py * py) + 0.0f);
        if (l > 0.0f) {
            const f32 edge = f(so, 0x4e0);
            if (l > edge) {
                ty = py / l * edge;
                tx = px / l * edge;
                tz = 0.0f / l * edge;
            }
        }
    } else {
        const f32 gy = f(tgt, 0x84), gx = f(tgt, 0x80), gz = f(tgt, 0x88), gw = f(tgt, 0x8c);
        engine::Mat4 fr, inv;
        flight_frame(&fr, so);
        render::mat4_inverse_affine(&inv, &fr);
        const auto I = [&inv](u32 i, u32 j) { return f32(inv.m[i * 4 + j]); };
        ty = std::fmaf(gw, I(3, 1), std::fmaf(gz, I(2, 1), std::fmaf(gx, I(0, 1), gy * I(1, 1))));
        tx = std::fmaf(gw, I(3, 0), std::fmaf(gz, I(2, 0), std::fmaf(gx, I(0, 0), gy * I(1, 0))));
        tz = std::fmaf(gw, I(3, 2), std::fmaf(gz, I(2, 2), std::fmaf(gx, I(0, 2), gy * I(1, 2))));
    }
    const f32 dy = ty - py, dx = tx - px, dz = tz - f32(f(so, 0x648));
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    f32 step;
    if (!tgt) {
        step = own_rate(so) * 480.0f;
        if (dist < 1.0f) w(so, 0x68c) = u32(w(so, 0x68c)) & ~0x180u;
        if (dist < step) step = dist;
    } else {
        step = own_rate(so) * 1280.0f;
        if (!(dist >= step)) step = dist;
    }
    if (dist > 0.0f) {
        m.m[15] = 1.0f;
        m.m[13] = std::fmaf(step, dy / dist, f32(f(so, 0x644)));
        m.m[12] = std::fmaf(step, dx / dist, f32(f(so, 0x640)));
        m.m[14] = std::fmaf(step, dz / dist, f32(f(so, 0x648)));
    } else {
        m.m[12] = tx;
        m.m[13] = ty;
        m.m[14] = tz;
        m.m[15] = 1.0f;
    }
    *out = m;
}

}

#include "gow1/core/quat.h"

namespace gowc::math {
void quat_slerp2(f32 t, f32 spins, be<f32>* out, const be<f32>* a, be<f32>* b);   // 0x2b77e0
}

namespace gowc::game {
f32 peg_spline_walk_c11(const u8* seg, f32 t0, u8* dist, u8* dir, u8* pos);   // 0x124824
void peg_spline_point_c11(u8* out, const u8* seg, f32 t);                      // 0x124288
void peg_flight_heading_c11(u8* out, const u8* rec, f32 t);                    // 0x124028
s32 peg_flight_next_point_c11(u8* r, u8* arg);                                 // 0x127340
s32 peg_flight_next_path_c11(u8* r, u8* arg);                                  // 0x126c48

namespace {
void xf(const engine::Mat4& m, f32 x, f32 y, f32 z, f32 w, f32 o[4]) {
    for (u32 j = 0; j < 4; ++j)
        o[j] = std::fmaf(z, f32(m.m[8 + j]), std::fmaf(x, f32(m.m[j]), y * f32(m.m[4 + j]))) + f32(m.m[12 + j]) * w;
}
void put(u8* at, const f32 v[4]) {
    for (u32 j = 0; j < 4; ++j) f(at, j * 4) = v[j];
}
}

// @gow2 001296b4
s32 peg_flight_path_step_c12(f32 scale, u8* r, u8* arg) {
    if (!u32(w(r, 0x1f0))) {
        peg_flight_next_path_c11(r, arg);
        if (!u32(w(r, 0x1f0))) return 0;
    }
    engine::Mat4 F;
    for (u32 i = 0; i < 16; ++i) F.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    u8* path = p8(u32(w(r, 0x1f0)));
    if (u32(w(p8(u32(w(path, 0x20))), 8))) {
        u8* in = p8(u32(w(path, 0x18)));
        if (in && u32(w(in, 0xfc))) {
            u8* mdl = p8(u32(w(in, 0xfc)));
            const engine::Mat4* root = reinterpret_cast<const engine::Mat4*>(mdl);
            if (s32(u32(w(p8(u32(w(mdl, 0x64))), 0x18))) < 0)
                root = reinterpret_cast<const engine::Mat4*>(
                    p8(u32(w(mdl, 0x50)) + u32(u16(*reinterpret_cast<be<u16>*>(mdl + 0x8a))) * 64));
            const engine::Mat4* wm = reinterpret_cast<const engine::Mat4*>(in + 0x20);
            if (s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) != -1) {
                if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
                    engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
                wm = reinterpret_cast<const engine::Mat4*>(in + 0x70);
            }
            render::mat4_mul(&F, root, wm);
        }
    }
    const f32 nx = -f32(f(r, 0x16c)), ny = -f32(f(r, 0x170)), nz = -f32(f(r, 0x174)), nw = -f32(f(r, 0x178));
    const f32 ux = f(r, 0x15c), uy = f(r, 0x160), uz = f(r, 0x164), uw = f(r, 0x168);
    const f32 opw = f(r, 0x188), opz = f(r, 0x184), opy = f(r, 0x180), opx = f(r, 0x17c);
    const f32 c2 = std::fmaf(ny, ux, -(nx * uy));
    const f32 c0 = std::fmaf(nz, uy, -(ny * uz));
    const f32 c1 = std::fmaf(nx, uz, -(nz * ux));
    const f32 e0 = f(r, 0x60);
    const f32 speed = std::fmaf(f32(f(r, 0x64)) - e0, f32(f(r, 0x1cc)), e0) * scale;
    alignas(16) u8 dist[4];
    *reinterpret_cast<be<f32>*>(dist) = speed;
    const auto left = [&dist] { return f32(*reinterpret_cast<be<f32>*>(dist)); };
    s32 moved = 0;
    f32 t = f(r, 0x1cc);
    while (!(left() <= 0.0f)) {
        f(r, 0x1cc) = peg_spline_walk_c11(r, t, dist, r + 0x16c, r + 0x17c);
        alignas(16) u8 tmp[16];
        peg_spline_point_c11(tmp, r + 0xe8, f(r, 0x1cc));
        std::memcpy(r + 0x15c, tmp, 16);
        peg_flight_heading_c11(tmp, r, f(r, 0x1cc));
        std::memcpy(r + 0x18c, tmp, 16);
        if (left() <= 0.0f) {
            f(r, 0x1d0) = speed + f32(f(r, 0x1d0));
            t = f(r, 0x1cc);
            break;
        }
        moved = peg_flight_next_point_c11(r, arg);
        f(r, 0x1cc) = 0.0f;
        f(r, 0x1d0) = 0.0f;
        t = 0.0f;
    }
    {
        const f32 a = f(r, 0x1e0), b = f(r, 0x1e8);
        f(r, 0x1d4) = std::fmaf(f32(f(r, 0x1e4)) - a, t, a);
        f(r, 0x1d8) = std::fmaf(f32(f(r, 0x1ec)) - b, t, b);
    }
    {
        const f32 dx = f(r, 0x16c), dy = f(r, 0x170), dz = f(r, 0x174);
        f(r, 0x1dc) = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    }
    f32 vx = f32(f(r, 0x15c)) - f32(f(r, 0x17c));
    f32 vy = f32(f(r, 0x160)) - f32(f(r, 0x180));
    f32 vz = f32(f(r, 0x164)) - f32(f(r, 0x184));
    {
        const f32 l = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
        if (l != 0.0f) {
            const f32 k = 1.0f / l;
            vz *= k;
            vx *= k;
            vy *= k;
        }
    }
    f(r, 0x15c) = vx;
    f(r, 0x160) = vy;
    f(r, 0x164) = vz;
    f(r, 0x168) = f32(f(r, 0x168)) - f32(f(r, 0x188));
    {
        const f32 k = 1.0f / f32(f(r, 0x1dc));
        f(r, 0x174) = k * f32(f(r, 0x174));
        f(r, 0x16c) = k * f32(f(r, 0x16c));
        f(r, 0x178) = k * f32(f(r, 0x178));
        f(r, 0x170) = k * f32(f(r, 0x170));
    }
    {
        const f32 mz = -f32(f(r, 0x174)), mx = -f32(f(r, 0x16c)), my = -f32(f(r, 0x170));
        f32 sy = std::fmaf(mx, vz, -(mz * vx));
        f32 sz = std::fmaf(my, vx, -(mx * vy));
        f32 sx = std::fmaf(mz, vy, -(my * vz));
        const f32 l = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
        if (l != 0.0f) {
            const f32 k = 1.0f / l;
            sz *= k;
            sx *= k;
            sy *= k;
        }
        const f32 qy = std::fmaf(mz, sx, -(mx * sz));
        const f32 qx = std::fmaf(my, sz, -(mz * sy));
        const f32 qz = std::fmaf(mx, sy, -(my * sx));
        f32 o[4];
        xf(F, qx, qy, qz, 0.0f, o);
        put(r + 0x15c, o);
        xf(F, f(r, 0x16c), f(r, 0x170), f(r, 0x174), 0.0f, o);
        put(r + 0x16c, o);
        xf(F, f(r, 0x17c), f(r, 0x180), f(r, 0x184), 1.0f, o);
        put(r + 0x17c, o);
    }
    if (!moved) {
        be<f32> rows[12] = {c0, c1, c2, 0.0f, ux, uy, uz, uw, nx, ny, nz, nw};
        be<f32> qa[4], qb[4], q[4];
        math::mat3_to_quat(qa, rows);
        {
            const f32 Nx = -f32(f(r, 0x16c)), Ny = -f32(f(r, 0x170)), Nz = -f32(f(r, 0x174)), Nw = -f32(f(r, 0x178));
            const f32 Ux = f(r, 0x15c), Uy = f(r, 0x160), Uz = f(r, 0x164), Uw = f(r, 0x168);
            be<f32> nrows[12] = {std::fmaf(Uy, Nz, -(Uz * Ny)), std::fmaf(Uz, Nx, -(Ux * Nz)),
                                 std::fmaf(Ux, Ny, -(Uy * Nx)), 0.0f, Ux, Uy, Uz, Uw, Nx, Ny, Nz, Nw};
            math::mat3_to_quat(qb, nrows);
        }
        f(r, 0x188) = 1.0f;
        f(r, 0x180) = std::fmaf(f32(f(r, 0x180)) - opy, 0.9f, opy);
        f(r, 0x184) = std::fmaf(f32(f(r, 0x184)) - opz, 0.9f, opz);
        f(r, 0x17c) = std::fmaf(f32(f(r, 0x17c)) - opx, 0.9f, opx);
        math::quat_slerp2(0.9f, 0.0f, q, qa, qb);
        f32 x = q[0], y = q[1], z = q[2], ww = q[3];
        {
            const f32 l = std::sqrt(std::fmaf(ww, ww, std::fmaf(z, z, std::fmaf(x, x, y * y))));
            if (l != 0.0f) {
                y = y / l;
                z = z / l;
                ww = ww / l;
                x = x / l;
            }
        }
        const f32 x2 = x + x, z2 = z + z, y2 = y + y;
        f(r, 0x168) = 0.0f;
        const f32 xx = x2 * x, xw = x2 * ww, yw = y2 * ww, zw = z2 * ww, zy = z2 * y;
        const f32 a = std::fmaf(y2, y, xx);
        const f32 b = std::fmaf(z2, z, xx);
        const f32 dx = -std::fmaf(z2, x, yw);
        const f32 ux2 = std::fmaf(y2, x, -zw);
        f(r, 0x15c) = ux2;
        f(r, 0x164) = zy + xw;
        f(r, 0x160) = 1.0f - b;
        f(r, 0x16c) = dx;
        f(r, 0x178) = -0.0f;
        f(r, 0x170) = -(zy - xw);
        f(r, 0x174) = -(1.0f - a);
    } else {
        engine::Mat4 from, to;
        const f32 a[16] = {c0, c1, c2, 0.0f, ux, uy, uz, uw, nx, ny, nz, nw, opx, opy, opz, opw};
        for (u32 i = 0; i < 16; ++i) from.m[i] = a[i];
        const f32 Nx = -f32(f(r, 0x16c)), Ny = -f32(f(r, 0x170)), Nz = -f32(f(r, 0x174)), Nw = -f32(f(r, 0x178));
        const f32 Ux = f(r, 0x15c), Uy = f(r, 0x160), Uz = f(r, 0x164), Uw = f(r, 0x168);
        const f32 b[16] = {std::fmaf(Nz, Uy, -(Ny * Uz)), std::fmaf(Nx, Uz, -(Nz * Ux)), std::fmaf(Ny, Ux, -(Nx * Uy)),
                           0.0f, Ux, Uy, Uz, Uw, Nx, Ny, Nz, Nw,
                           f(r, 0x17c), f(r, 0x180), f(r, 0x184), f(r, 0x188)};
        for (u32 i = 0; i < 16; ++i) to.m[i] = b[i];
        peg_world_follow_c12(&from, &to);
    }
    {
        const f32 Nz = -f32(f(r, 0x174)), Nx = -f32(f(r, 0x16c)), Ny = -f32(f(r, 0x170));
        const f32 Uz = f(r, 0x164), Uy = f(r, 0x160), Ux = f(r, 0x15c);
        const f32 hy = f(r, 0x190), hx = -f32(f(r, 0x18c)), hz = -f32(f(r, 0x194));
        const f32 px = f(r, 0x17c), py = f(r, 0x180), pz = f(r, 0x184);
        f(r, 0x198) = 1.0f;
        const f32 cy = std::fmaf(Uz, Nx, -(Ux * Nz));
        const f32 cz = std::fmaf(Ux, Ny, -(Uy * Nx));
        const f32 cx = std::fmaf(Uy, Nz, -(Uz * Ny));
        const f32 ry = std::fmaf(Ny, hz, std::fmaf(cy, hx, Uy * hy));
        const f32 rz = std::fmaf(Nz, hz, std::fmaf(cz, hx, Uz * hy));
        const f32 rx = std::fmaf(Nx, hz, std::fmaf(cx, hx, Ux * hy));
        f(r, 0x190) = ry + py;
        f(r, 0x194) = rz + pz;
        f(r, 0x18c) = px + rx;
    }
    return 1;
}

}
