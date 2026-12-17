#include <cstdio>
#include <cstdlib>

#include "gow1/core/ps2clock.h"
#include "platform/harness/harness.h"
#include "platform/settings.h"

extern "C" {
extern gowc::u8 g_00822650[8];
extern gowc::u8 g_0056bae4[0x18];
}

namespace gowc::engine {

f32 g_pc_frames2 = 1.0f;

namespace {

struct FrameTiming2 {
    be<u32> delta;   // 0x00
    be<u32> last;    // 0x04
};
struct FrameRate2 {
    be<s32> divisor;      // 0x00
    be<u32> flags;        // 0x04
    be<f32> step;         // 0x08
    be<f32> scaled_step;  // 0x0c
    be<f32> scale_a;      // 0x10
    be<f32> scale_b;      // 0x14
};
static_assert(sizeof(FrameRate2) == 0x18);

u32 clock_ticks2() {
    const u32 t = u32(ps2clock::cycles() >> 9);
    auto& c = ps2clock::g_clock;
    if (u32(c.counters.a) > t) c.total_a = u64(c.total_a) + 0x10000;
    c.counters.a = t;
    return t;
}

}

void pc_frame_step(f32 step);
f32 pc_even_frames(f32 frames, f32 percent, f32 least);

// @gow2 002b6c44
void frame_timing_update2() {
    auto& tm = *reinterpret_cast<FrameTiming2*>(g_00822650);
    auto& fr = *reinterpret_cast<FrameRate2*>(g_0056bae4);
    auto& c = ps2clock::g_clock;
    u32 t = clock_ticks2();
    tm.delta = t + u32(u64(c.total_a)) - u32(tm.last);
    t = clock_ticks2();
    tm.last = t + u32(u64(c.total_a));
    const u32 flags = fr.flags;
    const s32 rate = 60 / s32(fr.divisor);
    f32 frames = f32(rate);
    // PC: GOWC_FIXED_STEP=1 / PC harness "fixed_step": every frame takes the nominal step
    const bool fixed = gowc::harness::fixed_step();
    if ((flags & 1) == 0 || (flags & 2) != 0 || fixed) {
        fr.flags = flags & ~2u;
        // PC: a fixed step at a lower shown frame rate ("fps_limit") steps the frames each shown frame stands for
        if (fixed && (flags & 1) != 0 && (flags & 2) == 0) {
            const f32 f = f32(gowc::harness::fixed_step_frames());
            if (!(f < frames)) frames = f;
        }
    } else {
        const f32 percent = f32(u32(tm.delta)) / 96.1f;
        f32 f;
        if (percent > 100.0f) f = percent < 400.0f ? percent / 100.0f : 4.0f;
        else f = 100.0f / 100.0f;
        if (!(f < frames)) frames = f;
        frames = pc_even_frames(frames, percent, f32(rate));   // PC: pc_options.cpp
    }
    // PC: with an unlocked frame rate every frame steps by its real length (1/600 .. 4/60 s)
    g_pc_frames2 = 1.0f;
    // PC: GOWC_FPS_FILE=<file>: every 5 frames the file's first character, 0 or 1
    if (static const char* ff = std::getenv("GOWC_FPS_FILE"); ff && *ff) {
        static u32 n = 0;
        if (n++ % 5 == 0) {
            if (std::FILE* fp = std::fopen(ff, "rb")) {
                const int ch = std::fgetc(fp);
                std::fclose(fp);
                if ((ch == '0' || ch == '1') && int(platform::settings::fps_unlocked()) != ch - '0') {
                    platform::settings::set(platform::settings::kUnlockedFps, ch - '0');
                    std::fprintf(stderr, "fpsfile: unlocked %c\n", ch);
                }
            }
        }
    }
    if (platform::settings::fps_unlocked() && rate == 1 && !fixed && (flags & 2) == 0) {
        const f32 percent = f32(u32(tm.delta)) / 96.1f;
        frames = (percent < 10.0f ? 10.0f : percent > 400.0f ? 400.0f : percent) / 100.0f;
        g_pc_frames2 = frames;
    }
    const f32 step = frames / 60.0f;
    fr.step = step;
    fr.scaled_step = step * f32(fr.scale_a) * f32(fr.scale_b);
    pc_frame_step(step);
}

}
