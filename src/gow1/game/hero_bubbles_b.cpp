#include <cmath>

#include "gow1/engine/c13_part.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow1/fx/particle_iter.h"
#include "gow1/game/player.h"
#include "gow1/mem/heap.h"
#include "gow1/rope/creature.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::game {

extern const void* const g_player_brain_vt;
extern const void* const g_player_brain_base_vt;
void player_brain_free(void* b);

namespace {

void fx_instance_drop(engine::Instance* in) {
    auto* h = reinterpret_cast<engine::ObjHdr*>(in);
    if (u16(h->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->deactivate(c, h);
    }
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->destroy(c, h);
}

void joint_pos(engine::Model* m, s32 joint, f32 out[4]) {
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    const engine::Mat4& j = m->world_joints.get()[joint];
    out[0] = j.m[12];
    out[1] = j.m[13];
    out[2] = j.m[14];
    out[3] = j.m[15];
}

}

// @gow1 000d54d4 @gow2-twin 000dec9c @gow2-twin 000df2f8 @gow2-twin 000df4bc
void hero_bubbles_destruct(HeroBubbles* b) { fx_instance_drop(b->fx.get()); }

// @gow1 000d5728 @gow1 000d5b48
void hero_ripples_destruct(HeroRipples* r) { fx_instance_drop(r->fx.get()); }

// @gow1 000d5910 @gow1 000d5a2c
void player_brain_destruct(PlayerBrain* b) {
    HeroBubbles* bub = b->bubbles.get();
    b->vt = g_player_brain_vt;
    if (bub) {
        hero_bubbles_destruct(bub);
        mem::free_checked(bub);
    }
    if (HeroRipples* rip = b->ripples.get()) {
        hero_ripples_destruct(rip);
        mem::free_checked(rip);
    }
    auto* node = reinterpret_cast<engine::ObjHdr*>(b->node.get());
    if (u16(node->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(node);
        c->vt->deactivate(c, node);
        node = reinterpret_cast<engine::ObjHdr*>(b->node.get());
    }
    engine::ObjClass* c = engine::obj_class_of(node);
    c->vt->destroy(c, node);
    b->node = nullptr;
    b->vt = g_player_brain_base_vt;
}

// @gow1 000d57e4
void player_brain_destroy(PlayerBrain* b) {
    player_brain_destruct(b);
    player_brain_free(b);
}

// @gow1 000d5c04
void hero_bubbles_frame(f32 step, u32 arg, engine::C13Part* part) {
    auto* b = ptr<HeroBubbles>(arg);
    rope::Creature* cr = b->creature.get();
    engine::Model* model = cr->instance->model.get();
    f32 limb[4][4];
    f32 base[2][4];
    if (f32(b->_20) >= 1.0f) {
        joint_pos(model, b->joints[0], limb[0]);
        joint_pos(model, b->joints[1], limb[1]);
        joint_pos(model, b->joints[2], base[0]);
        joint_pos(model, b->joints[3], limb[2]);
        joint_pos(model, b->joints[4], limb[3]);
        joint_pos(model, b->joints[5], base[1]);
        cr = b->creature.get();
    }
    s32 moved = 0;
    const f32 surface = *reinterpret_cast<const be<f32>*>(&cr->_21c);
    fx::BlockIter it;
    fx::block_iter_begin(&it, part, step);
    while (it.block) {
        const u8 f_age = it.format[0];
        f32 age = *ptr<be<f32>>(u32(it.base[2 + (f_age & 3)]) + (f_age & 0xf0) + 0xc);
        if (!(age >= 0.0f)) {
            if (f32(b->_20) >= 1.0f) {
                moved += 1;
                const s32 seg = engine::rng_below(&engine::g_rng, 4);
                f32 t = engine::rng_next(&engine::g_rng);
                t = t * t;
                const f32* a = limb[seg];
                const f32* e = base[seg >> 1];
                const f32 py = std::fmaf(e[1] - a[1], t, a[1]);
                const f32 px = std::fmaf(e[0] - a[0], t, a[0]);
                const f32 pz = std::fmaf(e[2] - a[2], t, a[2]);
                const f32 r = engine::rng_next(&engine::g_rng);
                b->_20 = f32(b->_20) - 1.0f;
                const f32 rise = std::fmaf(r, 0.5f, 0.5f) * 16.0f * f32(g_0052b750);
                be<f32>* p = fx::block_iter_write(it, it.format[1], 0xf0);
                p[2] = pz;
                p[0] = px;
                p[1] = py;
                be<f32>* v = fx::block_iter_write(it, it.format[2], 0xf0);
                v[1] = rise;
                v[2] = 0.0f;
                v[0] = 0.0f;
                age = 0.0f;
            }
        } else {
            age = age + 0.01f;
            const be<f32>* p = fx::block_iter_read(it, it.format[1], 0xf0);
            const be<f32>* v = fx::block_iter_read(it, it.format[2], 0xf0);
            if (age >= 1.0f || surface < f32(p[1])) {
                age = -1.0f;
            } else {
                moved += 1;
                const f32 nx = f32(p[0]) + f32(v[0]), ny = f32(p[1]) + f32(v[1]), nz = f32(p[2]) + f32(v[2]);
                be<f32>* o = fx::block_iter_write(it, it.format[1], 0xf0);
                o[2] = nz;
                o[0] = nx;
                o[1] = ny;
            }
        }
        *fx::block_iter_write(it, it.format[0], 0xfc) = age;
        fx::block_iter_next(it);
    }
    b->_28 = u32(s32(moved) + s32(u32(b->_28)));
    if (f32(b->_20) >= 1.0f) b->_20 = 0.0f;
}

}
