#include "gow1/engine/c30_factory.h"
#include <cmath>
#include <cstring>
#include <initializer_list>

#include "sdk/libc.h"
#include "gow1/foe/actor_util.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/foe/enemy_ai_util.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/level_system.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_0056096c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b180;
extern gowc::bep<void> g_0053a6b4;
extern gowc::u8 g_0053aaa4[];
}

namespace gowc::engine {
struct C26Obj;
void c26_obj_stop_sound(C26Obj* o, const ObjDef* sound);   // 0x1aea30
}

namespace gowc::foe {

using engine::Instance;
using ai_util::fld;

namespace {

struct WpnSlot {
    bep<Instance> attachment;   // 0x00
    be<s32> joint;              // 0x04
    bep<u8> effect;             // 0x08
    be<u32> flags;              // 0x0c
    bep<u8> rings[5];           // 0x10
    be<u32> handle;             // 0x24
    be<u32> sound;              // 0x28
    be<s32> _2c;                // 0x2c
    be<u32> stamp;              // 0x30
};
GOWC_SIZE(WpnSlot, 0x34);

struct WpnAura {
    bep<const void> vt;         // 0x00
    WpnSlot slots[2];           // 0x04
    be<s32> weapon;             // 0x6c
    bep<u8> owner;              // 0x70
    be<u32> flags;              // 0x74
};
GOWC_SIZE(WpnAura, 0x78);

WpnAura* view(game::CreatureAura* a) { return reinterpret_cast<WpnAura*>(a); }

s32 owner_state(const WpnAura* a) { return s32(u32(*reinterpret_cast<const be<u32>*>(a->owner.get() + 0x160))); }
Instance* owner_instance(const WpnAura* a) { return reinterpret_cast<bep<Instance>*>(a->owner.get() + 4)->get(); }

engine::ObjClass* cls(u32 i) { return g_006cffd0[i].get(); }

void level_enter(engine::ObjHdr* h) {
    engine::ObjClass* c = cls(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(h) + 2)));
    c->vt->slot_40(c, h);
}

}

// @gow1 000bd738
void weapon_ring_add(WpnSlot* s, s32 list, void* obj) {
    u8* head = s->rings[list].get();
    if (!head) {
        head = static_cast<u8*>(mem::alloc(8));
        reinterpret_cast<be<u32>*>(head)[1] = addr_of(head);
        reinterpret_cast<be<u32>*>(head)[0] = addr_of(head);
        s->rings[list] = head;
    }
    auto* n = static_cast<be<u32>*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    n[2] = addr_of(obj);
    n[1] = 0;
    const u32 last = reinterpret_cast<be<u32>*>(head)[1];
    n[0] = addr_of(head);
    reinterpret_cast<be<u32>*>(head)[1] = addr_of(n);
    n[1] = last;
    *ptr<be<u32>>(last) = addr_of(n);
}

// @gow1 000be30c
void weapon_slot_scan(WpnSlot* s) {
    for (bep<u8>& r : s->rings) r = nullptr;
    Instance* in = s->attachment.get();
    for (void* link = in->children[engine::child_slot(30)].get(); link; link = *static_cast<bep<void>*>(link)) {
        u8* o = static_cast<u8*>(link) - 0x1c;
        if (engine::obj_type(fld<be<u32>>(o, 8)) == 0xb) weapon_ring_add(s, 0, o);
    }
    for (void* link = s->attachment->children[engine::child_slot(30)].get(); link;
         link = *static_cast<bep<void>*>(link)) {
        u8* o = static_cast<u8*>(link) - 0x1c;
        if (engine::obj_type(fld<be<u32>>(o, 8)) > 10) continue;
        const char* name = reinterpret_cast<const char*>(fld<bep<u8>>(fld<bep<u8>>(o, 0xa8).get(), 0x1c).get() + 0x28);
        if (sdk::strnicmp(name, "blooddrip", 9) == 0) weapon_ring_add(s, 1, o);
        else if (sdk::strnicmp(name, "bloodspray", 10) == 0) weapon_ring_add(s, 2, o);
        else if (sdk::strnicmp(name, "flame", 5) == 0) weapon_ring_add(s, 3, o);
    }
    trail_off(reinterpret_cast<u8*>(s), 0);
    trail_off(reinterpret_cast<u8*>(s), 3);
}

