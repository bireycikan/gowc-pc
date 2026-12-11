#include <cmath>

#include "gow1/game/actor.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/model.h"
#include "gow1/foe/actor_util.h"
#include "gow1/foe/combat_ctl.h"

namespace gowc::engine {

// @gow1 0005f8bc @gow2 00062228
void actor_set_164(Actor* a, f32 v) {
    if (v <= 0.0f) v = 0.0f;
    a->_164 = (v < f32(a->_168)) ? v : f32(a->_168);
}

// @gow1 00060db4 @gow2 00065558
void actor_set_xform(Actor* a, const Mat4* m) {
    a->xf = *m;
    a->xf_prev = a->xf;
    a->pos_prev = *reinterpret_cast<const Vec4*>(&a->xf.m[12]);
    a->_13c.x = 1.0f;
    a->_13c.w = 1.0f;
    a->_13c.y = 1.0f;
    a->_13c.z = 1.0f;
}

// @gow1 00046fb8 @gow2 00068684
Vec4* actor_point(Vec4* out, Actor* a, Vec4 off, f32 t) {
    const f32 px = a->point.x, py = a->point.y, pz = a->point.z, pw = a->point.w;
    f32 r[4];
    for (int i = 0; i < 4; ++i) {
        f32 v = py * f32(a->xf.m[4 + i]);
        v = std::fma(px, f32(a->xf.m[0 + i]), v);
        v = std::fma(pz, f32(a->xf.m[8 + i]), v);
        v = std::fma(pw, f32(a->xf.m[12 + i]), v);
        v = v + f32(a->xf.m[12 + i]);
        r[i] = std::fma(t, f32((&a->vel.x)[i]), v);
    }
    out->x = r[0] + f32(off.x);
    out->y = r[1] + f32(off.y);
    out->z = r[2] + f32(off.z);
    out->w = r[3] + f32(off.w);
    return out;
}

// @gow1 0004724c @gow2 00067b44
f32 ease_speed(f32 target, f32 cur, f32 up, f32 down, f32 min_speed) {
    f32 v = target;
    if (!(std::fabs(target) > 0.0001f)) {
        v = 0.0f;
    } else if (!(v < 0.0f)) {
        if (!(v > min_speed)) v = min_speed;
    } else if (!(v < -min_speed)) {
        v = -min_speed;
    }
    if (!(v <= cur)) {
        const f32 lim = v <= 0.0f ? cur + down : cur + up;
        return v < lim ? v : lim;
    }
    const f32 lim = v < 0.0f ? cur - up : cur - down;
    return v > lim ? v : lim;
}

}

namespace gowc::foe {

// @gow1 0005f8f0 @gow2 0006225c
void actor_add_164(f32 v, engine::Actor* a) { engine::actor_set_164(a, v + f32(a->_164)); }

// @gow1 00047674 @gow2 00068504
void phys_actor_follow_joint(engine::PhysActor* a) {
    auto* in = ptr<engine::Instance>(u32(a->_238));
    if (!in) return;
    engine::Model* m = in->model.get();
    const s32 joint = a->_23c;
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    const engine::Mat4& j = m->world_joints.get()[joint];
    a->xform = j;
    be<f32>* x = a->xform.m;
    a->_1ec.x = f32(a->xf.m[12]) - f32(x[12]);
    a->_1ec.y = f32(a->xf.m[13]) - f32(x[13]);
    a->_1ec.z = f32(a->xf.m[14]) - f32(x[14]);
    a->_1ec.w = f32(a->xf.m[15]) - f32(x[15]);
    x[15] = 1.0f;
    x[14] = 0.0f;
    x[12] = 0.0f;
    x[13] = 0.0f;
}

// @gow1 000606e4 @gow2 0006372c
engine::Vec4* vel_drag(f32 drag, f32 step, engine::Vec4* out, engine::Vec4 v) {
    const f32 x = v.x, y = v.y, z = v.z;
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (len <= 1.6f) {
        out->w = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
    f32 k = drag * 9.82f * -16.0f * step / len + 1.0f;
    if (k <= 0.0f) {
        k = 0.0f;
    } else if (!(k < 1.0f)) {
        k = 1.0f;
    }
    out->w = 0.0f;
    out->x = k * x;
    out->z = z * k;
    out->y = k * y;
    return out;
}

// @gow1 000470f0 @gow2 00067a48
f32 snap_min_size(f32 v, f32 limit) {
    if (std::fabs(v) <= 0.0001f) return 0.0f;
    if (v < 0.0f) return v <= -limit ? v : -limit;
    return v >= limit ? v : limit;
}

}
