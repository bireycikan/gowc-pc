#include "gow1/render/gfx.h"
#include "gow1/render/video.h"

namespace gowc::render {

extern u8 g_renderer_state[];

namespace {

union DebugLineRecord {
    struct {
        be<s32> points;   // 0x00
        u8 rgba[4];       // 0x04
        be<u32> _08;
    } color;
    struct {
        be<f32> x, y;     // 0x00
        be<u32> _08;
    } point;
};
static_assert(sizeof(DebugLineRecord) == 0x0c);

}

// @gow1 0014f158 @gow2 0024208c
void debug_lines_flush() {
    auto* count = reinterpret_cast<be<s32>*>(g_renderer_state);
    if (s32(*count) == 0) return;
    const u32 w = g_video.render_w, h = g_video.render_h;
    const f32 y_origin = h == 0x1a0 ? 70.75f : 65.125f;
    Gfx* g = g_gfx.get();
    const f32 sy = f32(s32(u32(g->layout.height))) / f32(h);
    const f32 sx = f32(s32(u32(g->layout.width))) / f32(w);
    if (s32(*count) > 0) {
        auto* rec = reinterpret_cast<const DebugLineRecord*>(g_renderer_state + 4);
        be<u32> color;
        color = 0xffffffffu;
        be<f32> prev[2], cur[2];
        prev[0] = 0.0f;
        prev[1] = 0.0f;
        bool first = true;
        s32 left = 0;
        for (s32 i = 0; i < s32(*count); ++i, ++rec) {
            if (left-- == 0) {
                const u8* c = rec->color.rgba;
                const u32 a = u32(s32(c[3]) * 255 / 128);
                color = a << 24 | u32(c[0]) << 16 | u32(c[1]) << 8 | u32(c[2]);
                left = rec->color.points;
                first = true;
                continue;
            }
            cur[0] = sx * ((f32(s32(w)) * -56.0f + f32(rec->point.x)) * 0.0625f);
            cur[1] = sy * ((f32(rec->point.y) - y_origin * f32(s32(h))) * 0.0625f);
            if (!first) gfx_draw_line(g_gfx.get(), prev, cur, &color);
            first = false;
            prev[0] = f32(cur[0]);
            prev[1] = f32(cur[1]);
        }
    }
    *count = 0;
}

}
