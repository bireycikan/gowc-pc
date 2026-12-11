#include <cmath>

#include "gow1/particle/emitter.h"
#include "gow1/engine/model.h"
#include "sdk/libc/libc.h"

namespace gowc::particle {

namespace {

struct BoneWeights {
    be<f32> weight[32];   // 0x00
    u8 joint[32];         // 0x80
};
static_assert(sizeof(BoneWeights) == 0xa0);

const BoneWeights* bone_weights(Emitter* o) {
    return ptr<const BoneWeights>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0xcc)));
}

f32 rand_unit() { return f32(sdk::rand()) * 9.31322575e-10f; }

const engine::Vec4& joint_pos(const engine::Model* m, u32 j) {
    return *reinterpret_cast<const engine::Vec4*>(&m->world_joints.get()[j].m[12]);
}

}

// @gow1 001d80d4
void emitter_bone_emit(Emitter* o, be<f32>* pos, be<f32>* vel, be<f32>*) {
    const BoneWeights* w = bone_weights(o);
    f32 r = rand_unit();
    u32 joint = 0;
    for (u32 i = 0; i < 32; ++i) {
        const f32 wi = w->weight[i];
        if (r < wi) {
            joint = w->joint[i];
            break;
        }
        if (i == 31) break;
        r = r - wi;
    }

    engine::Instance* owner = emitter_owner(o);
    engine::Instance* top = owner->owner.get();
    engine::Model* m = (top ? top : owner)->model.get();
    const s16 parent = m->joints.get()[joint].parent;
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) model_update(m, engine::g_xform_stamp);
    const engine::Vec4 a = joint_pos(m, u32(s32(parent)));
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) model_update(m, engine::g_xform_stamp);
    const engine::Vec4 b = joint_pos(m, joint);

    const f32 t = rand_unit();
    pos[3] = std::fmaf(t, f32(a.w) - f32(b.w), f32(b.w));
    pos[0] = std::fmaf(t, f32(a.x) - f32(b.x), f32(b.x));
    pos[1] = std::fmaf(t, f32(a.y) - f32(b.y), f32(b.y));
    pos[2] = std::fmaf(t, f32(a.z) - f32(b.z), f32(b.z));

    const be<f32>* p = reinterpret_cast<const be<f32>*>(o->params.get());
    f32 dx = p[0], dy = p[1], dz = p[2];
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        dz = dz * inv;
        dx = dx * inv;
        dy = dy * inv;
    }
    const f32 speed = p[0x54 / 4];
    const f32 vx = std::fmaf(speed, dx, rand_unit() * f32(p[0x50 / 4]));
    const f32 vy = std::fmaf(dy, speed, rand_unit() * f32(p[0x50 / 4]));
    const f32 vw = std::fmaf(speed, 0.0f, 0.0f);
    const f32 vz = std::fmaf(dz, speed, rand_unit() * f32(p[0x50 / 4]));
    vel[0] = vx;
    vel[3] = vw;
    vel[1] = vy;
    vel[2] = vz;
}

// @gow1 001d8434 @gow2 002d1308
void emitter_bone_nothing() {}

}
