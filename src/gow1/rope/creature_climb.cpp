#include <bit>
#include <cmath>
#include "gow1/foe/actor_util.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/rope/creature.h"
#include "gow1/rope/rope.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/coll_query.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/engine/pc_frames.h"

extern "C" {
extern gowc::bep<void> g_0053a6b4;
extern gowc::be<gowc::u32> g_00563984;
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::f32> g_0050570c;
extern gowc::be<gowc::f32> g_00539c34;
extern gowc::be<gowc::u32> g_00539c3c;
extern gowc::be<gowc::u32> g_00539c50;
extern gowc::u8 g_0052bbc0[0x2c];               // +0x28
}

namespace gowc::engine {
struct C26Obj;
void c26_obj_play(C26Obj* o, u32 sound);   // 0x1af2f0
}

namespace gowc::math {
f32 atan2_xy(f32 x, f32 y);   // 0x1cb3e0
}

namespace gowc::rope {

RopeClimb g_rope_climb;   // @gow1 0053af40

namespace {
template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

u8* tdata(const Creature* c) { return ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(
    reinterpret_cast<const u8*>(c->tmpl.get()) + 8))); }
f32 tfloat(const Creature* c, u32 off) { return *reinterpret_cast<const be<f32>*>(tdata(c) + off); }

SkinnedRope* held_rope(Creature* c) { return engine::vcall<SkinnedRope*>(c, 6); }

u32 material_flags(u32 index) { return *ptr<be<u32>>(u32(g_00539c3c) + index); }

Vec4 row(const engine::Mat4& x, u32 i) { return Vec4{x.m[4 * i], x.m[4 * i + 1], x.m[4 * i + 2], x.m[4 * i + 3]}; }
void set_row(engine::Mat4& x, u32 i, Vec4 v) {
    x.m[4 * i] = v.x;
    x.m[4 * i + 1] = v.y;
    x.m[4 * i + 2] = v.z;
    x.m[4 * i + 3] = v.w;
}

void norm3(f32& x, f32& y, f32& z) {
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        x = x * inv;
        y = y * inv;
        z = z * inv;
    }
}

void set_move(Creature* c, u16 code) { fld<be<u16>>(c->stance.get(), 0xd8) = code; }

f32 creature_speed(Creature* c) { return std::fmaf(engine::vcall<f32>(c, 25), 0.25f, 0.75f) * f32(c->_158); }
}

// @gow1 00092efc
s32 rope_search_report() {
    RopeClimb& g = g_rope_climb;
    u8* in = static_cast<u8*>(engine::g_coll_hit.instance.get());
    if (!(u32(fld<be<u32>>(in, 0xec)) & 0xf0)) return engine::kCollContinue;
    const u32 joint = u16(engine::g_coll_hit.joint);
    u8* ring = fld<bep<u8>>(in, 0xf4).get();
    u32 h = 0;
    SkinnedRope* r = nullptr;
    for (u8* l = fld<bep<u8>>(ring, 0).get(); l != ring; l = fld<bep<u8>>(l, 0).get()) {
        const u32 lh = fld<be<u32>>(l, 8);
        if ((lh & 0xe0000000u) != 0x20000000u) continue;
        const u32 e = addr_of(g_0053a6b4.get()) + 8 + (lh & 0x1ff) * 12;
        if (u32(*ptr<be<u32>>(e)) != lh) continue;
        u8* obj = ptr<u8>(u32(*ptr<be<u32>>(e + 8)));
        if (u32(fld<be<u32>>(obj, 0x40)) != joint) continue;
        h = lh;
        r = reinterpret_cast<SkinnedRope*>(obj);
        if (r == g.rope.get()) return engine::kCollContinue;
        break;
    }
    if (!r) return engine::kCollContinue;
    f32 dist;
    if (!(rope_closest(r, g.point, &dist) < 24.0f)) return engine::kCollContinue;
    g.dist = dist;
    g.found = h;
    return engine::kCollStop;
}

