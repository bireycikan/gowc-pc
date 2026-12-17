#include <cmath>

#include "gow1/foe/enemy_ai_util.h"
#include "gow1/foe/decision_tree.h"
#include "gow1/foe/fight_grid.h"
#include "gow1/game/player.h"
#include "gow1/engine/model.h"
#include "gow1/engine/util_rng.h"
#include "gow1/render/video.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/player_aim_b.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_005622cc;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_00505050[];
extern gowc::u8 g_00539c04[];
}

namespace gowc::game {
u32 player_move_hits(void* stats, s16 move);      // 0x71cd0
u32 player_context_hits(void* stats, s16 ctx);    // 0x71d18
void player_context_hit(void* stats, s16 ctx);    // 0x71c10
struct GroupLink;
struct CombatCtl;
void combat_ctl_set_move(CombatCtl* c, s16 move);   // 0xcae14
struct WatchedXform;
struct PlayerStatsState;
extern PlayerStatsState g_player_stats_state;   // 0x53ad70
void watched_xform_construct(WatchedXform* w);     // 0xd97b8
bool group_link_fits(const GroupLink* l, s32 n);   // 0xd7b1c
s32 game_var0();                                   // 0x3999c
}

namespace gowc::foe {

using namespace ai_util;

namespace {

u16 square_size(Creature* c) { return u16(fld<be<u16>>(tdata(c), 0x244)); }

void events_once(CombatCtl* k) {
    if (s32(k->stamp) != s32(render::g_video.frame)) {
        k->stamp = render::g_video.frame;
        combat_events_update(k);
    }
}

s32 step_ms() { return s32(step() * 1000.0f); }

game::WatchedXform* xf(u8* g) { return reinterpret_cast<game::WatchedXform*>(g); }

f32 gm(u8* g, u32 i) { return fld<be<f32>>(g, 4 + i * 4); }

bool cell_bit(u8* g, u32 off, s32 cell) {
    const s32 q = cell / 32, r = cell - q * 32;
    if (r < 0) return false;
    return (u32(fld<be<u32>>(g, off + u32(q * 4))) >> r) & 1u;
}

Vec4 cell_point(u8* g, s32 cell) {
    const s32 q = cell / 11;
    const f32 row = f32(q - 5) * 32.0f;
    const f32 col = f32(cell - q * 11 - 5) * 32.0f;
    const f32 y = std::fmaf(row, gm(g, 1), gm(g, 13));
    const f32 x = std::fmaf(row, gm(g, 0), gm(g, 12));
    const f32 z = std::fmaf(row, gm(g, 2), gm(g, 14));
    return Vec4{std::fmaf(col, gm(g, 8), x), std::fmaf(col, gm(g, 9), y), std::fmaf(col, gm(g, 10), z), 0.0f};
}

bool in_cell(u8* g, Vec4 p, Vec4 pos) {
    const f32 dy = p.y - pos.y, dx = p.x - pos.x, dz = p.z - pos.z;
    const f32 up = std::fmaf(dz, gm(g, 6), std::fmaf(dx, gm(g, 4), dy * gm(g, 5)));
    if (!(up <= 0.0f)) return false;
    const f32 a = std::fmaf(dz, gm(g, 2), std::fmaf(dx, gm(g, 0), dy * gm(g, 1)));
    if (!(a <= 16.0f && a >= -16.0f)) return false;
    const f32 b = std::fmaf(dz, gm(g, 10), std::fmaf(dx, gm(g, 8), dy * gm(g, 9)));
    return b <= 16.0f && b >= -16.0f;
}

}

// @gow1 0003c898
void enemy_ai_fight_square(f32 dist, EnemyAi* a, u8* foe) {
    Ai1Tweaks* tw = a->tweaks.get();
    if (!(u32(tw->flags) & 0x100)) return;
    const s16 mode = tw->ai_mode;
    Creature* c = a->creature.get();
    if (mode != kAiModeHunt && mode != kAiMode3 && mode != kAiMode4) return;
    auto* fc = reinterpret_cast<Creature*>(foe);
    if (group_of(c)[0x1a] & 4) {
        if (f32(u16(tw->second_fight_radius)) * 16.0f * 1.1f <= dist) return;
        CombatCtl* own = ctl_of(c);
        if (own->playing && fld<u8>(own->move.get(), 0x13) == 2) return;
        CombatCtl* fk = ctl_of(fc);
        if (!fk) return;
        if (fk->playing) events_once(fk);
        if (u32(fk->flags) & 2) return;
        if (game::game_var0()) return;
        u8* tl = group_of(fc);
        u8* ol = group_of(c);
        const u16 n = square_size(c);
        if (!game::group_link_fits(reinterpret_cast<game::GroupLink*>(tl), s16(n))) return;
        fld<be<u16>>(tl, 0x10) = u16(u16(fld<be<u16>>(tl, 0x10)) + n);
        ol[0x1a] = u8(ol[0x1a] & ~4u);
        return;
    }
    CombatCtl* fk = ctl_of(fc);
    const u16 r = tw->second_fight_radius;
    CombatCtl* own = ctl_of(c);
    const u32 busy = own->playing ? u32(fld<u8>(own->move.get(), 0x13) == 2) : 0u;
    u32 stop = 0;
    if (fk) {
        if (fk->playing) events_once(fk);
        if ((u32(fk->flags) & 2) || game::game_var0()) stop = 1;
    }
    if ((f32(r) * 16.0f * 1.5f < dist) | stop | busy) {
        u8* tl = group_of(fc);
        u8* ol = group_of(c);
        a->grid_cell = 0xff;
        ol[0x1a] = ol[0x1a] | 4;
        const u16 n = square_size(c);
        auto& count = fld<be<u16>>(tl, 0x10);
        count = u16(count) < n ? u16(0) : u16(u16(count) - n);
    }
}

// @gow1 0003ce3c
void enemy_ai_grid_place(EnemyAi* a) {
    if (!(u32(a->tweaks->flags) & 0x400)) return;
    u8* l = group_of(a->creature.get());
    if (!l) return;
    u8* grid = fld<bep<u8>>(l, 8).get();
    if (!grid) {
        grid = static_cast<u8*>(grid_alloc(0x78));
        game::watched_xform_construct(reinterpret_cast<game::WatchedXform*>(grid));
        fld<bep<u8>>(l, 8) = grid;
    }
    Creature* c = a->creature.get();
    if (state_of(c) & 0x4c) return;
    alignas(16) Mat4 jl;
    const Mat4* joint = nullptr;
    if (u8* n = fld<bep<u8>>(c, 0x238).get()) {
        if (auto* m = fld<bep<engine::Model>>(n, 0xfc).get()) {
            const s32 j = fld<be<s32>>(c, 0x23c);
            if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
            jl = m->world_joints.get()[j];
            joint = &jl;
        }
    }
    Mat4 b;
    const u32 st = state_of(c);
    u8* in = reinterpret_cast<u8*>(c->instance.get());
    if ((st & 0x20) || (st & 0x10)) {
        const f32 nx = fld<be<f32>>(c, 0x20c), ny = fld<be<f32>>(c, 0x210);
        const f32 nz = fld<be<f32>>(c, 0x214), nw = fld<be<f32>>(c, 0x218);
        const f32 x0 = nx * 0.0f, y0 = ny * 0.0f;
        const f32 x = f32(fld<be<f32>>(in, 0x50)) + 0.0f, y = fld<be<f32>>(in, 0x54);
        const f32 z = f32(fld<be<f32>>(in, 0x58)) + 0.0f, w = f32(fld<be<f32>>(in, 0x5c)) + 0.0f;
        const f32 h = height_of(c);
        b = Mat4{{y0 - nz, std::fmaf(nz, 0.0f, -x0), nx - y0, 0.0f,
                  nx, ny, nz, nw,
                  0.0f, 1.0f, 0.0f, 0.0f,
                  x, std::fmaf(h, 8.0f, y), z, w}};
    } else {
        b = Mat4{{1.0f, 0.0f, 0.0f, 0.0f,
                  0.0f, 1.0f, 0.0f, 0.0f,
                  0.0f, 0.0f, 1.0f, 0.0f,
                  fld<be<f32>>(in, 0x50), fld<be<f32>>(in, 0x54), fld<be<f32>>(in, 0x58), fld<be<f32>>(in, 0x5c)}};
    }
    grid_place(xf(grid), joint, b);
}

// @gow1 0003d7c8
s32 enemy_ai_target_far(EnemyAi* a) {
    Instance* t = handle_instance(a->target);
    if (!t) return 0;
    const Vec4 tp = cur_pos(t);
    const Vec4 p = cur_pos(a->creature->instance.get());
    const f32 dy = tp.y - p.y, dx = tp.x - p.x, dz = tp.z - p.z;
    const f32 r = f32(a->tweaks->safe_zone_radius) * 16.0f;
    return std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)) > r * r ? 1 : 0;
}

