#include <cmath>

#include "gowc/game.h"
#include "gow1/engine/object.h"
#include "gow1/game/actor.h"
#include "gow1/game/game_object.h"
#include "gow1/game/player.h"
#include "gow1/game/player_aim_b.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "gow1/rope/creature.h"

extern "C" {
extern gowc::be<gowc::u32> g_hero_cam;
}

namespace gowc::game {

f32 player_health_full(PlayerCtl* p);   // 0x72118
void player_hud_sync(PlayerCtl* p);     // 0x714ac

using engine::Vec4;

namespace {

template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
template <class T>
T& svar(u32 off) { return *reinterpret_cast<T*>(player_block_at(off)); }
u8& sbyte(u32 off) { return *player_block_at(off); }
be<u32>& gw(u32 off) { return at<be<u32>>(g_game_statics.game.get(), off); }

be<f32>& magic_now() { return svar<be<f32>>(0x3f0); }
f32 magic_top() { return svar<be<f32>>(0x14 + u32(sbyte(0x40b)) * 4); }

}

// @gow1 00074a40
void player_gain(PlayerCtl* p, f32 health, f32 magic, f32 orbs) {
    if (!(health <= 0.0f)) {
        rope::Creature* c = p->creature.get();
        engine::actor_set_164(c, health + f32(c->_164));
    }
    if (!(magic <= 0.0f)) {
        f32 v = magic + f32(magic_now());
        const f32 top = magic_top();
        if (v <= 0.0f) v = 0.0f;
        if (v >= top) v = top;
        magic_now() = v;
    }
    if (!(orbs <= 0.0f)) player_set_orbs(p, s32(u16(svar<be<u16>>(0x3fc))) + s32(orbs));
    player_hint(p, 2);
    at<be<u32>>(p, 0x1b0) = 1u;
}

// @gow1 00074b64
s32 player_health_level_up(PlayerCtl* p) {
    const u8 lv = sbyte(0x40a);
    if (lv > 3) return 0;
    sbyte(0x40a) = u8(lv + 1);
    const f32 full = player_health_full(p);
    p->creature->_168 = full;
    gw(0x54) = u32(sbyte(0x40a));
    at<be<u32>>(p, 0x1b0) = 1u;
    return 1;
}

// @gow1 00074be0
void player_stats_refill(PlayerCtl* p, u32 all) {
    rope::Creature* c = p->creature.get();
    engine::actor_set_164(c, c->_168);
    magic_now() = magic_top();
    for (u32 off = 0x413; off <= 0x415; ++off) {
        const u8 v = sbyte(off);
        sbyte(off) = v > 1 ? v : u8(1);
    }
    svar<be<u16>>(0x416) = 0xffffu;
    sbyte(0x412) = 5;
    c = p->creature.get();
    c->flags2 = (u32(c->flags2) & 0xffdfffdfu) | 0x200020u;
    if (all == 0) return;
    sbyte(0x411) = 4;
    if (Game* g = g_game_statics.game.get()) at<be<u32>>(g, 0x200) = 4u;
    sbyte(0x410) = 2;
    sbyte(0x40c) = 2;
    sbyte(0x40d) = 2;
    sbyte(0x40e) = 2;
    sbyte(0x40f) = 2;
    if (sbyte(0x40b) == 0) {
        sbyte(0x40b) = 1;
        gw(0x58) = 1u;
    }
    magic_now() = magic_top();
    player_hud_sync(p);
}

// @gow1 00074da8
void player_magic_spend(PlayerCtl* p, f32 amount) {
    if (u32(at<be<u32>>(p, 0xc)) & 2) {
        if (u32(svar<be<u32>>(0x8c + 0x48 * u32(sbyte(0x411)))) != 0) return;
    }
    if (u32(svar<be<u32>>(u32(0x20c + 0x20 * s32(gw(0x1c4))))) != 0) return;
    const f32 v = f32(magic_now()) - amount;
    const f32 top = magic_top();
    if (v <= 0.0f) {
        magic_now() = 0.0f < top ? 0.0f : top;
    } else {
        magic_now() = v >= top ? top : v;
    }
}

// @gow1 00074e94
Vec4* player_point_on_screen(Vec4* out, Vec4 p) {
    render::View* v = g_hero_cam ? ptr<render::View>(u32(*ptr<be<u32>>(u32(g_hero_cam) + 0xc))) : nullptr;
    render::view_world_to_screen(out, v, p);
    const f32 x = f32(out->x) - 32768.0f, y = f32(out->y) - 32768.0f;
    out->z = 0.0f;
    out->w = 1.0f;
    out->x = x / (f32(u32(render::g_video.render_w)) * 16.0f * 0.5f);
    out->y = y / (f32(u32(render::g_video.render_h)) * 16.0f * 0.5f);
    return out;
}

// @gow1 00074f94
void player_item_take(PlayerCtl* p, u32 item, s32 count, u32) {
    const u32 sh = (item - 1) & 63;
    const u32 bit = sh < 32 ? 1u << sh : 0u;
    const u16 owned = svar<be<u16>>(0x416);
    if (!(owned & bit)) return;
    if (count == 0) return;
    if (item <= 9 && ((u64(1) << item) & 0x2f8u)) {
        svar<be<u16>>(0x416) = u16(owned & ~bit);
        if (item == 9) {
            rope::Creature* c = p->creature.get();
            c->flags2 = u32(c->flags2) & 0xffdfffdfu;
        }
    }
    gw(0x70) = (u32(u16(svar<be<u16>>(0x416))) >> 2) & 1;
    gw(0x74) = (u32(u16(svar<be<u16>>(0x416))) >> 3) & 1;
    gw(0x78) = (u32(u16(svar<be<u16>>(0x416))) >> 4) & 1;
    gw(0x7c) = (u32(u16(svar<be<u16>>(0x416))) >> 5) & 1;
    gw(0x80) = (u32(u16(svar<be<u16>>(0x416))) >> 6) & 1;
    gw(0x6c) = (u32(u16(svar<be<u16>>(0x416))) >> 8) & 1;
    const u8 sel = sbyte(0x412);
    if (sel == 0) return;
    const u32 s = u32(sel - 1) & 63;
    const u32 has = s < 32 ? (u32(u16(svar<be<u16>>(0x416))) >> s) & 1 : 0u;
    if (has != 0) return;
    sbyte(0x412) = 0;
}

// @gow1 00076754 @gow2 0008ce8c
void player_offer_nearest(PlayerCtl* p, u32 id, Vec4 at_pt, u32 arg) {
    auto* n = reinterpret_cast<engine::WorldNode*>(p->creature->instance.get());
    const be<f32>* m = n->local.m;
    if (s16(n->joint) != -1) {
        if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
        m = n->world.m;
    }
    const f32 dy = f32(at_pt.y) - f32(m[13]);
    const f32 dx = f32(at_pt.x) - f32(m[12]);
    const f32 dz = f32(at_pt.z) - f32(m[14]);
    const f32 d = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))) * 0.0625f;
    if (f32(at<be<f32>>(p, GOWC_PICK(0x90, 0x5c))) > d) {
        at<be<u32>>(p, GOWC_PICK(0x94, 0x60)) = arg;
        at<be<f32>>(p, GOWC_PICK(0x90, 0x5c)) = d;
        at<be<u32>>(p, GOWC_PICK(0x8c, 0x58)) = id;
    }
}

