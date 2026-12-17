#include "gow1/assets/asset_handle.h"
#include "gow1/assets/asset_manager.h"
#include "gow1/core/ps2clock.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/game/std_string.h"
#include "gow1/mem/heap.h"
#include "gow1/render/debug_text.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/font.h"
#include "gow1/render/gfx.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_00822658;
extern gowc::u8 g_006b86dc[];
extern gowc::be<gowc::s32> g_008226c8;
extern gowc::be<gowc::u32> g_00543694;
extern gowc::be<gowc::s32> g_00543698;
extern gowc::u8 g_00577bb8[0x78];
}

namespace gowc::boot {

namespace {

struct LegalScreens {
    be<u32> hidden;                   // 0x00
    assets::AssetHandle screens[4];   // 0x04
    be<s32> start;                    // 0x34
    be<s32> count;                    // 0x38
    be<s32> delay[4];                 // 0x3c
    be<s32> gfx[4];                   // 0x4c
    be<s32> pal[4];                   // 0x5c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(LegalScreens, start, 0x34);
GOWC_OFFSET(LegalScreens, pal, 0x5c);
#pragma clang diagnostic pop

LegalScreens& S() { return *reinterpret_cast<LegalScreens*>(g_00577bb8); }

s32 blanks() { return s32(__builtin_bswap32(*reinterpret_cast<volatile u32*>(&g_008226c8))); }

struct ScreenQuad {
    be<f32> matrix[16];           // 0x00
    be<u32> _40;
    render::FontShader shader;    // 0x44
};

// @gow2 000b36a0
void legal_frame_draw(s32 , s32 ) {
    LegalScreens& s = S();
    if (u32(s.hidden)) return;
    render::draw_context_begin_frame(render::g_draw_context);
    const u32 t = u32(ps2clock::cycles() >> 9);
    auto& clock = ps2clock::g_clock;
    if (u32(clock.counters.a) > t) clock.total_a = u64(clock.total_a) + 0x10000;
    clock.counters.a = t;
    g_00822658 = t + u32(u64(clock.total_a)) - u32(gowc::render::g_video.frame_start_clock);

    render::RenderTargets targets{};
    targets.zmax = 1.0f;
    targets.viewport_mode = 1;
    render::gfx_set_targets(render::g_gfx, &targets);
    render::gfx_clear(render::g_gfx, 1, 0xff000000, 1.0f, 0, 0);

    ScreenQuad q;
    render::font_shader_construct(&q.shader);
    q.shader._94 = 0;
    assets::AssetHandle* h = &s.screens[0];
    if (!h->locked) {
        assets::entry_lock(h->entry.get());
        h->locked = 1;
    }
    q.shader.texture = assets::entry_get(h->entry.get());
    for (int i = 0; i < 16; ++i) q.matrix[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    q.shader._98 = 0;
    q.shader._99 = 0;
    render::gfx_set_matrix(render::g_gfx, q.matrix);
    render::gfx_set_camera(render::g_gfx, reinterpret_cast<const be<f32>*>(g_006b86dc));
    render::draw_with_shader(render::g_draw_context, &q.shader);
    if (!u32(g_00543694)) render::debug_text_flush();
    render::draw_context_end_frame(render::g_draw_context);
    render::draw_context_flip(render::g_draw_context);
    render::font_shader_destruct(&q.shader);
}

void entry_drop(assets::AssetEntry* e) {
    if (assets::entry_release(e) == 0) {
        assets::entry_destruct(e);
        mem::free_checked(e);
    }
}

}

// @gow2 000b3a54
void legal_screens_take(u8* level) {
    LegalScreens& s = S();
    u32 found;
    g_00543694 = 0;
    s.count = engine::level_find_s(level, "N_SCREENS", &found);
    if (s32(s.count) > 0) {
        char delay[] = "DELAY_99";
        char gfx[] = "GFX_SCREEN_99";
        char pal[] = "PAL_SCREEN_99";
        for (s32 i = 0; s32(s.count) > i; ++i) {
            assets::PackageLoader* loader = assets::g_package_loader.get();
            game::StdString name;
            game::construct(&name, "$/CP2/Legal_Screen/****/legalscreen720.ctxr");
            assets::AssetHandle tmp;
            loader->vt->find(&tmp, loader, &name);
            assets::AssetHandle& dst = s.screens[i];
            if (dst.locked) {
                assets::entry_unlock(dst.entry.get());
                dst.locked = 0;
            }
            if (assets::entry_release(dst.entry.get()) == 0) {
                if (assets::AssetEntry* e = dst.entry.get()) {
                    assets::entry_destruct(e);
                    mem::free_checked(e);
                }
                dst.entry = nullptr;
            }
            dst.entry = tmp.entry;
            tmp.entry->refs = s32(tmp.entry->refs) + 1;
            if (tmp.locked) {
                if (!dst.locked) {
                    assets::entry_lock(dst.entry.get());
                    dst.locked = 1;
                }
                assets::entry_unlock(tmp.entry.get());
            }
            entry_drop(tmp.entry.get());
            game::destruct(&name);
            if (!dst.locked) {
                assets::entry_lock(dst.entry.get());
                dst.locked = 1;
            }
            const char tens = char('0' + i / 10), ones = char('0' + i % 10);
            pal[11] = tens;
            delay[6] = tens;
            gfx[11] = tens;
            pal[12] = ones;
            delay[7] = ones;
            gfx[12] = ones;
            s.delay[i] = engine::level_find_s(level, delay, &found);
            s.gfx[i] = engine::level_find_s(level, gfx, &found);
            s.pal[i] = engine::level_find_s(level, pal, &found);
        }
    }
    g_00543698 = -1;
    s.start = blanks();
}

// @gow2 000b3910
void legal_screens_frame() {
    LegalScreens& s = S();
    const s32 n = s.count;
    s32 cur = g_00543698;
    if (n > 0) {
        s32 sum = 0, i = 0;
        bool exhausted = false;
        if (cur >= 0) {
            s32 left = n;
            do {
                ++i;
                if (--left == 0) {
                    exhausted = true;
                    break;
                }
                sum += s32(s.delay[i - 1]);
            } while (i <= cur);
        }
        if (!exhausted && sum <= blanks() - s32(s.start)) {
            g_00543698 = i;
            legal_frame_draw(s.gfx[i], s.pal[i]);
            return;
        }
    }
    cur = g_00543698;
    legal_frame_draw(cur >= 0 ? s32(s.gfx[cur]) : 0, cur >= 0 ? s32(s.pal[cur]) : 0);
}

// @gow2 000b39cc
void legal_screens_finish2() {
    if (u32(g_00543694) == 1) return;
    g_00543694 = 1;
    while (s32(S().count) - 1 > s32(g_00543698)) legal_screens_frame();
}

// @gow2 000b34b8
u32 loading_frames_off2() {
    if (u32(g_00543694) != 0) return 1;
    return s32(S().hidden) != 0 ? 1 : 0;
}

}
