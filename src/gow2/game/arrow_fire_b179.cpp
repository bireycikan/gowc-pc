#include "gowc/types.h"
#include <bit>
#include <cmath>
#include <cstdio>
#include "gow1/core/trig.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow2/game/effect_handle2.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::u8 g_00821fc8[0x414];
}

namespace gowc::orb {
be<f32>* arrow_aim(be<f32>* out, engine::Vec4 from, engine::Vec4 to, f32 speed, f32 gravity);   // 0xbdb84
}
namespace gowc::game {
u8* wad_level_by_kind2(u32 kind, u8* dflt);                                     // 0x44960
s32 model_find_joint2(engine::Model* m, u32 hash);                              // 0x256c6c
void* pool_bcf80_b173(const u8* level);                                         // 0xbcf80
void pc_arrow_pool_report(const u8* level, const char* name, u32 wad_kind);     // PC: addition
engine::Vec4* aim_lead_point_b177(engine::Vec4* out, engine::Vec4 from, engine::Vec4 from_vel, f32 speed,
                                  engine::Vec4 to, engine::Vec4 to_vel, f32 lead);   // 0xbcd08
void arrow_construct_b177(u8* h, u8* t, u32 owner, engine::Vec4 pos, engine::Vec4 dir, f32 gravity, u32 target,
                          engine::Vec4 aim);                                    // 0xbe654

namespace {
u32 word(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }
f32 fl(u32 a, u32 off) { return *ptr<be<f32>>(a + off); }

u32 hentry(u32 h) { return u32(g_00577518) + 8 + (h & 0x1ff) * 12; }
u32 hobject(u32 h) {
    if (h & 0xe0000000u) return 0;
    const u32 e = hentry(h);
    return word(e, 0) == h ? word(e, 8) : 0u;
}
u32 first_live(u32 in) {
    const u32 head = word(in, 0xf4);
    if (head == 0) return 0;
    for (u32 n = word(head, 0); n != head; n = word(n, 0)) {
        const u32 h = word(n, 8);
        if (!(h & 0xe0000000u)) return h;
    }
    return 0;
}
const be<f32>* node_world(u32 n) {
    if (s16(*ptr<be<u16>>(n + 0x60)) == -1) return ptr<be<f32>>(n + 0x20);
    if (u64(*ptr<be<u64>>(n + 0x68)) != u64(engine::g_xform_stamp))
        engine::node_update_world(ptr<engine::WorldNode>(n), engine::g_xform_stamp);
    return ptr<be<f32>>(n + 0x70);
}
void joint_world(f32* out, u32 model, s32 j) {
    if (u64(*ptr<be<u64>>(model + 0x40)) == u64(engine::g_xform_stamp)) {
        const be<f32>* m = ptr<be<f32>>(word(model, 0x54) + u32(j) * 64);
        for (u32 i = 0; i < 16; ++i) out[i] = m[i];
    } else {
        engine::Mat4 t;
        engine::model_joint_world(&t, ptr<engine::Model>(model), j);
        for (u32 i = 0; i < 16; ++i) out[i] = t.m[i];
    }
}
f32 half(u32 a) {
    const u32 h = *ptr<be<u16>>(a);
    return std::bit_cast<f32>(((h & 0x8000u) << 16) | ((h & 0x7fffu) << 13)) / std::bit_cast<f32>(0x07800000u);
}
void rows_mix(f32* v, const f32* m, f32 h0, f32 h1, f32 h2) {
    for (u32 j = 0; j < 4; ++j) v[j] = std::fmaf(m[8 + j], h2, std::fmaf(m[j], h0, m[4 + j] * h1));
}
engine::ObjClass* level_class() { return ptr<engine::ObjClass>(word(addr_of(g_00821fc8), 0x58)); }
}

// @gow2 000beb7c
void arrow_emitter_fire2(u8* em, u8* level, u8* from, u8* target, engine::Vec4 aim, engine::Vec4 lead, s32 joint) {
    const u32 e0 = addr_of(em);
    u32 src = addr_of(from);
    if (em[0] & 1) {
        const u32 o = hobject(first_live(addr_of(from)));
        if (o != 0) {
            const u32 o2 = hobject(word(o, 0x1b8));
            if (o2 != 0) src = word(o2, 4);
        }
    }
    const u32 model = word(src, 0xfc);
    f32 M[16];
    {
        const be<f32>* nw = node_world(src);
        for (u32 i = 0; i < 16; ++i) M[i] = nw[i];
    }
    if (joint != -1 && model != 0) {
        joint_world(M, model, joint);
    } else {
        const u32 rel = word(e0, 0x10);
        const u32 nm = rel ? rel + e0 + 0x10 : 0u;
        if (nm && *ptr<u8>(nm) != 0 && model != 0)
            joint_world(M, model, model_find_joint2(ptr<engine::Model>(model), engine::name_hash(ptr<const char>(nm), 0)));
    }
    f32 d[4];
    rows_mix(d, M, half(e0 + 0x14), half(e0 + 0x16), half(e0 + 0x18));
    {
        const f32 len = std::sqrt(std::fmaf(d[2], d[2], std::fmaf(d[0], d[0], d[1] * d[1])));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            d[2] = d[2] * inv;
            d[0] = d[0] * inv;
            d[1] = d[1] * inv;
        }
    }
    f32 c[3];
    if (std::fabs(std::fmaf(M[2], d[2], std::fmaf(M[0], d[0], M[1] * d[1]))) < 0.7f) {
        c[1] = std::fmaf(M[0], d[2], -(M[2] * d[0]));
        c[0] = std::fmaf(M[2], d[1], -(M[1] * d[2]));
        c[2] = std::fmaf(M[1], d[0], -(M[0] * d[1]));
    } else {
        c[1] = std::fmaf(M[6], d[0], -(M[4] * d[2]));
        c[0] = std::fmaf(M[5], d[2], -(M[6] * d[1]));
        c[2] = std::fmaf(M[4], d[1], -(M[5] * d[0]));
    }
    {
        const f32 len = std::sqrt(std::fmaf(c[2], c[2], std::fmaf(c[0], c[0], c[1] * c[1])));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            c[2] = c[2] * inv;
            c[0] = c[0] * inv;
            c[1] = c[1] * inv;
        }
    }
    const f32 u[3] = {std::fmaf(d[2], c[1], -(d[1] * c[2])), std::fmaf(d[0], c[2], -(d[2] * c[0])),
                      std::fmaf(d[1], c[0], -(d[0] * c[1]))};
    u8* lvl = wad_level_by_kind2(em[0x1a], level);
    bool pushed = false;
    {
        engine::ObjClass* lc = level_class();
        if (ptr<u8>(u32(lc->vt->slot_48(lc))) != lvl) {
            pushed = true;
            auto* cls = ptr<engine::ObjClass>(word(addr_of(g_00821fc8), u32(*ptr<be<u16>>(addr_of(lvl) + 6)) * 4));
            cls->vt->slot_40(cls, ptr<engine::ObjHdr>(addr_of(lvl) + 4));
        }
    }
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 speed2 = 0.0f;
    if (const u32 o = hobject(first_live(src))) {
        vel[0] = fl(o, 0xe0) * 0.0625f;
        vel[1] = fl(o, 0xe4) * 0.0625f;
        vel[2] = fl(o, 0xe8) * 0.0625f;
        vel[3] = fl(o, 0xec) * 0.0625f;
        speed2 = std::fmaf(vel[2], vel[2], std::fmaf(vel[0], vel[0], vel[1] * vel[1]));
    }
    const f32 speed = std::sqrt(speed2);
    f32 tp[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    if (target) {
        u32 tn = addr_of(target);
        if (const u32 o = hobject(first_live(tn))) tn = word(o, 4);
        const be<f32>* m = node_world(tn);
        tp[0] = m[12], tp[1] = m[13], tp[2] = m[14], tp[3] = m[15];
    }
    const s32 count = s32(word(e0, 0x1c) & 0xfffu);
    for (s32 i = 0; i < count; ++i) {
        engine::rng_next(&engine::g_rng);
        const f32 ra = engine::rng_next(&engine::g_rng) * 6.28318548202515f;
        (void)math::sin_cos(ra, 1);
        (void)math::sin_cos(ra, 0);
        const s32 lrel = s32(word(e0, 0x1c));
        const u32 base = lrel ? u32(lrel >> 12) + e0 + 0x1c : 0u;
        const u32 e = base + u32(i) * 0x1c;
        const f32 ang = fl(e, 8) / 180.0f * 3.14159274101257f;
        const f32 rad = fl(e, 0xc);
        const f32 rc = rad * math::sin_cos(ang, 1);
        const f32 rs = rad * math::sin_cos(ang, 0);
        f32 F[16];
        const u32 nrel = word(e, 0x10);
        const u32 nm = nrel ? nrel + e + 0x10 : 0u;
        if (nm && *ptr<u8>(nm) != 0 && model != 0) {
            joint_world(F, model, model_find_joint2(ptr<engine::Model>(model), engine::name_hash(ptr<const char>(nm), 0)));
        } else {
            const f32 def[16] = {u[0], u[1], u[2], 0.0f, c[0], c[1], c[2], 0.0f,
                                 d[0], d[1], d[2], d[3], M[12], M[13], M[14], M[15]};
            for (u32 k = 0; k < 16; ++k) F[k] = def[k];
        }
        const f32 muzzle = fl(e0, 0xc) * 16.0f;
        f32 o[4];
        rows_mix(o, F, half(e + 0x14), half(e + 0x16), half(e + 0x18));
        f32 p[4];
        for (u32 j = 0; j < 4; ++j) p[j] = std::fmaf(o[j], 16.0f, F[12 + j]);
        const u32 trel = word(e, 0);
        const u32 t = trel ? trel + e : 0u;
        f32 grav = 0.0f;
        if (u32(*ptr<be<u16>>(t + 0x6e)) & 1u) grav = fl(t, 0x14);
        f32 S[4] = {d[0], d[1], d[2], d[3]};
        u32 th = 0;
        if (fl(t, 0x10) != 0.0f) {
            const f32 hs = fl(e0, 8) * 0.5f / 180.0f * 3.14159274101257f;
            const f32 hc = math::sin_cos(hs, 1);
            const f32 k = math::sin_cos(hs, 0) / hc;
            f32 y = std::fmaf(k, u[1] * rc, std::fmaf(k, c[1] * rs, d[1]));
            f32 x = std::fmaf(k, u[0] * rc, std::fmaf(k, c[0] * rs, d[0]));
            f32 z = std::fmaf(k, u[2] * rc, std::fmaf(k, c[2] * rs, d[2]));
            const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
            if (len != 0.0f) {
                const f32 inv = 1.0f / len;
                z = z * inv;
                x = x * inv;
                y = y * inv;
            }
            const f32 w = std::fmaf(k, rc * 0.0f, std::fmaf(k, 0.0f * rs, d[3]));
            S[0] = x, S[1] = y, S[2] = z, S[3] = w;
            if (target) th = first_live(addr_of(target));
        } else if (target && !(em[0] & 2)) {
            engine::Vec4 lp;
            aim_lead_point_b177(&lp, engine::Vec4{p[0], p[1], p[2], p[3]}, engine::Vec4{vel[0], vel[1], vel[2], vel[3]},
                                fl(t, 8) * 16.0f, engine::Vec4{tp[0], tp[1], tp[2], tp[3]}, lead, fl(t, 0xc));
            const engine::Vec4 to{o[0] + (f32(aim.x) + f32(lp.x)), o[1] + (f32(aim.y) + f32(lp.y)),
                                  o[2] + (f32(aim.z) + f32(lp.z)), o[3] + (f32(aim.w) + f32(lp.w))};
            be<f32> r[4];
            orb::arrow_aim(r, engine::Vec4{p[0], p[1], p[2], p[3]}, to, speed + fl(t, 8), grav);
            const f32 lim = math::sin_cos(fl(e, 4) / 180.0f * 3.14159274101257f, 1);
            const f32 dot = std::fmaf(d[2], f32(r[2]), std::fmaf(d[0], f32(r[0]), d[1] * f32(r[1])));
            if (dot >= lim) S[0] = r[0], S[1] = r[1], S[2] = r[2], S[3] = r[3];
            th = first_live(addr_of(target));
        } else if (target) {
            th = first_live(addr_of(target));
        }
        const u32 owner = first_live(addr_of(from));
        f32 pos[4];
        for (u32 j = 0; j < 4; ++j) pos[j] = std::fmaf(muzzle, F[j] * rc, std::fmaf(muzzle, F[4 + j] * rs, p[j]));
        const engine::Vec4 at{f32(aim.x) + o[0], f32(aim.y) + o[1], f32(aim.z) + o[2], f32(aim.w) + o[3]};
        engine::ObjClass* lc = level_class();
        u8* rec = static_cast<u8*>(pool_bcf80_b173(ptr<u8>(u32(lc->vt->slot_48(lc)))));
        // PC: no record (the level's arrow pool empty or missing): no arrow
        if (!rec) {
            static u32 s_no_rec = 0;
            if (s_no_rec++ < 8) {
                const u32 nrel = word(t, 0x18);
                pc_arrow_pool_report(ptr<u8>(u32(lc->vt->slot_48(lc))), nrel ? ptr<const char>(nrel + t + 0x18) : "-",
                                     em[0x1a]);
            }
            continue;
        }
        arrow_construct_b177(rec, ptr<u8>(t), owner, engine::Vec4{pos[0], pos[1], pos[2], pos[3]},
                             engine::Vec4{S[0], S[1], S[2], S[3]}, grav, th, at);
        orb::fx_handle_register2(reinterpret_cast<orb::GameHandle*>(rec));
    }
    if (pushed) {
        engine::ObjClass* lc = level_class();
        lc->vt->slot_44(lc);
    }
}

