#include <cmath>
#include <utility>

#include "gowc/types.h"
#include "gow1/engine/flash_player.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"

namespace gowc::engine {

namespace {
u32 w32(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
}

// @gow2 002a3648
u8 c26_obj_paused(C26Obj* o) { return s8(reinterpret_cast<const u8*>(o)[0xcf]) > 0 ? 1 : 0; }

// @gow2 00252be0
InstanceLevel* instance_level_find(LevelClass* l, ObjClass* world, u32 key) {
    for (u32 link = w32(l, 0x24); link != 0; link = w32(ptr<u8>(link), 0)) {
        u8* il = link == 8 ? nullptr : ptr<u8>(link - 0xc);
        if (w32(il, 0x88) == addr_of(world) && w32(il, 0x98) == key) return reinterpret_cast<InstanceLevel*>(il);
    }
    return nullptr;
}

// @gow2 00252108
u32 instance_level_words2(InstanceLevel* l, be<u32>* second) {
    if (second != nullptr) *second = w32(l, 0xa0);
    return w32(l, 0x9c);
}

// @gow2 00210758
f32 anim_channel_rate2(u8* channel) {
    if (u8* e = anim_first_busy(channel)) return f32(*reinterpret_cast<be<f32>*>(e + 0x10));
    return 1.0f;
}

// @gow2 00269184
void stack_push_word2(FlashStack* st, u32 word) {
    st->e[s32(st->count)].type = 9;
    st->e[s32(st->count)].off = u16(u32(st->top));
    st->count = s32(st->count) + 1;
    *reinterpret_cast<be<u32>*>(st->data + u32(st->top)) = word;
    st->top = u32(st->top) + 4;
}

}

namespace gowc::foe {

// @gow2 00215630
s32 vec_major_axis2(engine::Vec4 v) {
    const f32 ax = std::fabs(f32(v.x)), ay = std::fabs(f32(v.y)), az = std::fabs(f32(v.z));
    if (!(ax > ay)) return ay > az ? 1 : 2;
    return ax > az ? 0 : 2;
}

// @gow2 00215688
void points_from_position2(be<f32>* m, const be<f32>* p) {
    m[8] = p[0];
    m[9] = p[1];
    m[10] = p[2];
    m[11] = 1.0f;
    m[4] = 0.0f;
    m[0] = 0.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 1.0f;
    m[7] = 1.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[12] = 0.0f;
}

}

namespace gowc::game {

// @gow2 0022cd4c
void hfsm_swap_flags2(u8* p) { std::swap(p[0x1c], p[0x1d]); }

}