// @gow1 000bda94
void weapon_slot_attach(WpnAura* a, s32 i, s32 joint) {
    Instance* in = a->slots[i].attachment.get();
    if (!in || s32(s16(in->joint)) == joint) return;
    Instance* owner = owner_instance(a);
    if (in->owner) engine::instance_detach(owner, in);
    if (joint != -1) engine::instance_attach(owner, in, s16(joint));
}

// @gow1 000be4f8
void weapon_slot_load(WpnAura* a, s32 i, const char* name) {
    if (!name || !*name || !engine::find_named(name)) return;
    if (engine::instance_cache_free_named(name) == 0) engine::instance_cache_prefill_named(name, 1);
    Instance* in = engine::instance_from_name(name);
    WpnSlot* s = &a->slots[i];
    if (void* link = in->children[engine::child_slot(15)].get()) {
        if (u8* part = static_cast<u8*>(link) - 0x14) {
            auto& set = *reinterpret_cast<be<u64>*>(static_cast<u8*>(link) + 0xac);
            auto& clr = *reinterpret_cast<be<u64>*>(static_cast<u8*>(link) + 0xb4);
            set = u64(set) | 0x2000000000000000ull;
            clr = u64(clr) & ~0x2000000000000000ull;
            engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(part), 0x40);
        }
    }
    fld<be<u32>>(in, 0xec) = u32(fld<be<u32>>(in, 0xec)) | 0x100;
    s->attachment = in;
    weapon_slot_attach(a, i, s->joint);
    weapon_slot_scan(s);
}

// @gow1 000bd168
void weapon_unstow(WpnAura* a) {
    a->flags = u32(a->flags) & ~2u;
    a->slots[0].flags = u32(a->slots[0].flags) & ~1u;
    a->slots[1].flags = u32(a->slots[1].flags) & ~1u;
}

namespace {

template <class T>
T& efld(u8* e, u32 off) { return *reinterpret_cast<T*>(e + off); }

struct BatchDef {
    engine::ObjDef def;          // 0x00
    be<u32> _10;                 // 0x10
    engine::HeapArray mats;      // 0x14
    be<u32> _2c;                 // 0x2c
    be<u32> _30;                 // 0x30
    be<u32> _34;                 // 0x34
};
GOWC_SIZE(BatchDef, 0x38);

struct TrailSrc {
    engine::ObjDefSrc src;       // 0x00
    be<u32> _50;                 // 0x50
    u8 _54;                      // 0x54
    u8 _55[0x17];
    be<f32> _6c;                 // 0x6c
};
GOWC_SIZE(TrailSrc, 0x70);

BatchDef* batch_def_make(void* material, u32 sub, u32 xform, u32 f10, u32 f2c, u32 f30, u32 f34) {
    auto* d = static_cast<BatchDef*>(mem::alloc(sizeof(BatchDef)));
    d->def.id = 0x1c;
    d->def._04 = 0;
    engine::heap_array_init(&d->mats, &engine::g_class8_array_vt, 1);
    d->def.joint = s16(sub >> 16);
    d->def.sub = s16(sub & 0xffff);
    d->def.xform = xform;
    d->_10 = f10;
    d->_2c = f2c;
    d->_30 = f30;
    d->_34 = f34;
    engine::heap_array_push(&d->mats, addr_of(material));
    return d;
}
u8* batch_create(BatchDef* d) {
    engine::ObjClass* c = cls(u16(u32(d->def.id)));
    return reinterpret_cast<u8*>(c->vt->create(c, &d->def));
}

void part_on(u8* b, u64 bits) {
    auto& set = *reinterpret_cast<be<u64>*>(b + 0xc0);
    auto& clr = *reinterpret_cast<be<u64>*>(b + 0xc8);
    set = u64(set) | bits;
    clr = u64(clr) & ~bits;
}
void part_off(u8* b, u64 bits) {
    auto& set = *reinterpret_cast<be<u64>*>(b + 0xc0);
    auto& clr = *reinterpret_cast<be<u64>*>(b + 0xc8);
    set = u64(set) & ~bits;
    clr = u64(clr) & ~bits;
}

void batch_def_swap(u8* holder, void* m) {
    auto* a = reinterpret_cast<engine::HeapArray*>(holder + 0x14);
    u8* data = a->data.get();
    u8* end = data + u32(a->count) * 4;
    if (end - 4 != data) std::memmove(data, data + 4, size_t(end - (data + 4)));
    a->count = u32(a->count) - 1;
    engine::heap_array_push(a, addr_of(m));
}

void slot_free_rings(WpnSlot* s) {
    for (bep<u8>& r : s->rings) {
        if (u8* head = r.get()) {
            auto next_of = [](u8* n) { return ptr<u8>(u32(*reinterpret_cast<be<u32>*>(n))); };
            u8* n = next_of(head);
            while (n != head) {
                u8* after = next_of(n);
                mem::pool_free(mem::g_heaps.pool_12.get(), n);
                n = after;
            }
            reinterpret_cast<be<u32>*>(head)[1] = addr_of(head);
            reinterpret_cast<be<u32>*>(head)[0] = addr_of(head);
            mem::free_checked(head);
        }
        r = nullptr;
    }
}
void slot_attachment_hide(Instance* in) {
    if (!in) return;
    for (u32 c : {0xfu, 0x27u, 0x11u, 0x1eu}) engine::instance_deactivate_class(in, c);
}

}

