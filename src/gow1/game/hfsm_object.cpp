#include <cstring>

#include "sdk/cxxrt.h"
#include "gow1//core/behavior_types.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/statics.h"
#include "gow1/mem/heap.h"

extern "C" {
}

namespace gowc::engine {

// @gow1 00563980
bep<HfsmMsg> g_hfsm_message;

namespace {

ObjClass* message_system() { return g_006cffd0[21]; }
Instance* current_instance() {
    return ptr<Instance>(u32(reinterpret_cast<InstanceSet*>(g_006cffd0[1].get())->_d8));
}
Hfsm* current_hfsm() { return ptr<Hfsm>(u32(game::g_behaviour_setups.current_hfsm)); }
void set_current_hfsm(Hfsm* h) { game::g_behaviour_setups.current_hfsm = addr_of(h); }

HfsmMsg make_msg(u16 type) {
    HfsmMsg m;
    m.type = type;
    m._02[0] = m._02[1] = 0;
    m.a = 0;
    m.b = 0;
    m.c = 0;
    m.d = 0;
    return m;
}

void hfsm_release(Hfsm* h) {
    if (!h->behaviour) return;
    if (HfsmState* s = h->state.get()) {
        HfsmMsg msg = make_msg(0);
        s->vt->exit(s, nullptr, h, &msg);
        if (!h->behaviour) return;
    }
    Behaviour* b = h->behaviour.get();
    b->vt->destroy(b);
}

}

void message_system_watch(ObjClass*, Instance*);
// @gow1 00141218
void message_system_unwatch(ObjClass*, Instance*) {}

// @gow1 0013a64c
void hfsm_watch_owner(Hfsm*, Instance* owner) { message_system_watch(message_system(), owner); }

void hfsm_def_destruct(HfsmDef* d);   // 0x13a798

void hfsm_base_destruct(Hfsm* h);
void hfsm_base_destroy(Hfsm* h);
void hfsm_finish(Hfsm* h);
static const HfsmVt k_hfsm_base_vt = {   // @gow1 004d44e8
    hfsm_base_destruct, hfsm_base_destroy,
    reinterpret_cast<void (*)(Hfsm*, HfsmMsg*)>(gowc::sdk::pure_virtual_called), reinterpret_cast<u32 (*)(Hfsm*)>(gowc::sdk::pure_virtual_called),
    reinterpret_cast<void (*)(Hfsm*)>(gowc::sdk::pure_virtual_called), reinterpret_cast<void (*)(Hfsm*)>(gowc::sdk::pure_virtual_called),
    reinterpret_cast<void (*)(Hfsm*)>(gowc::sdk::pure_virtual_called), reinterpret_cast<void (*)(Hfsm*, u32)>(gowc::sdk::pure_virtual_called),
    hfsm_finish,
};

// @gow1 0013a678 @gow1 0013b210
void hfsm_base_construct(Hfsm* h, HfsmDef* def) {
    obj_header_init(&h->obj, reinterpret_cast<const ObjDef*>(def));
    h->obj.owner = nullptr;
    h->obj.def = reinterpret_cast<const ObjDef*>(def);
    h->vt = &k_hfsm_base_vt;
    h->fallback = nullptr;
    h->_28 = 0;
    const char* name = behavior::name(reinterpret_cast<const HfsmDef*>(h->obj.def.get())->type);
    if (std::strcmp(name, "Breakable") == 0) {
        Instance* in = current_instance();
        in->flags = u32(in->flags) & ~1u;
    }
    h->finished = 0;
    hfsm_watch_owner(h, current_instance());
}

// @gow1 0013aba4 @gow1 0013a7cc
void hfsm_base_destruct(Hfsm* h) {
    h->vt = &k_hfsm_base_vt;
    Instance* owner = h->obj.owner;
    message_system_unwatch(message_system(), owner);
    message_handlers_drop(message_system(), h->obj.owner.get());
    auto* def = reinterpret_cast<HfsmDef*>(const_cast<ObjDef*>(h->obj.def.get()));
    if (def && def->owned) {
        hfsm_def_destruct(def);
        mem::free_checked(def);
    }
    obj_detach(&h->obj);
}

// @gow1 0013b330
void hfsm_base_destroy(Hfsm* h) {
    hfsm_base_destruct(h);
    mem::free_checked(h);
}

// @gow1 0013a48c
void hfsm_reset(Hfsm* h, u32 restart) {
    hfsm_release(h);
    h->finished = 0;
    h->behaviour = nullptr;
    h->state = nullptr;
    h->fallback = nullptr;
    h->_28 = 0;
    if (restart) h->vt->update(h);
}

// @gow1 0013b064
void hfsm_handle(Hfsm* h, HfsmMsg* msg) {
    if (!h->behaviour || !h->obj.def) return;
    HfsmMsg* saved = g_hfsm_message.get();
    g_hfsm_message = msg;
    if (HfsmState* s = h->state.get()) {
        if (HfsmState* next = s->vt->handle(s, h, msg)) {
            h->state = next;
        } else if (h->fallback) {
            h->fallback(h, msg);
        }
    }
    g_hfsm_message = saved;
}

u32 hfsm_slot_0c(Hfsm*);   // 0x13a5ac
void hfsm_slot_10(Hfsm*);   // 0x13a5b4
void hfsm_on_finish(Hfsm*);   // 0x3809a0

// @gow1 0013b67c
void hfsm_update(Hfsm* h) {
    if (!h->behaviour) {
        if (auto* def = reinterpret_cast<const HfsmDef*>(h->obj.def.get())) h->behaviour = static_cast<Behaviour*>(behavior::create(def->type));
    }
    if (h->state || !h->behaviour) return;
    HfsmMsg msg = make_msg(0x66);
    HfsmMsg* saved = g_hfsm_message.get();
    g_hfsm_message = &msg;
    Behaviour* b = h->behaviour.get();
    h->state = b->vt->enter(b, h, &msg);
    g_hfsm_message = saved;
}

// @gow1 0013b5a4
void hfsm_finish(Hfsm* h) {
    if (h->finished) return;
    HfsmMsg msg = make_msg(0x67);
    Hfsm* saved = current_hfsm();
    set_current_hfsm(h);
    h->vt->handle(h, &msg);
    h->vt->on_finish(h);
    message_system_unwatch(message_system(), h->obj.owner);
    set_current_hfsm(saved);
    h->finished = 1;
}

void hfsm_destruct(Hfsm* h);
void hfsm_destroy(Hfsm* h);
static const HfsmVt k_hfsm_vt = {   // @gow1 004d44b8
    hfsm_destruct, hfsm_destroy, hfsm_handle, hfsm_slot_0c, hfsm_slot_10,
    hfsm_update, hfsm_on_finish, hfsm_reset, hfsm_finish,
};

// @gow1 0013ad5c @gow1 0013ae3c
void hfsm_destruct(Hfsm* h) {
    h->vt = &k_hfsm_vt;
    hfsm_release(h);
    hfsm_base_destruct(h);
}

// @gow1 0013ac70
void hfsm_destroy(Hfsm* h) {
    hfsm_destruct(h);
    mem::free_checked(h);
}

// @gow1 0013b1b8 @gow1 0013b160
void hfsm_construct(Hfsm* h, HfsmDef* def) {
    hfsm_base_construct(h, def);
    h->behaviour = nullptr;
    h->vt = &k_hfsm_vt;
    h->state = nullptr;
    h->obj.owner = current_instance();
    hfsm_reset(h, 1);
}

// @gow1 0013bea0 @gow2-twin 0022e684
void hfsm_class_update_all(ObjClass* c) {
    for (ObjLink* link = c->active; link;) {
        ObjHdr* o = obj_from_active_link(link);
        const u16 state = o->state;
        link = link->next;
        if (state & kObjStatePaused) continue;
        if (state & (kObjStateKill | kObjStateDestroy)) {
            c->vt->deactivate(c, o);
        } else {
            Hfsm* h = hfsm_of(o);
            set_current_hfsm(h);
            h->vt->update(h);
        }
    }
}

// @gow1 0013bdcc @gow2-open 0022e52c
ObjHdr* hfsm_class_alloc(ObjClass* c, const ObjDef* d) {
    auto* def = reinterpret_cast<HfsmDef*>(const_cast<ObjDef*>(d));
    if (u32(def->kind) != 1) return nullptr;
    auto* h = static_cast<Hfsm*>(mem::pool_alloc(static_cast<PooledServer*>(c)->pool.get()));
    hfsm_construct(h, def);
    return h ? &h->obj : nullptr;
}

// @gow1 0013bc14 @gow2-twin 0022e0fc
void hfsm_class_free(ObjClass* c, ObjHdr* o) {
    Hfsm* h = hfsm_of(o);
    h->vt->dtor(h);
    mem::pool_free(static_cast<PooledServer*>(c)->pool.get(), h);
}

// @gow1 0013c01c
bool hfsm_class_can_free(ObjClass*, ObjHdr* o) {
    Hfsm* h = hfsm_of(o);
    h->vt->finish(h);
    return true;
}

// @gow1 0013c074 @gow2-twin 0022e7e0
bool hfsm_class_can_deactivate(ObjClass*, ObjHdr* o) {
    HfsmMsg msg = make_msg(0x7a);
    Hfsm* saved = current_hfsm();
    Hfsm* h = hfsm_of(o);
    set_current_hfsm(h);
    h->vt->handle(h, &msg);
    set_current_hfsm(saved);
    return true;
}

}
