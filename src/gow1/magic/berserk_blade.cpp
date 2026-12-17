#include <bit>
#include <cmath>

#include "gow1/game/game_object.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/engine/world_level.h"
#include "gow1/magic/berserk_blade.h"
#include "gow1/magic/magic.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/game/berserk_blade.h"
#include "gow1/mem/heap.h"
#include "gow1/orb/effect_handle.h"
#include "gow1/vfs/vfs.h"
#include "gow1/rope/creature.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/player.h"
#include "gow1/game/player_aim_b.h"

using gowc::engine::C4Obj;
using gowc::engine::Instance;
using gowc::engine::Vec4;

extern "C" {
}

namespace gowc::game { struct PlayerCtl; void player_hint(PlayerCtl* p, gowc::u32 n); }   // 0x72670
namespace gowc::game { extern mem::Pool* g_berserk_blade_pool; }   // 0x5622bc
namespace gowc::game { void game_pickup_line_show(f32 fade, Game* g, s32 which); }   // 0x2df88

namespace gowc::magic {

be<u32> g_berserk_blade_kept;              // @gow1 005622c0
bep<Instance> g_berserk_blade;             // @gow1 005622c4
be<u32> g_berserk_blade_hidden;            // @gow1 005622c8

namespace {

u32 cmd_word(C4Obj* o, u32 off) { return fld<be<u32>>(o, off); }

void* cmd_creature(C4Obj* o) {
    const u32 h = cmd_word(o, 0x60);
    if (h & 0xe0000000) return nullptr;
    HandleEntry* e = handle_entry(h);
    return u32(e->handle) == h ? e->obj.get() : nullptr;
}

f32 half_arg(C4Obj* o, u32 off) {
    const u16 h = fld<be<u16>>(fld<bep<u8>>(o, 0x64).get(), off);
    const u32 bits = (u32(h) << 16 & 0x80000000u) | (u32(h) << 13 & 0x0fffe000u);
    return std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u);
}

void push_level(engine::ObjClass* level) {
    engine::ObjHdr* h = &level->hdr;
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->slot_40(c, h);
}
void pop_level() {
    engine::ObjClass* world = engine::world_class();
    world->vt->slot_44(world);
}

}

// @gow1 000f53d8
void flash_sprite_release(C4Obj*) {
    if (gowc::addr_of(gowc::game::g_game_statics.game.get())) game::prompt_set(4, -1);
}

// @gow1 000f5414
engine::ObjClass* berserk_level() {
    auto* world = static_cast<engine::World*>(static_cast<engine::ClassSet*>(
        static_cast<void*>(engine::world_class())));
    const engine::Bank& bank = world->banks.get()[u32(world->bank)];
    engine::ObjHdr* h = bank.items.get()[u32(world->base_slot)].get();
    auto* base = h ? reinterpret_cast<engine::ObjClass*>(reinterpret_cast<u8*>(h) - 4) : nullptr;
    return reinterpret_cast<engine::ObjClass*>(
        engine::level_class_find(reinterpret_cast<engine::LevelClass*>(base), "WAD_R_Brsrk"));
}

// @gow1 000f5490
void berserk_blade_keep(u32 keep) {
    g_berserk_blade_kept = keep;
    if (!keep) return;
    if (g_berserk_blade) {
        engine::instance_def_release(g_berserk_blade.get());
        g_berserk_blade = nullptr;
    }
    orb::handles_release_level(berserk_level());
}

// @gow1 000f55ec
void berserk_blade_free(void* p) { mem::pool_free(game::g_berserk_blade_pool, p); }

// @gow1 000f561c
void* berserk_blade_alloc() {
    if (game::g_berserk_blade_pool) return mem::pool_alloc(game::g_berserk_blade_pool);
    game::g_berserk_blade_pool = vfs::pool_for(0x74);
    return mem::pool_alloc(game::g_berserk_blade_pool);
}

// @gow1 000f5698
void scr_flash_sprite(C4Obj* o) {
    o->release = flash_sprite_release;
    if (gowc::addr_of(gowc::game::g_game_statics.game.get())) game::prompt_set(4, s32(cmd_word(o, 0x68)));
    o->delay = -1;
}

// @gow1 000f56f4
void scr_hide_attachments(C4Obj* o) {
    void* weapons = engine::vcall<void*>(player_creature(), 13);
    game::aura_hide(reinterpret_cast<game::CreatureAura*>(weapons), s32(0));
    game::aura_hide(reinterpret_cast<game::CreatureAura*>(weapons), s32(1));
    o->delay = -1;
}

