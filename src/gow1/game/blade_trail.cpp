#include <cmath>
#include <cstring>
#include <initializer_list>

#include "engine/game/blade_chain.h"
#include "gow1/core/quat.h"
#include "gow1/engine/coll_query.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/light.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow1/engine/object.h"
#include "gow1/engine/trail.h"
#include "gow1/foe/actor_util.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/game_object.h"
#include "gow1/render/view.h"
#include "gow1/render/vu_batch.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::be<gowc::u32> g_00539c60;
extern gowc::u8 g_0053aaa4[];
extern gowc::bep<gowc::engine::ObjClass> g_00563984;
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::u8 g_0050e84c[0x28];
}

namespace gowc::game {

struct PlayerStatsTweaks;
extern PlayerStatsTweaks g_player_stats_tweaks;   // 0x53a710

u8* player_block_at(u32 off);

namespace {

template <typename T>
T& at(u8* p, u32 off) {
    return *reinterpret_cast<T*>(p + off);
}

const engine::Mat4* joint_world(engine::Model* m, s16 joint) {
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    return &m->world_joints.get()[joint];
}

struct BladeFx {
    engine::Mat4 m;                    // 0x00
    engine::Vec4 pos;                  // 0x40
    engine::Vec4 push;                 // 0x50
    be<f32> ground[4];                 // 0x60
    be<f32> shadow_from[4];            // 0x70
    bep<u8> owner;                     // 0x80
    be<s16> j_wrist;                   // 0x84
    be<s16> j_86;                      // 0x86
    be<s16> j_held;                    // 0x88
    be<s16> j_out;                     // 0x8a
    be<s16> j_rest;                    // 0x8c
    be<s16> j_pelvis;                  // 0x8e
    be<s16> slot;                      // 0x90
    be<s16> mode;                      // 0x92
    be<f32> speed_prev;                // 0x94
    be<f32> speed;                     // 0x98
    be<f32> scale;                     // 0x9c
    be<f32> scale_to;                  // 0xa0
    be<f32> since_hit;                 // 0xa4
    be<u32> flags;                     // 0xa8
    bep<engine::Light> light;          // 0xac
    bep<engine::TrailDef> trail_def;   // 0xb0
    bep<engine::Trail> trail;          // 0xb4
    bep<render::VuBatch> chain;        // 0xb8
    be<u32> chain_def;                 // 0xbc
    bep<render::VuBatch> links;        // 0xc0
    be<u32> links_def;                 // 0xc4
    bep<render::VuBatch> glow;         // 0xc8
    be<u32> glow_def;                  // 0xcc
    be<s32> chain_records;             // 0xd0
    be<s32> chain_verts;               // 0xd4
    bep<render::VuBatch> stencil;      // 0xd8
    be<u32> stencil_def;               // 0xdc
    be<s32> stencil_records;           // 0xe0
    be<s32> stencil_verts;             // 0xe4
};
GOWC_SIZE(BladeFx, 0xe8);

using V4 = engine::ChainV4;
using Chain = engine::BladeCurve;
using engine::chain_at;
V4 row(const engine::Mat4* m, int r) { return {m->m[r * 4], m->m[r * 4 + 1], m->m[r * 4 + 2], m->m[r * 4 + 3]}; }
engine::Vec4 vec(const V4& v) { return {v.x, v.y, v.z, v.w}; }
f32 len3(f32 x, f32 y, f32 z) { return engine::chain_len3(x, y, z); }

f32 clamp01(f32 x) { return x <= 0.0f ? 0.0f : (x < 1.0f ? x : 1.0f); }

constexpr const f32* kT020 = engine::kChainT020;
constexpr const f32* kT070 = engine::kChainT070;

template <class T>
T& player_block(u32 off) {
    return *reinterpret_cast<T*>(player_block_at(off));
}

bool player_alt() { return u32(*ptr<be<u32>>(u32(g_player_obj) + 0xc)) & 2; }

f32 blade_reach() {
    const u32 level = u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + 0x1c4));
    return player_block<be<f32>>(level * 0x20 + (player_alt() ? 0x220 : 0x21c));
}

engine::Instance* owner_instance(BladeFx* fx) { return ptr<engine::Instance>(u32(at<be<u32>>(fx->owner.get(), 4))); }

u8* aura_slot_of(BladeFx* fx) {
    auto* aura = engine::vcall<u8*>(fx->owner.get(), 13);
    return aura + 4 + s16(fx->slot) * 0x34;
}

engine::ObjHdr* hdr(render::VuBatch* b) { return reinterpret_cast<engine::ObjHdr*>(b); }