// @gow1 000c33ec
void blades_rewind(u8* e) {
    const s16 j = efld<be<s16>>(e, 0x8c);
    efld<be<f32>>(e, 0xa4) = 100.0f;
    efld<be<s16>>(e, 0x92) = 0;
    for (u32 off = 0x94; off <= 0xa0; off += 4) efld<be<f32>>(e, off) = 1.0f;
    efld<be<u32>>(e, 0xa8) = 0;
    auto* m = reinterpret_cast<engine::Mat4*>(e);
    if (j == -1) {
        for (u32 k = 0; k < 16; ++k) m->m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
    } else {
        u8* owner = efld<bep<u8>>(e, 0x80).get();
        engine::Model* model = reinterpret_cast<bep<Instance>*>(owner + 4)->get()->model.get();
        if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
        *m = model->world_joints.get()[j];
    }
    for (u32 k = 0; k < 4; ++k) efld<be<f32>>(e, 0x40 + k * 4) = f32(m->m[12 + k]);
    if (u8* light = efld<bep<u8>>(e, 0xac).get()) fld<be<u32>>(light, 0xe0) = 0;
}

// @gow1 000c2c20
void blades_set_look(u8* e, const char* blade, const char* trail, const char* link, const char* glow) {
    auto* world = static_cast<engine::World*>(static_cast<engine::ClassSet*>(static_cast<void*>(cls(27))));
    const engine::Bank& bank = world->banks.get()[u32(world->bank)];
    engine::ObjHdr* h = bank.items.get()[u32(world->base_slot)].get();
    auto* base = h ? reinterpret_cast<engine::LevelClass*>(reinterpret_cast<u8*>(h) - 4) : nullptr;
    u8* lvl = reinterpret_cast<u8*>(engine::level_class_find(base, "WAD_R_Wpn"));
    level_enter(reinterpret_cast<engine::ObjHdr*>(lvl + 4));

    void* m = engine::find_named(trail);
    u8* trail_obj = efld<bep<u8>>(e, 0xb4).get();
    batch_def_swap(fld<bep<u8>>(fld<bep<u8>>(trail_obj, 0x174).get(), 0x1c).get(), m);
    batch_def_swap(efld<bep<u8>>(e, 0xbc).get(), m);
    m = engine::find_named(link);
    batch_def_swap(fld<bep<u8>>(efld<bep<u8>>(e, 0xc0).get(), 0x1c).get(), m);
    m = engine::find_named(glow);
    batch_def_swap(fld<bep<u8>>(efld<bep<u8>>(e, 0xc8).get(), 0x1c).get(), m);

    u8* owner = efld<bep<u8>>(e, 0x80).get();
    auto* aura = view(engine::vcall<game::CreatureAura*>(owner, 13));
    const s16 idx = efld<be<s16>>(e, 0x90);
    WpnSlot* s = &aura->slots[idx];
    slot_free_rings(s);
    Instance* old = s->attachment.get();
    const engine::Mat4 local = old->local;
    engine::instance_def_release(old);
    if (engine::instance_cache_free_named(blade) == 0) engine::instance_cache_prefill_named(blade, 1);
    Instance* in = engine::instance_from_name(blade);
    s->attachment = in;
    engine::instance_attach(owner_instance(aura), in, -1);
    in->local = local;
    engine::node_touch(in);
    if (!(u32(s->flags) & 2)) slot_attachment_hide(in);
    weapon_slot_scan(s);
    weapon_ring_add(s, 0, trail_obj);
    efld<be<u32>>(e, 0xac) = 0;
    if (idx == 0) {
        efld<be<u32>>(e, 0xac) = addr_of(engine::find_named("LeftBladeLight"));
        fld<be<u32>>(in, 0xec) = u32(fld<be<u32>>(in, 0xec)) | 0x100;
    } else {
        efld<be<u32>>(e, 0xac) = addr_of(engine::find_named("RightBladeLight"));
        fld<be<u32>>(in, 0xec) = u32(fld<be<u32>>(in, 0xec)) | 0x200;
    }
    if (u8* light = efld<bep<u8>>(e, 0xac).get()) {
        weapon_ring_add(s, 4, light);
        fld<be<u32>>(light, 0xe0) = 0;
    }
    efld<be<u32>>(e, 0xa8) = u32(efld<be<u32>>(e, 0xa8)) & ~4u;
    cls(27)->vt->slot_44(cls(27));
}

