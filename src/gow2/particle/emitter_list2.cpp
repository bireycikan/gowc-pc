#include <cmath>
#include <cstddef>
#include <cstring>

#include "gow1/particle/emitter.h"
#include "gow1/particle/emitter_motion.h"
#include "gow1/particle/particle_writer.h"
#include "engine/engine/c30_objects.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/model.h"
#include "gow1/engine/instance.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::u8 g_00821fc8[];
extern gowc::u8 g_006ba088[];
}

namespace gowc::engine {
f32 c13_part_step2(C13Part* p);   // 0x28c05c
}

namespace gowc::particle {

using engine::C13Part;
using engine::Mat4;
using engine::Vec4;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(offsetof(ParticleScratch, cur) == 0xe0, "GOW2 scratch: the emitting matrix at +0xe0");
static_assert(offsetof(ParticleScratch, vel) == 0x120, "GOW2 scratch: the velocity matrix at +0x120");
#pragma clang diagnostic pop

// @gow2 0023e708
void motion_velocity2(Vec4* out, const EmitterMotion* m, f32 t) {
    if (f32(m->dt) <= 0.0f) {
        out->w = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    const ParticleScratch& s = g_particle_scratch;
    const f32 ax = s.vel_from.x, ay = s.vel_from.y, az = s.vel_from.z, aw = s.vel_from.w;
    out->x = std::fmaf(t, f32(s.vel_to.x) - ax, ax);
    out->y = std::fmaf(t, f32(s.vel_to.y) - ay, ay);
    out->z = std::fmaf(t, f32(s.vel_to.z) - az, az);
    out->w = std::fmaf(t, f32(s.vel_to.w) - aw, aw);
}

// @gow2 0023f188
void motion_fit2(const EmitterMotion* m) {
    motion_fit(m);
    f32 a = m->dt_prev;
    if (a == 0.0f) a = 1e-5f;
    ParticleScratch& s = g_particle_scratch;
    s.vel_from.x = (f32(s.base.m[12]) - f32(m->prev.m[12])) / a;
    s.vel_from.y = (f32(s.base.m[13]) - f32(m->prev.m[13])) / a;
    s.vel_from.z = (f32(s.base.m[14]) - f32(m->prev.m[14])) / a;
    s.vel_from.w = (f32(s.base.m[15]) - f32(m->prev.m[15])) / a;
    const f32 dt = m->dt;
    s.vel_to.x = (f32(m->prev.m[12]) - f32(m->cur.m[12])) / dt;
    s.vel_to.y = (f32(m->prev.m[13]) - f32(m->cur.m[13])) / dt;
    s.vel_to.z = (f32(m->prev.m[14]) - f32(m->cur.m[14])) / dt;
    s.vel_to.w = (f32(m->prev.m[15]) - f32(m->cur.m[15])) / dt;
}

// @gow2 002e7c98
void emitter_vel_offset_row2(Emitter* o) {
    ParticleScratch& s = g_particle_scratch;
    const f32 x = o->vel_offset.x, w = o->vel_offset.w, z = o->vel_offset.z, y = o->vel_offset.y;
    s.vel.m[15] = w;
    s.vel.m[12] = x;
    s.vel.m[13] = y;
    s.vel.m[14] = z;
}

// @gow2 002e8d24
void emitter_matrix_none2(Emitter*) {}

namespace {
template <void (*E)(Emitter*, be<f32>*, be<f32>*)>
void emit3(Emitter* o, be<f32>* p, be<f32>* v, be<f32>*) { E(o, p, v); }

f32 emitted_fade(const C13Part* sys, f32 v) {
    const s32 emitted = s32(sys->emitted);
    if (emitted <= 500) return v;
    f32 f = f32(2000 - emitted) / 1500.0f;
    if (!(f > 0.01f)) f = 0.01f;
    else if (!(f < 1.0f)) f = 1.0f;
    return v * f;
}

u16 owner_flags(Emitter* o) {
    return *reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(emitter_owner(o)) + 0xf0);
}
}

// @gow2 002ce274
EmitterMotion* emitter_motion_new2(Emitter* o) {
    u8* levels = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(g_00821fc8 + 0x64)));
    u8* level = engine::vcall<u8*>(levels, 20, &o->node);
    auto* m = static_cast<EmitterMotion*>(mem::pool_alloc(ptr<mem::Pool>(u32(*reinterpret_cast<be<u32>*>(level + 0x7c)))));
    if (m) motion_init(m, reinterpret_cast<const MotionConfig*>(g_006ba088));
    return m;
}