// @gow1 0003aea0
s32 enemy_ai_can_act(EnemyAi* a) {
    Creature* c = a->creature.get();
    u8* in = reinterpret_cast<u8*>(c->instance.get());
    const f32 x = fld<be<f32>>(in, 0x50), z = fld<be<f32>>(in, 0x58), y = fld<be<f32>>(in, 0x54);
    const f32 w = width_of(c);
    if (u16(a->_74)) return 0;
    CombatCtl* k = ctl_of(c);
    if (!k->playing || (u16(fld<be<u16>>(k->move.get(), 0xe)) & 0x100)) return 1;
    const s32 r = game::sphere_in_view(Vec4{x, y, z, w * 16.0f});
    return ((r >> 31) - ((r >> 31) ^ r)) >> 31;
}

// @gow1 0003dd2c
s32 enemy_ai_act(EnemyAi* a) {
    const u32 h = a->target;
    if (u32(fld<be<u32>>(handle_entry(h), 0)) != h) return 0;
    auto* tin = ptr<u8>(u32(fld<be<u32>>(handle_entry(h), 4)));
    if (!tin) return 0;
    if (!enemy_ai_can_act(a)) return 0;
    if (!a->dtree) return 0;
    if (ctl_of(a->creature.get())->playing) return 0;
    if (!(u32(fld<be<u32>>(tin, 0xec)) & u32(a->team))) return 0;
    u8* obj = handle_obj(h);
    if (!obj) return 0;
    Creature* c = a->creature.get();
    u8* ol = group_of(c);
    u8* tl = group_of(reinterpret_cast<Creature*>(obj));
    if (!ol) {
        a->dt_choice = dtree_pick(a->dtree.get(), a, obj);
        return 0;
    }
    u8* grp = fld<bep<u8>>(ol, 0xc).get();
    a->dt_choice = dtree_pick(a->dtree.get(), a, obj);
    if (!grp || !a->dt_choice) return 0;
    if (!(f32(fld<be<f32>>(c, 0x164)) > 0.0f)) return 0;
    const Vec4 p = cur_pos(c->instance.get());
    const Vec4 t = cur_pos(reinterpret_cast<Instance*>(tin));
    const f32 dy = p.y - t.y, dx = p.x - t.x, dz = p.z - t.z;
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    auto room = [tl](u32 cur, u32 max) -> u16 {
        if (tl[0x1a] & 3) return 0;
        if (game::game_var0()) return 0;
        if (!(u16(fld<be<u16>>(tl, max)) > u16(fld<be<u16>>(tl, cur)))) return 0;
        u16 most = 0;
        if (!(tl[0x1a] & 3) && !game::game_var0()) most = fld<be<u16>>(tl, max);
        return u16(most - u16(fld<be<u16>>(tl, cur)));
    };
    u16 r12 = room(0x12, 0x16);
    const u16 r14 = room(0x14, 0x18);
    if ((ol[0x1a] & 4) && s16(a->tweaks->ai_mode) != kAiModeIdle) r12 = 0;
    u8* pick = dt_choice_step(dist, a->dt_choice.get(), a->dtree.get(), 0, r12, r14);
    a->_38 = pick;
    if (!pick) return 0;
    fld<be<u16>>(tl, 0x12) = u16(u16(fld<be<u16>>(pick, 0x12)) + u16(fld<be<u16>>(tl, 0x12)));
    fld<be<u16>>(tl, 0x14) = u16(u16(fld<be<u16>>(a->_38.get(), 0x14)) + u16(fld<be<u16>>(tl, 0x14)));
    if (s16(fld<be<u16>>(a->_38.get(), 0xc)) >= 0)
        game::combat_ctl_set_move(reinterpret_cast<game::CombatCtl*>(ctl_of(c)),
                                  s16(fld<be<u16>>(a->_38.get(), 0xc)));
    const s32 diff = s16(*reinterpret_cast<const be<u16>*>(g_00505050));
    const f32 sc = *reinterpret_cast<const be<f32>*>(g_00539c04 + diff * 12 + 8);
    a->_74 = u16(s64(f32(u16(fld<be<u16>>(a->_38.get(), 0x16))) * sc));
    return 1;
}

