#include "gow1/foe/actor_util.h"
#include "gow1/game/creature_aura.h"

#include <initializer_list>

#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/heap_array.h"
#include "gow1/game/actor.h"

extern "C" {
}

namespace gowc::game {

u8* level_perm_or_innermost();   // 0x36de8

struct AuraSlot {
    be<u32> _00;      // 0x00
    be<s32> _04;      // 0x04
    be<u32> _08;      // 0x08
    be<u32> _0c;      // 0x0c
    bep<u8> rings[5]; // 0x10
    be<u32> _24;      // 0x24
    be<u32> _28;      // 0x28
    be<s32> _2c;      // 0x2c
    be<u32> _30;      // 0x30
};
GOWC_SIZE(AuraSlot, 0x34);

struct CreatureAura {
    bep<const void> vt;      // 0x00
    AuraSlot slots[2];       // 0x04
    be<s32> _6c;             // 0x6c
    bep<u8> owner;           // 0x70
    be<u32> _74;             // 0x74
};
GOWC_SIZE(CreatureAura, 0x78);

bep<mem::Pool> g_aura_pool;   // @gow1 00560968

namespace {

// @gow1 000bd8ec
void aura_free(CreatureAura* a) { mem::pool_free(g_aura_pool.get(), a); }

// @gow1 000bda74 @gow2-open 000d09fc @gow2-open 000d0a0c @gow1 000bda84
void aura_destruct(CreatureAura* a);
// @gow1 000bda3c @gow2-open 000d09c4
void aura_destroy(CreatureAura* a);

using VFn = void (*)(CreatureAura*);
const VFn k_aura_vt[] = {aura_destruct, aura_destroy};   // @gow1 004d28e0 @gow2-twin 00511f60

}
void aura_release(CreatureAura* a);
namespace {

void aura_destruct(CreatureAura* a) {
    a->vt = k_aura_vt;
    aura_release(a);
}
void aura_destroy(CreatureAura* a) {
    a->vt = k_aura_vt;
    aura_release(a);
    aura_free(a);
}

// @gow1 000bd19c
void aura_slot_clear(AuraSlot* s) {
    s->_30 = 0;
    s->_2c = -1;
    s->_24 = 0;
    s->_28 = 0;
}

// @gow1 000bd618
void aura_slot_reset(AuraSlot* s) {
    aura_slot_clear(s);
    if (u32(s->_08) != 0) foe::blades_rewind(ptr<u8>(u32(s->_08)));
}

constexpr u32 kShownClasses[4] = {0xf, 0x27, 0x11, 0x1e};

// @gow1 000bd3a8
void attachment_hide(engine::Instance* in) {
    if (!in) return;
    for (u32 c : kShownClasses) engine::instance_deactivate_class(in, c);
}

// @gow1 000bd41c
void attachment_show(AuraSlot* s, engine::Instance* in) {
    if ((u32(s->_0c) & 1) || !in) return;
    for (u32 c : kShownClasses) engine::instance_activate_class(in, c);
}

}

// @gow1 000c1654
void effect_mark_running(u8* e) {
    auto& f = *reinterpret_cast<be<u32>*>(e + 0xa8);
    f = u32(f) | 1u;
}

// @gow1 000c1664
void effect_set_grounded(u8* e, s32 on) {
    auto& f = *reinterpret_cast<be<u32>*>(e + 0xa8);
    f = on ? (u32(f) | 2u) : (u32(f) & ~2u);
}

// @gow1 000c22d4
void effect_stop(u8* e) {
    auto& f = *reinterpret_cast<be<u32>*>(e + 0xa8);
    f = u32(f) & ~1u;
    effect_halt(e);
}

namespace {

// @gow1 000c21f4
void effect_end(u8* e) {
    effect_halt(e);
    auto deactivate = [](engine::ObjHdr* h) {
        if (!(u16(h->state) & engine::kObjStateActive)) return;
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->deactivate(c, h);
    };
    deactivate(ptr<engine::ObjHdr>(u32(*reinterpret_cast<be<u32>*>(e + 0xb4)) + 8));
    deactivate(ptr<engine::ObjHdr>(u32(*reinterpret_cast<be<u32>*>(e + 0xb8))));
    auto& f = *reinterpret_cast<be<u32>*>(e + 0xa8);
    f = u32(f) | 4u;
}

// @gow1 000bd548
void aura_slot_put_away(AuraSlot* s) {
    s->_0c = u32(s->_0c) | 1u;
    attachment_hide(ptr<engine::Instance>(u32(s->_00)));
    if (u32(s->_08) != 0) {
        effect_stop(ptr<u8>(u32(s->_08)));
        effect_end(ptr<u8>(u32(s->_08)));
    }
}

// @gow1 000bd7f0
void aura_slot_free_rings(AuraSlot* s) {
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

engine::ObjHdr* effect_obj(u8* e, u32 off) { return ptr<engine::ObjHdr>(u32(*reinterpret_cast<be<u32>*>(e + off))); }

void obj_deactivate_if_active(engine::ObjHdr* h) {
    if (!(u16(h->state) & engine::kObjStateActive)) return;
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->deactivate(c, h);
}

}

// @gow1 000c20e0
void effect_halt(u8* e) {
    obj_deactivate_if_active(effect_obj(e, 0xc0));
    obj_deactivate_if_active(effect_obj(e, 0xc8));
    obj_deactivate_if_active(effect_obj(e, 0xd8));
}

void record_links_free(u8* r);

// @gow1 000c22e8
void effect_destruct(u8* e) {
    auto destroy = [](engine::ObjHdr* h) {
        obj_deactivate_if_active(h);
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->destroy(c, h);
    };
    for (u32 off : {0xd8u, 0xc8u, 0xc0u, 0xb8u}) {
        destroy(effect_obj(e, off));
        if (u8* holder = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(e + off + 4)))) {
            engine::heap_array_destruct(reinterpret_cast<engine::HeapArray*>(holder + 0x14));
            mem::free_checked(holder);
        }
    }
    const u32 second = *reinterpret_cast<be<u32>*>(e + 0xb4);
    destroy(second ? ptr<engine::ObjHdr>(second + 8) : nullptr);
    if (u8* rec = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(e + 0xb0)))) {
        record_links_free(rec);
        mem::free(rec);
    }
    auto* actor = ptr<engine::Actor>(u32(*reinterpret_cast<be<u32>*>(e + 0x80)));
    auto* aura = reinterpret_cast<CreatureAura* (*)(engine::Actor*)>(actor->vt.get()[13])(actor);
    aura_slot_free_rings(&aura->slots[s16(*reinterpret_cast<be<s16>*>(e + 0x90))]);
}

