#include <bit>
#include <cmath>
#include <cstdio>
#include "gow1/foe/actor_util.h"
#include "gow1/rope/creature.h"
#include "gow1/engine/collision.h"
#include "gow1/core/trig.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/engine/coll_query.h"
#include "engine/game/frame_rows.h"

extern "C" {
extern gowc::u8 g_0052bbc0[0x2c];               // +0x28
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::f32> g_00539bf8;
extern gowc::be<gowc::u32> g_00539c3c;
extern gowc::be<gowc::u32> g_00539c40;
extern gowc::be<gowc::u32> g_00563984;
}

namespace gowc::engine {
Vec4* actor_point(Vec4* out, Actor* a, Vec4 off, f32 t);   // 0x46fb8
}

namespace gowc::rope {

using engine::Vec4;

namespace {
template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

f32 tfloat(const Creature* c, u32 off) {
    const u8* d = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(c->tmpl.get()) + 8)));
    return *reinterpret_cast<const be<f32>*>(d + off);
}

void set_move(Creature* c, u16 code) { fld<be<u16>>(c->stance.get(), 0xd8) = code; }

f32 creature_speed(Creature* c) { return std::fmaf(engine::vcall<f32>(c, 25), 0.25f, 0.75f) * f32(c->_158); }

f32 default_grip() { return *reinterpret_cast<const be<f32>*>(g_0052bbc0 + 0x28); }

f32 ground_reach(const Creature* c) { return std::fmaf(1.0f - tfloat(c, 0x1ec), c->size.y, -f32(c->point.y)); }

bool clip_flag8(Creature* c) {
    u8* ctl = c->anim_ctl.get();
    if (fld<be<u32>>(ctl, 0x4c) != 0) return (fld<u8>(fld<bep<u8>>(ctl, 0x54).get(), 0x12) & 8) != 0;
    return (u16(fld<be<u16>>(fld<bep<u8>>(ctl, 0x3c).get(), 0x34)) & 8) != 0;
}
}

be<u32> g_plunge_blocked;   // @gow1 0053af98

// @gow1 00097a78
void creature_fall_move(Creature* c) {
    c->flags = u32(c->flags) & 0xfefffcffu;
    c->state = (u32(c->state) & 0xfffff800u) | 0x200;
    if (!clip_flag8(c)) {
        c->_150 = 0.0f;
        return;
    }
    u16 move;
    if (u32(c->state) & 0x4000) {
        const u32 tie = c->_180;
        move = (tie & 8) ? 0x5e : (tie & 0x40) ? 0x62 : 0x26;
    } else if (u32(c->flags) & 0x40000) {
        c->_150 = 0.0f;
        move = 0x2a;
    } else if (u32(c->flags) & 0x80000) {
        c->_150 = c->_2ac;
        move = 0x2c;
    } else {
        const f32 lx = c->_248.x, ly = c->_248.y, lz = c->_248.z;
        if (std::sqrt(std::fmaf(lz, lz, std::fmaf(lx, lx, ly * ly))) <= 1.6f) {
            move = 0x27;
        } else {
            const f32 vx = c->vel.x, vy = c->vel.y, vz = c->vel.z;
            const f32 fast = std::fmaf(tfloat(c, 0x1d4), 16.0f, 16.0f);
            move = fast < std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy))) ? 0x2c : 0x26;
        }
        c->_150 = tfloat(c, 0x1d4);
    }
    set_move(c, move);
}

// @gow1 00097c68
void creature_land_move(Creature* c) {
    c->flags = u32(c->flags) & 0xfef3fcffu;
    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c->anim_ctl.get()));
    c->state = (u32(c->state) & 0xfffff800u) | 0x100;
    u16 move;
    if (u32(c->flags) & 0x100000) move = f32(c->vel.y) >= 0.0f ? 0x26 : 0x2e;
    else move = f32(c->_248.z) <= 1.6f ? 0x28 : 0x26;
    set_move(c, move);
    c->_150 = tfloat(c, 0x1d4);
}

// @gow1 00097e58
void creature_wall_fall_step(Creature* c, Vec4 p) {
    c->flags = u32(c->flags) & ~0x400000u;
    const f32 grip = *reinterpret_cast<const be<f32>*>(g_0052bbc0 + 0x28);
    fld<be<f32>>(c, 0x21c) = grip;
    const f32 h = ground_reach(c);
    const Vec4 from = c->_108;
    if (creature_water_test(c, &p, from, h, 0, 0) != 0) {
        creature_land_move(c);
        f32 vy = f32(c->vel.y) * 0.4f;
        if (vy <= -64.0f) vy = -64.0f;
        c->vel.y = vy;
        c->_288 = 1.0f;
        c->_2a4 = 0.0f;
        c->_248.y = 0.0f;
        c->flags = u32(c->flags) | 0x20;
    }
    if (f32(fld<be<f32>>(c, 0x21c)) != f32(*reinterpret_cast<const be<f32>*>(g_0052bbc0 + 0x28)) &&
        (u32(c->state) & 0x4c))
        c->flags = u32(c->flags) | 0x400000;
}

// @gow1 00097c0c
s32 plunge_report() {
    const u32 m = engine::g_coll_hit.material;
    if (m != 0 && (u32(*ptr<be<u32>>(m + u32(g_00539c3c))) & 0x2000002u) == 2) return 0;
    g_plunge_blocked = 1;
    return engine::kCollContinue;
}

