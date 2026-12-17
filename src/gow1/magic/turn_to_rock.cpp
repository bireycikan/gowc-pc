#include "gow1/game/actor.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include "gow1/engine/instance.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/orb/effect_handle.h"

extern "C" {
extern gowc::bep<void> g_0053a6b4;
extern gowc::be<gowc::u32> g_player_obj;
}

namespace gowc::rope {
struct Creature;
void creature_set_health(f32 h, Creature* s);              // 0x819e8
void creature_release_spawned(Creature* s, u32 keep);      // 0x84058
engine::Node* creature_spawn_object(Creature* c);          // 0x84c04
}

namespace gowc::magic {

using engine::C4Obj;

bep<engine::Node> g_rock_statue;   // @gow1 00562568

void scr_turn_to_rock_statue(C4Obj* o);   // 0xfc290
void rock_statue_break();                 // 0xfc1ec
void scr_un_freeze(C4Obj* o);             // 0xfc178
void scr_turn_to_rock(C4Obj* o);          // 0xfc448

namespace {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

u8* player_obj() { return ptr<u8>(u32(g_player_obj)); }
u8* player_creature() { return ptr<u8>(u32(fld<be<u32>>(player_obj(), 4))); }

u8* handle_obj(u32 h) {
    if (h & 0xe0000000) return nullptr;
    const u32 e = addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12;
    if (u32(*ptr<be<u32>>(e)) != h) return nullptr;
    return ptr<u8>(u32(*ptr<be<u32>>(e + 8)));
}

void post(void* in, u16 type) {
    engine::InstanceEvent m;
    m.type = type;
    m.a = 0, m.b = 0, m.c = 0, m.d = 0;
    engine::message_post(g_006cffd0[21].get(), in, &m);
}

u8* rock_creature(C4Obj* o) {
    u8* c = handle_obj(fld<be<u32>>(o, 0x60));
    if (player_creature() == c) fld<be<u32>>(player_obj(), 0x50) = 0;
    return c;
}

bool stone_level(u8* creature, f32* out) {
    u8* ctl = engine::vcall<u8*>(creature, 11);
    if (!ctl) return false;
    *out = fld<be<f32>>(ptr<u8>(u32(fld<be<u32>>(ctl, 0xc4))), 0x20);
    return true;
}

}

// @gow1 000fc178
void scr_un_freeze(C4Obj*) {
    u8* c = player_creature();
    post(ptr<void>(u32(fld<be<u32>>(c, 4))), 0x40c);
    rope::creature_release_spawned(reinterpret_cast<rope::Creature*>(c), 1);
}

// @gow1 000fc1ec
void rock_statue_break() {
    if (!g_rock_statue) return;
    u8* c = player_creature();
    post(g_rock_statue.get(), 0x3f7);
    rope::creature_set_health(fld<be<f32>>(c, 0x274), reinterpret_cast<rope::Creature*>(c));
    engine::actor_wake(reinterpret_cast<engine::PhysActor*>(c));
    g_rock_statue = nullptr;
}

// @gow1 000fc290
void scr_turn_to_rock_statue(C4Obj* o) {
    u8* c = rock_creature(o);
    f32 level;
    if (!stone_level(c, &level) || !(level > 0.99f)) return;
    void* in = ptr<void>(u32(fld<be<u32>>(c, 4)));
    const bool is_player = addr_of(in) == u32(fld<be<u32>>(player_creature(), 4));
    engine::Node* statue = rope::creature_spawn_object(reinterpret_cast<rope::Creature*>(c));
    if (is_player) g_rock_statue = statue;
    else if (!statue) post(in, 0x405);
    o->delay = -1;
}

// @gow1 000fc448
void scr_turn_to_rock(C4Obj* o) {
    u8* c = rock_creature(o);
    f32 level;
    if (!stone_level(c, &level)) return;
    const u16 hb = fld<be<u16>>(ptr<u8>(u32(fld<be<u32>>(o, 0x64))), 4);
    const u32 bits = (u32(hb) << 16 & 0x80000000u) | (u32(hb) << 13 & 0x0fffe000u);
    if (!(std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u) < level)) return;
    auto* in = ptr<engine::Instance>(u32(fld<be<u32>>(c, 4)));
    const char* name = reinterpret_cast<const char*>(ptr<u8>(u32(fld<be<u32>>(ptr<u8>(u32(fld<be<u32>>(c, 0x2fc))), 8)))) + 0x38;
    if (name[0]) {
        orb::AnimEffectHandle* a = orb::anim_effect_handle_alloc();
        orb::anim_effect_construct_named_identity(a, name);
        if (s32(u32(a->flags)) >= 0) {
            engine::Instance* ai = a->instance.get();
            ai->local = in->local;
            engine::node_touch(ai);
        }
    }
    o->run = scr_turn_to_rock_statue;
}

}