// @gow2 002ce8cc
s32 emitter_count2(Emitter* o) {
    if (owner_flags(o) & 8) o->flags = u32(o->flags) | kEmitterRestart;
    if (!o->motion.get()) {
        engine::Instance* owner = emitter_owner(o);
        const u32 anim = addr_of(owner->children[engine::child_slot(3)].get());
        if ((owner_flags(o) & 2) || (anim != 0 && anim != 0x14)) o->motion = emitter_motion_new2(o);
    }
    C13Part* sys = o->system.get();
    const f32 step = engine::c13_part_step2(sys);
    if (EmitterMotion* m = o->motion.get()) motion_add_time(m, step);
    f32 n = (step * f32(o->params->rate)) * f32(o->scale);
    n = emitted_fade(o->system.get(), n);
    if (u32(o->flags) & kEmitterFade) {
        f32 fade = emitter_camera_fade(o);
        if (fade != fade) fade = 1.0f;
        n = n * fade;
    }
    const f32 acc = n + f32(o->carry);
    const s32 count = s32(acc);
    o->carry = acc - f32(count);
    if (count != 0 && (u32(o->flags) & kEmitterRestart)) {
        if (EmitterMotion* m = o->motion.get()) motion_reset(m);
        o->flags = u32(o->flags) & ~u32(kEmitterRestart);
    }
    return count;
}