namespace {

// @gow1 000bd49c
void aura_slot_hide(AuraSlot* s) {
    attachment_hide(ptr<engine::Instance>(u32(s->_00)));
    if (u32(s->_08) != 0) effect_stop(ptr<u8>(u32(s->_08)));
    s->_0c = u32(s->_0c) & ~2u;
}

// @gow1 000bd4f4
void aura_slot_show(AuraSlot* s) {
    attachment_show(s, ptr<engine::Instance>(u32(s->_00)));
    if (u32(s->_08) != 0) effect_mark_running(ptr<u8>(u32(s->_08)));
    s->_0c = u32(s->_0c) | 2u;
}

}

// @gow1 000bd65c
void aura_reset(CreatureAura* a) {
    aura_slot_reset(&a->slots[0]);
    aura_slot_reset(&a->slots[1]);
}

// @gow1 000bd91c
void aura_slot_release(CreatureAura* a, s32 i) {
    AuraSlot* s = &a->slots[i];
    auto* in = ptr<engine::Instance>(u32(s->_00));
    if (!in) return;
    if (u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0x18)) != 0)
        engine::instance_detach(ptr<engine::Instance>(u32(*reinterpret_cast<be<u32>*>(a->owner.get() + 4))), in);
    engine::instance_def_release(in);
    const u32 effect = s->_08;
    s->_00 = 0;
    if (effect) {
        effect_destruct(ptr<u8>(effect));
        mem::free_checked(ptr<void>(effect));
        s->_08 = 0;
    }
    aura_slot_free_rings(s);
}

// @gow1 000bd9f0
void aura_release(CreatureAura* a) {
    for (s32 i = 0; i < 2; ++i) aura_slot_release(a, i);
}

// @gow1 000bde5c
u32 aura_put_away(const CreatureAura* a) { return u32(a->_74) & 2; }

// @gow1 000bde6c
void aura_put_away_all(CreatureAura* a) {
    a->_74 = u32(a->_74) | 2;
    for (AuraSlot& s : a->slots) aura_slot_put_away(&s);
}

// @gow1 000bde34
void aura_hide(CreatureAura* a, s32 i) { aura_slot_hide(&a->slots[i]); }

// @gow1 000bde48
void aura_show(CreatureAura* a, s32 i) { aura_slot_show(&a->slots[i]); }

// @gow1 000bdd54
void aura_pool_create() {
    if (g_aura_pool) return;
    u8* level = level_perm_or_innermost();
    g_aura_pool = mem::pool_create(reinterpret_cast<bep<mem::Heap>*>(level + 0x74)->get(), 0x80, 0x20, 8, 0x10);
}

// @gow1 000bddc4
CreatureAura* aura_alloc(u32) {
    if (!g_aura_pool) aura_pool_create();
    return static_cast<CreatureAura*>(mem::pool_alloc(g_aura_pool.get()));
}

// @gow1 000bdec4 @gow1 000bd1b8
void aura_construct(CreatureAura* a, u8* owner) {
    a->_74 = 0;
    a->vt = k_aura_vt;
    a->owner = owner;
    a->_6c = -1;
    for (AuraSlot& s : a->slots) {
        s._0c = 2;
        s._04 = -1;
        s._00 = 0;
        s._08 = 0;
        aura_slot_clear(&s);
    }
}

}