// @gow1 00093094
Vec4* creature_rope_leap(Vec4* out, Creature* c, Vec4 a, Vec4 p) {
    RopeClimb& g = g_rope_climb;
    const f32 ax = a.x, ay = a.y, az = a.z;
    f32 px = p.x, py = p.y, pz = p.z, pw = p.w;
    if (s32(u32(c->state)) < 0) {
        const f32 step = g_0052b750;
        g.time = std::fmaf(step, creature_speed(c), g.time);
    }
    const u32 st = c->state;
    if ((u32(c->_2f8) & 1) && !(st & 0x40000)) {
        if (st & 0x20000) {
            if (!(s32(st) < 0 && f32(g.time) <= 0.5f) && fld<be<u32>>(c->anim_ctl.get(), 0x4c) == 0)
                creature_stand(c, 2);
        } else if (SkinnedRope* r = held_rope(c); r && !(f32(g.time) <= 0.5f)) {
            const be<f32>* prev = c->xf_prev.m;
            const f32 qw = prev[15], qz = prev[14], qy = prev[13], qx = prev[12];
            c->_13c.x = 0.1f;
            c->_13c.y = std::bit_cast<f32>(0x3f8e38dau);
            c->state = u32(c->state) | 0x20000000u;
            c->_248.y = tfloat(c, 0x140) * 16.0f;
            c->_248.z = tfloat(c, 0x144) * 16.0f;
            const f32 vx = r->_18.x, vy = r->_18.y, vz = r->_18.z, vw = r->_18.w;
            const f32 cy = std::fmaf(vz, 0.0f, -(vx * 0.0f));
            const f32 cz = vx - vy * 0.0f;
            const f32 cx = vy * 0.0f - vz;
            const Vec4 sides[4] = {{-vx, -vy, -vz, -vw}, {-cx, -cy, -cz, -0.0f}, {vx, vy, vz, vw}, {cx, cy, cz, 0.0f}};
            const s16 kind = r->tweaks->dir_type;
            u32 first = 0, stride = 1;
            if (kind == 1) {
                stride = 2;
            } else if (kind != 0) {
                first = 1;
                stride = 2;
            }
            u32 best = first;
            f32 most = -1.0f;
            for (u32 i = first; i <= 3; i += stride) {
                const f32 s = std::fmaf(-az, sides[i].z, std::fmaf(-ax, sides[i].x, -ay * f32(sides[i].y)));
                if (!(most >= s)) {
                    most = s;
                    best = i;
                }
            }
            set_row(c->xf, 0, sides[(best - 1) & 3]);
            set_row(c->xf, 2, sides[best]);
            be<f32>* m = c->xf.m;
            const f32 uy = c->_248.y, uz = c->_248.z;
            const f32 velx = std::fmaf(uy, m[4], -f32(m[8]) * uz);
            const f32 vely = std::fmaf(uy, m[5], -f32(m[9]) * uz);
            const f32 velz = std::fmaf(uy, m[6], -f32(m[10]) * uz);
            const f32 velw = std::fmaf(uy, m[7], -f32(m[11]) * uz);
            c->vel = Vec4{velx, vely, velz, velw};
            f32 k = f32(c->rope_dist) * 0.25f;
            if (!(k <= 1.0f)) k = 1.0f;
            px = qx;
            py = qy;
            pz = qz;
            pw = qw;
            rope_set_anchor(r, u32(s32(c->rope_anchor)),
                            Vec4{k * (-velx * 5.0f), k * (-vely * 5.0f), k * (-velz * 5.0f), k * (-velw * 5.0f)});
            creature_get_up(c);
            if (!(u32(c->state) & 0x10000)) c->flags = u32(c->flags) | 0x1000000;
        }
    }
    *out = Vec4{px, py, pz, pw};
    return out;
}

// @gow1 00093640
void creature_rope_catch(Creature* c, u32 mask) {
    if (!(u32(c->state) & 0x4c)) return;
    RopeClimb& g = g_rope_climb;
    const be<f32>* m = c->xf.m;
    const f32 h = c->size.y;
    const f32 x = std::fmaf(h, m[4], m[12]);
    const f32 y = std::fmaf(h, m[5], m[13]);
    const f32 z = std::fmaf(h, m[6], m[14]);
    const f32 w = std::fmaf(h, m[7], m[15]);
    g.found = 0;
    g.point = Vec4{x, y, z, w};
    SkinnedRope* held = held_rope(c);
    g.rope = !(f32(c->_290) <= 0.0f) ? held : nullptr;
    engine::CollQuery& q = engine::g_coll_query;
    q._10[5] = 0;
    q._00 = mask;
    q.report = rope_search_report;
    q._10[1] = addr_of(c->instance.get());
    q.mask = 0;
    q.flags = 0;
    q._10[0] = 0;
    q._10[2] = 0;
    q._10[3] = 0;
    q._10[4] = 0;
    engine::level_touch_spheres(ptr<engine::ObjClass>(u32(g_00563984)), g.point, 32.0f);
    if (!g.found) return;
    if (!creature_rope_grab(c, g.found, g.dist)) return;
    SkinnedRope* r = held_rope(c);
    g.row0 = row(c->xf, 0);
    g_0050570c = 0.25f;
    g.row2 = row(c->xf, 2);
    g.time = 0.0f;
    c->flags = u32(c->flags) & ~0x8000u;
    const u32 rf = r->flags;
    if (rf & kRopeFrozen) {
        c->state = (u32(c->state) & 0xfd80ffffu) | 0x10000;
    } else if (!(rf & kRopePinned)) {
        c->flags = u32(c->flags) | 0x4000;
        c->state = u32(c->state) & ~0x70000u;
        c->flags = u32(c->flags) | 0x2000000;
    } else {
        Vec4 pa, pb;
        bool up;
        if (!(rf & kRopePinHold)) {
            c->state = (u32(c->state) & 0xfd80ffffu) | 0x20000;
            rope_point_at(&pa, r, f32(c->rope_dist) + 0.25f);
            rope_point_at(&pb, r, c->rope_dist);
            f32 dx = f32(pa.x) - f32(pb.x), dy = 0.0f, dz = f32(pa.z) - f32(pb.z);
            const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, 0.0f)));
            if (len != 0.0f) {
                const f32 inv = 1.0f / len;
                dz = dz * inv;
                dx = dx * inv;
                dy = inv * 0.0f;
            }
            up = !(std::fmaf(dz, c->xf.m[10], std::fmaf(dx, c->xf.m[8], dy * f32(c->xf.m[9]))) <= 0.0f);
        } else {
            c->state = (u32(c->state) & 0xfd80ffffu) | 0x40000;
            rope_point_at(&pa, r, r->length);
            rope_point_at(&pb, r, 0.0f);
            up = !(f32(pa.y) - f32(pb.y) <= 0.0f);
        }
        if (up) c->flags = u32(c->flags) & ~0x2000u;
        else c->flags = u32(c->flags) | 0x2000;
        c->_13c.x = 0.1f;
        c->_13c.y = 1.0f;
        c->state = u32(c->state) | 0x20000000u;
    }
    creature_rope_move(c);
    c->_13c.z = 0.1f;
    fld<be<u32>>(c, 0x14c) = 0;
    c->_13c.w = std::bit_cast<f32>(0x3f8e38dau);
    c->state = u32(c->state) | 0x40000000u;
    c->flags = u32(c->flags) | 0x10000000;
}