// @gow1 000c33c4
void blades_look_chaos(u8* e) { blades_set_look(e, "goMAIblade", "MAT_swordtrail", "MAT_chainlink", "MAT_chainglow"); }

// @gow1 000c33d8
void blades_look_god(u8* e) {
    blades_set_look(e, "goMAIgodblade", "MAT_godswordtrail", "MAT_godchainlink", "MAT_godchainglow");
}

// @gow1 000c4278 @gow1 000c35cc
void blades_construct(u8* e, u8* owner, s32 slot, const char* a, const char* b, const char* joint, const char* c,
                      const char* d) {
    efld<be<u32>>(e, 0x80) = addr_of(owner);
    engine::Model* model = reinterpret_cast<bep<Instance>*>(owner + 4)->get()->model.get();
    auto find = [&](const char* name) { return s16(engine::model_find_joint(model, engine::name_hash(name, 0))); };
    efld<be<s16>>(e, 0x84) = find(a);
    efld<be<s16>>(e, 0x86) = find(b);
    efld<be<s16>>(e, 0x88) = find(joint);
    efld<be<s16>>(e, 0x8a) = find(c);
    efld<be<s16>>(e, 0x8c) = find(d);
    efld<be<s16>>(e, 0x8e) = find("Pelvis");
    efld<be<s16>>(e, 0x90) = s16(slot);

    TrailSrc src{};
    src.src.id = 0x000b001e;
    src.src._04 = 0xffffffffu;
    src.src.joint = 0;
    src.src.sub = -1;
    src.src._0c = 0;
    for (u32 k = 0; k < 16; ++k) src.src.local.m[k] = (k % 5 == 0) ? 1.0f : 0.0f;
    src._50 = 0x70;
    src._54 = 0;
    src._6c = 2.0f;
    void* tdef = mem::heap_alloc(mem::heap_current(), 100, 0x10);
    engine::trail_def_init(static_cast<u8*>(tdef), reinterpret_cast<const u8*>(&src), 3);
    efld<be<u32>>(e, 0xb0) = addr_of(tdef);
    engine::ObjClass* tc = cls(u16(*reinterpret_cast<be<u16>*>(static_cast<u8*>(tdef) + 2)));
    auto* t = reinterpret_cast<u8*>(tc->vt->create(tc, static_cast<engine::ObjDef*>(tdef)));
    u8* thdr = nullptr;
    if (!t) {
        efld<be<u32>>(e, 0xb4) = 0;
    } else {
        efld<be<u32>>(e, 0xb4) = addr_of(t) - 8;
        if (addr_of(t) - 8 != 0) thdr = t;
    }
    engine::ObjClass* ac = cls(u16(*reinterpret_cast<be<u16>*>(thdr + 2)));
    ac->vt->activate(ac, reinterpret_cast<engine::ObjHdr*>(thdr));

    BatchDef* bd = batch_def_make(engine::find_named("MAT_swordtrail"), 9, 0x52, 0x54, 0x20, 0x10, 1);
    efld<be<u32>>(e, 0xbc) = addr_of(bd);
    u8* bt = batch_create(bd);
    efld<be<u32>>(e, 0xb8) = addr_of(bt);
    part_off(bt, 0x804);
    part_on(bt, 0x20000);
    part_off(bt, 0x4);
    part_on(bt, 0x1000);
    fld<be<u32>>(bt, 0xd4) = 3;
    engine::c13_part_set_layer_mode(reinterpret_cast<engine::C13Part*>(bt), 2);

    efld<be<u32>>(e, 0xd4) = 0x44;
    efld<be<u32>>(e, 0xd0) = 2;
    void* link_mat = engine::find_named("MAT_chainlink");
    bd = batch_def_make(link_mat, 9, 0x52, 0x54, 0x20, efld<be<u32>>(e, 0xd4), efld<be<u32>>(e, 0xd0));
    efld<be<u32>>(e, 0xc4) = addr_of(bd);
    u8* bl = batch_create(bd);
    efld<be<u32>>(e, 0xc0) = addr_of(bl);
    part_off(bl, 0x804);
    part_on(bl, 0x1000);
    part_on(bl, 0x2000000000000000ull);
    engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(bl), 0x40);

    void* glow_mat = engine::find_named("MAT_chainglow");
    bd = batch_def_make(glow_mat, 9, 0x52, 0x54, 0x20, efld<be<u32>>(e, 0xd4), efld<be<u32>>(e, 0xd0));
    efld<be<u32>>(e, 0xcc) = addr_of(bd);
    u8* bg = batch_create(bd);
    efld<be<u32>>(e, 0xc8) = addr_of(bg);
    part_off(bg, 0x804);
    part_on(bg, 0x20000);
    part_off(bg, 0x4);
    part_on(bg, 0x1000);
    part_on(bg, 0x2000000000000000ull);
    engine::c13_part_mask(reinterpret_cast<engine::C13Part*>(bg), 0x40);
    fld<be<u32>>(bg, 0xb8) = 0;
    fld<be<u32>>(bg, 0xb0) = 0;
    fld<be<u32>>(bg, 0xb4) = 0;

    efld<be<u32>>(e, 0xe0) = 3;
    efld<be<u32>>(e, 0xe4) = 0xe5;
    void* st_mat = engine::find_named("MAT_stencil");
    bd = batch_def_make(st_mat, 1, 5, 0x44, 0x10, efld<be<u32>>(e, 0xe4), efld<be<u32>>(e, 0xe0));
    efld<be<u32>>(e, 0xdc) = addr_of(bd);
    u8* bs = batch_create(bd);
    efld<be<u32>>(e, 0xd8) = addr_of(bs);
    fld<be<u32>>(bs, 0x148) = 1;
    part_off(bs, 0x804);
    efld<be<u32>>(e, 0xac) = 0;
    blades_rewind(e);
    blades_look_chaos(e);
}

