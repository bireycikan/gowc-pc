#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/engine/name_hash.h"
#include "gow2/game/level_system2.h"
#include "gow2/game/c4_handle2.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/actor.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::u32> g_00576658[4];
extern gowc::be<gowc::u32> g_00576758;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_0057678c;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577db0;
extern gowc::be<gowc::u32> g_00576764;
extern gowc::be<gowc::u32> g_00576730;
extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::u32> g_00576830;
extern gowc::be<gowc::u32> g_00576788;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_00578158;
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_00577e1c;
extern gowc::be<gowc::u32> g_00576688;
extern gowc::be<gowc::u32> g_00576648;
extern gowc::be<gowc::u32> g_0057677c, g_00576784, g_00576774, g_00576770, g_00576778, g_00576780;
extern gowc::u8 g_0056bc90[0x30];
extern gowc::u8 g_0058da88[0x50];
extern gowc::u8 g_0058dde0[4];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::u8 g_0058d7cc[0x18];
extern gowc::u8 g_0058d778[0x54];
extern gowc::u8 g_0058da44[0x3c];
extern gowc::u8 g_0054ed0c[0x20];
extern gowc::u8 g_0058d5e8[0x188];
extern gowc::u8 g_0058cfc8[0x604];
extern gowc::u8 g_0058dad8[0xa0];
extern gowc::u8 g_0058de30[0x438];
extern gowc::u8 g_0058dc30[8];
extern gowc::u8 g_0058ba24[0x40];
extern gowc::u8 g_0058b9e4[0x40];
extern gowc::u8 g_007f3fa0[0x48];
extern gowc::be<gowc::u32> g_00578694;
extern gowc::u8 g_0058db78[8];
extern gowc::u8 g_0058cd20[8];
extern gowc::u8 g_0058d7f4[0x24c];
extern gowc::u8 g_0058dc1c[0xc];
extern gowc::be<gowc::s32> g_00577a24;
extern gowc::be<gowc::u32> g_00577df0;

}
namespace gowc::game { void game_flow_save_ask2(gowc::s32 kind); }   // 0xb6fd4
namespace gowc::engine {
s32 anim_record_find_anim2(u8* record, u32 hash, s32 any_kind);   // 0x224c10
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);   // 0x20f384
void anim_player_clip_rate2(f32 rate, Obj* anim, u32 idx);   // 0x20e3ec
void instance_activate_class2(Instance* in, u32 cls);     // 0x24cd00
Instance* instance_from_hash2(u32 hash);                  // 0x24edd8
void instance_attach2(Instance* in, Instance* child, s32 joint);   // 0x24caa0
void c26_obj_play2(void* emitter, u32 sound);         // 0x2a3f68
void c26_obj_stop_sound2(void* emitter, u32 sound);   // 0x2a35b0
}

namespace gowc::platform { void trophy_unlock(s32 id); }   // 0x148340
namespace gowc::render { struct TextureSet; void texture_set_visit(TextureSet*, void*); }   // 0x1489e0
namespace gowc::orb { struct HandleSet; void handle_set_destruct(HandleSet* s); }   // 0xc37dc
namespace gowc::foe { void instance_tint_models(engine::Instance* in, engine::Vec4 tint); }   // 0x621c0

namespace gowc::engine {
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
void instance_def_release2(Instance* in);                             // 0x24ea98
void instance_detach2(Instance* in, Instance* child, u32 keep);       // 0x24d574
struct C13Part;
void c13_part_release2(C13Part* o);                                   // 0x28bfec
void c13_part_mask(C13Part* o, u32 bits);                             // 0x27c298
Instance* instance_from_name2(const char* name);                      // 0x24ee58
void* find_hashed(u32 hash);                                          // 0x2b26c4
void* skipmap_find(SkipMap* m, const be<u32>* key);                   // 0x3a61e0
u32 skipmap_remove(SkipMap* m, const be<u32>* key, void* value);      // 0x3a6254
}

namespace gowc::game {
void hammer_souls_frame_c9();   // 0x111308
void creature_play_named2(u8* c, const char* name);   // 0x62548
void save_hero_to_record2(u8* player);   // 0x8c814
void game_pickup_line_show2(f32 t, u8* g, s32 id);   // 0x31d20
}

namespace gowc::game {
void anim_ctl_forget2(u8* ctl, u32 anim);   // 0xcf2c0
void anim_ctl_add_player2(u8* ctl, u8* player);   // 0xce2f0
void hv_anims_follow2(u32 hv);                    // 0xe7cdc
s32 model_find_joint2(engine::Model* m, u32 hash);   // 0x256c6c
s32 anim_record_find_name2(u8* record, const char* name, s32 any_kind);   // 0x224db8
void rage_add2(u8* player, f32 v, s32 force);   // 0x8a580
void stat_add2(u32 which, s32 n);                // 0xce150
void player_hint2(void* p, u32 n);               // 0x8a91c
u32 story_flag_test2(void*, u32 bit);            // 0x89e88
void game_play_sound2(void* gv, s32 slot, const char* sound);   // 0x320c4
void hero_red_orbs_set2(u8* p, u32 orbs);        // 0x8af98
void actor_tint_tree2(u8* a, engine::Vec4 tint);   // 0x64340
}
namespace gowc::game {
void chained_look_chaos2(u8* e);   // 0xd6ca4
void chained_look_god2(u8* e);     // 0xd6da8

void prompt_queue_show2(s32 id, f32 t, u32, s32 kind);   // 0xb40a4
void prompt_queue_held2(s32 id, s32 a, s32 b, s32 c);    // 0xb3ffc

struct BloodGlobals;
extern BloodGlobals g_blood;

u8* save_slot_record2(s32 i);                                         // 0xbaa28
s32 save_highest_flag2();                                             // 0xbaa48
void save_unlocks_set2(u32 v);                                       // 0xbaa98
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag);   // 0x62934
u8* actor_effects_start2(f32 a, f32 b, f32 c, u8* actor, s32 which);            // 0x62ae8
void actor_wake_tree2(u8* a);                                         // 0x65eac
void game_prompts_redraw2(u32 g);                                     // 0x31bc0
void game_hero_hud_reset2(u32 g);                                     // 0x2f594
void prompts_reset2();                                                // 0xb62b4
void script_counters_reset2();                                        // 0x14e58
void rage_counters_clear();                                           // 0x442e4
void player_controls_reset2(u8* s);                               // 0x976cc
void level_wad_prefill(const char* name);                             // 0x4147c
void aura_release2(u8* a);                                            // 0xd01a8
u32 aura_put_away2(const u8* a);                                      // 0xd0254
void aura_put_away_all2(u8* a);                                       // 0xd1100
u32 aura_attached_to2(u8* a, const char* name);                       // 0xd1188
void aura_attach2(u8* a, const char* name);                           // 0xd0a1c
s32 anim_ctl_bank_index2(u8* ac, u32 hash);                           // 0xcecfc
void hero_weapon_bank_bone2(u32 on, u32 drop);                        // 0xfbef0
void hero_weapon_bank_hammer2(u32 on, u32 drop);                      // 0x110854
void hero_weapon_bank_olympus2(u32 on, u32 drop);                     // 0x11e50c

namespace {

template <class T> T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

#pragma pack(push, 4)
struct HeroState2 {
    u8 _00[0x40];
    be<u64> story_flags;     // 0x40
    u8 _48[8];
    be<u32> _50;             // 0x50
    be<u32> items;           // 0x54
    be<u32> _58;             // 0x58
    be<f32> health;          // 0x5c
    be<f32> magic;           // 0x60
    be<f32> bar3;            // 0x64
    be<f32> _68;             // 0x68
    be<u32> _6c;             // 0x6c
    be<s32> orbs;            // 0x70
    be<u16> counts[9];       // 0x74
    u8 health_level;         // 0x86
    u8 magic_level;          // 0x87
    u8 bar3_level;           // 0x88
    u8 _89, _8a, _8b, _8c, _8d, _8e, _8f, _90, _91, _92;   // 0x89
    u8 last_item;            // 0x93
    u8 weapon;               // 0x94
    u8 _95;                  // 0x95
    u8 eyes;                 // 0x96
    u8 feathers;             // 0x97
    u8 _98, _99, _9a, _9b;   // 0x98
    u8 count4;               // 0x9c
    u8 unlocked;             // 0x9d
    u8 _9e[2];
    be<u32> state;           // 0xa0
    u8 _a4[0x300];
    be<u32> follow;          // 0x3a4
    u8 _3a8[8];
    bep<void> player;        // 0x3b0
};
#pragma pack(pop)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(HeroState2, items, 0x54);
GOWC_OFFSET(HeroState2, orbs, 0x70);
GOWC_OFFSET(HeroState2, health_level, 0x86);
GOWC_OFFSET(HeroState2, last_item, 0x93);
GOWC_OFFSET(HeroState2, count4, 0x9c);
GOWC_OFFSET(HeroState2, state, 0xa0);
GOWC_OFFSET(HeroState2, follow, 0x3a4);
#pragma clang diagnostic pop
GOWC_SIZE(HeroState2, 0x3b4);

HeroState2& H() { return *reinterpret_cast<HeroState2*>(g_005775b8); }
u8* game() { return p8(g_005761f4); }
u8* gbl() { return p8(g_00576790); }
u8* creature_of(u8* p) { return p8(w(p, 4)); }

u8* rel12(u8* at) {
    const s32 o = s32(u32(w(at, 0)));
    return o ? at + (o >> 12) : nullptr;
}
s16 level_value(u32 off, u32 level) {
    return s16(u16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<uintptr_t>(rel12(gbl() + off)) + level * 2)));
}
f32 clamp_to(f32 v, f32 lo, f32 hi) {
    if (!(v > lo)) v = lo;
    if (!(v < hi)) v = hi;
    return v;
}
bool owned(u32 item) { return (u32(H().items) & (1u << (item - 1))) != 0; }

engine::WorldLevel* world_wad_level2(const char* name) {
    u8* wb = reinterpret_cast<u8*>(engine::world_class());
    u8* entry = p8(u32(w(wb, 0x24)) + u32(w(wb, 0x44)) * 0xc);
    const u32 lk = w(p8(u32(w(entry, 0)) + u32(w(wb, 0xd4)) * 4), 0);
    return engine::level_class_find(ptr<engine::LevelClass>(lk ? lk - 4 : 0), name);
}

void post_reset_message(u32 instance) {
    struct {
        be<u16> type;
        u8 _pad[2];
        be<u32> a, b, c, d;
    } msg{};
    msg.type = 0x3f7;
    engine::message_post2(engine::obj_class_by_index(19), ptr<void>(instance), &msg);
}

void obj_kill(u32 o) {
    auto* h = ptr<engine::ObjHdr>(o);
    h->state = u16(u16(h->state) | 3);
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->deactivate(c, h);
}

void instance_release_slot(u8* at) {
    if (const u32 in = w(at, 0)) {
        engine::instance_def_release2(ptr<engine::Instance>(in));
        w(at, 0) = 0u;
    }
}

}

// @gow2 000c38b4
void level_handles_release2(u8* level) {
    if (!level) return;
    auto* hdr = reinterpret_cast<engine::ObjHdr*>(level + 4);
    engine::ObjClass* lc = engine::obj_class_of(hdr);
    lc->vt->slot_40(lc, hdr);
    be<u32> key;
    key = addr_of(level);
    auto* map = ptr<engine::SkipMap>(u32(g_00578694));
    if (void* s = engine::skipmap_find(map, &key)) {
        key = addr_of(level);
        engine::skipmap_remove(ptr<engine::SkipMap>(u32(g_00578694)), &key, s);
        orb::handle_set_destruct(static_cast<orb::HandleSet*>(s));
        mem::free_checked(s);
    }
    engine::ObjClass* po = engine::obj_class_by_index(22);
    po->vt->slot_44(po);
}