void obj_activate(engine::ObjHdr* h) {
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->activate(c, h);
}

// @gow1 000bdf84
void aura_ring_alpha(u8* slot, f32 a, s32 k) {
    u8* head = ptr<u8>(u32(at<be<u32>>(slot, 0x10 + 4 * k)));
    if (!head) return;
    for (u8* n = ptr<u8>(u32(at<be<u32>>(head, 0))); n != head; n = ptr<u8>(u32(at<be<u32>>(n, 0))))
        at<be<f32>>(ptr<u8>(u32(at<be<u32>>(n, 8))), 0xb4) = a;
}

be<u32> g_blade_struck;   // @gow1 00560a04

// @gow1 000c1690
s32 blade_sweep_report() {
    const engine::CollQuery& q = engine::g_coll_query;
    engine::CollHit& h = engine::g_coll_hit;
    auto* victim = static_cast<engine::Instance*>(h.instance.get());
    auto* attacker = ptr<engine::Instance>(u32(q._10[1]));
    const u16 joint = u16(u32(q._10[5]));
    foe::combat_contact(victim, u32(h.material), u16(h.joint), attacker, s32(u32(q._10[4])), joint, &h);
    foe::combat_contact(victim, u32(h.material), u16(h.joint), attacker, 0xb, joint, &h);
    g_blade_struck = 1;
    return 0xb;
}

void query_set(u32 head, engine::Instance* owner) {
    engine::CollQuery& q = engine::g_coll_query;
    q._00 = head;
    q._10[1] = addr_of(owner);
    q._10[5] = 0;
    q.mask = 0x0b130000u;
    q.report = nullptr;
    q.flags = 2;
    q._10[0] = 0;
    q._10[2] = 0;
    q._10[3] = 0;
    q._10[4] = 0;
}

// @gow1 000c172c
void blade_collide(BladeFx* fx, engine::Mat4* m) {
    u8* slot = aura_slot_of(fx);
    auto* att = ptr<engine::Instance>(u32(at<be<u32>>(slot, 0)));
    fx->push = engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    if (!(u16(att->state) & engine::kObjStateActive)) return;
    engine::Model* model = owner_instance(fx)->model.get();
    const V4 d{-f32(m->m[8]) * 0.5f * 16.0f, -f32(m->m[9]) * 0.5f * 16.0f, -f32(m->m[10]) * 0.5f * 16.0f,
               -f32(m->m[11]) * 0.5f * 16.0f};
    f32 pelvis_y;
    if (u64(model->stamp) == u64(engine::g_xform_stamp)) {
        pelvis_y = model->world_joints.get()[s16(fx->j_pelvis)].m[13];
    } else {
        engine::Mat4 jw;
        engine::model_joint_world(&jw, model, s16(fx->j_pelvis));
        pelvis_y = jw.m[13];
    }
    engine::Instance* oin = owner_instance(fx);
    const V4 mid{d.x + f32(m->m[12]), d.y + f32(m->m[13]), d.z + f32(m->m[14]), d.w + f32(m->m[15])};
    const V4 from{oin->local.m[12], pelvis_y, oin->local.m[14], oin->local.m[15]};
    if (engine::Light* l = fx->light.get()) {
        engine::light_set_pos(l, vec(mid));
        engine::light_set_dir(fx->light.get(), from.x - mid.x, from.y - mid.y, from.z - mid.z, 0.0f, 0.0f);
    }
    if (s16(fx->mode) != 2) return;

    const s32 kind = 2 + (s16(fx->slot) != 0 ? 1 : 0);
    auto* ctl = engine::vcall<foe::CombatCtl*>(fx->owner.get(), 12);
    engine::ObjClass* world = g_00563984.get();
    bool sweep = foe::combat_move_damage(ctl, kind) != 0.0f;
    if (!sweep) sweep = foe::combat_move_damage(ctl, 0xb) != 0.0f;
    if (sweep) {
        engine::CollQuery& q = engine::g_coll_query;
        q._00 = 0x100003u;
        q.report = blade_sweep_report;
        q._10[1] = addr_of(owner_instance(fx));
        q._10[4] = u32(kind);
        q._10[5] = u32(s32(s16(fx->j_86)));
        q.mask = 0;
        q.flags = 0;
        q._10[0] = 0;
        q._10[2] = 0;
        q._10[3] = 0;
        const V4 q0{d.x + f32(att->local.m[12]), d.y + f32(att->local.m[13]), d.z + f32(att->local.m[14]),
                    d.w + f32(att->local.m[15])};
        const V4 dv{mid.x - q0.x, mid.y - q0.y, mid.z - q0.z, mid.w - q0.w};
        const f32 len = len3(dv.x, dv.y, dv.z);
        f32 step = 1.0f, next = 0.0f;
        bool go = true;
        g_blade_struck = 0;
        if (!(len <= 6.4f)) {
            step = 6.4f / len;
            next = 1.0f - step;
            go = next >= 0.0f;
        }
        if (go) {
            f32 t = 1.0f;
            for (;;) {
                const engine::Vec4 to{std::fma(dv.x, t, q0.x), std::fma(dv.y, t, q0.y), std::fma(dv.z, t, q0.z),
                                      std::fma(dv.w, t, q0.w)};
                engine::level_hit_segment(world, vec(from), to);
                const f32 after = next - step;
                t = next;
                next = after;
                if (!(after >= 0.0f)) break;
            }
            if (u32(g_blade_struck)) fx->since_hit = 0.0f;
        }
    }

    query_set(0xff9ce00fu, owner_instance(fx));
    if (!engine::level_hit_segment(world, vec(from), vec(mid))) return;
    const engine::CollHit& h = engine::g_coll_hit;
    auto pull_back = [&](const engine::Vec4& p) {
        fx->push = engine::Vec4{f32(p.x) - mid.x, f32(p.y) - mid.y, f32(p.z) - mid.z, f32(p.w) - mid.w};
        m->m[12] = f32(p.x) - d.x;
        m->m[13] = f32(p.y) - d.y;
        m->m[14] = f32(p.z) - d.z;
        m->m[15] = f32(p.w) - d.w;
    };
    const s32 sfx = s32(u32(*ptr<be<u32>>(u32(h.material) + u32(g_00539c60))));
    auto* hit_in = static_cast<u8*>(h.instance.get());
    if (!hit_in || s32(at<be<s32>>(hit_in, 0xec)) < 0) {
        pull_back(h.point);
        foe::weapon_slot_spark(slot, fx->owner.get(), sfx, h.point, h.normal, ptr<engine::ObjClass>(u32(h.group)));
        return;
    }
    foe::weapon_slot_spark(slot, fx->owner.get(), sfx, h.point, h.normal, ptr<engine::ObjClass>(u32(h.group)));
    query_set(0x80000000u, owner_instance(fx));
    if (!engine::level_hit_segment(world, vec(from), vec(mid))) return;
    pull_back(engine::g_coll_hit.point);
}

