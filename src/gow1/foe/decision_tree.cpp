#include <bit>
#include <cmath>

#include "gow1/foe/spawn_handler.h"
#include "gow1/foe/decision_tree.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/foe/enemy_ai.h"
#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow1/game/actor.h"
#include "gow1/game/decision_tree.h"
#include "gow1/render/video.h"
#include "gow1/rope/creature.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/player_aim_b.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_005624b4;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_00505050[];
extern gowc::u8 g_00539c04[];
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::game {
struct AiFunctionTable;
extern AiFunctionTable g_ai_functions;   // 0x535150
}

namespace gowc::foe {

namespace {
using engine::Actor;
using engine::Instance;

constexpr f32 kUnit = 0.0625f;
constexpr f32 kDegrees = std::bit_cast<f32>(0x42652ee4u);

Actor* actor(void* p) { return static_cast<Actor*>(p); }
Instance* inst_of(void* a) { return actor(a)->instance.get(); }
Instance* self_inst(EnemyAi* a) { return inst_of(a->creature.get()); }
f32 L(const Instance* in, u32 i) { return in->local.m[i]; }
u32 bits(f32 f) { return std::bit_cast<u32>(f); }
CombatCtl* ctl_of(void* c) { return engine::vcall<CombatCtl*>(c, 12); }

u32 motion_kind(Actor* c) {
    const u32 s = c->state;
    if (s & 0x20) return 1;
    if (s & 4) return 2;
    return (s & 0x400) ? 3 : 0;
}

f32 meter(Actor* c) { return f32(c->_164) / f32(c->_168); }

f32 signed_angle(const Instance* b, f32 dx, f32 dy, f32 dz) {
    f32 nx = dx, ny = dy, nz = dz;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        nz = dz * inv;
        nx = dx * inv;
        ny = dy * inv;
    }
    const f32 c = std::fmaf(-L(b, 10), nz, std::fmaf(-L(b, 9), ny, -(L(b, 8) * nx)));
    const f32 ac = math::acos_poly(c);
    const f32 side = std::fmaf(nz, L(b, 2), std::fmaf(nx, L(b, 0), ny * L(b, 1)));
    if (side < 0.0f) return -kDegrees * ac;
    return kDegrees * ac;
}
}

// @gow1 00013548
u32 ai_foe_ahead(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dx = L(f, 12) - L(s, 12), dy = L(f, 13) - L(s, 13), dz = L(f, 14) - L(s, 14);
    return bits(std::fmaf(dz, -L(s, 10), std::fmaf(dy, -L(s, 9), -(L(s, 8) * dx))) * kUnit);
}

// @gow1 000135b0
u32 ai_foe_side(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dx = L(f, 12) - L(s, 12), dy = L(f, 13) - L(s, 13), dz = L(f, 14) - L(s, 14);
    return bits(std::fmaf(dz, -L(s, 2), std::fmaf(dy, -L(s, 1), -(L(s, 0) * dx))) * kUnit);
}

// @gow1 0001365c @gow1-inline 00013618
u32 ai_foe_motion(EnemyAi*, u8* foe, u32) { return motion_kind(actor(foe)); }

// @gow1 00013664
u32 ai_foe_above(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dy = L(f, 13) - L(s, 13), dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14);
    return std::fmaf(dz, L(s, 6), std::fmaf(dx, L(s, 4), dy * L(s, 5))) > 0.0f ? 1 : 0;
}

// @gow1 000136e4 @gow1-inline 000136c8
u32 ai_foe_meter(EnemyAi*, u8* foe, u32) { return bits(meter(actor(foe))); }

// @gow1 000136ec
u32 ai_foe_move_kind1(EnemyAi*, u8* foe, u32) {
    CombatCtl* c = ctl_of(foe);
    if (!c->playing) return 0;
    return s8(c->move.get()[0x13]) == 1 ? 1 : 0;
}

// @gow1 00013760
u32 ai_foe_still(EnemyAi*, u8* foe, u32) {
    return engine::vcall<f32>(foe, 25) < std::bit_cast<f32>(0x3c23d70au) ? 1 : 0;
}

// @gow1 000137b8
u32 ai_foe_attacking(EnemyAi*, u8* foe, u32) { return ctl_of(foe)->playing ? 1 : 0; }

// @gow1 00013810
u32 ai_player_half66(EnemyAi*, u8*, u32) { return *ptr<be<u16>>(u32(g_player_obj) + 0x66); }

// @gow1 00013f30
u32 ai_self_room(EnemyAi* a, u8*, u32) {
    rope::Creature* c = a->creature.get();
    const Instance* in = c->instance.get();
    const f32 x = L(in, 12), z = L(in, 14), y = L(in, 13);
    const f32 w = engine::vcall<f32>(c, 24);
    return u32(game::sphere_in_view(engine::Vec4{x, y, z, w * 16.0f}));
}

// @gow1 00013fc8
u32 ai_self_state(EnemyAi* a, u8*, u32) { return u32(a->creature->state) & 0x4c; }

// @gow1 00013fdc
u32 ai_self_meter(EnemyAi* a, u8*, u32) { return bits(meter(a->creature.get())); }