namespace {

void no_hook(Emitter*) {}

void call_xform2(void* xf, be<f32>* vel, Mat4* basis, be<f32>* dst) {
    reinterpret_cast<EmitterXform>(xf)(*reinterpret_cast<const Vec4*>(vel), basis, dst);
}

void set_vel_offset(Emitter* o, const Vec4& v) {
    o->vel_offset.x = f32(v.x);
    o->vel_offset.y = f32(v.y);
    o->vel_offset.z = f32(v.z);
    o->vel_offset.w = f32(v.w);
}

template <void (*Matrix)(Emitter*), void (*Emit)(Emitter*, be<f32>*, be<f32>*, be<f32>*), void (*VelHook)(Emitter*)>
void list_update2(EmitterList* l, engine::ObjClass* c) {
    ParticleScratch& s = g_particle_scratch;
    for (engine::ObjLink* link = l->head.get(); link;) {
        engine::ObjLink* const next = link->next.get();
        engine::ObjHdr* hdr = engine::obj_from_active_link(link);
        link = next;
        const u16 state = hdr->state;
        if (state & engine::kObjStatePaused) continue;
        if (state & (engine::kObjStateKill | engine::kObjStateDestroy)) {
            c->vt->deactivate(c, hdr);
            continue;
        }
        auto* o = reinterpret_cast<Emitter*>(reinterpret_cast<u8*>(hdr) - 8);
        C13Part* sys = o->system.get();
        if (!sys) continue;
        const f32 rate = emitted_fade(sys, f32(o->params->rate));
        if (rate <= 0.0f || !engine::node_joint_visible(&o->node)) {
            o->flags = u32(o->flags) | kEmitterRestart;
            continue;
        }

        const s32 n = emitter_count2(o);
        if (n != 0) {
            Matrix(o);
            EmitterMotion* m = o->motion.get();
            bool spread = false;
            if (m) {
                motion_push(m, &s.cur);
                spread = n > 1 && motion_moved(m);
            }
            const f32 step = engine::c13_part_step2(sys);
            const bool xfield = s32(o->xform_field) >= 0;
            void* const xf = o->xform.get();
            const f32 fn = f32(n);
            const f32 dtime = step / fn;
            bool add_vel = false;
            if (m) {
                add_vel = (u32(engine::c13_def(sys)->flags) & 0x10000) != 0;
                if (add_vel) {
                    motion_fit2(m);
                    Vec4 v;
                    motion_velocity2(&v, m, 0.0f);
                    set_vel_offset(o, v);
                    VelHook(o);
                }
            }
            Mat4 basis{};
            ParticleWriter w;
            const u8* fmt;
            if (spread) {
                if (!add_vel) motion_fit2(m);
                const s32 steps = motion_steps(m);
                const f32 fs = f32(steps + 1);
                const f32 per = fs / fn;
                const f32 sub = 1.0f / fs;
                f32 time = 0.0f, at = 0.0f, frac = 0.0f;
                writer_begin(&w, sys, n);
                be<f32>* dst = basis.m;
                while (s32(w.count) != 0) {
                    fmt = w.format.get();
                    be<f32>* pos = writer_field(w, fmt[1], 0xf0);
                    be<f32>* vel = writer_field(w, fmt[2], 0xf0);
                    if (xfield) dst = writer_field(w, fmt[s32(o->xform_field)], 0xf0);
                    frac = frac + per;
                    if (frac >= 1.0f) {
                        const f32 whole = f32(s32(frac));
                        at = std::fmaf(sub, whole, at);
                        frac = frac - whole;
                        motion_eval(at, m, &s.cur);
                        if (add_vel) {
                            Vec4 v;
                            motion_velocity2(&v, m, at);
                            set_vel_offset(o, v);
                            VelHook(o);
                        }
                    }
                    if (!xf) {
                        Emit(o, pos, vel, dst);
                    } else {
                        Emit(o, pos, vel, basis.m);
                        call_xform2(xf, vel, &basis, dst);
                    }
                    time = time + dtime;
                    *writer_field(w, w.format.get()[0], 0xfc) = time + f32(w.birth);
                    writer_advance(w);
                }
            } else if (!xfield) {
                f32 time = 0.0f;
                writer_begin(&w, sys, n);
                while (s32(w.count) != 0) {
                    time = time + dtime;
                    fmt = w.format.get();
                    Emit(o, writer_field(w, fmt[1], 0xf0), writer_field(w, fmt[2], 0xf0), basis.m);
                    *writer_field(w, w.format.get()[0], 0xfc) = time + f32(w.birth);
                    writer_advance(w);
                }
            } else {
                f32 time = 0.0f;
                writer_begin(&w, sys, n);
                while (s32(w.count) != 0) {
                    fmt = w.format.get();
                    be<f32>* pos = writer_field(w, fmt[1], 0xf0);
                    be<f32>* vel = writer_field(w, fmt[2], 0xf0);
                    be<f32>* dst = writer_field(w, fmt[s32(o->xform_field)], 0xf0);
                    if (!xf) {
                        Emit(o, pos, vel, dst);
                    } else {
                        Emit(o, pos, vel, basis.m);
                        call_xform2(xf, vel, &basis, dst);
                    }
                    time = time + dtime;
                    *writer_field(w, w.format.get()[0], 0xfc) = time + f32(w.birth);
                    writer_advance(w);
                }
            }
        }
        if (u32(o->flags) & kEmitterOwnsParams)
            std::memcpy(o->params.get(), emitter_def(o) + 0x44, sizeof(EmitterParams));
    }
}

}