// @gow2 0010e080
engine::WorldLevel* level_perm2() { return world_wad_level2("WAD_R_Perm"); }
// @gow2 0010a484
engine::WorldLevel* level_electric2() { return world_wad_level2("WAD_R_M_Elctrc"); }
// @gow2 001186a4
engine::WorldLevel* level_medusa2() { return world_wad_level2("WAD_R_M_Medusa"); }
// @gow2 001082c8
engine::WorldLevel* level_earth2() { return world_wad_level2("WAD_R_M_Earth"); }
// @gow2 00116160
engine::WorldLevel* level_lightning2() { return world_wad_level2("WAD_R_M_Lghtn"); }

// @gow2 0010df10
void lightning_instances_release2() {
    if (!w(g_0058d778, 8)) return;
    for (u32 off = 8; off != 0x2c; off += 4) instance_release_slot(g_0058d778 + off);
}

// @gow2 0010df94
void lightning_instances_attach2() {
    u8* c = p8(w(p8(u32(g_00577968)), 4));
    auto* hin = ptr<engine::Instance>(u32(w(c, 4)));
    for (u32 i = 0; i < 9; ++i) {
        u8* in = p8(w(g_0058d778, 8 + 4 * i));
        engine::ObjClass* cls = engine::obj_class_by_index(*reinterpret_cast<be<u16>*>(in + 2));
        cls->vt->activate(cls, reinterpret_cast<engine::ObjHdr*>(in));
        w(in, 0xf8) = 0xffffffffu;
        engine::instance_attach2(hin, reinterpret_cast<engine::Instance*>(in),
                                 s16(u16(*reinterpret_cast<be<u16>*>(g_0058d778 + 0x2c + 2 * i))));
    }
}

// @gow2 0010e844
void lightning_instances_make2() {
    u8* lvl = reinterpret_cast<u8*>(level_perm2());
    auto* lh = reinterpret_cast<engine::ObjHdr*>(lvl + 4);
    engine::ObjClass* lc = engine::obj_class_of(lh);
    lc->vt->slot_40(lc, lh);
    static const char* const kNames[9] = {"goGodModeArm",  "goGodModeArm",     "goGodModeArmGlow", "goGodModeArmGlow",
                                          "goGodModeBack", "goGodModeLeg",     "goGodModeLeg",     "goGodModeLegGlow",
                                          "goGodModeLegGlow"};
    for (u32 i = 0; i < 9; ++i) w(g_0058d778, 8 + 4 * i) = addr_of(engine::instance_from_name2(kNames[i]));
    for (u32 off = 8; off != 0x2c; off += 4) {
        u8* in = p8(w(g_0058d778, off));
        if (!in) continue;
        if (const u32 link = w(in, 0xb8 + u32(g_007eec74[15]) * 4)) {
            if (u8* part = p8(link - 0x14)) {
                auto& set = at<be<u64>>(part, 0xc0);
                auto& clr = at<be<u64>>(part, 0xc8);
                set = u64(set) | 0x2000000000000000ull;
                clr = u64(clr) & ~0x2000000000000000ull;
                engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(part), 0x40);
            }
        }
        auto* h = reinterpret_cast<engine::ObjHdr*>(in);
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->deactivate(c, h);
    }
    auto* model = ptr<engine::Model>(u32(w(p8(w(p8(w(p8(u32(g_00577968)), 4)), 4)), 0xfc)));
    static const char* const kJoints[9] = {"lHumerus", "rHumerus", "lRadius", "rRadius", "vertebrae3",
                                           "lFemur",   "rFemur",   "lTibia",  "rTibia"};
    for (u32 i = 0; i < 9; ++i)
        at<be<u16>>(g_0058d778, 0x2c + 2 * i) = u16(model_find_joint2(model, engine::name_hash(kJoints[i], 0)));
    engine::ObjClass* po = engine::obj_class_by_index(22);
    po->vt->slot_44(po);
}

// @gow2 0010f140
void golden_arm_instances_make2() {
    static const char* const kNames[3] = {"goGoldenShoulder", "goGoldenArmUpper", "goGoldenArmLower"};
    for (u32 i = 0; i < 3; ++i) w(g_0058d7cc, 8 + 4 * i) = addr_of(engine::instance_from_name2(kNames[i]));
    for (u32 off = 8; off != 0x14; off += 4) {
        u8* in = p8(w(g_0058d7cc, off));
        if (!in) continue;
        if (const u32 link = w(in, 0xb8 + u32(g_007eec74[15]) * 4)) {
            if (u8* part = p8(link - 0x14)) {
                auto& set = at<be<u64>>(part, 0xc0);
                auto& clr = at<be<u64>>(part, 0xc8);
                set = u64(set) | 0x2000000000000000ull;
                clr = u64(clr) & ~0x2000000000000000ull;
                engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(part), 0x40);
            }
        }
        auto* h = reinterpret_cast<engine::ObjHdr*>(in);
        engine::ObjClass* c = engine::obj_class_by_index(u16(at<be<u16>>(in, 2)));
        c->vt->deactivate(c, h);
    }
    auto* model = ptr<engine::Model>(u32(w(p8(w(p8(w(p8(u32(g_00577968)), 4)), 4)), 0xfc)));
    static const char* const kJoints[3] = {"rClavicle", "rHumerus", "rRadius"};
    for (u32 i = 0; i < 3; ++i)
        at<be<u16>>(g_0058d7cc, 2 * i) = u16(model_find_joint2(model, engine::name_hash(kJoints[i], 0)));
}

// @gow2 0010ebc4
void lightning_state_set2(u32 on) {
    u8* player = reinterpret_cast<u8*>(H().player.get());
    u8* c = creature_of(player);
    if (on) {
        if (!w(g_0058d778, 8)) {
            if (w(g_0058d778, 0x4c)) return;
            lightning_instances_make2();
            if (!w(g_0058d778, 8)) return;
        }
        if (u32(H().state) & 0x200) return;
        lightning_instances_attach2();
        u8* tab = rel12(gbl() + 0xbc);
        u8* e = p8(addr_of(tab) + u32(H()._8a) * 0x50);
        const u32 obj = w(c, 0x1a0);
        if (void* fx = engine::find_hashed(w(e, 0x40))) engine::c26_obj_play2(ptr<void>(obj), addr_of(fx));
        alignas(8) be<f32> col[4] = {f(e, 0x10), f(e, 0x14), f(e, 0x18), f(e, 0x1c)};
        actor_tint_tree2(c, engine::Vec4{f32(col[0]), f32(col[1]), f32(col[2]), f32(col[3])});
        u8* body = p8(engine::vcall<u32>(c, 14));
        if (const u32 a = w(body, 4); a && p8(w(p8(a), 4))[0x20] == 1) chained_look_god2(p8(a));
        if (const u32 b = w(body, 8); b && p8(w(p8(b), 4))[0x20] == 1) chained_look_god2(p8(b));
        f(player, 0x18) = 40.0f;
        if (!u32(g_00576774)) rage_add2(player, -f(e, 0x28), 0);
        H().state = u32(H().state) | 0x200;
        return;
    }
    if (u32(H().state) & 0x200) {
        lightning_instances_release2();
        u8* tab = rel12(gbl() + 0xbc);
        u8* e = p8(addr_of(tab) + u32(H()._8a) * 0x50);
        const u32 obj = w(c, 0x1a0);
        if (void* fx = engine::find_hashed(w(e, 0x40))) engine::c26_obj_stop_sound2(ptr<void>(obj), addr_of(fx));
        alignas(8) be<f32> col[4];
        for (auto& v : col) v = 1.0f;
        actor_tint_tree2(c, engine::Vec4{f32(col[0]), f32(col[1]), f32(col[2]), f32(col[3])});
        u8* body = p8(engine::vcall<u32>(c, 14));
        if (const u32 a = w(body, 4); a && p8(w(p8(a), 4))[0x20] == 1) chained_look_chaos2(p8(a));
        if (const u32 b = w(body, 8); b && p8(w(p8(b), 4))[0x20] == 1) chained_look_chaos2(p8(b));
    }
    H().state = u32(H().state) & ~0x200u;
}

// @gow2 0010ef50
void lightning_end2() {
    lightning_state_set2(0);
    lightning_instances_release2();
    level_handles_release2(reinterpret_cast<u8*>(level_perm2()));
    w(g_0058d778, 0x50) = 0u;
}

// @gow2 0010a500
void electric_end2() {
    if (const u32 o = w(g_0058d5e8, 0x180)) obj_kill(o);
    level_handles_release2(reinterpret_cast<u8*>(level_electric2()));
}

// @gow2 00118720
void medusa_end2() { level_handles_release2(reinterpret_cast<u8*>(level_medusa2())); }

// @gow2 00108344
void earth_end2() {
    if (const u32 o = w(g_0058cfc8, 0x5f8)) obj_kill(o);
    level_handles_release2(reinterpret_cast<u8*>(level_earth2()));
}

// @gow2 00116118
void bolt_free2(u8* r) {
    if (const u32 in = w(r, 0)) engine::instance_def_release2(ptr<engine::Instance>(in));
    w(r, 0) = 0u;
}

// @gow2 001161dc
void bolts_end2() {
    for (u32 i = 0; i < 5; i++) {
        u8* r = g_0058dad8 + 4 + i * 0x10;
        if (w(r, 4)) {
            const u32 h = w(r, 4);
            if (!(h & 0xe0000000u)) {
                u8* ent = p8(u32(g_00577518) + (h & 0x1ff) * 0xc + 8);
                if (u32(w(ent, 0)) == h) {
                    if (const u32 o = w(ent, 8)) {
                        const engine::Vec4 white{1.0f, 1.0f, 1.0f, 1.0f};
                        foe::instance_tint_models(ptr<engine::Instance>(u32(w(p8(o), 4))), white);
                    }
                }
            }
            w(r, 4) = 0u;
        }
        bolt_free2(r);
    }
    for (u32 off = 0x54; off != 0x6c; off += 4) instance_release_slot(g_0058dad8 + off);
    instance_release_slot(g_0058dad8);
    instance_release_slot(g_0058dad8 + 0x6c);
    instance_release_slot(g_0058dad8 + 0x70);
    level_handles_release2(reinterpret_cast<u8*>(level_lightning2()));
}

// @gow2 00142a54
u32 cutscene_objs_live2() {
    if (w(g_0058de30, 0) || w(g_0058de30, 4)) return 1;
    return w(g_0058de30, 8) ? 1u : 0u;
}

// @gow2 00142f44
void cutscene_objs_end2() {
    if (!cutscene_objs_live2()) return;
    instance_release_slot(g_0058de30);
    if (const u32 o = w(g_0058de30, 4)) obj_kill(o);
    if (const u32 o = w(g_0058de30, 8)) obj_kill(o);
}

// @gow2 000d3830
void blood_spots_clear2() {
    auto* bg = reinterpret_cast<u8*>(&g_blood);
    u8* s = p8(w(bg, 0));
    if (!s) return;
    if (const u32 part = w(s, 0x648)) engine::c13_part_release2(ptr<engine::C13Part>(part));
    std::memset(p8(w(bg, 0)) + 4, 0, 0x2c0);
    std::memset(p8(w(bg, 0)) + 0x2c4, 0, 0x380);
    p8(w(bg, 0))[0x64d] = 0;
    p8(w(bg, 0))[0x64c] = 0;
}

// @gow2 001124b8
void hero_fx_scale_reset2() {
    w(g_0058da44, 0) = 0u;
    f(g_0054ed0c, 4) = 1.0f;
    f(g_0054ed0c, 0) = 1.0f;
    w(g_0058da44, 4) = 0u;
}