// @gow1 0003e220
void enemy_ai_grid_clock(f32 radius, f32 len, EnemyAi* a, u8* grid, Vec4 pos) {
    Creature* c = a->creature.get();
    const u8 lb = group_of(c)[0x1a];
    if (a->grid_cell == 0xff) {
        a->grid_cell = u8(grid_free_cell(radius, xf(grid), grid_cell_of(xf(grid), pos)));
        a->_76 = 0;
        a->_72 = 0;
        return;
    }
    const u32 far = lb & 4;
    const s32 out = enemy_ai_target_far(a);
    const u8 cell = a->grid_cell;
    if (in_cell(grid, cell_point(grid, cell), pos)) {
        a->_76 = u16(step_ms() + u16(a->_76));
        a->_72 = u16(step_ms() + u16(a->_72));
    } else {
        a->_76 = u16(step_ms() + u16(a->_76));
        bool moved;
        if ((far | u32(out)) == 0 && u16(a->_72) != 0) moved = true;
        else moved = cell_bit(grid, 0x54, cell) || cell_bit(grid, 0x64, cell);
        if (moved) a->grid_cell = u8(grid_cell_of(xf(grid), pos));
        a->_72 = 0;
    }
    const Ai1Tweaks* tw = a->tweaks.get();
    const u16 wait = (group_of(c)[0x1a] & 4) ? u16(tw->pass_force_act_time) : u16(tw->force_action_time);
    if (!(u16(a->_72) > u16(tw->inside_square_time) || u16(a->_76) > u16(tw->force_action_time) ||
          f32(tw->prox_radius) * 16.0f >= len))
        return;
    const u32 st = state_of(c);
    if (st & 0x10) return;
    if ((st & 0x20) && (u32(fld<be<u32>>(c, 0x2c0)) & 0x300)) return;
    s32 acted = 0;
    if (!far) {
        acted = enemy_ai_act(a);
    } else if (f32(u16(tw->second_fight_radius)) * 16.0f * 0.75f <= len) {
        enemy_ai_act(a);
    }
    if (!out || far) return;
    if (acted) {
        a->_76 = 0;
        a->_72 = 0;
        fld<be<u32>>(c, 0x2c0) = u32(fld<be<u32>>(c, 0x2c0)) & ~1u;
        a->grid_cell = 0xff;
        return;
    }
    if (u16(a->_76) >= wait) {
        a->_76 = 0;
        a->_72 = 0;
        a->grid_cell = u8(grid_free_cell(radius, xf(grid), grid_cell_of(xf(grid), pos)));
    }
}