// @gow1 00097d4c
void creature_touch_down(Creature* c) {
    c->flags = u32(c->flags) & 0xfee3fcffu;
    c->state = u32(c->state) & ~0x1000u;
    c->flags = u32(c->flags) & ~0x200000u;
    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c->anim_ctl.get()));
    c->state = (u32(c->state) & 0xfffff800u) | 0x80;
    const f32 lx = c->_248.x, ly = c->_248.y, lz = c->_248.z;
    set_move(c, std::sqrt(std::fmaf(lz, lz, std::fmaf(lx, lx, ly * ly))) <= 1.6f ? 0x28 : 0x29);
    c->_150 = tfloat(c, 0x1d8);
}

// @gow1 00097fc8
Vec4* creature_jump_collide(Vec4* out, Creature* c, Vec4 p) {
    if (u32(c->state) & 0x380) {
        be<f32> tmp;
        const f32 y0 = p.y;
        const f32 vy0 = c->vel.y;
        if (creature_ground_test(c, &p, c->_108, 0x8020000u, &tmp) != 0) {
            const f32 lim = f32(fld<be<f32>>(c, 0x21c)) - ground_reach(c);
            if (lim < f32(p.y)) {
                creature_land_plain(c);
            } else if (!(y0 <= f32(p.y))) {
                p.y = y0;
                c->vel.y = vy0;
            }
        }
        if (creature_ceiling_test(c, &p, c->_108, 0x8020000u, &tmp) != 0) {
            const u32 st = c->state;
            if ((st & 0x80) || ((u32(c->flags2) & 0x20) && (st & 0x100))) creature_fall_move(c);
        }
    }
    *out = p;
    return out;
}

// @gow1 000981d8
u32 creature_plunge_path(f32 t1, f32 t2, Creature* c, Vec4 p) {
    const f32 g = (f32(g_00539bf8) * -16.0f) * 0.5f;
    const f32 s1 = t1 * t1, s2 = t2 * t2;
    const f32 z1 = s1 * 0.0f, z2 = s2 * 0.0f;
    const Vec4& v = c->vel;
    engine::CollQuery& q = engine::g_coll_query;
    q._00 = 0xff94e00cu;
    q.report = plunge_report;
    q.flags = 2;
    q._10[1] = addr_of(c->instance.get());
    q._10[5] = 0;
    g_plunge_blocked = 0;
    q.mask = 0;
    q._10[0] = 0;
    q._10[2] = 0;
    q._10[3] = 0;
    q._10[4] = 0;
    const Vec4 a{std::fmaf(t1, v.x, p.x) + z1, std::fmaf(g, s1, std::fmaf(t1, v.y, p.y)),
                 std::fmaf(t1, v.z, p.z) + z1, std::fmaf(t1, v.w, p.w) + z1};
    const Vec4 b{std::fmaf(t2, v.x, p.x) + z2, std::fmaf(g, s2, std::fmaf(t2, v.y, p.y)),
                 std::fmaf(t2, v.z, p.z) + z2, std::fmaf(t2, v.w, p.w) + z2};
    const u32 r = gowc::engine::level_hit_segment(gowc::ptr<gowc::engine::ObjClass>(u32(g_00563984)), a, b);
    if (r == 0 && !u32(g_plunge_blocked)) gowc::engine::level_hit_segment(gowc::ptr<gowc::engine::ObjClass>(u32(g_00563984)), p, a);
    if (u32(g_plunge_blocked)) {
        c->flags = u32(c->flags) | 0x200000;
        return 0;
    }
    return r != 0;
}

// @gow1 00098408
void creature_plunge(Creature* c) {
    if (!(u32(c->flags) & 0x100000)) {
        c->_13c.x = 0.1f;
        c->_13c.y = 1.11111f;
        c->state = u32(c->state) | 0x20000000u;
        c->timer = 0.0f;
    } else {
        const f32 t = c->timer;
        const f32 step = g_0052b750;
        c->timer = std::fmaf(step, creature_speed(c), t);
    }
    c->_220 = 0;
    c->_22c = 0;
    c->_1fc = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    c->_23c = 0;
    c->_238 = 0;
    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c->anim_ctl.get()));
    c->state = (u32(c->state) & 0xfffff800u) | 8;
    c->flags = u32(c->flags) | 0x100000;
    c->state = u32(c->state) | 0x1000;
    set_move(c, 0x2d);
    c->_150 = std::bit_cast<f32>(0x551184e7u);
    c->_2a4 = 0.0f;
}

// @gow1 0009854c
u32 creature_plunge_check(Creature* c, Vec4 p) {
    const u32 fl = c->flags;
    if (!(fl & 0x100000)) {
        if ((fl & 0x200000) || fld<be<u32>>(c->anim_ctl.get(), 0x4c) != 0) return 0;
        u32 hit;
        if (f32(c->vel.y) < -(tfloat(c, 0xc4) * 16.0f)) hit = creature_plunge_path(0.35f, 0.4f, c, p);
        else if (f32(c->_248.z) > 80.0f) hit = creature_plunge_path(0.2f, 0.35f, c, p);
        else return 0;
        if (hit == 0) return 0;
    }
    creature_plunge(c);
    return 1;
}