// @gow2 000c0148
void arrow_event_fire2(u8* p, u8* level, u8* c, u32 handle) {
    u32 obj = 0;
    if (!(handle & 0xe0000000u)) {
        const u32 e = hentry(handle);
        if (word(e, 0) == handle) obj = word(e, 8);
    }
    const be<f32>* cw = node_world(word(addr_of(c), 4));
    f32 aim[4] = {-f32(cw[8]), -f32(cw[9]), -f32(cw[10]), -f32(cw[11])};
    f32 lead[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    u32 target = 0;
    if (obj != 0) {
        alignas(16) engine::Vec4 pt;
        void* const* vt = reinterpret_cast<bep<void* const>*>(ptr<u8>(obj))->get();
        reinterpret_cast<void (*)(engine::Vec4*, void*, u32)>(vt[32])(&pt, ptr<u8>(obj), 1u);
        target = word(obj, 4);
        const be<f32>* tw = node_world(target);
        aim[3] = f32(pt.w) - f32(tw[15]);
        aim[2] = f32(pt.z) - f32(tw[14]);
        aim[1] = f32(pt.y) - f32(tw[13]);
        aim[0] = f32(pt.x) - f32(tw[12]);
        lead[0] = fl(obj, 0xe0), lead[3] = fl(obj, 0xec), lead[2] = fl(obj, 0xe8), lead[1] = fl(obj, 0xe4);
    } else {
        const u32 e = hentry(handle);
        if (word(e, 0) == handle) {
            const u32 in = word(e, 4);
            if (in != 0) {
                target = in;
                const u32 link = word(in, 0xb8 + u32(g_007eec74[15]) * 4);
                if (link != 0 && link - 0x14 != 0) {
                    const u32 part = link - 0x14;
                    const u32 mdl = word(in, 0xfc);
                    const s32 j = s32(u32(*ptr<be<u16>>(word(word(part, 0xe8), 0) + 0x14)));
                    f32 J[16];
                    joint_world(J, mdl, j);
                    aim[3] = J[15] - fl(in, 0x5c);
                    aim[1] = J[13] - fl(in, 0x54);
                    aim[2] = J[14] - fl(in, 0x58);
                    aim[0] = J[12] - fl(in, 0x50);
                }
            }
        }
    }
    arrow_emitter_fire2(p, level, ptr<u8>(word(addr_of(c), 4)), ptr<u8>(target), engine::Vec4{aim[0], aim[1], aim[2], aim[3]},
                        engine::Vec4{lead[0], lead[1], lead[2], lead[3]}, -1);
}

}