// @gow2 00140068
void held_object_drop2(u32 owner) {
    const u32 h = w(g_0058dde0, 0);
    u8* ent = p8(u32(g_00577518) + (h & 0x1ff) * 0xc + 8);
    if (u32(w(ent, 0)) == h) {
        if (const u32 o = w(ent, 4)) {
            bool post = true;
            if (owner) {
                engine::ObjClass* c1 = engine::obj_class_by_index(1);
                u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(o)));
                post = s32(u32(w(lvl, 0x88))) == s32(owner);
                if (!post) return;
            }
            post_reset_message(o);
        }
    }
    w(g_0058dde0, 0) = 0u;
    if (u32(s32(g_00577de8) - 2) <= 5) return;
    u8* c = creature_of(reinterpret_cast<u8*>(H().player.get()));
    f(c, 0x308) = f(c, 0x30c);
    actor_wake_tree2(c);
}

// @gow2 0011434c
void bound_parts_set2(u8* s) {
    for (u32 off = 0x1c; off < 0x4c; off += 4)
        if (const u32 part = w(s, off)) *ptr<be<f32>>(part + 0xac) = *reinterpret_cast<const be<f32>*>(s + 8);
}

// @gow2 00114530
void bound_object_stop2(u8* s) {
    const s8 st = s8(s[0x4d]);
    if (st == 1) {
        s[0x4d] = 5;
        w(s, 8) = 0u;
        bound_parts_set2(s);
        const u32 anim = w(p8(w(p8(w(s, 0x10)), 0xfc)), 0x8c);
        u8* ctl = engine::vcall<u8*>(p8(w(p8(g_00577968), 4)), 13);
        anim_ctl_forget2(ctl, anim);
        return;
    }
    if (st != 2) return;
    const u32 anim = w(p8(w(p8(w(s, 0x10)), 0xfc)), 0x8c);
    u8* t = gbl() + 0x324;
    const s32 idx = engine::anim_record_find_anim2(p8(w(p8(anim), 0x1c)), w(t, 8), 0);
    alignas(16) be<u32> out[4] = {0u, 0u, 0u, 0u};
    if (idx != -1) {
        engine::anim_play_clip2(-1.0f, ptr<engine::Obj>(anim), u32(idx), out, 4, 0, 0);
        engine::anim_player_clip_rate2(*reinterpret_cast<const be<f32>*>(t + 0xc), ptr<engine::Obj>(anim), u32(idx));
    }
    w(s, 8) = 0u;
    bound_parts_set2(s);
    creature_play_named2(p8(w(p8(g_00577968), 4)), "SND_ICARUS_IN");
    w(p8(out[0]), 0x44) = addr_of(s);
    u8* ctl = engine::vcall<u8*>(p8(w(p8(g_00577968), 4)), 13);
    anim_ctl_forget2(ctl, anim);
    w(s, 0x14) = u32(out[0]);
    s[0x4d] = 3;
}

// @gow2 001150b4
void bound_object_release2(u8* s) {
    if (!s[0x4d]) return;
    u8* player = reinterpret_cast<u8*>(H().player.get());
    bound_object_stop2(s);
    w(s, 8) = 0u;
    bound_parts_set2(s);
    for (u32 off = 0x1c; off <= 0x48; off += 4) w(s, off) = 0u;
    auto* n = ptr<engine::WorldNode>(u32(w(s, 0x10)));
    if (s16(n->joint) != engine::kJointNone) {
        if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
        std::memcpy(&n->local, &n->world, sizeof(engine::Mat4));
    }
    engine::node_touch(n);
    auto* in = ptr<engine::Instance>(u32(w(s, 0x10)));
    engine::instance_detach2(ptr<engine::Instance>(u32(w(creature_of(player), 4))), in, 0);
    engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0xf);
    engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0x20);
    auto* o = ptr<engine::ObjHdr>(u32(w(s, 0xc)));
    o->state = u16(u16(o->state) | 1);
    engine::instance_remove_child(ptr<engine::Instance>(u32(w(s, 0x10))), ptr<engine::Obj>(u32(w(s, 0xc))));
    o = ptr<engine::ObjHdr>(u32(w(s, 0xc)));
    o->state = u16(u16(o->state) | 3);
    s[0x4d] = 0;
    engine::instance_def_release2(ptr<engine::Instance>(u32(w(s, 0x10))));
    w(s, 0x14) = 0u;
    w(s, 0x10) = 0u;
}

namespace {
// @gow2 001143ac
s32 bound_anim_done2(u8* s) {
    for (u32 node = *ptr<be<u32>>(u32(w(s, 0x10)) + 0xb8 + u32(g_007eec74[17]) * 4); node != 0; node = *ptr<be<u32>>(node))
        if (s32(u32(*ptr<be<u32>>(node - 0x14 + 0x160))) > 0) return 0;
    return 1;
}
}

// @gow2 0011533c
void bound_object_frame2() {
    u8* s = g_0058da88;
    switch (s[0x4d]) {
        case 1:
            s[0x4c] = u8(s[0x4c] + 1);
            if (s[0x4c] > 2) {
                engine::instance_activate_class2(ptr<engine::Instance>(u32(w(s, 0x10))), 0xf);
                engine::instance_activate_class2(ptr<engine::Instance>(u32(w(s, 0x10))), 0x20);
                s[0x4d] = 2;
            }
            return;
        case 2: bound_parts_set2(s); return;
        case 4:
            if (bound_anim_done2(s)) s[0x4d] = 5;
            [[fallthrough]];
        case 3:
            w(s, 8) = 0u;
            bound_parts_set2(s);
            return;
        case 5: bound_object_release2(s); return;
        default: return;
    }
}

namespace {
u32 child_obj2(u32 in, u32 cls) {
    const u32 link = *ptr<be<u32>>(in + 0xb8 + u32(g_007eec74[cls]) * 4);
    return link ? link - 0x14 : 0u;
}
}

// @gow2 0011473c
void bound_object_bring_out2(u8* s, u32 follow) {
    const s8 st = s8(s[0x4d]);
    if (st == 1) return;
    if (st != 0) {
        at<be<u16>>(p8(w(s, 0x18)), 0x22) = 0;
        if (s[0x4d] == 3) {
            w(p8(w(s, 0x14)), 0x44) = 0u;
            w(s, 0x14) = 0u;
        }
        if (s8(s[0x4d]) != 2) {
            u8* hero = p8(w(p8(g_00577968), 4));
            u8* ctl = engine::vcall<u8*>(hero, 13);
            const u32 anim = child_obj2(w(s, 0x10), 3);
            anim_ctl_add_player2(ctl, anim ? p8(anim) : nullptr);
            if (follow) hv_anims_follow2(w(hero, 0x1c0));
        }
        engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0xf);
        engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0x20);
        s[0x4d] = 1;
        return;
    }
    engine::ObjHdr* h = c4_handle_create2(0x1000, reinterpret_cast<void*>(bound_object_frame2));
    u8* hero = p8(w(p8(g_00577968), 4));
    auto* hin = ptr<engine::Instance>(u32(w(hero, 4)));
    u8* t = gbl() + 0x324;
    const s32 joint = model_find_joint2(ptr<engine::Model>(u32(w(reinterpret_cast<u8*>(hin), 0xfc))), w(t, 4));
    const f32 sc = f(t, 0x10);
    s[0x4d] = 1;
    s[0x4c] = 0;
    if (!w(s, 0x10)) {
        const f32 z = sc * 0.0f;
        engine::Instance* in = engine::instance_from_hash2(w(t, 0));
        w(s, 0x10) = addr_of(in);
        u8* part = p8(child_obj2(addr_of(in), 15));
        u8* draw = p8(w(p8(w(p8(w(part, 0x1c)), 0x20)), 0));
        w(s, 0x18) = w(p8(w(p8(w(draw, 0x54)), 0x44)), 0x10);
        at<be<u64>>(part, 0xc0) = u64(at<be<u64>>(part, 0xc0)) | 8u;
        at<be<u64>>(part, 0xc8) = u64(at<be<u64>>(part, 0xc8)) & ~u64(8);
        if (const u32 o = w(draw, 0x4c)) {
            auto* oh = ptr<engine::ObjHdr>(o);
            if (u16(oh->state) & 4) {
                engine::ObjClass* c = engine::obj_class_of(oh);
                c->vt->deactivate(c, oh);
            }
        }
        u32 n = 0, off = 0x1c;
        for (u32 node = *ptr<be<u32>>(u32(w(s, 0x10)) + 0xb8 + u32(g_007eec74[25]) * 4); node != 0;) {
            const u32 o = node == 0x14 ? 0u : node - 0x1c;
            if (((u32(w(p8(o), 8)) >> 16) & 0xfff) <= 10) {
                w(s, off) = o;
                off += 4;
                n++;
                w(p8(o), 0xac) = 0u;
            }
            node = *ptr<be<u32>>(node);
            if (node == 0 || s32(n) > 11) break;
        }
        const s32 clip = anim_record_find_name2(p8(w(p8(child_obj2(w(s, 0x10), 3)), 0x1c)), "turbulence", 0);
        engine::anim_play_clip2(-1.0f, ptr<engine::Obj>(child_obj2(w(s, 0x10), 3)), u32(clip), nullptr, 0, 1, 0);
        u8* m = p8(w(s, 0x10)) + 0x20;
        const f32 rows[16] = {sc, z, z, 0.0f, z, sc, z, 0.0f, z, z, sc, 0.0f, z, z, z, 1.0f};
        for (u32 i = 0; i < 16; i++) {
            if (i == 3 || i == 7 || i == 11) w(m, 4 * i) = 0u;
            else f(m, 4 * i) = rows[i];
        }
        engine::node_touch(ptr<engine::Node>(u32(w(s, 0x10))));
        engine::instance_attach2(hin, ptr<engine::Instance>(u32(w(s, 0x10))), joint);
    }
    u8* ctl = engine::vcall<u8*>(hero, 13);
    const u32 anim = child_obj2(w(s, 0x10), 3);
    anim_ctl_add_player2(ctl, anim ? p8(anim) : nullptr);
    hv_anims_follow2(w(hero, 0x1c0));
    engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0xf);
    engine::instance_deactivate_class(ptr<engine::Instance>(u32(w(s, 0x10))), 0x20);
    at<be<u16>>(p8(w(s, 0x18)), 0x22) = 0;
    w(s, 8) = 0u;
    bound_parts_set2(s);
    engine::instance_add_child(ptr<engine::Instance>(u32(w(s, 0x10))), reinterpret_cast<engine::Obj*>(h));
    engine::ObjClass* mc = engine::obj_class_of(h);
    mc->vt->activate(mc, h);
    w(s, 8) = 0u;
    w(s, 0xc) = addr_of(h);
}

// @gow2 0028da0c
void camera_shake_reset2() {
    u8* m = g_007f3fa0;
    for (u32 i = 0; i < 16; i++) f(m, 4 * i) = (i % 5) == 0 ? 1.0f : 0.0f;
    at<be<u64>>(m, 0x40) = 0;
}

// @gow2 0012c2ac
void hero_cam_reset2() {
    camera_shake_reset2();
    for (u8* m : {g_0058ba24, g_0058b9e4})
        for (u32 i = 0; i < 16; i++) f(m, 4 * i) = (i % 5) == 0 ? 1.0f : 0.0f;
    if (const u32 r = w(g_0058dc30, 4)) post_reset_message(w(p8(w(p8(r), 4)), 4));
}

void cam_entity_point2(engine::Vec4* out, u32 ent, u8* mode);   // 0x60974