// @gow1 00076854
void player_stats_from_game(PlayerCtl* p) {
    for (u32 i = 0; i < 6; ++i) svar<be<u16>>(0x3fe + 2 * i) = u16(u32(gw(0x1d4 + 4 * i)));
    const s32 orbs = s32(u32(gw(0x1d0)));
    if (orbs >= 0) player_set_orbs(p, orbs);
    gw(0x1d0) = 0xffffffffu;
    Game* g = g_game_statics.game.get();
    const u32 shown = u16(svar<be<u16>>(0x3fc));
    if (u32(at<be<u32>>(g, 0x1d0)) != shown) {
        at<be<u32>>(g, 0x1d0) = shown;
        at<be<u32>>(g, 0x21c) = 2u;
        game_prompts_redraw(g);
    }
    at<be<u32>>(p, 0x1b0) = 1u;
}

// @gow1 00071560
u8 player_stat_get(PlayerCtl*, u32 stat) {
    switch (stat) {
    case 3: case 4: case 5: case 6: case 7: case 9: {
        const u32 sh = (stat - 1) & 63;
        const u32 bit = sh < 32 ? 1u << sh : 0u;
        return (u32(u16(svar<be<u16>>(0x416))) & bit) != 0 ? 1 : 0;
    }
    case 10: return sbyte(0x413);
    case 11: return sbyte(0x414);
    case 14: return sbyte(0x415);
    default: return 0;
    }
}

// @gow1 0007161c
u32 player_stat_max(PlayerCtl*, u32 stat) {
    switch (stat) {
    case 3: case 4: case 5: case 6: case 7: case 9: return 1;
    case 10: case 11: return u32(svar<be<u32>>(0x44)) * 3;
    case 14: return 2;
    default: return 0;
    }
}

}