// @gow1 00098674
Vec4* creature_jump_ground_step(Vec4* out, Creature* c, Vec4 p) {
    c->flags = u32(c->flags) & ~0x400000u;
    const f32 h = ground_reach(c);
    const u32 st = c->state;
    if (!(st & 0x380)) {
        if (f32(c->vel.y) <= 0.0f) {
            fld<be<f32>>(c, 0x21c) = default_grip();
            if (creature_water_test(c, &p, c->_108, h, 0, 0) != 0) {
                creature_land_move(c);
                const f32 vy = f32(c->vel.y) * 0.4f;
                c->vel.y = vy > -64.0f ? vy : -64.0f;
                c->_288 = 1.0f;
                c->_2a4 = 0.0f;
                c->_248.y = 0.0f;
                c->flags = u32(c->flags) | 0x20;
            }
            if (f32(fld<be<f32>>(c, 0x21c)) != default_grip()) c->flags = u32(c->flags) | 0x400000;
        }
    } else if ((st & 0x80) || (st & 0x100)) {
        if (f32(c->vel.y) >= 0.0f) {
            c->flags = u32(c->flags) & ~0x100000u;
            c->state = u32(c->state) & ~0x1000u;
        }
        const f32 grip0 = fld<be<f32>>(c, 0x21c);
        if (creature_water_test(c, &p, c->_108, h, 0, 1) == 0) {
            creature_land_move(c);
            if ((u32(c->flags2) & 0x20) && (u32(c->_2f8) & 0x40) && f32(c->_248.y) <= 0.0f &&
                !(u32(c->state) & 0x4000000))
                creature_fall_move(c);
        } else {
            creature_touch_down(c);
            if (f32(fld<be<f32>>(c, 0x21c)) >= grip0 && (u32(c->flags2) & 0x20) && (u32(c->_2f8) & 0x40) &&
                f32(c->_248.y) <= 0.0f)
                creature_fall_move(c);
        }
    } else {
        const Vec4 v0 = c->vel;
        const Vec4 p0 = p;
        if (creature_water_test(c, &p, c->_108, h, 0, 1) == 0) {
            creature_fall_move(c);
        } else if (!((tfloat(c, 0x1d4) * 16.0f) * 0.5f <= f32(v0.y))) {
            creature_touch_down(c);
            fld<be<u32>>(c, 0x14c) = 0;
            c->_13c.z = 0.1f;
            c->_13c.w = 1.0f;
            c->state = u32(c->state) | 0x40000000u;
        } else {
            creature_plunge(c);
            f32 k = ((tfloat(c, 0xc4) * 16.0f) * 1.5f) / f32(v0.y);
            if (k > 2.0f) k = 2.0f;
            c->vel = Vec4{k * f32(v0.x), k * f32(v0.y), k * f32(v0.z), k * f32(v0.w)};
            p = p0;
        }
        if (u32(c->state) & 0x200) {
            const u32 fl = c->flags;
            if (fl & 0x80000) {
                const f32 t = c->timer;
                const f32 step = g_0052b750;
                const f32 left = t - step * creature_speed(c);
                c->timer = left;
                if (left <= 0.0f) c->flags = u32(c->flags) & ~0x80000u;
            } else if ((u32(c->_2f8) & 0x800) && (u32(c->flags2) & 0x200000)) {
                if (fl & 0x40000) {
                    const f32 t = c->timer;
                    const f32 step = g_0052b750;
                    c->timer = std::fmaf(step, creature_speed(c), t);
                } else {
                    c->flags = fl | 0x40000;
                    c->timer = 0.0f;
                }
            } else if (fl & 0x40000) {
                const u32 f2 = fl & ~0x40000u;
                c->flags = f2;
                if (!(u32(c->state) & 0x4000000)) {
                    const f32 lo = tfloat(c, 0x1f8);
                    f32 k = (f32(c->timer) - lo) / (tfloat(c, 0x1fc) - lo);
                    if (k > 0.0f) {
                        if (!(k < 1.0f)) k = 1.0f;
                        c->flags = f2 | 0x80000;
                        const f32 s0 = tfloat(c, 0x200);
                        const f32 spd = std::fmaf(k, tfloat(c, 0x204) - s0, s0);
                        c->_2ac = spd;
                        const f32 t0 = tfloat(c, 0x208);
                        c->timer = std::fmaf(k, tfloat(c, 0x20c) - t0, t0) + 1.0f;
                        const f32 ly = c->_248.y;
                        const f32 base = tfloat(c, 0x1d4);
                        const f32 rest = std::fmaf(base, 16.0f, -std::fabs(ly));
                        c->_248.w = 0.0f;
                        c->_248.x = 0.0f;
                        const f32 r = spd / base;
                        c->_248.z = r * rest;
                        c->_248.y = r * ly;
                    }
                }
            }
        }
    }
    *out = p;
    return out;
}