// @gow2 0008d110
u32 hero_engaged2(u32 player) {
    const u32 actor = w(p8(player), 4);
    if (!actor) return 0;
    const u32 link = w(p8(actor), 0x1c4);
    if (!link) return 0;
    const u32 grp = w(p8(link), 0xc);
    if (!grp) return 0;
    const u32 n = p8(grp)[0x1a8];
    u32 obj = 0;
    for (u32 i = 0; i < n; i++) {
        const u32 h = w(p8(grp), 0xe0 + 4 * i);
        if (!(h & 0xe0000000u)) {
            u8* rec = p8(u32(g_00577518) + (h & 0x1ff) * 0xc + 8);
            if (u32(w(rec, 0)) == h) obj = w(rec, 8);
        }
        if (!obj) continue;
        const u32 a = w(p8(obj), 4);
        if (!a || !(u32(w(p8(a), 0xec)) & 0x80000u)) continue;
        if (u16(*reinterpret_cast<be<u16>*>(p8(w(p8(obj), 0x3ac)) + 0xe)) & 2) return 1;
    }
    return 0;
}

// @gow2 0008a390
void hero_point2(engine::Vec4* out) { cam_entity_point2(out, u32(H().follow), nullptr); }

// @gow2 0008a444
void hero_effect_on2(u8* p) {
    if (u8* e = actor_effects_start2(0.0f, 0.0f, 0.0f, creature_of(p), 0)) H().follow = addr_of(e);
}

// @gow2 0008a48c
void hero_effect_off2(u8* p) {
    actor_effects_stop2(0.0f, 0.0f, 0.0f, creature_of(p), 0, 1);
    H().follow = 0u;
}

// @gow2 0008b4d4
void hero_weapon_end2(u8* p, s32 drop) {
    const u32 was = H().state;
    switch (H().weapon) {
    case 0xf: hero_weapon_bank_hammer2(0, u32(drop)); break;
    case 0x11: hero_weapon_bank_olympus2(0, u32(drop)); break;
    case 0xe: hero_weapon_bank_bone2(0, u32(drop)); break;
    default: break;
    }
    if (!(was & 0x7c00) || (u32(H().state) & 0x7c00)) return;
    u8* body = p8(engine::vcall<u32>(creature_of(p), 13));
    at<be<u16>>(body, 0xd4) = u16(at<be<u16>>(body, 0xd0));
    u8* brain = p8(engine::vcall<u32>(creature_of(p), 14));
    w(brain, 0x14) = u32(w(brain, 0x14)) | 4;
}

// @gow2 0008c3f4
void hero_reset2(u8* p) {
    u8* c = creature_of(p);
    post_reset_message(w(c, 4));
    held_object_drop2(0);
    hero_effect_off2(p);
    engine::vcall<void>(c, 3, 1u);
    hero_effect_on2(p);
    actor_wake_tree2(c);
    level_handles_release2(p8(g_00576648));
    blood_spots_clear2();
    lightning_end2();
    hero_fx_scale_reset2();
    earth_end2();
    electric_end2();
    bolts_end2();
    medusa_end2();
    cutscene_objs_end2();
    hero_weapon_end2(p, 1);
    if (s32(g_00577de8) != 9 && !u32(g_00576688)) rage_counters_clear();
    prompts_reset2();
    script_counters_reset2();
    H().state = u32(H().state) & ~0x8u;
    for (u32 off : {0xcu, 0x10u, 0x14u, 0x18u, 0x1cu, 0x20u, 0x28u, 0x2cu, 0x30u, 0x58u}) w(p, off) = 0u;
    f(p, 0x5c) = f(g_0056bc90, 0x28);
    w(p, 0x60) = 0u;
    H().state = u32(H().state) & ~0x40u;
    const u32 g = g_005761f4;
    if (g && !u32(w(p8(g), 0x1ff0))) w(p, 0x180) = 0u;
    else f(p, 0x180) = f(gbl(), 0x20);
    H().state = u32(H().state) | 0x40;
    w(p, 0x188) = 0u;
    w(p, 0x184) = 0u;
    player_controls_reset2(ptr<u8>(u32(w(p, 8))));
    game_hero_hud_reset2(g_005761f4);
}

// @gow2 0008c630
void hero_stats_reset2(u8* p) {
    H().state = u32(H().state) & 0x1e00u;
    hero_reset2(p);
    u8* c = creature_of(p);
    const f32 full = f32(level_value(0, H().health_level));
    f(c, 0x174) = full;
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), full);
    HeroState2& h = H();
    h._68 = 100.0f;
    h._50 = 0u;
    h.health = f(c, 0x170);
    h.weapon = 0x11;
    h._6c = 0u;
    h.magic = 0.0f;
    h.bar3 = 0.0f;
    h.orbs = 0;
    for (u32 i = 1; i < 9; i++) h.counts[i] = 0;
    h.counts[0] = 0;
    h.health_level = 0;
    h.magic_level = 0;
    h.bar3_level = 0;
    h._8b = h._8c = h._8d = h._91 = h._8e = h._8f = h._90 = h._92 = h._89 = h._8a = h.last_item = 0;
    h._95 = 1;
    h.count4 = 0;
    h.items = 0u;
    h.eyes = 0;
    h.feathers = 0;
    w(p, 0xd8) = 0u;
    auto* t = ptr<engine::ObjHdr>(u32(w(p, 0x44)));
    if (u16(t->state) & 4) {
        engine::ObjClass* tc = engine::obj_class_of(t);
        tc->vt->deactivate(tc, t);
    }
    bound_object_release2(g_0058da88);
    hero_cam_reset2();
    hero_effect_off2(p);
    hero_effect_on2(p);
    render::texture_set_visit(nullptr, nullptr);
}

// @gow2 0008a7b0
void hero_health_level_set2(u8* p, u32 level) {
    if (level > 4) return;
    if (u32(g_0057678c) && s32(level) < s32(H().health_level)) {
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(creature_of(p)), f32(level_value(0, H().health_level)));
        return;
    }
    H().health_level = u8(level);
    f(creature_of(p), 0x174) = f32(level_value(0, level & 0xff));
    w(game(), 0x60) = H().health_level;
    H().state = u32(H().state) | 0x20;
}

// @gow2 00089b34
void hero_magic_level_set2(u8*, u32 level) {
    if (level > 5) return;
    if (u32(g_0057678c) && s32(level) < s32(H().magic_level)) {
        const f32 full = f32(level_value(4, H().magic_level));
        H().magic = clamp_to(full, 0.0f, full);
        return;
    }
    H().magic_level = u8(level);
    w(game(), 0x64) = level & 0xff;
    H().state = u32(H().state) | 0x20;
}

// @gow2 00089890
u8 hero_item_count2(u8*, u32 item) {
    if (item > 0x18) return 0;
    switch (item) {
    case 0: case 12: case 13: return 0;
    case 4: return H().count4;
    case 8: return H().eyes;
    case 9: return H().feathers;
    default: return owned(item) ? 1 : 0;
    }
}

// @gow2 00089984
u32 hero_item_max2(u8*, u32 item) {
    if (item > 0x18) return 0;
    switch (item) {
    case 0: case 12: case 13: return 0;
    case 4: return 0x14;
    case 8: case 9: return u32(s32(s8(gbl()[0x15])) * 3);
    default: return 1;
    }
}

// @gow2 00089a50
u8 hero_item_byte2(u32 item) {
    if (item > 0x11) return 0;
    switch (item) {
    case 1: return H()._8d;
    case 2: return H()._8c;
    case 3: return H()._8e;
    case 6: return H()._8b;
    case 14: return H()._8f;
    case 15: return H()._90;
    case 16: return H()._91;
    case 17: return H()._92;
    default: return 0;
    }
}

// @gow2 00149018
void hero_item_trophy_new2(u8* p, u32 item, u32, u32, u32 changed) {
    hero_item_count2(p, item);
    hero_item_byte2(item);
    if (!changed || item > 0x10) return;
    switch (item) {
    case 2: platform::trophy_unlock(3); break;
    case 3: platform::trophy_unlock(1); break;
    case 5: platform::trophy_unlock(4); break;
    case 6: platform::trophy_unlock(7); break;
    case 16: platform::trophy_unlock(5); break;
    default: break;
    }
}

// @gow2 00149130
void hero_item_trophy_count2(u8* p, u32 item, u32, u32) {
    const u32 have = hero_item_count2(p, item);
    hero_item_byte2(item);
    const bool full = have == hero_item_max2(p, item);
    if (item == 8) {
        if (full) platform::trophy_unlock(0x13);
    } else if (item == 9) {
        if (full) platform::trophy_unlock(0x14);
    } else if (item == 4) {
        if (have > 0x13) platform::trophy_unlock(0x15);
    }
}

// @gow2 00089168
void hero_hud_sync2(u8*) {
    HeroState2& h = H();
    w(game(), 0x70) = h.eyes;
    w(game(), 0x74) = h.feathers;
    w(game(), 0x78) = h.count4;
    w(game(), 0x7c) = (u32(h.items) >> 5) & 1;
    w(game(), 0x80) = (u32(h.items) >> 1) & 1;
    w(game(), 0x84) = u32(h.items) & 1;
    w(game(), 0x8c) = (u32(h.items) >> 2) & 1;
    u32 v = 0;
    if (u32(h.items) & 0x2000) v = h._95 ? 1u : u32(h.weapon == 0xe);
    w(game(), 0x90) = v;
    v = 0;
    if (u32(h.items) & 0x4000) v = h._95 ? 1u : u32(h.weapon == 0xf);
    w(game(), 0x94) = v;
    v = 0;
    if (u32(h.items) & 0x10000) v = h._95 ? 1u : u32(h.weapon == 0x11);
    w(game(), 0x98) = v;
    w(game(), 0x88) = (u32(h.items) >> 15) & 1;
    w(game(), 0x9c) = (u32(h.items) >> 10) & 1;
    w(game(), 0xa0) = (u32(h.items) >> 6) & 1;
    w(game(), 0xa4) = (u32(h.items) >> 4) & 1;
    w(game(), 0xa8) = (u32(h.items) >> 9) & 1;
    if (!u32(g_0057678c) && !u32(g_00576834)) {
        for (u32 i = 0; i < 6; i++) w(game(), 0x280 + 4 * i) = (u32(h.items) >> (18 + i)) & 1;
        return;
    }
    for (u32 i = 0; i < 6; i++)
        w(game(), 0x280 + 4 * i) = (h.unlocked & (2u << i)) ? 2u : (u32(h.items) >> (18 + i)) & 1;
}

void hero_hud_counts2(u8*);   // 0x89530

// @gow2 0008db88
void hero_stats_fill2(u8* p, u32 full) {
    u8* c = creature_of(p);
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), f(c, 0x174));
    HeroState2& h = H();
    h.eyes = h.eyes > 1 ? h.eyes : u8(1);
    h.feathers = h.feathers > 1 ? h.feathers : u8(1);
    const u32 most = hero_item_max2(p, 4);
    h.last_item = 3;
    h.count4 = u8(most - 1);
    h.items = 0xffffffffu;
    w(c, 0x36c) = u32(w(c, 0x36c)) | 0x40000u;
    if (h.magic_level == 0) {
        h.magic_level = 1;
        w(p8(u32(g_005761f4)), 0x64) = 1u;
    }
    if (h.bar3_level == 0) {
        h.bar3_level = 1;
        w(p8(u32(g_005761f4)), 0x68) = 1u;
    }
    const f32 m = f32(level_value(4, h.magic_level));
    h.magic = clamp_to(m, 0.0f, m);
    const f32 b = f32(level_value(8, h.bar3_level));
    h.bar3 = clamp_to(b, 0.0f, b);
    if (!full) return;
    h._89 = 4;
    if (const u32 g = g_005761f4) w(p8(g), 0x25c) = 4u;
    h._92 = 2, h._8b = 2, h._8c = 2, h._8d = 2, h._91 = 2, h._8e = 2, h._8f = 2, h._90 = 2;
    hero_hud_counts2(p);
}

