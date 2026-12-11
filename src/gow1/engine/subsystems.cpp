#include "gow1/engine/pc_frames.h"
#include "gow1/mem/heap.h"
#include "gow1/render/video.h"
#include "gow1/engine/rb_tree.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/core/ps2clock.h"
#include "gow1/core/trig.h"
#include "gow1/vfs/vfs.h"
#include "gowc/arena.h"
#include "platform/settings.h"
#include "platform/time.h"

#include <cstdio>
#include <cstdlib>

extern "C" {
extern gowc::u8 g_006d0858[0xc];
extern gowc::u8 g_0052b73c[0x20];
}

namespace gowc::engine {
struct C4Obj;
}
namespace gowc::game {
void scr_mirror_first_run(engine::C4Obj* o);
void scr_cloth_first_run(engine::C4Obj* o);
}

namespace gowc::engine {

// @gow1 001b7160
void rb_node_pool_init() {
    RbNodePool& r = rb_nodes();
    if (r.pool) return;
    mem::Heap* previous = mem::heap_current();
    void* block = mem::heap_alloc(mem::g_root_heap.get(), 0x402bc, 8);
    mem::Heap* h = mem::heap_create(block, 0x402bc, "RB NODE Heap", 0x40);
    mem::Pool* p = mem::pool_create(h, 0x10, 0x4000, 0, 0x10);
    r.pool = p;
    r.base = (u32(uintptr_t(p->heap->lo.get())) & ~0xfu) + 0x10;
    mem::heap_set_current(previous);
}

// @gow1 001ca48c
void tweak_templates_init() { vfs::make_dir("/TweakTemplates"); }

namespace {

struct FrameTiming {
    be<u32> delta;   // 0x00
    be<u32> last;    // 0x04
    be<u32> skip;    // 0x08
};
struct FrameRate {
    be<s32> divisor;      // 0x00
    be<s32> rate;         // 0x04
    be<f32> nominal;      // 0x08
    be<s32> adaptive;     // 0x0c
    be<f32> step;         // 0x10
    be<f32> scaled_step;  // 0x14
    be<f32> scale_a;      // 0x18
    be<f32> scale_b;      // 0x1c
};
static_assert(sizeof(FrameRate) == 0x20);

u32 clock_ticks() {
    const u32 t = u32(ps2clock::cycles() >> 9);
    auto& c = ps2clock::g_clock;
    if (u32(c.counters.a) > t) c.total_a = u64(c.total_a) + 0x10000;
    c.counters.a = t;
    return t;
}

}

void pc_frame_step(f32 step);
f32 g_pc_frames = 1.0f;         // PC: this frame's length in 60 Hz frames when unlocked, else 1
bool g_pc_tick = true;          // PC: a whole 60 Hz frame has passed by the end of this frame
static f32 g_pc_tick_acc = 0.0f;

// @gow1 001c23d0
void frame_timing_update() {
    auto& tm = *reinterpret_cast<FrameTiming*>(g_006d0858);
    auto& fr = *reinterpret_cast<FrameRate*>(g_0052b73c);
    auto& c = ps2clock::g_clock;
    u32 t = clock_ticks();
    tm.delta = t + u32(u64(c.total_a)) - u32(tm.last);
    t = clock_ticks();
    tm.last = t + u32(u64(c.total_a));
    const s32 rate = 60 / s32(fr.divisor);
    fr.rate = rate;
    const f32 rate_f = f32(rate);
    f32 step = rate_f / 60.0f;
    fr.nominal = step;
    const bool skipped = u32(tm.skip) != 0;
    if (s32(fr.adaptive) == 0 || skipped) {
        tm.skip = 0;
    } else {
        const f32 per = s32(render::g_video._30) == 3 ? 115.2f : 96.1f;
        f32 percent = f32(u32(tm.delta)) / per;
        f32 frames;
        if (percent > 100.0f) frames = percent < 400.0f ? percent / 100.0f : 4.0f;
        else frames = 100.0f / 100.0f;
        if (!(rate_f > frames)) step = frames / 60.0f;
    }
    // PC: with an unlocked frame rate every frame steps by its real length, so the game keeps its speed
    g_pc_frames = 1.0f;
    if (platform::settings::fps_unlocked() && rate == 1 && !skipped) {
        const f32 percent = f32(u32(tm.delta)) / (s32(render::g_video._30) == 3 ? 115.2f : 96.1f);
        step = (percent < 10.0f ? 10.0f : percent > 400.0f ? 400.0f : percent) / 6000.0f;
        g_pc_frames = step * 60.0f;
    }
    g_pc_tick_acc = g_pc_tick_acc + g_pc_frames;
    g_pc_tick = g_pc_tick_acc >= 1.0f;
    if (g_pc_tick) g_pc_tick_acc = g_pc_frames >= 1.0f ? 0.0f : g_pc_tick_acc - 1.0f;
    fr.step = step;
    fr.scaled_step = step * f32(fr.scale_a) * f32(fr.scale_b);
    pc_frame_step(step);
}

// @gow1 001d93d4
void script_types_register() {
    frame_register(current_frame(), "SCR_Mirror", bfn<void(C4Obj*)>::to_addr(game::scr_mirror_first_run));
    frame_register(current_frame(), "SCR_cloth", bfn<void(C4Obj*)>::to_addr(game::scr_cloth_first_run));
}

}