// @gow1 00093ae4
void creature_rope_set_xform(Creature* c, Vec4 p) {
    const u32 st = c->state;
    if ((st & 0x40000) || (st & 0x10000) || (st & 0x20000)) {
        foe::actor_place_smooth(0.0f, c, p, c->xf);
        return;
    }
    const RopeClimb& g = g_rope_climb;
    f32 ux = g.up.x, uy = g.up.y, uz = g.up.z;
    const f32 uw = g.up.w;
    {
        const f32 len = std::sqrt(std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            uz = uz * inv;
            ux = ux * inv;
            uy = uy * inv;
        }
    }
    const be<f32>* m = c->xf.m;
    const f32 m0 = m[0], m1 = m[1], m2 = m[2];
    f32 ay = std::fmaf(m2, ux, -(m0 * uz));
    f32 ax = std::fmaf(m1, uz, -(uy * m2));
    f32 az = std::fmaf(uy, m0, -(m1 * ux));
    {
        const f32 len = std::sqrt(std::fmaf(az, az, std::fmaf(ax, ax, ay * ay)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            az = az * inv;
            ax = ax * inv;
            ay = ay * inv;
        }
    }
    f32 by = std::fmaf(uz, ax, -(az * ux));
    f32 bx = std::fmaf(uy, az, -(uz * ay));
    f32 bz = std::fmaf(ay, ux, -(uy * ax));
    {
        const f32 len = std::sqrt(std::fmaf(bz, bz, std::fmaf(bx, bx, by * by)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            bz = bz * inv;
            bx = bx * inv;
            by = by * inv;
        }
    }
    engine::Mat4 xf;
    set_row(xf, 0, Vec4{bx, by, bz, 0.0f});
    set_row(xf, 1, Vec4{ux, uy, uz, uw});
    set_row(xf, 2, Vec4{ax, ay, az, 0.0f});
    set_row(xf, 3, row(c->xf, 3));
    foe::actor_place_smooth(c->size.y, c, p, xf);
}

// @gow1 00093e44
Vec4* creature_rope_climb(Vec4* out, Creature* c, Vec4 d, Vec4 face) {
    const f32 dx = d.x, dy = d.y, dz = d.z, dw = d.w;
    const f32 fx = face.x, fy = face.y, fw = face.w;
    SkinnedRope* r = held_rope(c);
    if (!r) {
        c->flags = u32(c->flags) & ~0x10000000u;
        *out = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        return out;
    }
    RopeClimb& g = g_rope_climb;
    const f32 step = g_0052b750;
    const f32 dt = step * creature_speed(c);
    c->_238 = 0;
    c->_23c = -1;
    const bool tied = (u32(c->_2f8) >> 4) & 1;
    const f32 end = f32(r->length) - 0.25f;
    be<f32>* m = c->xf.m;

    if (u32(c->state) & 0x40000) {
        c->_248.x = 0.0f;
        c->_248.y = 0.0f;
        const f32 rate = dt * (tfloat(c, 0x164) * 16.0f);
        c->_248.z = engine::ease_speed(tfloat(c, 0x160) * 16.0f, c->_248.z, rate, rate, 0.0f);
        f32 dd = dt * (f32(c->_248.z) * 0.0625f);
        if (!(u32(c->flags) & 0x2000)) dd = -dd;
        f32 v = dd + f32(c->rope_dist);
        if (!(v > 0.25f)) v = 0.25f;
        if (!(v < end)) v = end;
        c->rope_dist = v;
    } else {
        const f32 old_y = c->_248.y;
        c->_248 = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        const u32 st = c->state;
        enum { kInput, kBelow, kStay } how;
        if (st & 0x20000) how = kBelow;
        else if (st & 0x10000) how = kInput;
        else if (u32(c->flags) & 0x8000) how = kInput;
        else how = tied ? kStay : kInput;

        if (how != kStay) {
            f32 delta = 0.0f;
            if (how == kBelow) {
                u8* ctl = c->anim_ctl.get();
                const bool flag8 = fld<be<u32>>(ctl, 0x4c) != 0
                                       ? (fld<u8>(fld<bep<u8>>(ctl, 0x54).get(), 0x12) & 8) != 0
                                       : (u16(fld<be<u16>>(fld<bep<u8>>(ctl, 0x3c).get(), 0x34)) & 8) != 0;
                if (flag8 && !(dw <= 0.25f)) {
                    f32 k = dw * -std::fmaf(dz, m[10], std::fmaf(dx, m[8], dy * f32(m[9])));
                    if (k < 0.0f) {
                        for (u32 i = 0; i < 4; ++i) {
                            m[8 + i] = -f32(m[8 + i]);
                            m[i] = -f32(m[i]);
                        }
                        const f32 r2x = m[8], r2y = m[9], r2z = m[10], r0x = m[0], r0y = m[1], r0z = m[2];
                        f32 ux = std::fmaf(r2y, r0z, -(r2z * r0y));
                        f32 uy = std::fmaf(r2z, r0x, -(r2x * r0z));
                        f32 uz = std::fmaf(r2x, r0y, -(r2y * r0x));
                        norm3(ux, uy, uz);
                        set_row(c->xf, 1, Vec4{ux, uy, uz, 0.0f});
                        c->flags = u32(c->flags) ^ 0x2000;
                        k = -k;
                        c->_13c.x = 0.1f;
                        c->_13c.y = std::bit_cast<f32>(0x3f8e38dau);
                        c->state = u32(c->state) | 0x20000000u;
                    }
                    c->_248.z = foe::snap_min_size(k * tfloat(c, 0x158) * 16.0f, tfloat(c, 0x15c) * 16.0f);
                    delta = dt * (f32(c->_248.z) * 0.0625f);
                    if (!(u32(c->flags) & 0x2000)) delta = -delta;
                }
            } else {
                u32 fl = c->flags;
                const f32 vert = -(fy * fw);
                if (!(std::fabs(vert) >= 0.1f) && std::fabs(fw * fx) < 0.1f) {
                    fl &= ~0x2000000u;
                    c->flags = fl;
                }
                if (!(fl & 0x2000000)) {
                    if ((u32(c->flags2) & 0x8000) && !(fl & 0x8000) && vert > 0.8f) {
                        c->flags = fl | 0x8000;
                        c->_248.y = 0.0f;
                    }
                    fl = c->flags;
                    if (!(fl & 0x8000)) {
                        c->_248.y = foe::snap_min_size(vert * tfloat(c, 0x138) * 16.0f, tfloat(c, 0x13c) * 16.0f);
                    } else {
                        const f32 hi = tfloat(c, 0x14c) * 16.0f;
                        f32 v;
                        if (vert > 0.8f) {
                            v = std::fmaf(dt, tfloat(c, 0x150) * 16.0f, old_y);
                            if (v <= 0.0f) v = 0.0f;
                            if (!(v < hi)) v = hi;
                        } else {
                            v = std::fmaf(dt, tfloat(c, 0x154) * -16.0f, old_y);
                            if (v <= 0.0f) v = 0.0f;
                            else if (!(v < hi)) v = hi;
                            if (v == 0.0f) c->flags = fl & ~0x8000u;
                        }
                        c->_248.y = v;
                    }
                    delta = dt * (f32(c->_248.y) * 0.0625f);
                }
            }
            Vec4 top, here, next;
            rope_point_at(&top, r, 0.0f);
            rope_point_at(&here, r, c->rope_dist);
            const f32 lo = (u32(c->state) & 0x10000) ? 0.5f : 0.25f;
            f32 t = delta + f32(c->rope_dist);
            const f32 hi = end - 0.01f;
            if (!(lo < t)) t = lo;
            const f32 target = (t >= hi) ? hi : t;
            rope_point_at(&next, r, target);
            f32 ax = f32(here.x) - f32(top.x), ay = f32(here.y) - f32(top.y), az = f32(here.z) - f32(top.z);
            norm3(ax, ay, az);
            f32 bx = f32(next.x) - f32(here.x), by = f32(next.y) - f32(here.y), bz = f32(next.z) - f32(here.z);
            norm3(bx, by, bz);
            f32 k = std::fmaf(bz, az, std::fmaf(ax, bx, ay * by));
            k = k * k;
            k = k * k;
            const f32 dist = c->rope_dist;
            c->rope_dist = std::fmaf(k, target - dist, dist);
        }
    }

    creature_rope_update(c);
    Vec4 p;
    rope_point_at(&p, r, c->rope_dist);
    const f32 px = p.x, py = p.y, pz = p.z, pw = p.w;
    const f32 sy = c->size.y;
    const f32 qx = px - sy * f32(m[4]), qy = py - sy * f32(m[5]), qz = pz - sy * f32(m[6]), qw = pw - sy * f32(m[7]);
    const f32 ly = c->point.y;
    f32 rx, ry, rz, rw;
    if (!(u32(c->flags) & 0x10000000)) {
        const f32 inv = 1.0f / dt;
        c->vel = Vec4{(qx - f32(m[12])) * inv, (qy - f32(m[13])) * inv, (qz - f32(m[14])) * inv,
                      (qw - f32(m[15])) * inv};
        rx = std::fmaf(ly, m[4], m[12]);
        ry = std::fmaf(ly, m[5], m[13]);
        rz = std::fmaf(ly, m[6], m[14]);
        rw = std::fmaf(ly, m[7], m[15]);
    } else {
        c->vel = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        rx = std::fmaf(ly, m[4], qx);
        ry = std::fmaf(ly, m[5], qy);
        rz = std::fmaf(ly, m[6], qz);
        rw = std::fmaf(ly, m[7], qw);
    }

    if (u32(c->state) & 0x60000) {
        Vec4 a;
        rope_point_at(&a, r, f32(c->rope_dist) + 0.25f);
        f32 x = f32(a.x) - px, y = 0.0f, z = f32(a.z) - pz, w = f32(a.w) - pw;
        norm3(x, y, z);
        if (u32(c->flags) & 0x2000) {
            x = -x;
            y = -y;
            z = -z;
            w = -w;
        }
        set_row(c->xf, 2, Vec4{x, y, z, w});
        const f32 r1x = m[4], r1y = m[5], r1z = m[6];
        f32 ox = std::fmaf(z, r1y, -(y * r1z));
        f32 oy = std::fmaf(x, r1z, -(z * r1x));
        f32 oz = std::fmaf(y, r1x, -(x * r1y));
        norm3(ox, oy, oz);
        set_row(c->xf, 0, Vec4{ox, oy, oz, 0.0f});
    } else if (!tied && !(u32(c->flags) & 0x8000)) {
        const u32 fl = c->flags;
        const f32 vx = r->_18.x, vy = r->_18.y, vz = r->_18.z, vw = r->_18.w;
        const f32 cy = std::fmaf(vz, 0.0f, -(vx * 0.0f));
        const f32 cz = vx - vy * 0.0f;
        const f32 cx = vy * 0.0f - vz;
        const Vec4 sides[4] = {{-vx, -vy, -vz, -vw}, {-cx, -cy, -cz, -0.0f}, {vx, vy, vz, vw}, {cx, cy, cz, 0.0f}};
        const s16 kind = r->tweaks->dir_type;
        u32 first = 0, stride = 1;
        if (kind == 1) {
            stride = 2;
        } else if (kind != 0) {
            first = 1;
            stride = 2;
        }
        const f32 r2x = m[8], r2y = m[9], r2z = m[10];
        u32 best = first;
        f32 most = -1.0f;
        for (u32 i = first; i <= 3; i += stride) {
            const f32 s = std::fmaf(r2z, sides[i].z, std::fmaf(r2x, sides[i].x, r2y * f32(sides[i].y)));
            if (!(most >= s)) {
                most = s;
                best = i;
            }
        }
        if (!(fl & 0x2000000) && f32(c->_13c.x) == 1.0f) {
            bool turned = false;
            if (stride == 2) {
                u32 to = first;
                f32 m2 = -1.0f;
                for (u32 i = first; i <= first + 2; i += 2) {
                    const f32 s = std::fmaf(-dz, sides[i].z, std::fmaf(-dx, sides[i].x, -dy * f32(sides[i].y)));
                    if (!(m2 >= s)) {
                        m2 = s;
                        to = i;
                    }
                }
                if (best != to) {
                    best = to;
                    turned = true;
                }
            } else {
                const f32 k = fw * fx;
                if (k > 0.5f || !(k >= -0.5f)) {
                    best = (k < 0.0f ? best - 1 : best + 1) & 3;
                    turned = true;
                }
            }
            if (turned) {
                c->_13c.x = 0.1f;
                c->_13c.y = std::bit_cast<f32>(0x3f8e38dau);
                c->state = u32(c->state) | 0x20000000u;
            }
        }
        set_row(c->xf, 0, sides[(best - 1) & 3]);
        set_row(c->xf, 2, sides[best]);
    }

    bool hold = true;
    if (!(f32(c->rope_dist) >= end)) {
        creature_rope_move(c);
        Vec4 b, e;
        creature_rope_leap(&b, c, d, Vec4{rx, ry, rz, rw});
        creature_rope_move_to(&e, c, Vec4{std::fmaf(dt, c->vel.x, b.x), std::fmaf(dt, c->vel.y, b.y),
                                          std::fmaf(dt, c->vel.z, b.z), std::fmaf(dt, c->vel.w, b.w)});
        rx = e.x;
        ry = e.y;
        rz = e.z;
        rw = e.w;
        hold = (u32(c->state) & 0x400) != 0;
    } else {
        c->vel = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        creature_stand(c, 2);
        hold = (u32(c->state) & 0x400) != 0;
    }

    if (!hold) {
        creature_rope_let_go(c, 0);
        c->_280 = 0;
        c->_13c.x = 0.1f;
        c->_13c.y = std::bit_cast<f32>(0x3f8e38dau);
        c->state = u32(c->state) | 0x20000000u;
        c->flags = u32(c->flags) & ~0x4000u;
    } else if (!(u32(c->state) & 0x70000) && fld<be<u32>>(r->script.get(), 8) != 0) {
        f32 kick = tfloat(c, 0x148) * f32(c->rope_dist);
        Vec4 top;
        rope_point_at(&top, r, 0.0f);
        const f32 tx = top.x, ty = top.y, tz = top.z;
        const f32 ux = tx - px, uy = ty - py, uz = tz - pz;
        g.up = Vec4{ux, uy, uz, f32(top.w) - pw};
        const auto up_dot = [&](f32 r2x, f32 r2y, f32 r2z) {
            f32 x = ux, y = uy, z = uz;
            norm3(x, y, z);
            return std::fmaf(z, r2z, std::fmaf(x, r2x, y * r2y));
        };
        const auto across = [&](f32 r0x, f32 r0y, f32 r0z, f32& nx, f32& ny, f32& nz) {
            ny = std::fmaf(r0x, uz, -(r0z * ux));
            nx = std::fmaf(r0z, uy, -(r0y * uz));
            nz = std::fmaf(r0y, ux, -(r0x * uy));
            norm3(nx, ny, nz);
        };
        f32 nx, ny, nz;
        const f32 left = g_0050570c;
        if (!(left <= 0.0f)) {
            c->flags = u32(c->flags) | 0x4000;
            const f32 r0x = g.row0.x, r0y = g.row0.y, r0z = g.row0.z;
            const f32 r2x = g.row2.x, r2y = g.row2.y, r2z = g.row2.z;
            across(r0x, r0y, r0z, nx, ny, nz);
            const f32 sx = std::fmaf(-uz, r2y, -(-uy * r2z));
            const f32 sy2 = std::fmaf(-ux, r2z, -(-uz * r2x));
            const f32 sz = std::fmaf(-uy, r2x, -(-ux * r2y));
            const f32 s = std::fmaf(sz, r0z, std::fmaf(sx, r0x, sy2 * r0y));
            const f32 two = left + left;
            const f32 k = up_dot(r2x, r2y, r2z);
            if (s > 0.0f) kick = (k <= 0.1f) ? kick * two : 0.0f;
            else kick = (k >= -0.1f) ? two * -kick : 0.0f;
            g_0050570c = left - dt;
        } else {
            across(m[0], m[1], m[2], nx, ny, nz);
            const u32 fl = c->flags;
            if ((fl & 0x8000) || !tied) {
                kick = 0.0f;
            } else {
                c->flags = fl | 0x2000000;
                const f32 vx = c->vel.x, vy = c->vel.y, vz = c->vel.z;
                const f32 wx = std::fmaf(uz, vy, -(uy * vz));
                const f32 wy = std::fmaf(ux, vz, -(uz * vx));
                const f32 wz = std::fmaf(uy, vx, -(ux * vy));
                const f32 s = std::fmaf(wz, m[2], std::fmaf(wx, m[0], wy * f32(m[1])));
                const f32 k = up_dot(m[8], m[9], m[10]);
                if (s > 0.0f) kick = (k <= 0.1f) ? kick : 0.0f;
                else kick = (k >= -0.1f) ? -kick : 0.0f;
            }
        }
        const f32 r2x = m[8], r2y = m[9], r2z = m[10];
        const f32 vx = c->vel.x, vy = c->vel.y, vz = c->vel.z;
        const f32 along = -std::fmaf(rz - tz, r2z, std::fmaf(rx - tx, r2x, (ry - ty) * r2y));
        const f32 speed = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, 0.0f)));
        const bool slow = s32(g.step) == -1 ? !(std::fabs(along) >= 16.0f) && speed < 24.0f
                                            : !(std::fabs(along) >= 8.0f) && !(speed >= 16.0f);
        if (slow) {
            g.step = -1;
            c->flags = u32(c->flags) & ~0x4000u;
        } else {
            const f32 back = std::fmaf(-r2z, vz, std::fmaf(-r2y, vy, -(r2x * vx)));
            s32 q;
            if (back >= 0.0f) q = !(along <= 0.0f) ? 0 : 3;
            else q = along > 0.0f ? 1 : 2;
            const s32 prev = g.phase;
            if (q < prev && !(prev == 3 && q == 0)) q = prev;
            if (tied && ((prev == 1 && q == 2) || (prev == 3 && q == 0))) {
                if (void* s = engine::find_named(r->tweaks->swing_sound))
                    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(c->body.get()), addr_of(s));
            }
            g.phase = q;
            if (u32(c->flags) & 0x4000) {
                g.step = tied ? q : -2;
            } else {
                g.step = (tied && !(along <= 0.0f) && back >= 0.0f) ? -3 : -2;
                c->flags = u32(c->flags) | 0x4000;
            }
        }
        be<f32>& push = fld<be<f32>>(c, 0x280);
        const f32 cur = push;
        // PC: a tenth of the way per 1/60 s of game time, not per frame: pc_ease
        const f32 v = std::fmaf(kick - cur, engine::pc_ease(0.1f), cur);
        push = v;
        rope_set_anchor(r, u32(s32(c->rope_anchor)), Vec4{v * nx, v * ny, v * nz, v * 0.0f});
    } else {
        c->flags = u32(c->flags) & ~0x4000u;
        g.step = -1;
    }
    c->flags = u32(c->flags) & ~0x10000000u;
    *out = Vec4{rx, ry, rz, rw};
    return out;
}