// @gow2 00089530
void hero_hud_counts2(u8*) {
    HeroState2& h = H();
    static const u16 k_counts[9] = {0x238, 0x23c, 0x240, 0x244, 0x24c, 0x250, 0x254, 0x248, 0x258};
    for (u32 i = 1; i < 9; i++) w(game(), k_counts[i]) = u16(h.counts[i]);
    w(game(), k_counts[0]) = u16(h.counts[0]);
    w(game(), 0x60) = h.health_level;
    w(game(), 0x64) = h.magic_level;
    w(game(), 0x68) = h.bar3_level;
    w(game(), 0x260) = h._8b;
    w(game(), 0x264) = h._8c;
    w(game(), 0x268) = h._8d;
    w(game(), 0x270) = h._8e;
    w(game(), 0x274) = h._8f;
    w(game(), 0x278) = h._90;
    w(game(), 0x26c) = h._91;
    w(game(), 0x27c) = h._92;
    w(game(), 0x25c) = h._89;
    w(game(), 0x298) = h.weapon;
}

// @gow2 0008974c
void hero_item_take2(u8* p, u32 item, u32 take, u32) {
    const u32 mask = 1u << (item - 1);
    if (!(u32(H().items) & mask) || !take) return;
    if (u32(g_0057678c) && (item == 0x11 || item == 1)) return;
    if (item <= 0x18) {
        const u64 m = u64(1) << item;
        if (m & 0x1ffcc6eu) {
            H().items = u32(H().items) & ~mask;
        } else if (u32(m) & 0x80u) {
            u8* c = creature_of(p);
            w(c, 0x36c) = u32(w(c, 0x36c)) & ~0x40000u;
            H().items = u32(H().items) & ~mask;
        }
    }
    hero_hud_sync2(p);
    if (const u8 b = H().last_item; b && !owned(b)) H().last_item = 0;
    if (const u8 b = H().weapon; b && !owned(b)) H().weapon = 0;
}

// @gow2 0008e0a0
void hero_item_give2(u8* p, u32 item, u32 count, u32 note) {
    if (u32(g_0057678c) && item == 1) return;
    if (!count) return;
    const u32 have = hero_item_count2(p, item);
    if (have >= hero_item_max2(p, item)) return;
    HeroState2& h = H();
    const u32 old = h.items;
    const u32 now = old | (1u << (item - 1));
    h.items = now;
    hero_item_trophy_new2(p, item, count, note, now != old ? 1u : 0u);
    s32 kind = -1, a = 0, b = 0, c = 0;
    switch (item > 0x16 ? 0u : item) {
    case 1: case 2: case 3: case 6: case 16:
        if (h.magic_level == 0) {
            h.magic_level = 1;
            w(game(), 0x64) = 1u;
            h.state = u32(h.state) | 0x20;
        }
        if (u32(h.items) != old) h.last_item = u8(item);
        break;
    case 4: {
        h.count4 = u8(count + h.count4);
        w(game(), 0x78) = h.count4;
        const u8 n = h.count4;
        if (n == 1) {
            kind = 5;
        } else if (n == hero_item_max2(p, 4)) {
            save_unlocks_set2(u32(g_00578158) | 0x100);
            gowc::game::save_hero_to_record2(p);
            game_flow_save_ask2(7);
        } else {
            gowc::game::game_pickup_line_show2(5.0f, ptr<u8>(u32(g_005761f4)), 9);
        }
        break;
    }
    case 7: {
        u8* cr = creature_of(p);
        w(cr, 0x36c) = u32(w(cr, 0x36c)) | 0x40000u;
        break;
    }
    case 8: {
        const u32 before = h.eyes;
        u32 n = u8(count + before);
        const s32 per = s8(gbl()[0x15]);
        const s32 lv0 = s32(before) / per;
        const u32 mx = u8(hero_item_max2(p, 8));
        if (!(n < mx)) n = mx;
        h.eyes = u8(n);
        const s32 lv1 = s32(n) / s32(s8(gbl()[0x15]));
        a = 0;
        b = 0;
        if (lv0 != lv1) {
            const s32 lv = lv1 + h.health_level - lv0;
            if (lv <= 4) {
                h.health_level = u8(lv);
                u8* cr = creature_of(p);
                f(cr, 0x174) = f32(level_value(0, h.health_level));
                engine::actor_set_164(reinterpret_cast<engine::Actor*>(creature_of(p)), f(creature_of(p), 0x174));
                w(game(), 0x60) = h.health_level;
                b = s32(f(creature_of(p), 0x174));
                a = 1;
            }
        }
        kind = 3;
        c = 0;
        w(game(), 0x70) = h.eyes;
        break;
    }
    case 9: {
        const u32 before = h.feathers;
        u32 n = u8(count + before);
        const s32 per = s8(gbl()[0x15]);
        const s32 lv0 = s32(before) / per;
        const u32 mx = u8(hero_item_max2(p, 9));
        if (!(n < mx)) n = mx;
        h.feathers = u8(n);
        const s32 lv1 = s32(n) / s32(s8(gbl()[0x15]));
        a = 0;
        c = 0;
        if (lv0 != lv1) {
            const s32 lv = lv1 + h.magic_level - lv0;
            if (lv <= 5) {
                h.magic_level = u8(lv);
                const f32 full = f32(level_value(4, h.magic_level));
                h.magic = clamp_to(full, 0.0f, full);
                w(game(), 0x64) = h.magic_level;
                c = s32(f32(level_value(4, h.magic_level)));
                a = 2;
            }
        }
        kind = 4;
        b = 0;
        w(game(), 0x74) = h.feathers;
        break;
    }
    case 11:
        if (h.bar3_level == 0) {
            h.bar3_level = 1;
            w(game(), 0x68) = 1u;
            h.state = u32(h.state) | 0x20;
        }
        break;
    case 14: case 15: case 17:
        if (u32(h.items) != old) {
            h.weapon = u8(item);
            w(game(), 0x298) = item;
            w(game(), 0x328) = 1u;
            game_prompts_redraw2(g_005761f4);
            h.state = u32(h.state) | 0x20;
        }
        break;
    case 19: case 20: case 21: case 22:
        if (u32(h.items) != old) kind = 8;
        break;
    default:
        break;
    }
    hero_hud_sync2(p);
    if (kind >= 0) {
        if (note && kind == 8) {
            s32 n = s32(note);
            if (u32(g_0057678c)) n += 10;
            prompt_queue_show2(n, 0.0f, 0, a);
        } else {
            prompt_queue_held2(kind, a, b, c);
        }
    }
    hero_item_trophy_count2(p, item, count, note);
}

// @gow2 0008e75c
void hero_item_pickup2(u8* p, u32 item, u32 note) {
    if (item == 0xc) {
        u8* c = creature_of(p);
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), f32(*reinterpret_cast<be<f32>*>(c + 0x174)));
        return;
    }
    if (item == 0xd) {
        const f32 top = f32(level_value(4, H().magic_level));
        H().magic = clamp_to(top, 0.0f, top);
        return;
    }
    if (item == 0) return;
    hero_item_give2(p, item, 1, note);
}

// @gow2 0008bae4
void hero_unlocks_apply2(u8* p) {
    if (!u32(g_0057678c) && !u32(g_00576834)) return;
    HeroState2& h = H();
    const u32 it = h.items;
    if (it & 0x40000) g_00576780 = (h.unlocked >> 1) & 1;
    if (it & 0x80000) g_00576778 = (h.unlocked >> 2) & 1;
    if (it & 0x100000) g_00576770 = (h.unlocked >> 3) & 1;
    if (it & 0x200000) g_00576774 = (h.unlocked >> 4) & 1;
    if (it & 0x400000) g_00576784 = (h.unlocked >> 5) & 1;
    if (it & 0x800000) g_0057677c = (h.unlocked >> 6) & 1;
    if (u32(g_0057677c)) {
        if (!(it & 1)) {
            h.items = it | 1;
            hero_hud_sync2(p);
        }
    } else if (it & 1) {
        h.items = it & ~1u;
        hero_hud_sync2(p);
    }
    u32 on = 0;
    for (u32 i = 1; i <= 6; i++) on += (u32(h.unlocked) >> i) & 1;
    if (s32(on) > 1) platform::trophy_unlock(0x1f);
}

// @gow2 0008e9dc
void hero_stats_start2(u8* p) {
    HeroState2& h = H();
    h.story_flags = 0;
    h._98 = 0;
    h._58 = 0u;
    h._9b = 0;
    h._9a = 0;
    h._99 = 0;
    hero_stats_reset2(p);
    const bool fresh = !u32(g_0057678c) && !u32(g_00576834) && !u32(g_00576830);
    if (fresh) {
        hero_health_level_set2(p, 4);
        hero_magic_level_set2(p, 5);
        const f32 full = f32(level_value(4, h.magic_level));
        h.magic = clamp_to(full, 0.0f, full);
        h._89 = 5;
        if (u8* g = game()) w(g, 0x25c) = 5u;
        hero_item_give2(p, 1, 1, 0);
        if (u32(g_00576788) || u16(g_005434a0) == 3) h.story_flags = 0x0fffffffffffffffull;
    } else {
        s32 slot;
        if (u32(g_0057678c) && !u32(g_00576834) && !u32(g_00576830)) {
            slot = s16(u16(g_005434a0));
        } else {
            slot = s16(save_highest_flag2());
            if (slot < 0) slot = 0;
        }
        u8* rec = save_slot_record2(slot);
        bool empty = f(rec, 0x5c) == 0.0f;
        if (empty && slot <= 2) {
            for (s32 s = slot + 1;; s++) {
                rec = save_slot_record2(s);
                if (f(rec, 0x5c) != 0.0f) {
                    empty = false;
                    break;
                }
                if (s == 3) break;
            }
        }
        if (empty) {
            h.items = 0xff03fffeu;
            h._89 = 4;
            h._8a = 1;
            h._92 = 2;
            h.last_item = 3;
            h.weapon = 0x11;
            h.count4 = rec[0x9c];
            h.unlocked = rec[0x9d];
            h._8b = h._8c = h._91 = h._8e = h._8f = h._90 = 2;
        } else {
            h.items = u32(w(rec, 0x54));
            h.orbs = s32(u32(w(rec, 0x70)));
            for (u32 off : {0x74u, 0x76u, 0x78u, 0x7cu, 0x7eu, 0x80u, 0x82u, 0x84u})
                at<be<u16>>(&h, off) = u16(at<be<u16>>(rec, off));
            for (u32 off : {0x89u, 0x8au, 0x8bu, 0x8cu, 0x8eu, 0x8fu, 0x90u, 0x91u, 0x92u, 0x93u, 0x94u, 0x9cu, 0x9du})
                reinterpret_cast<u8*>(&h)[off] = rec[off];
        }
        if (u32(g_00576834)) {
            u8* g = game();
            if (u32(h.items) & 0x100000) h.unlocked = u8(w(g, 0x2a4) ? (h.unlocked | 8) : (h.unlocked & ~8));
            if (u32(h.items) & 0x200000) h.unlocked = u8(w(game(), 0x2a8) ? (h.unlocked | 0x10) : (h.unlocked & ~0x10));
        }
        const u32 un = g_00578158;
        if (un & 0x10) h.items = u32(h.items) | 0x400000;
        if (un & 0x20) h.items = u32(h.items) | 0x800000;
        hero_unlocks_apply2(p);
        h.eyes = u8(hero_item_max2(p, 8));
        h.feathers = u8(hero_item_max2(p, 9));
        hero_health_level_set2(p, 4);
        hero_magic_level_set2(p, 5);
        const f32 full = f32(level_value(4, h.magic_level));
        h.magic = clamp_to(full, 0.0f, full);
        if (!u32(g_00576834) && !u32(g_00576830)) {
            hero_item_take2(p, 10, 1, 0);
            hero_item_take2(p, 5, 1, 0);
            hero_item_take2(p, 11, 1, 0);
            hero_item_take2(p, 7, 1, 0);
        } else {
            hero_item_give2(p, 10, 1, 0);
            hero_item_give2(p, 5, 1, 0);
            hero_item_give2(p, 11, 1, 0);
            hero_item_give2(p, 7, 1, 0);
            h.bar3_level = 1;
            w(game(), 0x68) = 1u;
            const f32 full3 = f32(level_value(8, h.bar3_level));
            h.bar3 = clamp_to(full3, 0.0f, full3);
        }
        h.story_flags = 0x0fffffffffffffffull;
        hero_hud_sync2(p);
    }
    h._8d = 2;
    u8* c = creature_of(p);
    const f32 full = f32(level_value(0, h.health_level));
    f(c, 0x174) = full;
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), full);
    u8* g = game();
    w(g, 0x14) = 0xffffffffu;
    w(game(), 0x18) = 0xffffffffu;
    w(game(), 0x1c) = 0xffffffffu;
    w(game(), 0x234) = 0xffffffffu;
    struct Shown { u32 var, flag; f32 v; };
    const Shown shown[3] = {{0x14, 0x30c, h.health}, {0x18, 0x310, h.magic}, {0x1c, 0x314, h.bar3}};
    for (const Shown& s : shown) {
        const s32 v = s32(s.v);
        if (s32(u32(w(game(), s.var))) != v) {
            w(game(), s.var) = u32(v);
            w(game(), s.flag) = 2u;
            game_prompts_redraw2(g_005761f4);
        }
    }
    w(game(), 0x38) = u32(s32(f32(h._68)));
    if (s32(u32(w(game(), 0x234))) != s32(h.orbs)) {
        w(game(), 0x234) = u32(s32(h.orbs));
        w(game(), 0x318) = 2u;
        game_prompts_redraw2(g_005761f4);
    }
    h.state = u32(h.state) | 0x60;
    u8* cr = creature_of(p);
    if (u32(h.items) & 0x40) w(cr, 0x36c) = u32(w(cr, 0x36c)) | 0x40000u;
    else w(cr, 0x36c) = u32(w(cr, 0x36c)) & ~0x40000u;
    hero_hud_counts2(p);
}