// @gow1 000bea30
void aura_set_weapon(game::CreatureAura* aura, s32 id) {
    WpnAura* a = view(aura);
    bool force = false, allow = true;
    if (owner_state(a) < 0) {
        game::ItemSlot* w = game::g_level_system.items[0].get();
        if ((u32(w->flags) & 2) && s32(g_0053aaa4[0x7d]) == s32(s16(u16(w->number)))) {
            force = allow = !(u32(a->flags) & 1);
        } else {
            force = allow = false;
        }
    }
    if (!force && (s32(a->weapon) == id || !allow)) return;

    a->weapon = id;
    game::aura_release(aura);
    if (id == -1) return;
    u8* t = reinterpret_cast<u8*>(vfs::template_instance(g_0056096c.get(), u16(id), true));
    Instance* oin = owner_instance(a);
    engine::Model* model = oin->model.get();
    const bool hero = owner_state(a) < 0;
    if (hero) {
        a->flags = u32(a->flags) | 1;
        weapon_unstow(a);
        auto* world = static_cast<engine::World*>(static_cast<engine::ClassSet*>(static_cast<void*>(cls(27))));
        const engine::Bank& bank = world->banks.get()[u32(world->bank)];
        engine::ObjHdr* h = bank.items.get()[u32(world->base_slot)].get();
        auto* base = h ? reinterpret_cast<engine::LevelClass*>(reinterpret_cast<u8*>(h) - 4) : nullptr;
        u8* lvl = reinterpret_cast<u8*>(engine::level_class_find(base, "WAD_R_Wpn"));
        level_enter(reinterpret_cast<engine::ObjHdr*>(lvl + 4));
    } else {
        engine::ObjClass* c1 = cls(1);
        u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, oin));
        level_enter(reinterpret_cast<engine::ObjHdr*>(fld<bep<u8>>(lvl, 0x88).get() + 4));
        lvl = static_cast<u8*>(c1->vt->slot_50(c1, oin));
        level_enter(reinterpret_cast<engine::ObjHdr*>(lvl + 4));
    }

    const char* j0 = reinterpret_cast<const char*>(t + 0x44);
    const char* j1 = reinterpret_cast<const char*>(t + 0x5c);
    a->slots[0].joint = engine::model_find_joint(model, engine::name_hash(j0, 0));
    a->slots[1].joint = engine::model_find_joint(model, engine::name_hash(j1, 0));
    weapon_slot_load(a, 0, reinterpret_cast<const char*>(t + 0x14));
    weapon_slot_load(a, 1, reinterpret_cast<const char*>(t + 0x2c));
    if (!(u32(a->slots[0].flags) & 2)) game::aura_hide(aura, 0);
    if (!(u32(a->slots[1].flags) & 2)) game::aura_hide(aura, 1);
    if (u32(fld<be<u32>>(t, 0x134)) != 0) {
        auto s = [&](u32 off) { return reinterpret_cast<const char*>(t + off); };
        if (a->slots[0].attachment) {
            void* e = mem::alloc(0xe8);
            blades_construct(static_cast<u8*>(e), a->owner.get(), 0, s(0xa4), s(0xd4), j0, s(0x74), s(0x104));
            a->slots[0].effect = static_cast<u8*>(e);
        }
        if (a->slots[1].attachment) {
            void* e = mem::alloc(0xe8);
            blades_construct(static_cast<u8*>(e), a->owner.get(), 1, s(0xbc), s(0xec), j1, s(0x8c), s(0x11c));
            a->slots[1].effect = static_cast<u8*>(e);
        }
    }
    if (owner_state(a) < 0) {
        cls(27)->vt->slot_44(cls(27));
    } else {
        cls(1)->vt->slot_44(cls(1));
        cls(27)->vt->slot_44(cls(27));
    }
}