// @gow1 0009543c
void creature_wall_set(Creature* c, u32 fresh, u32 side) {
    if (fresh) {
        c->state = u32(c->state) & ~0x700000u;
        c->_2a8 = std::bit_cast<f32>(0x3fc90fd8u);
        c->flags = u32(c->flags) & ~0x8000u;
    }
    c->flags = u32(c->flags) & ~0x20u;
    c->state = (u32(c->state) & 0xfffff800u) | 0x20;
    if (side & 2) {
        c->flags = (u32(c->flags) | 0x100) & ~0x200u;
        c->state = u32(c->state) | 0x1000;
    } else if (side & 4) {
        c->flags = (u32(c->flags) | 0x200) & ~0x100u;
        c->state = u32(c->state) | 0x1000;
    } else {
        c->flags = u32(c->flags) & ~0x300u;
        c->state = u32(c->state) & ~0x1000u;
    }
    c->flags = u32(c->flags) & ~0x1000000u;
    const u32 mat = material_flags(c->_224);
    u32 st;
    if (mat & 0x80000) {
        st = (u32(c->state) & 0xfd80ffffu) | 0x200000;
    } else {
        const u32 old = c->state;
        st = old & ~0x200000u;
        c->state = st;
        if (mat & 0x10000004) {
            st = (st & 0xfd80ffffu) | 0x100000;
        } else {
            st = old & ~0x300000u;
            c->state = st;
            if (mat & 0x10) st = (st & 0xfd80ffffu) | 0x400000;
            else st = old & ~0x700000u;
        }
    }
    c->state = st;
    auto by_sign = [](f32 v, u16 still, u16 pos, u16 neg) -> u16 {
        if (v < 0.0f) return neg;
        if (v <= 0.0f) return still;
        return pos;
    };
    if (st & 0x100000) {
        const u16 code = by_sign(c->_248.x, 0x35, 0x36, 0x37);
        c->_150 = tfloat(c, 0x168);
        set_move(c, code);
        return;
    }
    if (st & 0x200000) {
        const u16 code = by_sign(c->_248.x, 0x38, 0x39, 0x3a);
        c->_150 = tfloat(c, 0x168);
        set_move(c, code);
        return;
    }
    if (st & 0x400000) {
        if (u32(c->flags) & 0x8000) {
            c->_150 = std::bit_cast<f32>(0x551184e7u);
            set_move(c, 0x4d);
            return;
        }
        const u16 code = by_sign(c->_248.y, 0x48, 0x49, 0x4a);
        c->_150 = tfloat(c, 0x124);
        set_move(c, code);
        return;
    }
    const u32 fl = c->flags;
    u16 code;
    if (fl & 0x100) {
        code = 0x1f;
    } else if (fl & 0x200) {
        code = 0x20;
    } else if (fl & 0x800) {
        c->flags = fl & ~0x800u;
        code = 0x23;
    } else if (fl & 0x1000) {
        c->flags = fl & ~0x1000u;
        code = 0x24;
    } else {
        code = (f32(c->_248.x) == 0.0f && f32(c->_248.y) == 0.0f) ? 0x1e : 0x1d;
    }
    c->_150 = tfloat(c, 0x110);
    set_move(c, code);
}