// @gow2 0008d200
void hero_bank_pop2(u32 player, const char* bank) {
    u8* ac = p8(engine::vcall<u32>(creature_of(p8(player)), 13));
    const s32 idx = anim_ctl_bank_index2(ac, engine::name_hash(bank, 0));
    u8* stack = ac + 0xe2;
    const s8 n = s8(stack[4] + 1);
    if (n <= 0) return;
    s32 i = 0;
    while (s8(stack[i]) != s8(idx)) {
        if (++i == n) return;
    }
    const s8 top = s8(stack[4]);
    for (s32 j = i + 1; j <= top; j++) stack[j - 1] = stack[j];
    stack[4] = u8(top - 1);
}

// @gow2 00091190
void hero_bank_push2(u32 player, const char* bank) {
    u8* ac = p8(engine::vcall<u32>(creature_of(p8(player)), 13));
    const s32 idx = anim_ctl_bank_index2(ac, engine::name_hash(bank, 0));
    u8* stack = ac + 0xe2;
    const s8 n = s8(stack[4] + 1);
    for (s32 i = 0; i < n; i++)
        if (s8(stack[i]) == s8(idx)) return;
    stack[4] = u8(n);
    stack[n] = u8(idx);
}

// @gow2 0008ca58
void hero_aura_pick2(u32 player) {
    u8* aura = p8(engine::vcall<u32>(creature_of(p8(player)), 14));
    if (!(u32(H().state) & 0x1c00)) {
        aura_attach2(aura, "ATT_Chains");
        return;
    }
    switch (H().weapon) {
    case 0xf: aura_attach2(aura, "ATT_Hammer"); break;
    case 0x11: aura_attach2(aura, "ATT_Olympus"); break;
    case 0xe: aura_attach2(aura, "ATT_Bone"); break;
    default: break;
    }
}

namespace {
void weapon_bank_set(u32 on, u32 drop, u32 bit, u32 kept, const char* bank) {
    const u32 player = addr_of(H().player.get());
    if (on) {
        if ((u32(H().state) & bit) || kept) return;
        H().state = u32(H().state) | bit;
        hero_bank_push2(player, bank);
        hero_aura_pick2(player);
        return;
    }
    if (drop) hero_bank_pop2(player, bank);
    if (!(u32(H().state) & bit)) return;
    H().state = u32(H().state) & ~bit;
    hero_aura_pick2(player);
}
}

// @gow2 000fbef0
void hero_weapon_bank_bone2(u32 on, u32 drop) { weapon_bank_set(on, drop, 0x400, w(g_0058cd20, 0), "NB_BoneBank"); }
// @gow2 00110854
void hero_weapon_bank_hammer2(u32 on, u32 drop) { weapon_bank_set(on, drop, 0x800, w(g_0058d7f4, 0x248), "NB_HammerBank"); }
// @gow2 0011e50c
void hero_weapon_bank_olympus2(u32 on, u32 drop) { weapon_bank_set(on, drop, 0x1000, w(g_0058dc1c, 8), "NB_OlympusBank"); }

// @gow2 000fc000
engine::WorldLevel* level_sub_weapon_bone2() { return world_wad_level2("WAD_R_SubWeapon"); }
// @gow2 00110964
engine::WorldLevel* level_sub_weapon_hammer2() { return world_wad_level2("WAD_R_SubWeapon"); }
// @gow2 0011e61c
engine::WorldLevel* level_sub_weapon_olympus2() { return world_wad_level2("WAD_R_SubWeapon"); }
// @gow2 00142d70
engine::WorldLevel* level_wind2() { return world_wad_level2("WAD_R_M_Wind"); }

// @gow2 001083cc
void earth_keep2(u32 keep) {
    w(g_0058cfc8, 0x600) = keep;
    if (keep) earth_end2();
}
// @gow2 0010a588
void electric_keep2(u32 keep) {
    w(g_0058d5e8, 0x184) = keep;
    if (keep) electric_end2();
}
// @gow2 001163ac
void bolts_keep2(u32 keep) {
    w(g_0058dad8, 0x74) = keep;
    if (keep) bolts_end2();
}
// @gow2 0011874c
void medusa_keep2(u32 keep) {
    w(g_0058db78, 4) = keep;
    if (keep) medusa_end2();
}
// @gow2 00143048
void wind_keep2(u32 keep) {
    w(g_0058de30, 0x434) = keep;
    if (keep) {
        cutscene_objs_end2();
        level_handles_release2(reinterpret_cast<u8*>(level_wind2()));
    }
}
// @gow2 000fc07c
void bone_keep2(u32 keep) {
    w(g_0058cd20, 0) = keep;
    if (!keep) return;
    hero_weapon_bank_bone2(0, 1);
    if (const u32 o = w(g_0058cd20, 4)) obj_kill(o);
    level_handles_release2(reinterpret_cast<u8*>(level_sub_weapon_bone2()));
}
// @gow2 001109e0
void hammer_keep2(u32 keep) {
    w(g_0058d7f4, 0x248) = keep;
    if (!keep) return;
    hero_weapon_bank_hammer2(0, 1);
    if (const u32 o = w(g_0058d7f4, 0x244)) obj_kill(o);
    level_handles_release2(reinterpret_cast<u8*>(level_sub_weapon_hammer2()));
}
// @gow2 0011e698
void olympus_keep2(u32 keep) {
    w(g_0058dc1c, 8) = keep;
    if (!keep) return;
    hero_weapon_bank_olympus2(0, 1);
    instance_release_slot(g_0058dc1c + 4);
    level_handles_release2(reinterpret_cast<u8*>(level_sub_weapon_olympus2()));
}

// @gow2 0008ba1c
void hero_levels_trophy2() {
    static const struct { u8 at; u16 off; } k[] = {
        {0x8b, 0x260}, {0x8c, 0x264}, {0x8d, 0x268}, {0x8e, 0x270}, {0x8f, 0x274},
        {0x90, 0x278}, {0x91, 0x26c}, {0x92, 0x27c}, {0x89, 0x25c},
    };
    const u8* h = g_005775b8;
    for (const auto& e : k) {
        if (s32(h[e.at]) < s32(u32(w(game(), e.off)))) {
            platform::trophy_unlock(0x12);
            return;
        }
    }
}

// @gow2 00089d8c
s32 hero_all_upgraded2(u32) {
    const u8* h = g_005775b8;
    if (h[0x89] <= 3) return 0;
    for (u32 at : {0x8bu, 0x8du, 0x91u, 0x8eu, 0x8fu, 0x90u}) {
        if (h[at] <= 1) return 0;
    }
    return 1;
}

namespace {
bool item_slot_ready(s32 slot, u32 want, void (*keep)(u32), const char* wad) {
    NamedSlot2* it = level_system2().items[slot].get();
    const u32 fl = it->flags;
    if (!(fl & kSlot2Loaded) || s32(it->arg) != s32(want)) return false;
    if (!(fl & kSlot2Started)) {
        keep(0);
        level_system2().items[slot]->flags = u32(level_system2().items[slot]->flags) | kSlot2Started;
        level_wad_prefill(wad);
    }
    return true;
}
}