// @gow2 0023827c
void emitter_bone_emit2(Emitter* o, be<f32>* pos, be<f32>* vel, be<f32>*) {
    const f32 k = 9.31322575e-10f;
    const s32 r0 = sdk::rand();
    const u8* bw = ptr<const u8>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0xc4)));
    engine::Instance* owner = emitter_owner(o);
    if (!bw) {
        auto* n = reinterpret_cast<engine::WorldNode*>(owner);
        const engine::Mat4* m = &n->local;
        if (s16(n->joint) != engine::kJointNone) {
            if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
            m = &n->world;
        }
        pos[1] = f32(m->m[13]);
        pos[3] = f32(m->m[15]);
        pos[0] = f32(m->m[12]);
        pos[2] = f32(m->m[14]);
        return;
    }
    engine::Instance* top = owner->owner.get();
    engine::Model* mdl = (top ? top : owner)->model.get();
    const auto* wt = reinterpret_cast<const be<f32>*>(bw);
    f32 r = f32(r0) * k;
    u32 joint = 0;
    for (u32 i = 0;; ++i) {
        const f32 wi = wt[i];
        if (!(r >= wi)) {
            joint = bw[0x84 + i];
            break;
        }
        if (i == 31) break;
        r = r - wi;
    }
    const s32 parent = s16(mdl->joints.get()[joint].parent);
    if (u64(mdl->stamp) != u64(engine::g_xform_stamp)) engine::model_update(mdl, engine::g_xform_stamp);
    const be<f32>* a = &mdl->world_joints.get()[parent].m[12];
    const f32 ax = a[0], ay = a[1], az = a[2], aw = a[3];
    if (u64(mdl->stamp) != u64(engine::g_xform_stamp)) engine::model_update(mdl, engine::g_xform_stamp);
    const be<f32>* b = &mdl->world_joints.get()[joint].m[12];
    const f32 dy = f32(b[1]) - ay, dz = f32(b[2]) - az, dx = f32(b[0]) - ax;
    const f32 bwv = b[3];
    f32 t = f32(sdk::rand()) * k;
    const f32 lim = f32(*reinterpret_cast<const be<f32>*>(bw + 0x80)) + 16.0f;
    const f32 len2 = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (!(len2 <= lim)) {
        if (t >= 0.5f) t = std::fmaf(t, -0.1f, 1.0f);
        else t = t * 0.1f;
    }
    pos[0] = std::fmaf(t, dx, ax);
    pos[1] = std::fmaf(t, dy, ay);
    pos[2] = std::fmaf(t, dz, az);
    pos[3] = std::fmaf(t, bwv - aw, aw);

    const be<f32>* p = reinterpret_cast<const be<f32>*>(o->params.get());
    f32 vx = p[0], vy = p[1], vz = p[2];
    const f32 len = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        vz = vz * inv;
        vx = vx * inv;
        vy = vy * inv;
    }
    const f32 speed = p[0x54 / 4];
    const f32 jx = (f32(sdk::rand()) * k) * f32(reinterpret_cast<const be<f32>*>(o->params.get())[0x50 / 4]);
    const f32 jy = (f32(sdk::rand()) * k) * f32(reinterpret_cast<const be<f32>*>(o->params.get())[0x50 / 4]);
    const f32 ox = std::fmaf(vx, speed, jx);
    const s32 rz = sdk::rand();
    const f32 ow = std::fmaf(speed, 0.0f, 0.0f);
    vel[0] = ox;
    const f32 oy = std::fmaf(vy, speed, jy);
    vel[3] = ow;
    vel[1] = oy;
    const f32 jz = (f32(rz) * k) * f32(reinterpret_cast<const be<f32>*>(o->params.get())[0x50 / 4]);
    vel[2] = std::fmaf(vz, speed, jz);
}

