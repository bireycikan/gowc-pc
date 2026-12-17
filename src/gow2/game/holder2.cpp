#include <cmath>

#include "gowc/types.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_005753e0;
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::engine {
void flash_inst_goto_label2(const u8* inst, const char* label, s32 play);   // 0x276820
}

namespace gowc::game {

using engine::Instance;

namespace {
struct EmptyHolder2;
struct EmptyHolderVt2 {
    void (*dtor)(EmptyHolder2* self);      // 0x00
    void (*destroy)(EmptyHolder2* self);   // 0x04
};
struct EmptyHolder2 {
    bep<const EmptyHolderVt2> vt;   // 0x00
    be<u32> _04;                    // 0x04
    be<u32> _08;                    // 0x08
};
GOWC_SIZE(EmptyHolder2, 0xc);
Instance* holder_instance2(const u8* h) { return ptr<Instance>(u32(*reinterpret_cast<const be<u32>*>(h + 4))); }
}

void empty_holder_destruct2(EmptyHolder2* self);
void empty_holder_destroy2(EmptyHolder2* self);
const EmptyHolderVt2 g_empty_holder_vt2 = {empty_holder_destruct2, empty_holder_destroy2};   // 0x00511368

// @gow2 0003dc4c @gow2 0003dc64
void empty_holder_construct2(EmptyHolder2* self) {
    self->_08 = 0u;
    self->vt = &g_empty_holder_vt2;
    self->_04 = 0u;
}

// @gow2 0003dd38 @gow2 0003dd44
void empty_holder_destruct2(EmptyHolder2* self) { self->vt = &g_empty_holder_vt2; }

// @gow2 0003dd08
void empty_holder_destroy2(EmptyHolder2* self) {
    self->vt = &g_empty_holder_vt2;
    mem::free_checked(self);
}

// @gow2 0003dc84
void flags8_clear_bit2(u8* o, u32 bit) {
    auto* w = reinterpret_cast<be<u32>*>(o + 8);
    *w = u32(*w) & ~(1u << (bit & 31));
}

// @gow2 0003dc9c
engine::Mat4* holder_joint_world2(const u8* h, s32 joint) {
    engine::Model* m = holder_instance2(h)->model.get();
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    return m->world_joints.get() + joint;
}

// @gow2 0003dd50
s32 holder_claim_joint2(u8* h) {
    const u32 n = holder_instance2(h)->model->num_joints;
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

// @gow2 0003ddcc
void holder_follow2(u8* h, const engine::Mat4* m) {
    Instance* in = holder_instance2(h);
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

// @gow2 00031e04
void game_prompts_goto_label2(u8* game, const char* label, s32 play) {
    for (u32 i = 0; i < 3; i++)
        if (const u32 f = *reinterpret_cast<const be<u32>*>(game + 0x1fcc + 4 * i))
            engine::flash_inst_goto_label2(ptr<u8>(f), label, play);
}

// @gow2 0002e064
void group_list_free2() {
    if (const u32 o = g_005753e0) mem::free_checked(ptr<void>(o));
    g_005753e0 = 0u;
}

// @gow2 000722c4
void handle_table_destruct2(void*) {}

// @gow2 000722c8
void handle_table_free2() {
    if (const u32 o = g_00577518) {
        handle_table_destruct2(ptr<void>(o));
        mem::free_checked(ptr<void>(o));
    }
    g_00577518 = 0u;
}

}