// @gow1 00098cc8
void creature_jump_face(Creature* c, Vec4 p) {
    const f32 k = f32(c->_248.z) + 24.0f;
    const be<f32>* m = c->xf.m;
    const f32 fw = m[11], fz = m[10], fx = m[8];
    f32 y;
    if (!(u32(c->flags) & 0x100000)) {
        y = c->_248.y;
    } else if (u32(c->state) & 0x100) {
        y = c->vel.y;
    } else {
        const f32 d = f32(c->vel.y) * 0.4f;
        y = d <= -128.0f ? -128.0f : d;
    }
    const Vec4 eye{0.0f, 0.0f, 0.0f, 1.0f};
    const Vec4 up{0.0f, 1.0f, 0.0f, 0.0f};
    const Vec4 at{-fx * k, y, -fz * k, -fw * k};
    engine::Mat4 look, frame;
    engine::mat_look_at(&look, eye, at, up, f32(c->_2a4) * tfloat(c, 0x1f4), &frame);
    foe::actor_place_smooth(f32(c->size.y) * 0.5f, c, p, frame);
}

namespace {
void upright_frame(Creature* c, Vec4 fwd) {
    Vec4* r = reinterpret_cast<Vec4*>(c->xf.m);
    r[2] = fwd;
    r[1] = Vec4{0.0f, 1.0f, 0.0f, 0.0f};
    {
        const f32 fx = r[2].x, fy = r[2].y, fz = r[2].z, fw = r[2].w;
        f32 ox = fx, oy = fy, oz = fz;
        const f32 len = std::sqrt(std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            oz = fz * inv;
            ox = inv * fx;
            oy = fy * inv;
        }
        r[2] = Vec4{ox, oy, oz, fw};
    }
    const f32 fz = r[2].z, ux = r[1].x, fy = r[2].y, fx = r[2].x, uz = r[1].z, uy = r[1].y;
    const f32 yy = std::fmaf(uz, fx, -(ux * fz));
    const f32 xx = std::fmaf(uy, fz, -(uz * fy));
    const f32 zz = std::fmaf(ux, fy, -(uy * fx));
    f32 ox = xx, oy = yy, oz = zz;
    const f32 len = std::sqrt(std::fmaf(zz, zz, std::fmaf(xx, xx, yy * yy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        oz = zz * inv;
        ox = xx * inv;
        oy = yy * inv;
    }
    r[0] = Vec4{ox, oy, oz, 0.0f};
}

void frame_from_forward(Creature* c) { engine::frame_from_forward(c->xf.m); }
}

// @gow1 00095ec8
Vec4* creature_wall_catch(Vec4* out, Creature* c, Vec4 p, Vec4 d) {
    const f32 dx = d.x, dy = d.y, dz = d.z;
    u32 st = c->state;
    const u32 ladder0 = (st & 0x20) ? (st >> 22) & 1 : 0;
    if ((st & 1) || (st & 2) || (st & 0x80) || (st & 0x20)) {
        c->flags = u32(c->flags) & ~0x400u;
        fld<be<f32>>(c, 0x28c) = default_grip();
    }
    u32 r = 0;
    u8* ctl = c->anim_ctl.get();
    auto clip = [&] { return fld<be<u32>>(ctl, 0x4c); };
    auto to_old = [&] {
        *out = c->_108;
        return out;
    };
    auto stand = [&] {
        creature_stand(c, 2);
        *out = p;
        return out;
    };
    auto settle = [&](f32 z, f32 w, u32 v14c) {
        fld<be<u32>>(c, 0x14c) = v14c;
        c->_13c.z = z;
        c->_13c.w = w;
        c->state = u32(c->state) | 0x40000000u;
    };
    st = c->state;
    if (!(st & 0x30)) {
        if ((!(f32(c->vel.y) <= 0.0f) && !(st & 0x80))) {
        } else if (st & 0x4c) {
            if (clip() == 0) {
                bool tried = false;
                if (f32(fld<be<f32>>(c, 0x28c)) > 0.0f) {
                    r = creature_cling_test(c, &p, c->_108);
                    if (r != 0) {
                        tried = true;
                        if (r & 1) {
                            settle(0.1f, 1.111f, 1);
                            creature_wall_start(c);
                            c->_248.z = 0.0f;
                        }
                    }
                }
                if (!tried) {
                    const u32 fl = c->flags;
                    if (!(fl & 0x20) && !(fl & 0x300)) {
                        r = creature_side_test(c, &p, c->_108, 1, 0, 0);
                        if (r & 1) {
                            creature_wall_set(c, 1, r);
                            const u32 kind = u32(c->state) & 0x300000;
                            c->_13c.z = 0.1f;
                            fld<be<u32>>(c, 0x14c) = kind != 0 ? 1 : 0;
                            c->_13c.w = 1.111f;
                            c->state = u32(c->state) | 0x40000000u;
                        }
                    } else {
                        r = 0;
                    }
                }
            }
        } else if (((st & 1) || (st & 0x80)) && clip() == 0) {
            const u32 fl = c->flags;
            if (!(fl & 0x20) && ((fl & 0x80) || !(f32(c->_248.z) <= 0.0f))) {
                r = creature_side_test(c, &p, c->_108, 0, 0, 0);
                if (r & 1) {
                    creature_wall_set(c, 1, r);
                    c->vel.y = 0.1f;
                    p.y = f32(p.y) + 1.6f;
                    settle(0.1f, 1.111f, 0);
                    if (s32(u32(c->state)) < 0) creature_default_box(c);
                } else if (u32(c->flags) & 0x80) {
                    r = creature_side_test(c, &p, c->_108, 0, 1, 0);
                    if (r & 1) {
                        creature_wall_set(c, 1, r);
                        c->vel.y = 0.1f;
                        settle(0.1f, 1.0f, 0);
                    }
                } else if (!(u32(c->state) & 0x80) && r == 0) {
                    r = creature_climb_test(c, &p);
                    if (r != 0) {
                        c->_108 = p;
                        creature_wall_set(c, 1, r);
                        settle(0.05f, 1.052f, 0);
                        if (s32(u32(c->state)) < 0) creature_default_box(c);
                        c->vel = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
                    }
                }
            }
        }
    } else if (!(st & 0x20)) {
        const f32 grip = f32(fld<be<f32>>(c, 0x28c)) - f32(g_0052b750) * creature_speed(c);
        if (grip <= 0.0f) {
            fld<be<f32>>(c, 0x28c) = 0.0f;
            return stand();
        }
        fld<be<f32>>(c, 0x28c) = grip;
        if (!(creature_cling_test(c, &p, c->_108) & 1)) return stand();
        if ((u32(c->flags) & 0x40) || !(f32(c->_248.z) <= (tfloat(c, 0x11c) * 16.0f) * -0.5f)) {
            creature_wall_start(c);
            r = 0;
        } else {
            r = creature_side_test(c, &p, c->_108, 0, 0, 0);
            if (r & 1) creature_wall_set(c, 1, r);
            else creature_wall_start(c);
        }
    } else {
        const u32 clip5 = clip() != 0 ? (u32(*ptr<be<u32>>(clip())) >> 5) & 1 : 0;
        bool held = true;
        if ((!(f32(c->vel.y) <= 0.0f) || clip5) && !(st & 0x200000)) {
            if (creature_cling_test(c, &p, c->_108) & 1) {
                held = false;
                if (!(u32(c->state) & 0x400000) && !clip5) {
                    settle(0.1f, 1.111f, 0);
                    creature_wall_start(c);
                    r = 0;
                } else {
                    c->state = (u32(c->state) & 0xfffff800u) | 1;
                    c->_150 = 0.0f;
                    r = 0;
                    set_move(c, 0x4b);
                    c->_248.z = 0.0f;
                    c->vel.y = 0.1f;
                    c->flags = u32(c->flags) | 0x800000;
                    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c->anim_ctl.get()));
                }
            }
        }
        if (held) {
            const u32 fl = c->flags;
            const f32 lx = c->_248.x;
            if (((fl & 0x100) && lx < 0.0f) || ((fl & 0x200) && lx > 0.0f)) return to_old();
            const u32 flat = u32(c->state) & 0x200000;
            r = creature_side_test(c, &p, c->_108, 1, flat, 1);
            if ((r & 6) && (creature_side_test(c, &p, c->_108, 1, u32(c->state) & 0x200000, 0) & 6)) return stand();
            if (!(r & 1)) return stand();
            creature_wall_set(c, 0, r);
        }
    }