// @gow1 00095770
void creature_wall_start(Creature* c) {
    c->flags = u32(c->flags) & 0xfefffcffu;
    c->state = u32(c->state) & ~0x600000u;
    const u32 wall = material_flags(c->_224);
    const u32 ground = material_flags(c->_220);
    const u32 ledge = ground & 0x10000004u;
    const f32 deflt = *reinterpret_cast<const be<f32>*>(g_0052bbc0 + 0x28);
    if (!(wall & 0x18) && ledge) {
        const f32 t = tfloat(c, 0x22c);
        u32 fl = c->flags;
        if (t == 0.0f) {
            fl |= 0x400;
            c->flags = fl;
            c->_28c = deflt;
        } else if (!(fl & 0x400) || f32(c->_28c) == 0.0f) {
            fl |= 0x400;
            c->flags = fl;
            c->_28c = t;
        }
        c->flags = fl | 0x40;
        set_move(c, (ledge & 4) ? 0x30 : 0x33);
    } else {
        u16 code = 0xd;
        if (!(u32(c->state) & 0x4c)) {
            const f32 v = *ptr<be<f32>>(u32(c->_220) + u32(g_00539c50));
            u32 fl = c->flags;
            if (v == 0.0f) {
                fl |= 0x400;
                c->flags = fl;
                c->_28c = deflt;
            } else if (!(fl & 0x400) || f32(c->_28c) == 0.0f) {
                fl |= 0x400;
                c->flags = fl;
                c->_28c = v;
            }
            c->flags = fl & ~0x40u;
            const f32 x = c->_248.x;
            if (x < 0.0f) code = 0xf;
            else if (x <= 0.0f) code = 0xc;
            else code = 0xe;
        }
        set_move(c, code);
    }
    c->state = (u32(c->state) & 0xfffff800u) | 0x10;
    c->_150 = tfloat(c, 0x104);
}