// @gow2 0008d340
void hero_items_frame2(u32 player) {
    hero_levels_trophy2();
    HeroState2& h = H();
    u8* g = game();
    h._8b = u8(u32(w(g, 0x260)));
    h._8c = u8(u32(w(g, 0x264)));
    h._8d = u8(u32(w(g, 0x268)));
    h._8e = u8(u32(w(g, 0x270)));
    h._8f = u8(u32(w(g, 0x274)));
    h._90 = u8(u32(w(g, 0x278)));
    h._91 = u8(u32(w(g, 0x26c)));
    h._92 = u8(u32(w(g, 0x27c)));
    h._89 = u8(u32(w(g, 0x25c)));
    h.weapon = u8(u32(w(g, 0x298)));
    LevelSystem2& l = level_system2();

    u32 hero_level = u32(s32(l.hero->index));
    u8* tab = rel12(gbl() + 0xc0);
    u32 high = hero_level << 16;
    if (!(p8(addr_of(tab) + hero_level * 0x24)[0x20] & 2)) {
        hero_level = 0;
        high = 0;
    }
    const u32 blades = u32(h._89) | high;
    u8* aura = p8(engine::vcall<u32>(creature_of(p8(player)), 14));
    NamedSlot2* w0 = l.items[0].get();
    if ((u32(w0->flags) & kSlot2Loaded) && s32(w0->arg) == s32(blades)) {
        if (!(u32(w0->flags) & kSlot2Started)) {
            if (aura_attached_to2(aura, "ATT_Chains")) w(aura, 0x14) = u32(w(aura, 0x14)) & ~1u;
            l.items[0]->flags = u32(l.items[0]->flags) | kSlot2Started;
            level_wad_prefill("WAD_R_Weapon");
        }
    } else {
        const u32 chains = aura_attached_to2(aura, "ATT_Chains");
        if (!aura_put_away2(aura) && chains) {
            aura_put_away_all2(aura);
            g_00577a24 = 1;
        } else if (s32(g_00577a24) != 0) {
            g_00577a24 = s32(g_00577a24) - 1;
        } else {
            if (chains) aura_release2(aura);
            if (u32(g_00577df0) == 0) {
                char name[0x20];
                std::sprintf(name, "R_Weapon%d_", s32(hero_level));   // @lib gow2 00373638 sprintf
                level_item_load2(name, 0, s32(blades));
            }
        }
    }

    const u32 earth = hero_item_byte2(6);
    if (!item_slot_ready(4, earth, earth_keep2, "WAD_R_M_Earth")) {
        if (!w(g_0058cfc8, 0x600)) earth_keep2(1);
        else level_item_load2("R_M_Earth", 4, s32(earth));
    }

    if (u32(g_0057677c) == 0 && ((u32(h.items) & 2) || !(u32(h.items) & 1))) {
        const u32 v = hero_item_byte2(2) | 0x10000u;
        NamedSlot2* it = l.items[5].get();
        if ((u32(it->flags) & kSlot2Loaded) && s32(it->arg) == s32(v)) {
            if (!(u32(it->flags) & kSlot2Started)) {
                electric_keep2(0);
                l.items[5]->flags = u32(l.items[5]->flags) | kSlot2Started;
                level_wad_prefill("WAD_R_M_Elctrc");
                if (h.last_item == 1) h.last_item = 2;
            }
        } else if (!w(g_0058d5e8, 0x184)) {
            electric_keep2(1);
        } else if (w(g_0058dad8, 0x74)) {
            level_item_load2("R_M_Elctrc", 5, s32(v));
        } else {
            bolts_keep2(1);
        }
    } else {
        const u32 v = hero_item_byte2(1);
        NamedSlot2* it = l.items[5].get();
        if ((u32(it->flags) & kSlot2Loaded) && s32(it->arg) == s32(v)) {
            if (!(u32(it->flags) & kSlot2Started)) {
                bolts_keep2(0);
                l.items[5]->flags = u32(l.items[5]->flags) | kSlot2Started;
                level_wad_prefill("WAD_R_M_Lghtn");
                if (h.last_item == 2) h.last_item = 1;
            }
        } else if (!w(g_0058d5e8, 0x184)) {
            electric_keep2(1);
        } else if (!w(g_0058dad8, 0x74)) {
            bolts_keep2(1);
        } else {
            level_item_load2("R_M_Lghtn", 5, s32(v));
        }
    }

    const u32 medusa = hero_item_byte2(0x10);
    if (!item_slot_ready(3, medusa, medusa_keep2, "WAD_R_M_Medusa")) {
        if (!w(g_0058db78, 4)) medusa_keep2(1);
        else level_item_load2("R_M_Medusa", 3, s32(medusa));
    }

    const u32 wind = hero_item_byte2(3);
    if (!item_slot_ready(2, wind, wind_keep2, "WAD_R_M_Wind")) {
        if (!w(g_0058de30, 0x434)) wind_keep2(1);
        else level_item_load2("R_M_Wind", 2, s32(wind));
    }

    const u8 sub = h.weapon;
    const u32 v = hero_item_byte2(sub) | u32(sub) << 16;
    NamedSlot2* it = l.items[1].get();
    if ((u32(it->flags) & kSlot2Loaded) && s32(it->arg) == s32(v)) {
        if (u32(it->flags) & kSlot2Started) return;
        switch (sub) {
        case 0xf: hammer_keep2(0); break;
        case 0x11: olympus_keep2(0); break;
        case 0xe: bone_keep2(0); break;
        default: return;
        }
        l.items[1]->flags = u32(l.items[1]->flags) | kSlot2Started;
        level_wad_prefill("WAD_R_SubWeapon");
        return;
    }
    switch (s32(it->arg) >> 16) {
    case 0xf:
        if (!w(g_0058d7f4, 0x248)) { hammer_keep2(1); return; }
        break;
    case 0x11:
        if (!w(g_0058dc1c, 8)) { olympus_keep2(1); return; }
        break;
    case 0xe:
        if (!w(g_0058cd20, 0)) { bone_keep2(1); return; }
        break;
    default: break;
    }
    if (sub == 0xf) level_item_load2("R_S_Hammer", 1, s32(v));
    else if (sub == 0x11) level_item_load2("R_S_Olympus", 1, s32(v));
    else if (sub == 0xe) level_item_load2("R_S_Bone", 1, s32(v));
}

// @gow2 0008c304
void hero_level_gone2(engine::ObjClass* level) {
    const u32 player = *reinterpret_cast<be<u32>*>(g_005775b8 + 0x3b0);
    if (!player) return;
    if (const u32 actor = *ptr<be<u32>>(player + 4)) engine::vcall<void>(ptr<void>(actor), 9, level);
    held_object_drop2(addr_of(level));
}

// @gow2 00089e74
void story_flags_set_all2(u8*) { H().story_flags = 0x0fffffffffffffffull; }

// @gow2 0008b62c
void hero_weapon_start2(u8* p, s32 drop) {
    const u32 item = H().weapon;
    const u32 b = hero_item_byte2(item);
    u8* rec = p8(u32(g_00576658[1]));
    if (!(u32(w(rec, 0x1c)) & 8) || (b | (item << 16)) != u32(w(rec, 0x18))) return;
    const u32 was = H().state;
    switch (item) {
    case 0xf: hero_weapon_bank_hammer2(1, u32(drop)); break;
    case 0x11: hero_weapon_bank_olympus2(1, u32(drop)); break;
    case 0xe: hero_weapon_bank_bone2(1, u32(drop)); break;
    default: break;
    }
    if ((was & 0x7c00) || !(u32(H().state) & 0x7c00)) return;
    u8* body = p8(engine::vcall<u32>(creature_of(p), 13));
    at<be<u16>>(body, 0xd4) = u16(at<be<u16>>(body, 0xd0));
}

// @gow2 0008b600
void hero_weapon_hide2(u8* p, u32 bits) {
    const u32 st = H().state;
    if (!(st & 0x7c00)) return;
    H().state = st | bits;
    hero_weapon_end2(p, 0);
}

// @gow2 0008b760
void hero_weapon_show2(u8* p, u32 bits) {
    const u32 st = H().state;
    const u32 now = st & ~bits;
    H().state = now;
    if (!(st & 0x6000) || (now & 0x6000)) return;
    hero_weapon_start2(p, 0);
}

// @gow2 0008b794
void player_weapon_step2(u8* p) {
    u8* c = creature_of(p);
    const u32 st = w(c, 0x168);
    const u32 f16c = w(c, 0x16c);
    bool end = false;
    if ((st & 0x400) && (f16c & 0x20)) end = true;
    else if ((st & 0x20) && !(f16c & 0x400) && !(f16c & 0x300)) end = true;
    else if ((st & 0x800) || (st & 0x380) || (st & 0x8000) || (st & 0x4000)) end = true;
    bool ended = false;
    if (end) {
        H().state = u32(H().state) & ~0x6000u;
        hero_weapon_end2(p, 1);
        ended = true;
    } else {
        bool hide = false;
        if (f16c & 4) {
            u8* t = engine::vcall<u8*>(p8(u32(w(c, 0x184))), 33);
            if (!(t[0] & 1)) hide = true;
        }
        if (!hide) {
            const u32 s2 = w(c, 0x168);
            hide = (s2 & 0x400) || (s2 & 0x10) || (u32(w(c, 0x16c)) & 0x80) || (s2 & 0x20) ||
                   (u32(w(c, 0x364)) & 0x4000);
        }
        if (hide) {
            hero_weapon_hide2(p, 0x2000);
        } else {
            hero_weapon_show2(p, 0x2000);
            if (!H()._95 && !(u32(H().state) & 0x6000)) hero_weapon_start2(p, 1);
        }
    }
    bool keep = false;
    if (u32(g_00576758) == 0 && !ended && H()._95) {
        const u32 items = H().items;
        if ((items & 0x2000) || (items & 0x4000) || (items & 0x10000)) {
            keep = true;
            u8* pads = p8(u32(w(p8(u32(w(p, 8))), 4)));
            if ((u32(w(pads, 0x28)) & ~u32(w(pads, 0x2c))) & 2) H().state = u32(H().state) | 0x8000u;
        }
    }
    if (!keep) H().state = u32(H().state) & ~0x8000u;
    if (u32(H().state) & 0x800) hammer_souls_frame_c9();
}

// @gow2 00089c74
void hero_bar3_level_set2(u8*, u32 level) {
    if (level > 4) return;
    H().bar3_level = u8(level);
    w(game(), 0x68) = level & 0xff;
    H().state = u32(H().state) | 0x20;
}

// @gow2 0001aef0
void internal3_vars_write2(engine::ScriptVarTable*, u16 index, u32 value) {
    u8* p = p8(g_00577968);
    auto own = [&](u32 item) {
        if (!p) return;
        if (value) hero_item_give2(p, item, 1, 0);
        else hero_item_take2(p, item, 1, 0);
    };
    auto counted = [&](u32 item) {
        if (!p) return;
        hero_item_give2(p, item, value - hero_item_count2(p, item), 0);
    };
    switch (u16(index - 0x21)) {
    case 0x00:
        if (p) engine::actor_set_164(reinterpret_cast<engine::Actor*>(creature_of(p)), std::bit_cast<f32>(value));
        break;
    case 0x02:
        if (p) H().magic = clamp_to(std::bit_cast<f32>(value), 0.0f, f32(level_value(4, H().magic_level)));
        break;
    case 0x04: own(1); break;
    case 0x05: own(0x10); break;
    case 0x06: own(3); break;
    case 0x07: g_00577db0 = value; break;
    case 0x08: own(0xf); break;
    case 0x09:
        if (!p) break;
        if (u32(g_0057678c) && value == 0) break;
        hero_red_orbs_set2(p, value);
        break;
    case 0x0a: counted(8); break;
    case 0x0b: counted(9); break;
    case 0x10: {
        if (!p) break;
        const u32 m = value > 5 ? 5u : value - 1;
        if (u32(g_0057678c) && m == 0) break;
        H()._89 = u8(m);
        if (u8* g = game()) w(g, 0x25c) = m;
        break;
    }
    case 0x19: own(7); break;
    case 0x29: own(0xb); break;
    case 0x2a: own(6); break;
    case 0x2b: own(0xe); break;
    case 0x2c: own(0x11); break;
    case 0x2d: own(5); break;
    case 0x34: own(2); break;
    case 0x37: own(0xa); break;
    case 0x3d: if (p) hero_health_level_set2(p, value); break;
    case 0x3e: if (p) hero_magic_level_set2(p, value); break;
    case 0x3f: if (p) hero_bar3_level_set2(p, value); break;
    case 0x47: if (p) H()._8a = u8(value); break;
    case 0x48:
        if (p) H().bar3 = clamp_to(std::bit_cast<f32>(value), 0.0f, f32(level_value(8, H().bar3_level)));
        break;
    default: break;
    }
}

// @gow2 0001a66c
void internal3_vars_read2(engine::ScriptVarTable*, u16 index, be<u32>* out) {
    *out = 0u;
    u8* p = p8(g_00577968);
    auto bits = [&](u32 mask) { *out = p ? (u32(H().items) & mask) : 0u; };
    auto top = [&](u32 off, u32 level) { *out = p ? std::bit_cast<u32>(f32(level_value(off, level))) : 0u; };
    switch (u16(index - 0x21)) {
    case 0x00: *out = p ? u32(w(creature_of(p), 0x170)) : 0u; break;
    case 0x01: *out = p ? u32(w(creature_of(p), 0x174)) : 0u; break;
    case 0x02: *out = p ? std::bit_cast<u32>(f32(H().magic)) : 0u; break;
    case 0x03: top(4, H().magic_level); break;
    case 0x04: bits(1); break;
    case 0x05: bits(0x8000); break;
    case 0x06: bits(4); break;
    case 0x07: *out = u32(g_00577db0); break;
    case 0x08: bits(0x4000); break;
    case 0x09: *out = p ? u32(s32(H().orbs)) : 0u; break;
    case 0x0a: *out = p ? u32(hero_item_count2(p, 8)) : 0u; break;
    case 0x0b: *out = p ? u32(hero_item_count2(p, 9)) : 0u; break;
    case 0x0e: *out = u32(s32(s16(u16(g_005434a0)))); break;
    case 0x10: *out = p ? u32(H()._89) + 1 : 1u; break;
    case 0x19: bits(0x40); break;
    case 0x1d:
    case 0x1e: *out = 0u; break;
    case 0x1f: *out = u32(g_00576764); break;
    case 0x29: bits(0x400); break;
    case 0x2a: bits(0x20); break;
    case 0x2b: bits(0x2000); break;
    case 0x2c: bits(0x10000); break;
    case 0x2d: bits(0x10); break;
    case 0x34: bits(2); break;
    case 0x37: bits(0x200); break;
    case 0x3d: *out = p ? u32(H().health_level) : 0u; break;
    case 0x3e: *out = p ? u32(H().magic_level) : 0u; break;
    case 0x3f: *out = p ? u32(H().bar3_level) : 0u; break;
    case 0x48: *out = p ? std::bit_cast<u32>(f32(H().bar3)) : 0u; break;
    case 0x49: top(8, H().bar3_level); break;
    default: break;
    }
}