    const u32 fl = c->flags;
    c->flags = fl & ~0x80u;
    be<f32>* m = c->xf.m;
    bool face_wall = false;
    if (u32(c->state) & 0x30) {
        c->timer = 0.0f;
        const Vec4& n = *reinterpret_cast<const Vec4*>(reinterpret_cast<const u8*>(c) + 0x20c);
        if (u32(c->state) & 0x200000)
            *reinterpret_cast<Vec4*>(&m[8]) = Vec4{-f32(n.x), -f32(n.y), -f32(n.z), -f32(n.w)};
        else
            *reinterpret_cast<Vec4*>(&m[8]) = n;
        frame_from_forward(c);
        if ((u32(c->state) & 0x400000) && !ladder0) creature_ladder_fit(c, &p);
        face_wall = true;
    } else {
        bool turn;
        if (!(fl & 0x300)) {
            c->flags = (fl & ~0x80u) & ~0x1800u;
            turn = (r & 8) != 0;
        } else if (r & 8) {
            c->flags = (fl & ~0x80u) & ~0x1800u;
            turn = true;
        } else {
            const f32 t = c->timer;
            const f32 step = g_0052b750;
            c->timer = std::fmaf(step, creature_speed(c), t);
            if (!(f32(c->timer) > 0.2f)) {
                *out = p;
                return out;
            }
            const u32 side = (u32(c->flags) & 0x100) ? 0x10 : 0x20;
            if (creature_corner_test(c, &p, side) & 8) {
                const u32 f2 = c->flags;
                c->flags = (f2 & 0x100) ? (f2 | 0x800) : (f2 | 0x1000);
                const engine::Mat4 keep = c->xf;
                engine::frame_face_flat(m, fld<be<f32>>(c, 0x20c), fld<be<f32>>(c, 0x214));
                const u32 w = creature_side_test(c, &p, c->_108, 1, 0, 0);
                if (w & 1) {
                    c->flags = u32(c->flags) & ~0x300u;
                    creature_wall_set(c, 1, w);
                    c->vel.y = 0.1f;
                    settle(0.1f, 1.0f, 0);
                } else {
                    c->xf = keep;
                    c->flags = u32(c->flags) & ~0x1800u;
                }
            }
            *out = p;
            return out;
        }
        if (!turn) {
            *out = p;
            return out;
        }
        const f32 nx = fld<be<f32>>(c, 0x20c), ny = fld<be<f32>>(c, 0x210), nz = fld<be<f32>>(c, 0x214);
        if (!(std::fmaf(dz, nz, std::fmaf(dx, nx, dy * ny)) < 0.0f)) {
            *out = p;
            return out;
        }
        engine::frame_face_flat(m, nx, nz);
    }
    (void)face_wall;
    const u32 s2 = c->state;
    if (!(s2 & 0x10) || !(u32(c->flags) & 0x40)) {
        c->_13c.x = 0.1f;
        c->_13c.y = 1.11111f;
        c->state = u32(c->state) | 0x20000000u;
    }
    const u32 s3 = c->state;
    if (!(s3 & 0x400000) && (u32(*ptr<be<u32>>(u32(c->_224) + u32(g_00539c3c))) & 0x10)) {
        if (r & 0x20) {
            const f32 k = f32(g_0052b750) * creature_speed(c);
            p = Vec4{std::fmaf((f32(m[0]) * 3.0f) * 16.0f, k, p.x), std::fmaf((f32(m[1]) * 3.0f) * 16.0f, k, p.y),
                     std::fmaf((f32(m[2]) * 3.0f) * 16.0f, k, p.z), std::fmaf((f32(m[3]) * 3.0f) * 16.0f, k, p.w)};
        } else if (r & 0x10) {
            const f32 k = f32(g_0052b750) * creature_speed(c);
            p = Vec4{f32(p.x) - ((f32(m[0]) * 3.0f) * 16.0f) * k, f32(p.y) - ((f32(m[1]) * 3.0f) * 16.0f) * k,
                     f32(p.z) - ((f32(m[2]) * 3.0f) * 16.0f) * k, f32(p.w) - ((f32(m[3]) * 3.0f) * 16.0f) * k};
        }
    }
    *out = p;
    return out;
}