// @gow1 00044418
s32 enemy_ai_toward_site(EnemyAi* a, Vec4* move, Vec4* look, Vec4 p) {
    return enemy_ai_path_step(a, move, look, site_nearest(0.0f, a->site.get(), p));
}

// @gow1 000444ac
void enemy_ai_grid_step(f32 radius, EnemyAi* a, u8* grid, Vec4* move, Vec4* look, Vec4 pos) {
    PatrolSite* site = a->site.get();
    if (a->grid_cell == 0xff) {
        enemy_ai_toward_site(a, move, look, Vec4{move->x + pos.x, pos.y + move->y, pos.z + move->z,
                                                 pos.w + move->w});
        return;
    }
    const s32 cell = grid_cell_of(xf(grid), pos);
    if (cell_bit(grid, 0x54, cell) || cell_bit(grid, 0x64, cell)) {
        a->_72 = 0;
        a->grid_cell = 0xff;
        enemy_ai_toward_site(a, move, look, Vec4{move->x + pos.x, pos.y + move->y, pos.z + move->z,
                                                 pos.w + move->w});
        return;
    }
    s32 target = cell;
    s32 brake = 1;
    if (cell != s32(a->grid_cell)) {
        if (cell == -1) {
            target = a->grid_cell;
        } else {
            const u32 r = u32(grid_path_next(xf(grid), cell, a->grid_cell));
            target = s32(r & 0xff);
            brake = u8(r ^ a->grid_cell) == 0 ? 1 : 0;
            if (cell == target) {
                a->_72 = 0;
                a->grid_cell = u8(grid_free_cell(radius, xf(grid), grid_cell_of(xf(grid), pos)));
            }
        }
    }
    const Vec4 p = cell_point(grid, target);
    if (!in_cell(grid, p, pos)) {
        const f32 dy = f32(site->center[1]) - p.y;
        const f32 dx = f32(site->center[0]) - p.x;
        const f32 dz = f32(site->center[2]) - p.z;
        if (f32(site->radius) > std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)))) {
            enemy_ai_steer_to(a, Vec4{p.x, p.y, p.z, 8.0f}, move, look, brake);
            return;
        }
    }
    *move = Vec4{0.0f, 0.0f, 0.0f, 0.0f};
}