// @gow2 00090290
void hero_state_restore2(u8* p) {
    HeroState2& h = H();
    u8* g = game();
    static const u16 kFrom[9] = {0x238, 0x23c, 0x240, 0x244, 0x24c, 0x250, 0x254, 0x248, 0x258};
    for (u32 i = 0; i < 9; ++i) h.counts[i] = u16(u32(w(g, kFrom[i])));
    const s32 kept = s32(u32(w(g, 0x234)));
    if (kept >= 0) {
        hero_red_orbs_set2(p, u32(kept));
        g = game();
    }
    w(g, 0x234) = u32(-1);
    g = game();
    if (s32(u32(w(g, 0x234))) != s32(h.orbs)) {
        w(g, 0x234) = u32(s32(h.orbs));
        w(g, 0x318) = 2u;
        game_prompts_redraw2(addr_of(g));
        g = game();
    }
    h.state = u32(h.state) | 0x20u;
    for (u32 i = 0; i < 6; ++i) {
        const u8 bit = u8(2u << i);
        if (s32(u32(w(g, 0x280 + 4 * i))) == 2) h.unlocked = u8(h.unlocked | bit);
        else h.unlocked = u8(h.unlocked & ~bit);
    }
    hero_unlocks_apply2(p);
}

// @gow2 0008af98
void hero_red_orbs_set2(u8* p, u32 orbs) {
    if (orbs > 999998) orbs = 999999;
    H().orbs = s32(orbs);
    if (u32(w(p8(u32(g_00576730)), 4)) != 0) return;
    if (orbs + u32(u16(H().counts[0])) <= 0xabd) return;
    const HeroState2& h = H();
    if (h._89 || h._8b || h._8c || h._8e || h._8f || h._90 || h._91 || h._92) return;
    if (!story_flag_test2(p, 0x12)) game_play_sound2(game(), 0, "SND_LEVELUPCARD");
    player_hint2(p, 0x12);
}

// @gow2 0008cc6c
void magic_spend2(u8* p, f32 v) {
    if (u32(g_00576770) && !(u32(w(creature_of(p), 0x168)) & 0x4000)) return;
    const u8* row = reinterpret_cast<const u8*>(reinterpret_cast<uintptr_t>(rel12(gbl() + 0xc4)) +
                                                uintptr_t(s32(s16(u16(g_005434a0))) * 0x38));
    const f32 cost = v * f32(*reinterpret_cast<const be<f32>*>(row + 8));
    const f32 r = cost + 0.5f;
    s32 n;
    if (!(r == r) || r <= -2147483648.0f) n = s32(0x80000000u);
    else if (r >= 2147483648.0f) n = 0x7fffffff;
    else n = s32(r);
    stat_add2(0xc, n);
    f32 m = f32(H().magic) - cost;
    const f32 top = f32(level_value(4, H().magic_level));
    if (m <= 0.0f) m = 0.0f;
    if (m >= top) m = top;
    H().magic = m;
}

// @gow2 0009002c
void hero_orbs_gain2(u8* p, f32 health, f32 magic, f32 rage, f32 red) {
    if (health > 0.0f) {
        u8* c = creature_of(p);
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), health + f32(f(c, 0x170)));
        stat_add2(5, s32(health));
        player_hint2(p, 0x11);
    }
    if (magic > 0.0f) {
        f32 m = magic + f32(H().magic);
        const f32 top = f32(level_value(4, H().magic_level));
        if (m <= 0.0f) m = 0.0f;
        if (m >= top) m = top;
        H().magic = m;
        stat_add2(6, s32(magic));
        player_hint2(p, 0x14);
    }
    if (rage > 0.0f) {
        rage_add2(p, rage, 1);
        stat_add2(7, s32(rage));
        player_hint2(p, 0x16);
    }
    if (red > 0.0f) {
        const s32 n = s32(s64(red));
        hero_red_orbs_set2(p, u32(n + s32(H().orbs)));
        stat_add2(4, n);
        u8* g = game();
        if (u32(w(g, 0x234)) != u32(s32(H().orbs))) {
            w(g, 0x234) = u32(s32(H().orbs));
            w(g, 0x318) = 2u;
            game_prompts_redraw2(addr_of(g));
        }
        player_hint2(p, 2);
    }
    H().state = u32(H().state) | 0x20;
}

// @gow2 0008fc8c
void player_combo_reward2(u8* p, u8* reward) {
    const s32 orbs = s16(u16(*reinterpret_cast<be<u16>*>(reward)));
    *reinterpret_cast<be<s32>*>(p + 0x184) = orbs;
    *reinterpret_cast<be<s32>*>(p + 0x188) = s16(u16(*reinterpret_cast<be<u16>*>(reward + 2)));
    auto& red = *reinterpret_cast<be<u32>*>(g_005775b8 + 0x70);
    hero_red_orbs_set2(p, u32(red) + u32(orbs));
    stat_add2(4, s32(*reinterpret_cast<be<s32>*>(p + 0x184)));
    u8* g = p8(g_005761f4);
    if (u32(*reinterpret_cast<be<u32>*>(g + 0x234)) != u32(red)) {
        *reinterpret_cast<be<u32>*>(g + 0x234) = u32(red);
        *reinterpret_cast<be<u32>*>(g + 0x318) = 2u;
        game_prompts_redraw2(addr_of(g));
    }
    const s32 st = s32(*reinterpret_cast<be<s32>*>(reward + 4));
    if (st != -1) stat_add2(u32(st - 7), 1);
}

void magic_instances_set2(u32 on);   // 0x10f314
void creature_movement_init2(u8* c); // 0x9ca60

// @gow2 00095224
void player_state_restore2(const u8* src) {
    u8* hs = g_005775b8;
    u8* pl = p8(u32(g_00577968));
    const u32 deaths = w(hs, 0x58);
    const u64 flags = u64(at<be<u64>>(hs, 0x40));
    u8* c = creature_of(pl);
    hero_stats_reset2(pl);
    std::memmove(hs, src, 0xa0);   // @lib gow2 0036b3a4 memmove
    const bool restart = u32(g_00577e1c) == 0 && u32(g_00576688) == 0;
    if (restart) {
        w(hs, 0x58) = deaths;
        at<be<u64>>(hs, 0x40) = flags;
    } else {
        w(hs, 0x58) = 0u;
    }
    std::memcpy(c + 0x10, hs, 0x40);
    engine::vcall<void>(c, 5, hs);
    w(c, 0x168) = 0u;
    w(c, 0x16c) = 0u;
    w(c, 0x168) = u32(w(hs, 0x48));
    w(c, 0x16c) = u32(w(hs, 0x4c));
    f(c, 0x174) = f32(level_value(0, hs[0x86]));
    f32 h;
    if (u32(g_00577e1c) != 0 || u32(g_00576688) != 0) {
        h = f(hs, 0x5c);
        if (h <= 2.0f) h = 2.0f;
    } else {
        const f32 saved = f(hs, 0x5c);
        h = saved > 25.0f ? saved : 25.0f;
        const u32 n = w(hs, 0x58);
        if (n > 3) {
            const f32 more = std::fmaf(f32(u32(n - 3)), 10.0f, h);
            const f32 max = f(c, 0x174);
            h = more < max ? more : max;
            if (!(saved >= 75.0f) && h >= 75.0f) h = 75.0f;
        }
    }
    f(hs, 0x5c) = h;
    engine::actor_set_164(reinterpret_cast<engine::Actor*>(c), h);
    if (u32(w(hs, 0x54)) & 0x40)
        w(c, 0x36c) = u32(w(c, 0x36c)) | 0x40000u;
    else
        w(c, 0x36c) = u32(w(c, 0x36c)) & ~0x40000u;
    magic_instances_set2((u32(w(hs, 0x54)) & 0x10) ? 1u : 0u);
    creature_movement_init2(c);
    u8* g = game();
    w(g, 0x14) = 0xffffffffu;
    w(g, 0x18) = 0xffffffffu;
    w(g, 0x1c) = 0xffffffffu;
    w(g, 0x234) = 0xffffffffu;
    auto shown = [&](u32 off, u32 state_off, s32 v) {
        u8* gg = game();
        if (s32(u32(w(gg, off))) == v) return;
        w(gg, off) = u32(v);
        w(gg, state_off) = 2u;
        game_prompts_redraw2(addr_of(gg));
    };
    shown(0x14, 0x30c, s32(f32(f(hs, 0x5c))));
    shown(0x18, 0x310, s32(f32(f(hs, 0x60))));
    shown(0x1c, 0x314, s32(f32(f(hs, 0x64))));
    w(game(), 0x38) = u32(s32(f32(f(hs, 0x68))));
    shown(0x234, 0x318, s32(u32(w(hs, 0x70))));
    w(hs, 0xa0) = u32(w(hs, 0xa0)) | 0x20u;
    hero_hud_counts2(pl);
}

// @gow2 00142dec
void scr_wind_show_bow_release2(engine::C4Obj*) {
    u8& users = g_0058de30[0x430];
    users = u8(users - 1);
    if (s8(users) != 0) return;
    const u32 pl = g_00577968;
    if (!pl) return;
    hero_aura_pick2(pl);
    u8* c = p8(w(p8(pl), 4));
    w(c, 0x364) = u32(w(c, 0x364)) & ~1u;
    hero_bank_pop2(pl, "NB_WindBank");
}

// @gow2 00143528
void scr_wind_show_bow2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    const u32 pl = g_00577968;
    if (!pl) return;
    u8* c = p8(w(p8(pl), 4));
    if (!(u32(*reinterpret_cast<be<u16>*>(o + 0x2c)) & 0x4000)) {
        *reinterpret_cast<be<u16>*>(o + 0x2c) = 0x4000;
        reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(scr_wind_show_bow_release2));
        u8& users = g_0058de30[0x430];
        users = u8(users + 1);
        if (s8(users) == 1) {
            aura_attach2(engine::vcall<u8*>(c, 14), "ATT_WindBow");
            hero_bank_push2(pl, "NB_WindBank");
            u8* t = engine::vcall<u8*>(c, 12);
            u8* in = p8(w(c, 4));
            const u8* m = in + 0x20;
            if (s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) != -1) {
                if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
                    engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
                m = in + 0x70;
            }
            f(t, 0x20) = -f32(*reinterpret_cast<const be<f32>*>(m + 0x20));
            f(t, 0x24) = -f32(*reinterpret_cast<const be<f32>*>(m + 0x24));
            f(t, 0x28) = -f32(*reinterpret_cast<const be<f32>*>(m + 0x28));
            w(t, 0x2c) = 0u;
        }
    }
    if (!(u32(w(c, 0x364)) & 1)) {
        w(c, 0x2e0 + 0xc) = 0u;
        w(c, 0x2e0) = 0u;
        w(c, 0x2e0 + 4) = 0u;
        w(c, 0x2e0 + 8) = 0u;
    }
    w(c, 0x364) = u32(w(c, 0x364)) | 1u;
    if (u32(w(g_0058de30, 0x434)) == 0 && cutscene_objs_live2()) return;
    aura_release2(engine::vcall<u8*>(c, 14));
}

}