// @gow1 000bd2d8
void weapon_slot_release_extras(WpnSlot* s, u8* owner) {
    const u32 h = s->handle;
    u8* e = ptr<u8>(addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12);
    if (u32(fld<be<u32>>(e, 0)) == h) {
        if (u8* o = fld<bep<u8>>(e, 8).get()) {
            fld<be<u32>>(o, 4) = u32(fld<be<u32>>(o, 4)) | 1;
            s->handle = 0;
        }
    }
    if (const u32 snd = s->sound) {
        engine::c26_obj_stop_sound(fld<bep<engine::C26Obj>>(owner, 0x18c).get(), ptr<const engine::ObjDef>(snd));
        s->sound = 0;
    }
}

// @gow1 000bd384
void weapon_slot_idle(WpnSlot* s, u8* owner) {
    if (u32(render::g_video.frame) - u32(s->stamp) <= 1) return;
    weapon_slot_release_extras(s, owner);
}

// @gow1 000bd698
void weapon_slot_frame(WpnSlot* s, u8* owner) {
    if (s->effect) game::blade_fx_frame(s->effect.get());
    weapon_slot_idle(s, owner);
}

// @gow1 000bd6ec
void aura_frame(game::CreatureAura* aura) {
    WpnAura* a = view(aura);
    weapon_slot_frame(&a->slots[0], a->owner.get());
    weapon_slot_frame(&a->slots[1], a->owner.get());
}