// @gow1 0004498c
void enemy_ai_fight_step(EnemyAi* a, u8* foe) {
    Creature* c = a->creature.get();
    Vec4 pos = cur_pos(c->instance.get());
    Instance* fin = fld<bep<Instance>>(foe, 4).get();
    const Vec4 fp = cur_pos(fin);
    Vec4 d{fp.x - pos.x, fp.y - pos.y, fp.z - pos.z, fp.w - pos.w};
    f32 len = std::sqrt(std::fmaf(d.z, d.z, std::fmaf(d.x, d.x, d.y * d.y)));
    if (len == 0.0f) len = 0.0001f;
    Vec4 look{0.0f, 0.0f, 0.0f, 1.0f};
    Vec4 dir{d.x / len, d.y / len, d.z / len, d.w / len};
    enemy_ai_fight_square(len, a, foe);
    enemy_ai_distract_tick(a);
    u32 st = state_of(c);
    if ((st & 0x400) || ((st & 0x20) && (st & 0x400000))) {
        enemy_ai_steer_surface(a, &d, &look, fp, pos);
        enemy_ai_steer(a, d, look, d);
        return;
    }
    const Ai1Tweaks* tw = a->tweaks.get();
    const u16 rr = (group_of(c)[0x1a] & 4) ? u16(tw->second_fight_radius) : u16(tw->fight_radius);
    const f32 radius = f32(rr) * 16.0f;
    st = state_of(c);
    if (st & 0x30) {
        const f32 h = height_of(c);
        pos.w = pos.w + 0.0f;
        pos.y = std::fmaf(h, 8.0f, pos.y);
        pos.x = pos.x + 0.0f;
        pos.z = pos.z + 0.0f;
        const Vec4 f2 = cur_pos(fin);
        d = Vec4{f2.x - pos.x, f2.y - pos.y, f2.z - pos.z, f2.w - pos.w};
        const f32 l2 = std::sqrt(std::fmaf(d.z, d.z, std::fmaf(d.x, d.x, d.y * d.y)));
        dir = d;
        if (l2 != 0.0f) {
            const f32 inv = 1.0f / l2;
            dir.z = inv * d.z;
            dir.x = d.x * inv;
            dir.y = inv * d.y;
        }
    } else if (!(st & 0x40)) {
        fld<be<u32>>(c, 0x2c0) = u32(fld<be<u32>>(c, 0x2c0)) | 1u;
    }
    if (u8* grid = fld<bep<u8>>(group_of(reinterpret_cast<Creature*>(foe)), 8).get()) {
        const f32 ry = gm(grid, 13) - pos.y, rx = gm(grid, 12) - pos.x, rz = gm(grid, 14) - pos.z;
        const f32 u = std::fmaf(rz, gm(grid, 2), std::fmaf(rx, gm(grid, 0), ry * gm(grid, 1)));
        bool on = false;
        if (u <= 176.0f && u >= -176.0f) {
            const f32 v = std::fmaf(rz, gm(grid, 10), std::fmaf(rx, gm(grid, 8), ry * gm(grid, 9)));
            on = v <= 176.0f && v >= -176.0f;
        }
        if (on) {
            enemy_ai_grid_clock(radius, len, a, grid, pos);
            enemy_ai_grid_step(radius, a, grid, &d, &look, pos);
        } else {
            enemy_ai_toward_site(a, &d, &look, Vec4{pos.x + d.x, pos.y + d.y, pos.z + d.z, pos.w + d.w});
        }
    }
    enemy_ai_steer(a, d, look, dir);
}