// @gow1 000f5780
void scr_first_time_msg(C4Obj* o) {
    game::player_hint(reinterpret_cast<game::PlayerCtl*>(player()), cmd_word(o, 0x68));
    o->delay = -1;
}

// @gow1 000f57c4
void scr_detach_from_wall(C4Obj* o) {
    rope::creature_drop_from_wall(reinterpret_cast<rope::Creature*>(cmd_creature(o)));
    o->delay = -1;
}

// @gow1 000f5854
void hide_blade_release(C4Obj* o) {
    if (void* creature = cmd_creature(o)) {
        u8* ctl = engine::vcall<u8*>(creature, 12);
        foe::combat_cmd_remove(foe::combat_ctl(ctl), o);
        if (foe::combat_cmd_find_like(foe::combat_ctl(ctl), o, 2) != 0) return;
        g_berserk_blade_hidden = 0;
        return;
    }
    g_berserk_blade_hidden = 0;
}

// @gow1 000f5940
void scr_hide_berserk_blade(C4Obj* o) {
    void* creature = cmd_creature(o);
    if (foe::combat_cmd_find_like(foe::combat_ctl(engine::vcall<u8*>(creature, 12)), o, 2) == 0) g_berserk_blade_hidden = 1;
    o->release = hide_blade_release;
    o->delay = -1;
    foe::combat_cmd_add(foe::combat_ctl(engine::vcall<u8*>(creature, 12)), o);
}

// @gow1 000f5a60
void scr_show_attachments(C4Obj* o) {
    void* weapons = engine::vcall<void*>(player_creature(), 13);
    game::aura_show(reinterpret_cast<game::CreatureAura*>(weapons), s32(0));
    game::aura_show(reinterpret_cast<game::CreatureAura*>(weapons), s32(1));
    o->delay = -1;
}

// @gow1 000f5aec
void scr_commend(C4Obj* o) {
    if (gowc::addr_of(gowc::game::g_game_statics.game.get())) gowc::game::game_pickup_line_show(half_arg(o, 4), gowc::game::g_game_statics.game.get(), s32(cmd_word(o, 0x68)));
    o->delay = -1;
}

// @gow1 000f5b78
void scr_clear_radius(C4Obj* o) {
    u8* pl = player();
    void* creature = cmd_creature(o);
    const s32 n = game::player_find_around(reinterpret_cast<game::PlayerCtl*>(pl), half_arg(o, 6), 3, static_cast<rope::Creature*>(creature));
    for (s32 i = 0; i != n && n > 0; ++i) {
        be<u32> found[4];
        game::player_found(found, reinterpret_cast<game::PlayerCtl*>(pl), i);
        const u32 h = found[0];
        if (u32(fld<be<u32>>(engine::vcall<u8*>(creature, 12), 0x84)) == h) continue;
        void* other = nullptr;
        if (!(h & 0xe0000000)) {
            HandleEntry* e = handle_entry(h);
            if (u32(e->handle) == h) other = e->obj.get();
        }
        Vec4 pos;
        reinterpret_cast<void (*)(Vec4*, void*, u32)>(static_cast<bep<void* const>*>(other)->get()[29])(&pos, other, 0);
        Instance* ci = instance_of(creature);
        const f32 dy = f32(pos.y) - f32(ci->local.m[13]);
        const f32 dx = f32(pos.x) - f32(ci->local.m[12]);
        const f32 cw = ci->local.m[15];
        const f32 dz = f32(pos.z) - f32(ci->local.m[14]);
        const f32 pw = pos.w;
        f32 reach = half_arg(o, 6);
        reach = (reach + engine::vcall<f32>(other, 24)) * 16.0f;
        const f32 x2 = dx * dx, z2 = dz * dz;
        const f32 dist = std::sqrt(std::fma(dy, dy, x2) + z2);
        if (!(reach > dist)) continue;
        const f32 zero = 0.0f;
        const f32 flat = std::sqrt(z2 + (x2 + zero));
        f32 px = dx, pz = dz, py = zero;
        if (flat != zero) {
            const f32 inv = 1.0f / flat;
            const f32 iy = inv * zero;
            px = dx * inv;
            pz = dz * inv;
            py = (iy * 10.0f) * 16.0f;
        }
        const Vec4 push{(px * 10.0f) * 16.0f, py, (pz * 10.0f) * 16.0f, ((pw - cw) * 10.0f) * 16.0f};
        engine::vcall<void>(other, 9, push);
    }
}

// @gow1 000f5f18
void scr_add_item(C4Obj* o) {
    game::player_item_add(reinterpret_cast<game::PlayerCtl*>(player()), cmd_word(o, 0x68), s32(half_arg(o, 6) + 0.5f), 0);
    o->delay = -1;
}