// @gow1 00013fe4 @gow1 00014034
u32 ai_group_poke(EnemyAi* a, u8*, u32) {
    engine::vcall<u8*>(a->creature.get(), 15);
    return 0;
}

// @gow1 0001402c
u32 ai_self_motion(EnemyAi* a, u8*, u32) { return motion_kind(a->creature.get()); }

// @gow1 0001407c
u32 ai_foe_distance(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dy = L(s, 13) - L(f, 13), dx = L(s, 12) - L(f, 12), dz = L(s, 14) - L(f, 14);
    return bits(std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))) * kUnit);
}

// @gow1 000140d4
u32 ai_foe_height(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dy = L(f, 13) - L(s, 13), dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14);
    return bits(std::fmaf(dz, L(s, 6), std::fmaf(dx, L(s, 4), dy * L(s, 5))) * kUnit);
}

// @gow1 00014430
u32 ai_group_free(EnemyAi* a, u8*, u32) {
    if (!a || !a->creature) return 0;
    if (!engine::vcall<u8*>(a->creature.get(), 15)) return 0;
    const u8* g = engine::vcall<u8*>(a->creature.get(), 15);
    return (g[0x1a] & 4) ? 0 : 1;
}

// @gow1 000144f4
u32 ai_foe_in_front(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dy = L(f, 13) - L(s, 13), dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14);
    return std::fmaf(dz, L(s, 10), std::fmaf(dx, L(s, 8), dy * L(s, 9))) < 0.0f ? 1 : 0;
}

// @gow1 00014558
u32 ai_foe_on_side(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dy = L(f, 13) - L(s, 13), dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14);
    return std::fmaf(dz, L(s, 2), std::fmaf(dx, L(s, 0), dy * L(s, 1))) < 0.0f ? 1 : 0;
}

// @gow1 000145bc
u32 ai_spawner_ready(EnemyAi* a, u8*, u32 arg) {
    auto* t = reinterpret_cast<u8*>(vfs::template_instance(g_005624b4.get(), u16(arg), true));
    if (t[0x18] == 0) return 0;
    engine::ObjClass* c1 = g_006cffd0[1];
    auto* level = static_cast<u8*>(c1->vt->slot_50(c1, a->creature->instance.get()));
    game::LevelScriptObj* sp = spawn_handler_find(reinterpret_cast<const char*>(t + 0x18), ptr<engine::ObjClass>(*reinterpret_cast<be<u32>*>(level + 0x88)));
    if (!sp) return 0;
    return u32(spawn_handler_ready(sp));
}

// @gow1 0001469c @gow1-inline 00014708
u32 ai_foe_on_top(EnemyAi* a, u8* foe, u32) {
    if (!ai_foe_above(a, foe, 0)) return 0;
    const f32 side = std::bit_cast<f32>(ai_foe_side(a, foe, 0));
    if (std::fabs(side) >= 8.0f) return 0;
    const f32 ahead = std::bit_cast<f32>(ai_foe_ahead(a, foe, 0));
    return std::fabs(ahead) >= 8.0f ? 0 : 1;
}

// @gow1 00014770
u32 ai_player_word88(EnemyAi*, u8*, u32) { return *ptr<be<u32>>(u32(g_player_obj) + 0x88); }

// @gow1 00014780
u32 ai_foe_move_id(EnemyAi*, u8* foe, u32) {
    CombatCtl* c = ctl_of(foe);
    if (!c || !c->playing) return u32(-1);
    return u32(s32(c->move_id));
}

// @gow1 000147fc
u32 ai_foe_flat_distance(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14);
    return bits(std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, 0.0f))) * kUnit);
}

// @gow1 00014848
u32 ai_foe_bearing(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    return bits(signed_angle(s, L(f, 12) - L(s, 12), L(f, 13) - L(s, 13), L(f, 14) - L(s, 14)));
}

// @gow1 00014990
u32 ai_foe_azimuth(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    const f32 dx = L(f, 12) - L(s, 12), dz = L(f, 14) - L(s, 14), dy = L(f, 13) - L(s, 13);
    f32 xx = dx * dx;
    f32 zz = dz * dz;
    f32 hx = dx, hz = dz;
    const f32 len = std::sqrt(std::fmaf(dy, dy, xx) + zz);
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        hz = dz * inv;
        hx = dx * inv;
        zz = hz * hz;
        xx = hx * hx;
    }
    f32 c = (xx + 0.0f) + zz;
    const f32 flat = std::sqrt(c);
    if (flat != 0.0f) {
        const f32 inv = 1.0f / flat;
        const f32 ux = hx * inv, uy = inv * 0.0f, uz = hz * inv;
        c = std::fmaf(hz, uz, std::fmaf(uy, 0.0f, hx * ux));
    }
    return bits(math::acos_poly(c) * kDegrees);
}

// @gow1 00014a6c
u32 ai_self_bearing_from_foe(EnemyAi* a, u8* foe, u32) {
    const Instance* s = self_inst(a);
    const Instance* f = inst_of(foe);
    return bits(signed_angle(f, L(s, 12) - L(f, 12), L(s, 13) - L(f, 13), L(s, 14) - L(f, 14)));
}