// @gow1 0003bf1c
s32 enemy_ai_block(EnemyAi* a, u32 who, s16 move, s16 ctx) {
    u8* w = ptr<u8>(who);
    auto* stats = &game::g_player_stats_state;
    auto pick = [a, w] {
        if (!a->dt_choice && a->dtree) a->dt_choice = dtree_pick(a->dtree.get(), a, handle_obj(first_handle(w)));
    };
    auto block = [a] {
        CombatCtl* k = ctl_of(a->creature.get());
        u8* mv = a->dt_choice ? dt_choice_link(a->dt_choice.get()) : nullptr;
        if (!k || !mv) return false;
        game::combat_ctl_set_move(reinterpret_cast<game::CombatCtl*>(k), s16(fld<be<u16>>(mv, 0xc)));
        return true;
    };
    auto lucky = [](f32 mb, s32 cnt, s32 mn, s32 lim) {
        const f32 r = engine::rng_next(&engine::g_rng) * 100.0f;
        return std::fmaf(100.0f - mb, f32(cnt - mn) / f32(lim - mn), mb) >= r;
    };
    const s16 bmref = a->tweaks->block_mod;
    if (bmref != -1 && u32(fld<be<u32>>(fld<bep<u8>>(ptr<u8>(u32(g_player_obj)), 4).get(), 4)) == who) {
        u8* bm = reinterpret_cast<u8*>(vfs::template_instance(g_005622cc.get(), u16(bmref), true));
        if (u16(move) != 0xffff) {
            for (u32 i = 0; i < 10; ++i) {
                if (u16(move) != u16(fld<be<u16>>(bm, 0x44 + 2 * i))) continue;
                const s32 lim = bm[0x68 + i], mn = bm[0x5c + i];
                const s32 cnt = s32(game::player_move_hits(stats, move));
                pick();
                if (!(lim > cnt) && block()) return 1;
                if (cnt > mn && lucky(fld<be<f32>>(bm, 0x14 + 4 * i), cnt, mn, lim) && block()) return 1;
                break;
            }
        }
        if (u16(ctx) != 0xffff) {
            s32 k = -1;
            if (u16(ctx) == u16(fld<be<u16>>(bm, 0x58))) k = 0;
            else if (u16(ctx) == u16(fld<be<u16>>(bm, 0x5a))) k = 1;
            if (k >= 0) {
                const s32 mn = bm[0x66 + k], lim = bm[0x72 + k];
                const s32 cnt = s32(game::player_context_hits(stats, ctx));
                pick();
                if (!(lim > cnt) && block()) return 1;
                if (!(cnt < mn) && lucky(fld<be<f32>>(bm, 0x3c + 4 * k), cnt, mn, lim) && block()) return 1;
            }
            game::player_context_hit(stats, ctx);
        }
    }
    if (!a->dtree) return 0;
    u8* g = enemy_ai_group(a);
    a->dt_choice = dtree_pick(a->dtree.get(), a, handle_obj(first_handle(w)));
    if (!g || !a->dt_choice) return 0;
    if (!(engine::rng_next(&engine::g_rng) * 100.0f <= f32(a->block))) return 0;
    CombatCtl* k = ctl_of(a->creature.get());
    u8* mv = dt_choice_link(a->dt_choice.get());
    if (!k || !mv) return 0;
    game::combat_ctl_set_move(reinterpret_cast<game::CombatCtl*>(k), s16(fld<be<u16>>(mv, 0xc)));
    return 1;
}

// @gow1 0003b808
s32 enemy_ai_away_tick(EnemyAi* a) {
    Creature* c = a->creature.get();
    CombatCtl* k = ctl_of(c);
    engine::Node* sp = c->spawned.get();
    if (!sp) {
        vcall<u32>(a->creature.get(), 2, 1u);
        if (!(f32(fld<be<f32>>(a->creature.get(), 0x164)) > 0.0f)) return 1;
        return (u32(u16(fld<be<u16>>(tdata(c), 0x270))) ^ u32(s32(k->move_id))) != 0 ? 1 : 0;
    }
    const u32 limit = a->tweaks->auto_smash_time;
    f32 t = f32(u32(a->_3c)) / f32(limit);
    const f32 dx = engine::rng_next(&engine::g_rng) - 0.5f;
    const f32 dz = engine::rng_next(&engine::g_rng) - 0.5f;
    t = (t * 16.0f) * 0.1f;
    const f32 x = sp->local.m[12], y = sp->local.m[13], z = sp->local.m[14], w = sp->local.m[15];
    sp->local.m[15] = t * 0.0f + w;
    sp->local.m[12] = std::fmaf(dx, t, x);
    sp->local.m[13] = t * 0.0f + y;
    sp->local.m[14] = std::fmaf(dz, t, z);
    engine::node_touch(sp);
    a->_3c = s32(s32(a->_3c) + s32(s64(step() * 1000.0f)));
    vcall<u32>(a->creature.get(), 2, 4u);
    return limit < u32(a->_3c) ? 1 : 0;
}

}