// @gow1 000f5fb4
void scr_berserk_blade_fx(C4Obj* o) {
    if (u32(g_berserk_blade_kept)) {
        o->delay = -1;
        return;
    }
    push_level(berserk_level());
    Instance* in = instance_of(cmd_creature(o));
    const s32 joint = s32(engine::model_find_joint(in->model.get(), engine::name_hash("RWRIST", 0)));
    if (joint >= 0) {
        engine::Model* model = in->model.get();
        if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
        const engine::Mat4 m = model->world_joints.get()[joint];
        orb::AnimEffectHandle* h = orb::anim_effect_handle_alloc();
        orb::anim_effect_construct_named(h, "goMAIBSActive", m, in, joint);
    }
    pop_level();
    o->delay = -1;
}

// @gow1 000f6270
void scr_deduct_item(C4Obj* o) {
    game::player_item_take(reinterpret_cast<game::PlayerCtl*>(player()), cmd_word(o, 0x68), s32(half_arg(o, 6) + 0.5f), 0);
    o->delay = -1;
}

// @gow1 000f630c
void berserk_blade_enable(u32 on) {
    u8* pl = player();
    const u32 stage = game::player_item_level(static_cast<game::PlayerCtl*>(static_cast<void*>(pl)), 7);
    pl = player();
    auto* creature = ptr<u8>(u32(fld<be<u32>>(pl, 4)));
    if (!on) {
        fld<be<u32>>(pl, 0xc) = u32(fld<be<u32>>(pl, 0xc)) & ~0x20u;
        if (g_berserk_blade) {
            engine::instance_def_release(g_berserk_blade.get());
            g_berserk_blade = nullptr;
        }
        fld<be<u16>>(engine::vcall<u8*>(creature, 11), 0xa0) = 0;
        void* weapons = engine::vcall<void*>(creature, 13);
        game::aura_show(reinterpret_cast<game::CreatureAura*>(weapons), s32(0));
        game::aura_show(reinterpret_cast<game::CreatureAura*>(weapons), s32(1));
        return;
    }
    fld<be<u32>>(pl, 0xc) = u32(fld<be<u32>>(pl, 0xc)) | 0x20;
    if (g_berserk_blade || u32(g_berserk_blade_kept)) return;
    push_level(berserk_level());
    g_berserk_blade = static_cast<Instance*>(engine::instance_from_name(game::g_berserk_blade_stages[stage].blade_object));
    if (Instance* blade = g_berserk_blade.get()) {
        if (void* link = blade->children[engine::child_slot(15)].get()) {
            if (auto* part = static_cast<engine::C13Part*>(engine::obj_from_link(link))) {
                part->bits_c0 = u64(part->bits_c0) | 0x2000000000000000ull;
                part->bits_c8 = u64(part->bits_c8) & ~0x2000000000000000ull;
                engine::c13_part_mask(part, 0x40);
            }
        }
        Instance* in = instance_of(creature);
        const u16 hand = u16(engine::model_find_joint(in->model.get(), engine::name_hash("RWEAPIH", 0)));
        engine::instance_attach(in, g_berserk_blade.get(), s16(hand));
        fld<be<u32>>(g_berserk_blade.get(), 0xec) = u32(fld<be<u32>>(g_berserk_blade.get(), 0xec)) | 0x200;
        for (auto* link = static_cast<bep<u8>*>(g_berserk_blade->children[engine::child_slot(30)].get()); link;) {
            u8* obj = addr_of(link) == 0x14 ? nullptr : reinterpret_cast<u8*>(link) - 0x1c;
            if (((u32(fld<be<u32>>(obj, 8)) >> 16) & 0xfff) <= 10) fld<be<f32>>(obj, 0xb4) = 1.0f;
            link = reinterpret_cast<bep<u8>*>(link->get());
        }
    }
    fld<be<u16>>(engine::vcall<u8*>(creature, 11), 0xa0) = 1;
    void* weapons = engine::vcall<void*>(creature, 13);
    game::aura_hide(reinterpret_cast<game::CreatureAura*>(weapons), s32(0));
    game::aura_hide(reinterpret_cast<game::CreatureAura*>(weapons), s32(1));
    pop_level();
}

// @gow1 000f66e0
void scr_disable_berserk_blade(C4Obj* o) {
    if (u32(fld<be<u32>>(player(), 0xc)) & 0x20) berserk_blade_enable(0);
    o->delay = -1;
}

// @gow1 000f6730
void scr_enable_berserk_blade(C4Obj* o) {
    if (!(u32(fld<be<u32>>(player(), 0xc)) & 0x20)) berserk_blade_enable(1);
    o->delay = -1;
}

}
