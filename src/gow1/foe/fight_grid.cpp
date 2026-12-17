#include <cmath>
#include <cstdint>
#include <cstring>

#include "gow1/engine/model_obj.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/foe/enemy_ai.h"
#include "gow1/game/player.h"
#include "gow1/engine/util_rng.h"
#include "gow1/foe/fight_grid.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/vfs.h"

namespace gowc::game {
struct HeroStatics;
extern HeroStatics g_hero_statics;   // 0x539c70
}

namespace gowc::foe {

namespace {
u8* statics() { return reinterpret_cast<u8*>(&game::g_hero_statics); }
s32 site_count() { return *reinterpret_cast<be<s32>*>(statics() + 0x280); }
foe::PatrolSite* site_at(s32 i) {
    return ptr<foe::PatrolSite>(u32(*reinterpret_cast<be<u32>*>(statics() + 0x288 + 8 * i)));
}
u32 sites_changed() { return *reinterpret_cast<be<u32>*>(statics() + 0x384); }

f32 row(const WatchedXform* w, u32 r, u32 c) { return w->m.m[r * 4 + c]; }

}

u32 grid_sites_changed() { return sites_changed(); }

// @gow1 000da998
u32 grid_cell_blocked(const WatchedXform* w, s32 i) {
    const f32 a = f32(s64(i / 11 - 5)) * 32.0f;
    const f32 b = f32(s64(i % 11 - 5)) * 32.0f;
    const f32 cw = std::fmaf(b, row(w, 2, 3), std::fmaf(a, row(w, 0, 3), row(w, 3, 3)));
    const f32 cx = std::fmaf(b, row(w, 2, 0), std::fmaf(a, row(w, 0, 0), row(w, 3, 0)));
    const f32 cy = std::fmaf(b, row(w, 2, 1), std::fmaf(a, row(w, 0, 1), row(w, 3, 1)));
    const f32 cz = std::fmaf(b, row(w, 2, 2), std::fmaf(a, row(w, 0, 2), row(w, 3, 2)));
    const s32 n = site_count();
    for (s32 k = 0; k < n; ++k) {
        foe::PatrolSite* s = site_at(k);
        if (!s) continue;
        engine::Vec4 c;
        c.x = cx;
        c.y = cy;
        c.z = cz;
        c.w = cw;
        const u16 idx = foe::site_nearest(0.0f, s, c);
        const u8* path = s->path.get();
        const u8* hdr = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(path + 0x20)));
        const u32 stride = *reinterpret_cast<const be<u32>*>(hdr + 0x4c);
        const u32 base = *reinterpret_cast<const be<u32>*>(path + 0x30);
        const f32 half = f32(*ptr<be<f32>>(base + u32(s32(s->width_field)) + u32(idx) * stride)) * 16.0f;
        engine::Vec4 p;
        engine::waypoint_point(&p, path, idx);
        const f32 dy = f32(p.y) - cy, dx = f32(p.x) - cx, dz = f32(p.z) - cz;
        if (!(half > std::fabs(std::fmaf(dz, row(w, 0, 2), std::fmaf(dx, row(w, 0, 0), dy * row(w, 0, 1))))))
            continue;
        if (!(half > std::fabs(std::fmaf(dz, row(w, 2, 2), std::fmaf(dx, row(w, 2, 0), dy * row(w, 2, 1))))))
            continue;
        if (std::fabs(std::fmaf(dz, row(w, 1, 2), std::fmaf(dx, row(w, 1, 0), dy * row(w, 1, 1)))) < 64.0f)
            return 0;
    }
    return 1;
}

}

namespace gowc::game {
struct CombatFileStatics;
extern CombatFileStatics g_combat_files;   // 0x560a48
}

namespace gowc::foe {
namespace {
u8* combat_files() { return reinterpret_cast<u8*>(&game::g_combat_files); }
}

static bep<mem::Pool>& grid_pool() { return *reinterpret_cast<bep<mem::Pool>*>(combat_files() + 0x20); }

// @gow1 000d906c
void grid_free(void* w) { mem::pool_free(grid_pool().get(), w); }

// @gow1 000d90f4
void* grid_alloc(u32) {
    if (!grid_pool()) grid_pool() = vfs::pool_for(0x78);
    return mem::pool_alloc(grid_pool().get());
}

}
