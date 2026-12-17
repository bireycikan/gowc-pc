#include <initializer_list>

#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/mem/heap.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/gfx.h"
#include "gow1/render/shader.h"
#include "gow1/sound/event_queue.h"

namespace gowc::render {

// @gow1 00563a78 @gow2 006ba098
alignas(128) u8 g_renderer_state[GOWC_PICK(0x134980, 0x1349cc)];

namespace {
u8* at(u32 off) { return g_renderer_state + off; }
be<u32>& word(u32 off) { return *reinterpret_cast<be<u32>*>(at(off)); }
void* ptr(u32 off) { return reinterpret_cast<void*>(uintptr_t(u32(word(off)))); }
}

struct StateRecord {
    be<u32> depth;   // 0x00
    u8 rgba[4];      // 0x04
    u8 flag;         // 0x08
    u8 _09[3];
};
static_assert(sizeof(StateRecord) == 0xc);

// @gow1 0014d184 @gow2 0023f97c
void state_stack_nop() {}

// @gow1 0014d188 @gow2 0023f980
void state_stack_push(u8 r, u8 g, u8 b, u8 a, u8 flag) {
    const s32 n = s32(word(0));
    auto* rec = reinterpret_cast<StateRecord*>(at(4 + u32(n) * 0xc));
    if (n > 0x3fff) return;
    word(0x30004) = addr_of(rec);
    rec->flag = flag;
    rec->depth = 0;
    rec->rgba[0] = r;
    rec->rgba[1] = g;
    rec->rgba[2] = b;
    rec->rgba[3] = a;
    word(0) = u32(word(0)) + 1;
}

// @gow1 0014d1e4 @gow2 0023f9dc
void state_stack_pop() {
    const u32 depth = reinterpret_cast<StateRecord*>(ptr(0x30004))->depth;
    if (depth > 1) return;
    word(0) = u32(word(0)) - depth - 1;
}

// @gow1 0014fc78 @gow2 00242774
void state_stack_add_point(f32 x, f32 y, f32 z) {
    if (s32(word(0)) > 0x3fff) return;
    auto* top = reinterpret_cast<StateRecord*>(ptr(0x30004));
    top->depth = u32(top->depth) + 1;
    auto* p = reinterpret_cast<be<f32>*>(at(4 + u32(word(0)) * 0xc));
    p[2] = z;
    p[0] = x;
    p[1] = y;
    word(0) = u32(word(0)) + 1;
}

// @gow1 0014fce8 @gow2 002427e4
void state_stack_add_line(f32 ax, f32 ay, f32 az, f32, u8 r, u8 g, u8 b, u8 a, f32 bx, f32 by, f32 bz, f32,
                          u8, u8, u8, u8, u8 flag) {
    const s32 n = s32(word(0));
    auto* rec = reinterpret_cast<StateRecord*>(at(4 + u32(n) * 0xc));
    if (n > 0x3ffd) return;
    auto* p0 = reinterpret_cast<be<f32>*>(rec + 1);
    auto* p1 = reinterpret_cast<be<f32>*>(rec + 2);
    word(0x30004) = addr_of(rec);
    rec->flag = flag;
    rec->depth = 2;
    rec->rgba[0] = r;
    rec->rgba[1] = g;
    rec->rgba[2] = b;
    rec->rgba[3] = a;
    p0[2] = az;
    p0[0] = ax;
    p0[1] = ay;
    p1[2] = bz;
    p1[0] = bx;
    p1[1] = by;
    word(0) = u32(word(0)) + 3;
}

}