// @gow1 000c1f78
void blade_chain_show(BladeFx* fx) {
    if (u32(fx->flags) & 4) return;
    for (render::VuBatch* b : {fx->links.get(), fx->glow.get(), fx->stencil.get()})
        if (!(u16(hdr(b)->state) & engine::kObjStateActive)) obj_activate(hdr(b));
}

}

// @gow1 000c7d0c
void blade_fx_frame(void* effect) {
    auto* fx = static_cast<BladeFx*>(effect);
    u8* slot = aura_slot_of(fx);
    auto* att = ptr<engine::Instance>(u32(at<be<u32>>(slot, 0)));
    if (u16(hdr(fx->chain.get())->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(hdr(fx->chain.get()));
        c->vt->deactivate(c, hdr(fx->chain.get()));
    }
    const f32 dt = g_0052b750;
    const f32 left = 4.0f - (f32(fx->since_hit) + dt);
    fx->since_hit = f32(fx->since_hit) + dt;
    aura_ring_alpha(slot, clamp01(left), 1);
    const f32 g = f32(fx->since_hit) / -0.100000001f + 1.0f;
    aura_ring_alpha(slot, clamp01(g + g), 2);

    const u32 base = g_0053aaa4[0x7d] * 0x48u + (player_alt() ? 0x60 : 0x50) + 4;
    const f32 cr = player_block<be<f32>>(base), cg = player_block<be<f32>>(base + 4),
              cb = player_block<be<f32>>(base + 8), ca = player_block<be<f32>>(base + 0xc);
    engine::trail_set_color(fx->trail.get(), cr, cg, cb, ca);
    auto* sc = reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(fx->chain.get()) + 0xb0);
    sc[0] = cr;
    sc[3] = f32(sc[3]);
    sc[1] = cg;
    sc[2] = cb;
    sc[3] = ca;

    engine::Model* model = owner_instance(fx)->model.get();
    const engine::Mat4* jw = joint_world(model, s16(fx->j_wrist));
    const engine::Mat4* j86 = joint_world(model, s16(fx->j_86));
    const engine::Mat4* jout = joint_world(model, s16(fx->j_out));
    const engine::Mat4* jheld = joint_world(model, s16(fx->j_held));
    const engine::Mat4* jrest = joint_world(model, s16(fx->j_rest));

    auto* ctl = engine::vcall<foe::CombatCtl*>(fx->owner.get(), 12);
    const bool busy = ctl->playing.get() != nullptr;
    if (!busy || !(u16(*ptr<be<u16>>(addr_of(ctl->move.get()) + 0xe)) & 0x80)) {
        const f32 d_held = len3(f32(jout->m[12]) - f32(jheld->m[12]), f32(jout->m[13]) - f32(jheld->m[13]),
                                f32(jout->m[14]) - f32(jheld->m[14]));
        const f32 d_rest = len3(f32(jout->m[12]) - f32(jrest->m[12]), f32(jout->m[13]) - f32(jrest->m[13]),
                                f32(jout->m[14]) - f32(jrest->m[14]));
        constexpr f32 kApart = 5.5999999f;   // 0x40b33333
        if (!busy) {
            if (s16(fx->mode) == 1) {
                if (d_rest < kApart) fx->mode = 0;
            } else if (s16(fx->mode) == 2 && !(kApart <= d_held && kApart <= d_rest)) {
                fx->mode = 1;
            }
        } else if (kApart <= d_held) {
            fx->mode = kApart <= d_rest ? 2 : 0;
        } else {
            fx->mode = 1;
        }
    }

    engine::Mat4 e_rot;
    engine::mat4_orthonormalize(&e_rot, &fx->m);
    be<f32> qa[4];
    math::mat3_to_quat(qa, e_rot.m);
    engine::Mat4 target = e_rot;
    switch (s16(fx->mode)) {
    case 1:
        fx->speed = 1.0f;
        fx->scale_to = 1.0f;
        target = *jheld;
        effect_mark_running(reinterpret_cast<u8*>(fx));
        break;
    case 2:
        fx->speed = 0.4f;
        fx->speed_prev = 0.4f;
        fx->scale_to = 1.0f;
        target = *jout;
        effect_mark_running(reinterpret_cast<u8*>(fx));
        break;
    case 0:
        fx->speed = 1.0f;
        fx->scale_to = 1.0f;
        target = *jrest;
        effect_stop(reinterpret_cast<u8*>(fx));
        break;
    default: break;
    }
    engine::Mat4 t_rot;
    engine::mat4_orthonormalize(&t_rot, &target);
    be<f32> qb[4];
    math::mat3_to_quat(qb, t_rot.m);
    fx->speed_prev = f32(fx->speed);
    fx->scale = std::fma(f32(fx->scale_to) - f32(fx->scale), 0.100000001f, f32(fx->scale));
    const f32 t = clamp01(dt / 0.0166666675f * f32(fx->speed));
    be<f32> q[4];
    math::quat_slerp(t, 0.0f, q, qa, qb);
    const f32 x = q[0], y = q[1], z = q[2], w = q[3];
    const f32 x2 = x + x, y2 = y + y, z2 = z + z;
    engine::Mat4 m;
    m.m[0] = 1.0f - (z2 * z + y2 * y);
    m.m[1] = z2 * w + y2 * x;
    m.m[2] = z2 * x - y2 * w;
    m.m[3] = 0.0f;
    m.m[4] = y2 * x - z2 * w;
    m.m[5] = 1.0f - (z2 * z + x2 * x);
    m.m[6] = z2 * y + x2 * w;
    m.m[7] = 0.0f;
    m.m[8] = z2 * x + y2 * w;
    m.m[9] = z2 * y - x2 * w;
    m.m[10] = 1.0f - (y2 * y + x2 * x);
    m.m[11] = 0.0f;
    for (int i = 12; i < 16; ++i) m.m[i] = std::fma(t, f32(t_rot.m[i]) - f32(e_rot.m[i]), f32(e_rot.m[i]));
    blade_collide(fx, &m);
    fx->m = m;

    fx->pos = engine::Vec4{att->local.m[12], att->local.m[13], att->local.m[14], att->local.m[15]};
    att->joint = s16(-1);
    engine::node_touch(att);
    const f32 s = fx->scale;
    for (int i = 0; i < 12; ++i) att->local.m[i] = f32(m.m[i]) * s;
    for (int i = 12; i < 16; ++i) att->local.m[i] = m.m[i];
    engine::node_touch(att);

    engine::Mat4 inv, rel, end_rot;
    render::mat4_inverse_rigid(&inv, jout);
    render::mat4_mul(&rel, j86, &inv);
    render::mat4_mul(&end_rot, &rel, &m);
    Chain c;
    c.p0 = row(jw, 3);
    V4 d0{-f32(jw->m[8]), -f32(jw->m[9]), -f32(jw->m[10]), -f32(jw->m[11])};
    if (const f32 l = len3(d0.x, d0.y, d0.z); l != 0.0f) {
        const f32 k = 1.0f / l;
        d0.x *= k;
        d0.y *= k;
        d0.z *= k;
    }
    V4 d1 = row(&end_rot, 2);
    if (const f32 l = len3(d1.x, d1.y, d1.z); l != 0.0f) {
        const f32 k = 1.0f / l;
        d1.x = k * d1.x;
        d1.y = k * d1.y;
        d1.z = k * d1.z;
    }
    c.p1 = row(&m, 3);
    const f32 k = len3(c.p1.x - c.p0.x, c.p1.y - c.p0.y, c.p1.z - c.p0.z) * 0.330000013f;
    c.c1 = {std::fma(k, d1.x, c.p1.x), std::fma(k, d1.y, c.p1.y), std::fma(k, d1.z, c.p1.z),
            std::fma(k, d1.w, c.p1.w)};
    c.c0 = {std::fma(k, d0.x, c.p0.x), std::fma(k, d0.y, c.p0.y), std::fma(k, d0.z, c.p0.z),
            std::fma(d0.w, k, c.p0.w)};

    engine::Mat4 minv;
    render::mat4_inverse_rigid(&minv, &m);
    engine::TrailDef* td = fx->trail_def.get();
    td->local = m;
    be<f32>* shape = td->shape.get();
    engine::chain_shape_point(shape, &minv, chain_at(c, kT020));
    engine::chain_shape_point(shape + 4, &minv, chain_at(c, kT070));
    const f32 reach = blade_reach();
    const V4 tip{c.p1.x - reach * f32(m.m[8]) * 16.0f, c.p1.y - reach * f32(m.m[9]) * 16.0f,
                 c.p1.z - reach * f32(m.m[10]) * 16.0f, c.p1.w - reach * f32(m.m[11]) * 16.0f};
    engine::chain_shape_point(shape + 8, &minv, tip);

    engine::blade_chain_build(fx->chain.get(), (u32(fx->flags) & 4) != 0, fx->trail->emitting != 0, reach, c, tip);
    if (u32(fx->flags) & 1) {
        blade_chain_show(fx);
        auto* cam = ptr<engine::WorldNode>(u32(g_hero_cam) ? u32(*ptr<be<u32>>(u32(g_hero_cam) + 8)) : 0u);
        const auto* rope = reinterpret_cast<const be<f32>*>(g_0050e84c);
        const engine::BladeChainDraw draw{fx->links.get(), fx->glow.get(), fx->stencil.get(),
                                          s32(fx->chain_records), s32(fx->chain_verts), s32(fx->stencil_records),
                                          s32(fx->stencil_verts), fx->ground, fx->shadow_from, (u32(fx->flags) & 2) != 0,
                                          cam, rope[0], rope[1], rope[2], rope[3], effect_halt,
                                          reinterpret_cast<u8*>(fx)};
        engine::blade_chain_draw(draw, c.p0, d0, c.p1, d1);
    }
}