// @gow1 000972ec
Vec4* creature_wall_move(Vec4* out, Creature* c, Vec4 d, Vec4 face, Vec4 off) {
    const f32 step = g_0052b750;
    const f32 spd = step * creature_speed(c);
    const f32 y0 = c->_248.y;
    c->_248.x = 0.0f;
    c->_248.y = 0.0f;
    const be<f32>* m = c->xf.m;
    const f32 fwd = -std::fmaf(f32(d.z), m[10], std::fmaf(f32(d.x), m[8], f32(d.y) * f32(m[9]))) * f32(d.w);
    auto side = [&] { return f32(d.w) * std::fmaf(f32(d.z), m[2], std::fmaf(f32(d.x), m[0], f32(d.y) * f32(m[1]))); };
    auto signed_by = [](f32 s, f32 v) {
        if (!(s >= -0.0001f)) return -v;
        if (s > 0.0001f) return v;
        return 0.0f;
    };
    auto signed_by0 = [](f32 s, f32 v) {
        if (s < -0.0001f) return -v;
        if (s > 0.0001f) return v;
        return 0.0f;
    };
    bool back = fwd < 0.0f;
    const u32 st = c->state;
    if (st & 0x10) {
        if (!(st & 0x400000) && !(u32(c->flags) & 0x40)) c->_248.x = signed_by(side(), tfloat(c, 0x104) * 16.0f);
    } else if (st & 0x400000) {
        f32 push = fwd;
        const u32 mat = c->_224;
        if (s32(st) < 0 && mat != 0 && (u32(*ptr<be<u32>>(mat + u32(g_00539c40))) & 0x20))
            push = f32(face.y) * f32(face.w);
        u32 fl;
        if (!(u32(c->flags2) & 0x4000) || (mat != 0 && (u32(*ptr<be<u32>>(mat + u32(g_00539c40))) & 0x40))) {
            fl = c->flags;
        } else {
            fl = c->flags;
            if (!(fl & 0x8000) && -tfloat(c, 0x128) > push && !(y0 >= -16.0f)) {
                c->flags = fl | 0x8000;
                c->_248.y = y0;
                fl = c->flags;
            }
        }
        if (!(fl & 0x8000)) {
            c->_248.y = signed_by(push, tfloat(c, 0x124) * 16.0f);
        } else if (-tfloat(c, 0x128) > push) {
            const f32 lo = tfloat(c, 0x12c) * -16.0f;
            f32 y = std::fmaf(spd, tfloat(c, 0x130) * -16.0f, y0);
            if (lo >= y) y = lo;
            if (!(y < 0.0f)) y = 0.0f;
            c->_248.y = y;
        } else {
            const f32 lo = tfloat(c, 0x12c) * -16.0f;
            f32 y = std::fmaf(spd, tfloat(c, 0x134) * 16.0f, y0);
            if (lo >= y) y = lo;
            if (!(y < 0.0f)) y = 0.0f;
            if (!(tfloat(c, 0x124) * -16.0f >= y)) c->flags = fl & ~0x8000u;
            c->_248.y = y;
        }
    } else if (st & 0x300000) {
        c->_248.x = signed_by0(side(), tfloat(c, 0x168) * 16.0f);
    } else {
        const f32 top = tfloat(c, 0x110);
        const f32 y = (fwd * top) * 16.0f;
        const f32 x = (side() * tfloat(c, 0x10c)) * 16.0f;
        const f32 len = std::sqrt(std::fmaf(x, x, y * y) + 0.0f);
        f32 k = 1.0f;
        if (len > 0.1f) {
            f32 lo = tfloat(c, 0x108) * 16.0f;
            const f32 hi = top * 16.0f;
            if (len > lo) lo = len;
            k = (lo < hi ? lo : hi) / len;
        }
        c->_248.y = k * y;
        c->_248.x = k * x;
        back = !(fwd >= 0.0f);
    }
    if (!back) c->_248.z = (fwd * tfloat(c, 0x11c)) * 16.0f;
    else if (!(u32(c->state) & 0x200000)) c->_248.z = tfloat(c, 0x11c) * -16.0f;
    c->vel.y = 0.0f;
    if (!(u32(c->state) & 0x4000000) && (u32(c->flags2) & 0x100000) && creature_check_ledge(c) != 0) {
        engine::actor_point(out, c, off, spd);
        return out;
    }
    const f32 lx = c->_248.x, ly = c->_248.y;
    c->vel = Vec4{std::fmaf(lx, m[0], ly * f32(m[4])), std::fmaf(lx, m[1], ly * f32(m[5])),
                  std::fmaf(lx, m[2], ly * f32(m[6])), std::fmaf(lx, m[3], ly * f32(m[7]))};
    Vec4 p, t;
    engine::actor_point(&p, c, off, spd * f32(fld<be<f32>>(c->anim_ctl.get(), 0x2c)));
    c->_23c = -1;
    c->_238 = 0;
    if (!(u32(c->state) & 0x4000000) && (u32(c->flags2) & 1)) {
        creature_wall_catch(&t, c, p, d);
        p = t;
    }
    if (u32(c->flags2) & 0x10) {
        creature_jump_ground_step(&t, c, p);
        p = t;
    }
    creature_step(&t, c, p);
    *out = t;
    return out;
}