// @gow1 000beee8
void weapon_slot_spark(u8* slot, u8* owner, s32 id, engine::Vec4 pos, engine::Vec4 dir, engine::ObjClass* set) {
    WpnSlot* s = reinterpret_cast<WpnSlot*>(slot);
    const u32 h = s->handle;
    s->stamp = u32(render::g_video.frame);
    u8* e = ptr<u8>(addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12);
    u8* obj = nullptr;
    if (u32(fld<be<u32>>(e, 0)) == h) obj = fld<bep<u8>>(e, 8).get();
    if (!obj || s32(s->_2c) != id) {
        u8* entry = reinterpret_cast<u8*>(vfs::template_instance(g_0053b180.get(), u16(id), true));
        weapon_slot_release_extras(s, owner);
        u32 handle;
        creature_mfx_effect(&handle, entry, pos, dir, set, nullptr, -1);
        s->handle = handle;
        void* snd = creature_mfx_sound(entry, set, fld<bep<engine::C26Obj>>(owner, 0x18c).get());
        s->_2c = id;
        s->sound = addr_of(snd);
        return;
    }
    const f32 dx = dir.x, dy = dir.y, dz = dir.z;
    const f32 z5 = dz * 0.0f, x2 = dx * 0.0f, y4 = dy * 0.0f;
    f32 a0 = dy - z5, a1 = z5 - dx, a2 = x2 - y4;
    f32 len2 = std::fmaf(a2, a2, std::fmaf(a0, a0, a1 * a1));
    if (std::sqrt(len2) != 0.0f) {
        const f32 inv = 1.0f / std::sqrt(len2);
        a0 *= inv;
        a1 *= inv;
        a2 *= inv;
        len2 = std::fmaf(a2, a2, std::fmaf(a1, a1, a0 * a0));
    }
    if (len2 < 0.5f) {
        f32 b0 = y4 - dz, b1 = z5 - x2, b2 = dx - y4;
        const f32 bl = std::sqrt(std::fmaf(b2, b2, std::fmaf(b0, b0, b1 * b1)));
        if (bl != 0.0f) {
            const f32 inv = 1.0f / bl;
            b2 *= inv;
            b0 *= inv;
            b1 *= inv;
        }
        a0 = b0;
        a1 = b1;
        a2 = b2;
    }
    f32 c0 = std::fmaf(dz, a1, -(dy * a2));
    f32 c1 = std::fmaf(dx, a2, -(dz * a0));
    f32 c2 = std::fmaf(dy, a0, -(dx * a1));
    const f32 cl = std::sqrt(std::fmaf(c2, c2, std::fmaf(c0, c0, c1 * c1)));
    if (cl != 0.0f) {
        const f32 inv = 1.0f / cl;
        c2 *= inv;
        c0 *= inv;
        c1 *= inv;
    }
    auto* n = fld<bep<engine::Node>>(obj, 0xc).get();
    be<f32>* m = n->local.m;
    m[0] = a0;
    m[1] = a1;
    m[2] = a2;
    m[3] = 0.0f;
    m[4] = dir.x;
    m[5] = dir.y;
    m[6] = dir.z;
    m[7] = dir.w;
    m[8] = c0;
    m[9] = c1;
    m[10] = c2;
    m[11] = 0.0f;
    m[12] = pos.x;
    m[13] = pos.y;
    m[14] = pos.z;
    m[15] = pos.w;
    engine::node_touch(n);
}

// @gow1 000be678
void weapon_drop(void* aura_obj, Instance* piece) {
    WpnAura* a = static_cast<WpnAura*>(aura_obj);
    u32 idx = 0;
    if (a->slots[0].attachment.get() != piece) {
        if (a->slots[1].attachment.get() != piece) return;
        idx = 1;
    }
    const engine::Mat4* src = &piece->local;
    if (s16(piece->joint) != -1) {
        if (u64(piece->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(piece, engine::g_xform_stamp);
        src = &piece->world;
    }
    f32 m[16];
    for (u32 k = 0; k < 16; ++k) m[k] = src->m[k];
    engine::instance_detach(owner_instance(a), piece);
    for (u32 k = 0; k < 16; ++k) piece->local.m[k] = m[k];
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    piece->stamp = s16(piece->joint) == -1 ? u64(engine::g_xform_stamp) : u64(0);
    WpnSlot* s = &a->slots[idx];
    s->attachment = nullptr;
    if (u8* e = s->effect.get()) {
        game::effect_destruct(e);
        mem::free_checked(e);
        s->effect = nullptr;
    }
    slot_free_rings(s);
}

}