namespace {
u8* ai_function_entry(u32 i) { return reinterpret_cast<u8*>(&game::g_ai_functions) + i * 16; }

u16 h(const u8* n, u32 off) { return *reinterpret_cast<const be<u16>*>(n + off); }
u32 w(const u8* n, u32 off) { return *reinterpret_cast<const be<u32>*>(n + off); }

bool test_holds(u16 kind, u8 op, u32 r, u32 v) {
    if (kind > 2) {
        if (kind != 3 || op > 5) return true;
        const s32 x = s32(r), y = s32(v);
        switch (op) {
        case 0: return x == y;
        case 1: return x != y;
        case 2: return x < y;
        case 3: return x <= y;
        case 4: return x > y;
        default: return x >= y;
        }
    }
    if (kind >= 1) {
        if (op == 0) return r == v;
        if (op == 1) return r != v;
        return true;
    }
    const f32 x = std::bit_cast<f32>(r), y = std::bit_cast<f32>(v);
    switch (op) {
    case 2: return x < y;
    case 3: return x <= y;
    case 4: return x > y;
    case 5: return x >= y;
    default: return true;
    }
}
}

// @gow1 00013850
u8* dtree_walk(u8* tree, u8* node, EnemyAi* a, u8* foe) {
    for (;;) {
        const u8 kind = node[8];
        if (kind == 1) return ptr<u8>(w(node, 0xc));
        if (kind != 0) return nullptr;
        const u8* e = ai_function_entry(h(node, 0x10));
        const u16 hb = h(node, 0x12);
        const u32 v = w(node, 0x14);
        auto* fn = ptr<AiCondition>(w(e, 4));
        const u32 r = fn(a, foe, (hb >> 8) & 0xff);
        const u16 fkind = h(e, 0xc);
        const u16 idx = test_holds(fkind, u8(hb), r, v) ? h(node, 0xc) : h(node, 0xe);
        u8* head = tree + 4;
        u8* n = ptr<u8>(w(tree, 4));
        if (n != head && idx != 0) {
            for (u32 k = idx;;) {
                n = ptr<u8>(w(n, 0));
                if (n == head || --k == 0) break;
            }
        }
        node = n;
    }
}

// @gow1 00013b78
u8* dtree_pick(u8* tree, EnemyAi* a, u8* foe) {
    u8* first = ptr<u8>(w(tree, 4));
    if (first == tree + 4) return nullptr;
    return dtree_walk(tree, first, a, foe);
}

// @gow1 000b7594
u8* dt_choice_link(u8* choice) {
    f32 x = engine::rng_next(&engine::g_rng) * 100.0f;
    u8* head = choice + 0x1c;
    for (u8* l = ptr<u8>(w(choice, 0x1c)); l != head; l = ptr<u8>(w(l, 0))) {
        const f32 wt = *reinterpret_cast<be<f32>*>(l + 8);
        if (x <= wt) return l;
        x -= wt;
    }
    return nullptr;
}

namespace {
bool step_fits(const u8* st, f32 dist, u16 room_a, u16 room_b, const u8* tree, const be<f32>* scale, f32* pause) {
    if ((f32(h(st, 0x10)) / 100.0f) * 16.0f <= dist) return false;
    if ((f32(h(st, 0xe)) / 100.0f) * 16.0f >= dist) return false;
    if (room_a < h(st, 0x12)) return false;
    if (room_b < h(st, 0x14)) return false;
    *pause = (f32(h(st, 0x18)) * 0.001f) * f32(*scale);
    if (!(*pause <= 0.0f) && w(tree, 0xc) != 0) return false;
    return true;
}
}

// @gow1 000b7628
u8* dt_choice_step(f32 dist, u8* choice, u8* tree, u32, u16 room_a, u16 room_b) {
    be<u32>& until = *reinterpret_cast<be<u32>*>(tree + 0xc);
    if (u32(until) <= u32(render::g_video.frame)) until = 0u;
    const s32 diff = s16(*reinterpret_cast<const be<u16>*>(g_00505050));
    const auto* scale = reinterpret_cast<const be<f32>*>(g_00539c04 + diff * 12 + 8);
    u8* head = choice + 0x14;
    f32 total = 0.0f;
    f32 pause;
    for (u8* s = ptr<u8>(w(choice, 0x14)); s != head; s = ptr<u8>(w(s, 0)))
        if (step_fits(s, dist, room_a, room_b, tree, scale, &pause)) total += f32(*reinterpret_cast<be<f32>*>(s + 8));
    f32 x = total * engine::rng_next(&engine::g_rng);
    for (u8* s = ptr<u8>(w(choice, 0x14)); s != head; s = ptr<u8>(w(s, 0))) {
        if (!step_fits(s, dist, room_a, room_b, tree, scale, &pause)) continue;
        const f32 wt = *reinterpret_cast<be<f32>*>(s + 8);
        if (x < wt) {
            until = u32(render::g_video.frame) + u32(s64(pause / f32(g_0052b750)));
            return s;
        }
        x -= wt;
    }
    return nullptr;
}

}