// @gow1 00098ed8
Vec4* creature_jump_move(Vec4* out, Creature* c, Vec4 d, Vec4 off) {
    const f32 scale = c->_154;
    const f32 s = scale * (tfloat(c, 0x238) * 16.0f);
    const f32 lift_k = tfloat(c, 0x23c);
    const f32 step = g_0052b750;
    const f32 spd = step * creature_speed(c);
    if (f32(c->size.x) != s) {
        fld<be<u32>>(c, 0x14c) = 0;
        c->_13c.z = 0.1f;
        c->_13c.w = 1.111f;
        c->state = u32(c->state) | 0x40000000u;
    }
    const f32 lift = scale * (lift_k * 16.0f);
    c->size = Vec4{s, s, s, 0.0f};
    c->point = Vec4{0.0f, lift, 0.0f, 0.0f};
    c->_138 = f32(c->size.y) - lift;
    c->_248.x = 0.0f;
    u8* ctl = c->anim_ctl.get();
    const u32 clip_flags = fld<be<u32>>(ctl, 0x4c) != 0 ? fld<u8>(fld<bep<u8>>(ctl, 0x54).get(), 0x12)
                                                        : u32(u16(fld<be<u16>>(fld<bep<u8>>(ctl, 0x3c).get(), 0x34)));
    be<f32>* m = c->xf.m;
    if (!(clip_flags & 0x18)) {
        Vec4 t;
        foe::vel_drag(tfloat(c, 0x88), spd, &t, c->vel);
        c->vel = t;
    } else {
        const f32 frames = spd / (1.0f / 60.0f);
        const f32 rate = tfloat(c, 0x1e8);
        const f32 pi = std::bit_cast<f32>(0x40490fd8u), two_pi = std::bit_cast<f32>(0x40c90fd8u);
        const f32 want = math::atan2_xy(-f32(d.z), -f32(d.x));
        const f32 now = math::atan2_xy(m[10], m[8]);
        f32 diff = want - now;
        f32 ang;
        if (!(diff <= pi)) {
            diff = (want - two_pi) - now;
            ang = std::fmaf(frames, diff * rate, now);
            if (!(ang <= pi)) ang = ang - two_pi;
            else if (!(ang >= -pi)) ang = ang + two_pi;
        } else if (diff >= -pi) {
            ang = std::fmaf(frames, diff * rate, now);
            if (!(ang <= pi)) ang = ang - two_pi;
            else if (!(ang >= -pi)) ang = ang + two_pi;
        } else {
            diff = (want + two_pi) - now;
            ang = std::fmaf(frames, diff * rate, now);
            if (ang > pi) ang = ang - two_pi;
            else if (!(ang >= -pi)) ang = ang + two_pi;
        }
        const f32 cs = math::sin_cos(ang, 1);
        const f32 sn = math::sin_cos(ang, 0);
        upright_frame(c, Vec4{cs, 0.0f, sn, 0.0f});
        const f32 up = spd * (tfloat(c, 0x1e0) * 16.0f);
        const f32 down = spd * (tfloat(c, 0x1e4) * 16.0f);
        const f32 v = (u32(c->state) & 0x80) ? tfloat(c, 0x1d8) * 16.0f : tfloat(c, 0x1d4) * 16.0f;
        const f32 boost = (u32(c->flags) & 4) ? tfloat(c, 0x230) : 1.0f;
        f32 reach = d.w;
        if (reach > 1.0f) reach = 1.0f;
        f32 z = engine::ease_speed(v * std::fabs(boost * reach), c->_248.z, up, down, tfloat(c, 0x1dc) * 16.0f);
        if (z < 0.0f) z = 0.0f;
        c->_248.z = z;
        f32 roll = ((u32(c->state) & 0x200) && (u32(c->flags) & 0x40000)) ? 0.0f : -diff;
        roll = roll * rate;
        const f32 most = std::bit_cast<f32>(0x3fa0d97au);
        if (roll <= -most) roll = -most;
        else if (roll >= most) roll = most;
        const f32 r0 = c->_2a4;
        c->_2a4 = std::fmaf(frames, (roll - r0) * 0.15f, r0);
        auto lean_vel = [&](f32 y, f32 zz) {
            return Vec4{std::fmaf(y, m[4], zz * -f32(m[8])), std::fmaf(y, m[5], zz * -f32(m[9])),
                        std::fmaf(y, m[6], zz * -f32(m[10])), std::fmaf(y, m[7], zz * -f32(m[11]))};
        };
        auto lean_len = [&] {
            const f32 lx = c->_248.x, ly = c->_248.y, lz = c->_248.z;
            return std::sqrt(std::fmaf(lz, lz, std::fmaf(lx, lx, ly * ly)));
        };
        auto cut = [&](Vec4 vv, f32 lim) {
            const f32 len = lean_len();
            if (!(lim >= len)) {
                const f32 k = lim / len;
                vv = Vec4{k * f32(vv.x), k * f32(vv.y), k * f32(vv.z), k * f32(vv.w)};
            }
            c->vel = vv;
        };
        auto air_target = [&](f32 w) {
            const u32 b = c->_2f8;
            return (b & 0x40) ? -w : (b & 0x20) ? w : 0.0f;
        };
        const u32 st = c->state;
        if (st & 0x200) {
            if ((u32(c->flags) & 0x80000) && f32(c->timer) >= 1.0f) {
                const f32 w = f32(c->_2ac) * 16.0f;
                const f32 r = w / v;
                const f32 y = engine::ease_speed(air_target(w), c->_248.y, up * r, down * r, 0.0f);
                c->_248.w = 0.0f;
                const f32 zz = w - std::fabs(y);
                c->_248.x = 0.0f;
                c->_248.y = y;
                c->_248.z = zz;
                cut(lean_vel(y, zz), w);
            } else {
                const f32 y = engine::ease_speed(air_target(v), c->_248.y, up, down, 0.0f);
                c->_248.y = y;
                if (!(u32(c->flags) & 0x40000)) {
                    const Vec4 vv = lean_vel(y, c->_248.z);
                    const f32 lz = c->_248.z;
                    cut(vv, v >= lz ? v : lz);
                } else {
                    const f32 k = std::fmaf(frames, -0.1f, 1.0f);
                    const Vec4& o = c->vel;
                    c->vel = Vec4{k * f32(o.x), k * f32(o.y), k * f32(o.z), k * f32(o.w)};
                }
            }
        } else {
            bool plain = true;
            if ((st & 0x100) && (u32(c->flags) & 0x100000)) {
                c->_248.y = c->vel.y;
            } else {
                c->_248.y = engine::ease_speed(0.0f, c->_248.y, up, down, 0.0f);
                if (!(u32(c->state) & 0x4000000)) creature_check_ledge(c);
                if (u32(c->state) & 4) {
                    c->vel = lean_vel(c->_248.y, c->_248.z);
                    plain = false;
                }
            }
            if (plain) {
                const f32 zz = c->_248.z;
                const f32 vy = c->vel.y;
                const f32 g = std::fmaf(spd * tfloat(c, 0x1f0), 16.0f, vy);
                c->vel = Vec4{std::fmaf(-f32(m[8]), zz, 0.0f), std::fmaf(-f32(m[9]), zz, g),
                              std::fmaf(-f32(m[10]), zz, 0.0f), std::fmaf(-f32(m[11]), zz, 0.0f)};
            }
        }
    }
    c->_238 = 0;
    c->_23c = -1;
    engine::actor_point(out, c, off, spd);
    if ((u32(c->flags2) & 1) && !(u32(c->state) & 0x4000000)) {
        Vec4 t;
        creature_wall_catch(&t, c, *out, d);
        *out = t;
        if (u32(c->state) & 0x20) {
            const f32 back = std::fmaf(scale, (tfloat(c, 0x234) * 16.0f) * -2.0f, c->size.z) * 0.5f;
            const Vec4 q = *out;
            *out = Vec4{f32(q.x) - back * f32(m[8]), f32(q.y) - back * f32(m[9]), f32(q.z) - back * f32(m[10]),
                        f32(q.w) - back * f32(m[11])};
            creature_default_box(c);
            fld<be<u32>>(c, 0x14c) = 0;
            c->_13c.z = 0.1f;
            c->_13c.w = 1.111f;
            c->state = u32(c->state) | 0x40000000u;
        }
    }
    if (u32(c->flags2) & 0x10) {
        Vec4 t;
        creature_jump_ground_step(&t, c, *out);
        *out = t;
    }
    Vec4 t;
    creature_step(&t, c, *out);
    *out = t;
    if (!(u32(c->state) & 0x380)) creature_default_box(c);
    return out;
}

}