// @gow1 000c9244
void trail_reset(void* trail) {
    auto* t = static_cast<u8*>(trail);
    u8* owner = ptr<u8>(u32(at<be<u32>>(t, 0x80)));
    auto* in = ptr<engine::Instance>(u32(at<be<u32>>(owner, 4)));
    engine::Model* m = in->model.get();
    const engine::Mat4* by_8a = joint_world(m, s16(at<be<s16>>(t, 0x8a)));
    const engine::Mat4* by_88 = joint_world(m, s16(at<be<s16>>(t, 0x88)));
    const engine::Mat4* by_8c = joint_world(m, s16(at<be<s16>>(t, 0x8c)));
    const engine::Mat4* src = nullptr;
    switch (s16(at<be<s16>>(t, 0x92))) {
    case 0: src = by_8c; break;
    case 1: src = by_88; break;
    case 2: src = by_8a; break;
    default: break;
    }
    if (src) std::memcpy(t, src, sizeof(engine::Mat4));
    engine::trail_reset(ptr<engine::Trail>(u32(at<be<u32>>(t, 0xb4))));
    blade_fx_frame(t);
}

// @gow1 000bd5a8
void trail_slot_reset(void* slot) {
    if (const u32 t = u32(at<be<u32>>(static_cast<u8*>(slot), 8))) trail_reset(ptr<void>(t));
}

// @gow1 000bd5dc
void trail_pair_reset(void* pair) {
    trail_slot_reset(static_cast<u8*>(pair) + 4);
    trail_slot_reset(static_cast<u8*>(pair) + 0x38);
}

}