// @gow2 00418e50
void emitter_bone_list_update2(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_system_matrix, emitter_bone_emit2, no_hook>(l, c);
}
// @gow2 004365e0
void emitter_sphere_list_update2(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_system_matrix, emit3<emitter_sphere_emit>, no_hook>(l, c);
}
// @gow2 00436ffc
void emitter_list_update2_6ffc(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_scaled_matrix, emit3<emitter_box_emit>, emitter_vel_offset_row2>(l, c);
}
// @gow2 00437a24
void emitter_list_update2_7a24(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_scaled_matrix, emit3<emitter_ball_emit>, emitter_vel_offset_row2>(l, c);
}
// @gow2 0043844c
void emitter_list_update2_844c(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_mesh_matrix, emitter_mesh_emit, no_hook>(l, c);
}
// @gow2 00438e64
void emitter_curve_list_update2(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_curve_matrix, emit3<emitter_curve_emit>, no_hook>(l, c);
}
// @gow2 0043987c
void emitter_list_update2_987c(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_scaled_matrix, emit3<emitter_cylinder_emit>, emitter_vel_offset_row2>(l, c);
}
// @gow2 0043a2a4
void emitter_list_update2_a2a4(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_scaled_matrix, emit3<emitter_cone_solid_emit>, emitter_vel_offset_row2>(l, c);
}
// @gow2 0043accc
void emitter_list_update2_accc(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_matrix_none2, emit3<emitter_torus_emit>, emitter_vel_offset_row2>(l, c);
}
// @gow2 0043b6f4
void emitter_cone_list_update2(EmitterList* l, engine::ObjClass* c) {
    list_update2<emitter_cone_matrix, emit3<emitter_cone_emit>, no_hook>(l, c);
}

}

namespace gowc::engine {
static const C30ListVt g_emitter_list_vt2_bone = {reinterpret_cast<void (*)()>(particle::emitter_bone_list_update2)};   // @gow2 005156b8
static const C30ListVt g_emitter_list_vt2_mesh = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_844c)};   // @gow2 005181d0
static const C30ListVt g_emitter_list_vt2_curve = {reinterpret_cast<void (*)()>(particle::emitter_curve_list_update2)};   // @gow2 005181e0
static const C30ListVt g_emitter_list_vt2_cone = {reinterpret_cast<void (*)()>(particle::emitter_cone_list_update2)};   // @gow2 00518250
static const C30ListVt g_emitter_list_vt2_sphere = {reinterpret_cast<void (*)()>(particle::emitter_sphere_list_update2)};   // @gow2 00518240
static const C30ListVt g_emitter_list_vt2_box = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_6ffc)};   // @gow2 00518230
static const C30ListVt g_emitter_list_vt2_ball = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_7a24)};   // @gow2 00518220
static const C30ListVt g_emitter_list_vt2_cylinder = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_987c)};   // @gow2 00518210
static const C30ListVt g_emitter_list_vt2_cone_solid = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_a2a4)};   // @gow2 00518200
static const C30ListVt g_emitter_list_vt2_torus = {reinterpret_cast<void (*)()>(particle::emitter_list_update2_accc)};   // @gow2 005181f0

// @gow2 0023802c @gow2 0042dfe8
void* emitter_list_alloc2_bone() { return c30_list_alloc(&g_emitter_list_vt2_bone); }
// @gow2 002e7e98 @gow2 0042de28
void* emitter_list_alloc2_mesh() { return c30_list_alloc(&g_emitter_list_vt2_mesh); }
// @gow2 002e7d28 @gow2 0042de80
void* emitter_list_alloc2_curve() { return c30_list_alloc(&g_emitter_list_vt2_curve); }
// @gow2 002e7ccc @gow2 0042dea8
void* emitter_list_alloc2_cone() { return c30_list_alloc(&g_emitter_list_vt2_cone); }
// @gow2 002e7fac @gow2 0042ded0
void* emitter_list_alloc2_sphere() { return c30_list_alloc(&g_emitter_list_vt2_sphere); }
// @gow2 002e7f50 @gow2 0042def8
void* emitter_list_alloc2_box() { return c30_list_alloc(&g_emitter_list_vt2_box); }
// @gow2 002e7ef4 @gow2 0042df20
void* emitter_list_alloc2_ball() { return c30_list_alloc(&g_emitter_list_vt2_ball); }
// @gow2 002e7e3c @gow2 0042df48
void* emitter_list_alloc2_cylinder() { return c30_list_alloc(&g_emitter_list_vt2_cylinder); }
// @gow2 002e7de0 @gow2 0042df70
void* emitter_list_alloc2_cone_solid() { return c30_list_alloc(&g_emitter_list_vt2_cone_solid); }
// @gow2 002e7d84 @gow2 0042df98
void* emitter_list_alloc2_torus() { return c30_list_alloc(&g_emitter_list_vt2_torus); }
}
