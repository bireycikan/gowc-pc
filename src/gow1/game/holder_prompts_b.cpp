#include <cmath>

#include "gow1/engine/model.h"
#include "gow1/game/game_object.h"

namespace gowc::flash {
void inst_drop_view(engine::FlashInst* f);
void inst_goto_label(engine::FlashInst* f, const char* label, s32 play);
}

namespace gowc::game {

using engine::Instance;

// @gow1 0002e07c
void game_prompts_drop_views(Game* g) {
    for (s32 i = 0; i < 3; i++)
        if (engine::FlashInst* f = g->prompts[i].get()) flash::inst_drop_view(f);
}

// @gow1 0002e0dc
void game_prompts_goto_label(Game* g, const char* label, s32 play) {
    for (s32 i = 0; i < 3; i++)
        if (engine::FlashInst* f = g->prompts[i].get()) flash::inst_goto_label(f, label, play);
}

// @gow1 0002f6ec
void game_prompts_set_active(Game* g, s32 on) {
    for (s32 i = 0; i < 3; i++) {
        auto* f = reinterpret_cast<engine::ObjHdr*>(g->prompts[i].get());
        if (f == nullptr) continue;
        const bool active = (u16(f->state) & engine::kObjStateActive) != 0;
        engine::ObjClass* c = engine::obj_class_of(f);
        if (on == 0) {
            if (active) c->vt->deactivate(c, f);
        } else if (!active) {
            c->vt->activate(c, f);
        }
    }
}

namespace {
Instance* holder_instance(const u8* h) { return ptr<Instance>(u32(*reinterpret_cast<const be<u32>*>(h + 4))); }
}

// @gow1 00034ed0
engine::Mat4* holder_joint_world(const u8* h, s32 joint) {
    engine::Model* m = holder_instance(h)->model.get();
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    return m->world_joints.get() + joint;
}

// @gow1 00034f84
s32 holder_claim_joint(u8* h) {
    const u32 n = holder_instance(h)->model->num_joints;
    if (n < 2) return -1;
    auto* bits = reinterpret_cast<be<u32>*>(h + 8);
    for (u32 i = 1; i < n; i++) {
        const u32 bit = 1u << i;
        if ((u32(*bits) & bit) == 0) {
            *bits = u32(*bits) | bit;
            return s32(i);
        }
    }
    return -1;
}

// @gow1 00035000 @gow2-twin 0003ddcc
void holder_follow(u8* h, const engine::Mat4* m) {
    Instance* in = holder_instance(h);
    const auto* src = reinterpret_cast<const be<f32>*>(m);
    auto* dst = reinterpret_cast<be<f32>*>(&in->local);
    const f32 px = src[12], py = src[13], pz = src[14];
    const f32 dy = py - f32(dst[13]);
    const f32 dx = px - f32(dst[12]);
    const f32 dz = pz - f32(dst[14]);
    if (std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)) > 25600.0f) {
        in->local = *m;
    } else {
        const f32 d = std::fmaf(f32(src[10]), dst[10], std::fmaf(f32(src[8]), dst[8], f32(src[9]) * f32(dst[9])));
        if (d < 0.0f) return;
        dst[15] = f32(src[15]);
        dst[12] = px;
        dst[13] = py;
        dst[14] = pz;
    }
    engine::node_touch(in);
}

}