// @gow1 00095958
void creature_drop_from_wall(Creature* c) {
    c->_288 = 4.0f;
    c->flags = u32(c->flags) | 0x20;
    c->state = (u32(c->state) & 0xfffff800u) | 8;
}

// @gow1 00095980
Vec4* creature_wall_drop_step(Vec4* out, Creature* c, Vec4 p) {
    if (!(u32(c->state) & 0x300000)) {
        const f32 dy = f32(p.y) - f32(c->_108.y);
        const bool down = dy < -0.0001f || (!(dy >= 0.0001f) && f32(c->_248.y) < 0.0f);
        if (down) {
            be<f32> cos_up;
            const Vec4 from{c->_108.x, c->_108.y, c->_108.z, c->_108.w};
            if (creature_land_test(c, &p, from, 0x8000000, &cos_up) != 0) {
                if (f32(cos_up) <= f32(g_00539c34) ||
                    (material_flags(c->_220) & 0x20020u)) {
                    c->_238 = 0;
                    c->_23c = -1;
                } else {
                    c->flags = u32(c->flags) | 0x20;
                    c->_288 = 0.25f;
                    c->_13c.x = 0.15f;
                    c->_13c.y = std::bit_cast<f32>(0x3f96872bu);
                    c->vel.y = 0.0f;
                    c->state = u32(c->state) | 0x20000000u;
                    u8* ctl = c->anim_ctl.get();
                    bool stop = true;
                    if (fld<be<u32>>(ctl, 0x4c) != 0) {
                        if (fld<u8>(fld<bep<u8>>(ctl, 0x54).get(), 0x13) == 2) stop = false;
                        else if (f32(fld<be<f32>>(fld<bep<u8>>(ctl, 0x48).get(), 0x164)) <= 0.0f) stop = false;
                    }
                    if (stop) game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(ctl));
                    creature_land_plain(c);
                }
            }
        }
    }
    *out = p;
    return out;
}

// @gow1 00095b7c
f32 creature_wall_anim(f32 spd, Creature* c) {
    const u32 st = c->state;
    const f32 base = c->_15c;
    f32 b = c->_2a4;
    f32 w3 = 0.0f;
    f32 w7;
    f32 a1 = base;
    if ((st & 0x300000) || (st & 0x10)) {
        w7 = std::fabs(f32(c->_248.x)) * 0.0625f;
    } else if (st & 0x400000) {
        w7 = 0.0f;
        if (!(u32(c->flags) & 0x8000)) {
            const f32 y = f32(c->xf.m[13]) * 0.03125f;
            f32 frac = y - f32(s32(y));
            if (frac < 0.0f) frac = frac + 1.0f;
            a1 = frac;
        }
    } else {
        const f32 lx = c->_248.x, ly = c->_248.y;
        w7 = std::sqrt(std::fmaf(lx, lx, ly * ly) + 0.0f) * 0.0625f;
        f32 hx = lx / (tfloat(c, 0x10c) * 16.0f);
        bool hx_zero = false;
        if (hx <= -1.0f) {
            hx = -1.0f;
        } else if (hx < 1.0f) {
            hx_zero = hx == 0.0f;
        } else {
            hx = 1.0f;
        }
        f32 hy = ly / (tfloat(c, 0x110) * 16.0f);
        if (hy <= -1.0f) hy = -1.0f;
        else if (!(hy < 1.0f)) hy = 1.0f;
        const f32 pi = std::bit_cast<f32>(0x40490fd8u), two_pi = std::bit_cast<f32>(0x40c90fd8u);
        f32 ang;
        if (hx_zero && hy == 0.0f) {
            ang = c->_2a8;
        } else {
            const f32 sum = std::fabs(hx) + std::fabs(hy);
            f32 ny = hy / sum, nx = hx / sum;
            const f32 len = std::sqrt(std::fmaf(ny, ny, std::fmaf(nx, nx, 0.0f)));
            if (len != 0.0f) {
                const f32 inv = 1.0f / len;
                ny = ny * inv;
                nx = nx * inv;
            }
            const f32 to = math::atan2_xy(ny, nx);
            const f32 cur = c->_2a8;
            f32 d = to - cur;
            if (d > pi) d = (to - two_pi) - cur;
            else if (!(d >= -pi)) d = (to + two_pi) - cur;
            ang = std::fmaf(d, (spd / std::bit_cast<f32>(0x3c888889u)) * 0.075f, cur);
            if (ang > pi) ang = ang - two_pi;
            else if (!(ang >= -pi)) ang = ang + two_pi;
            c->_2a8 = ang;
        }
        const f32 q = std::bit_cast<f32>(0x3fc90fd8u), nq = std::bit_cast<f32>(0xbfc90fd8u);
        if (ang > q) {
            b = (ang - q) / nq;
            w3 = 1.0f - std::fabs(b);
        } else if (ang > 0.0f) {
            b = ang / nq + 1.0f;
            w3 = 1.0f - std::fabs(b);
        } else if (ang > nq) {
            b = ang / q + 1.0f;
            w3 = std::fabs(b) - 1.0f;
        } else {
            b = (ang + q) / q;
            w3 = std::fabs(b) - 1.0f;
        }
    }
    return foe::stance_frame(a1, b, w3, 0.0f, 0.0f, 0.0f, w7, c->_154, spd / f32(g_0052b750), c->stance.get(), c);
}

}
