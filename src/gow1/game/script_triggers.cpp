#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/foe/actor_util.h"
#include "gow1/game/game_object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/script_handlers.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_0052bbc0[0x2c];                       // +0x28
}

namespace gowc::game {
u32 record_mark_instance(VisitedRecord* r, engine::Instance* in);

ScriptEntity* script_entity_find(u16 id, u16 node_id);

namespace {

using engine::kScriptBool;
using engine::kScriptFloat;
using engine::kScriptInt;

ScriptParam& rearm_param(LevelScriptObj* o) { return o->base[0]; }   // 0x78
ScriptParam& delay_param(LevelScriptObj* o) { return o->base[1]; }   // 0x80

u32 eval(LevelScriptObj* o, ScriptParam& p, u32 kind) {
    if (s32(p.code) != -1) {
        g_script_variables.eval_obj = reinterpret_cast<ScriptObj*>(o);
        p.value = engine::script_eval(&o->code, u32(o->code) + u32(s32(p.code)), kind);
    }
    return u32(p.value);
}

f32 as_f(u32 v) {
    f32 f;
    std::memcpy(&f, &v, 4);
    return f;
}

f32 script_time() { return g_script_entity_lists.time; }

}

struct SavedDelay : SavedObj {
    be<f32> time;          // 0x0c
    be<u16> handler_id;    // 0x10
    be<u16> _12;           // 0x12
    be<u16> _14;           // 0x14
    u8 _16[2];
};
GOWC_SIZE(SavedDelay, 0x18);

namespace {

// @gow1 00360b68
void saved_delay_dtor(SavedObj* o) { o->vt = &g_saved_obj_vt; }
// @gow1 00360b38
// @gow1-inline 00019120
void saved_delay_destroy(SavedObj* o) {
    o->vt = &g_saved_obj_vt;
    mem::pool_free(g_script_entity_lists.pools[8].get(), o);
}
// @gow1 00360a54 @gow2-twin 003a703c
u32 saved_delay_kind(SavedObj*) { return 0xf; }
// @gow1 000db85c
u32 saved_delay_data_offset(SavedObj*) { return 0xc; }
// @gow1 00360a5c @gow2-twin 003a7044
u32 saved_delay_data_size(SavedObj*) { return 10; }

}

void saved_obj_save(SavedObj*);
void saved_obj_load(SavedObj*);

const SavedObjVt g_saved_delay_vt = {   // @gow1 004d2be0 @gow2-twin 005121d0
    saved_delay_dtor, saved_delay_destroy, saved_delay_kind, saved_delay_data_offset, saved_delay_data_size,
    saved_obj_slot_14, saved_obj_slot_18,
    saved_obj_save, saved_obj_load, nullptr, nullptr, nullptr,
};

// @gow1 00019ff0
SavedDelay* saved_delay_alloc(u32) {
    return static_cast<SavedDelay*>(mem::pool_alloc(g_script_entity_lists.pools[8].get()));
}

// @gow1 000155e0 @gow2-twin 000149c8 @gow1 0001b37c @gow2-twin 0001ac64
void saved_delay_construct(SavedDelay* s, f32 time, u16 handler_id, u16 a, u16 b) {
    s->link.next = nullptr;
    s->link.prev = nullptr;
    s->vt = &g_saved_obj_vt;
    s->_14 = b;
    s->vt = &g_saved_delay_vt;
    s->handler_id = handler_id;
    s->time = time;
    s->_12 = a;
}

// @gow1 0001a020
void saved_delay_keep(f32 time, LevelScriptObj* h, u16 a, u16 b) {
    VisitedRecord& r = g_visited_records[s16(h->record)];
    ListHead& list = r.lists[2];
    const u16 id = h->id;
    for (ListHead* n = list.next.get(); n != &list; n = n->next.get()) {
        auto* s = reinterpret_cast<SavedDelay*>(n ? reinterpret_cast<u8*>(n) - 4 : nullptr);
        if (u16(s->handler_id) != id) continue;
        s->time = time;
        s->_12 = a;
        s->_14 = b;
        return;
    }
    SavedDelay* s = saved_delay_alloc(0x18);
    saved_delay_construct(s, time, id, a, b);
    ListHead* link = s ? &s->link : nullptr;
    ListHead* last = list.prev.get();
    list.prev = link;
    link->next = &list;
    link->prev = last;
    last->next = link;
}

// @gow1 00022b98
f32 trigger_rearm(LevelScriptObj* o) {
    f32 t = as_f(eval(o, rearm_param(o), kScriptFloat));
    if (double(t) < double(0.0f)) t = *reinterpret_cast<const be<f32>*>(g_0052bbc0 + 0x28);
    return t;
}

// @gow1 00021498
f32 trigger_delay(LevelScriptObj* o) { return as_f(eval(o, delay_param(o), kScriptFloat)); }

// @gow1 00022f84
u32 trigger_blocked(LevelScriptObj* o, ScriptEntity*) {
    if (o->vt->enabled(o) != 0) {
        const f32 at = f32(o->fired_at) + trigger_rearm(o);
        if (at <= script_time()) {
            o->fired_at = script_time();
            return 0;
        }
    }
    return 1;
}

void trophy_watch_trigger(const char* object, const char* trigger);   // 0xfec44

// @gow1 00023034
void trigger_fire(LevelScriptObj* o, ScriptEntity* e) {
    const u32 blocked = trigger_blocked(o, e);
    static const bool ev_log = std::getenv("GOWC_EVLOG") != nullptr;
    if (ev_log)
        std::fprintf(stderr, "firelog %s ent %d blocked %u%s at %.2f rearm %.2f t %.2f\n", o->name ? o->name.get() : "-",
                     e ? s32(u16(e->id)) : -1, blocked, blocked ? (level_script_obj_enabled(o) ? " (re-arm/count)" : " (disabled)") : "",
                     f32(o->fired_at), trigger_rearm(o), script_time());
    if (ev_log && blocked) {
        auto code_at = [o](s32 off) {
            static char buf[64];
            buf[0] = 0;
            if (off == -1) return static_cast<const char*>("-");
            const u8* p = ptr<const u8>(u32(o->code) + u32(off));
            char* w = buf;
            for (int i = 0; i < 16 && p[i] != 0x3a; ++i) w += std::snprintf(w, 4, "%02x ", p[i]);
            return static_cast<const char*>(buf);
        };
        std::fprintf(stderr, "s69why %s enabled code %d value %u [%s]", o->name ? o->name.get() : "-",
                     s32(o->enabled.code), u32(o->enabled.value), code_at(s32(o->enabled.code)));
        if (o->vt->enabled == enabled_counted) {
            const auto* p = reinterpret_cast<const ScriptParam*>(reinterpret_cast<const u8*>(o) + 0xa8);
            std::fprintf(stderr, " limit code %d value %d [%s] count %u", s32(p[0].code), s32(u32(p[0].value)),
                         code_at(s32(p[0].code)), u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0xf8)));
        }
        std::fprintf(stderr, "\n");
    }
    if (blocked) return;
    ScriptEntityLists& l = g_script_entity_lists;
    f32 d = trigger_delay(o);
    if (u32(l._fc) != 0) {
        d = 0.0f;
    } else if (u32(l._100) != 0 && d <= 0.25f) {
        d = 0.25f;
    }
    const char* name = o->name.get();
    if (std::strcmp(name, "Ledge2-AnimForward") == 0 || std::strcmp(name, "Ledge1-AnimForward") == 0) d = 9.3f;
    script_timer_add(f32(double(d) + double(script_time())), o, e);
    if (e && e->instance) {
        auto* def = reinterpret_cast<const u8*>(e->instance->def.get());
        trophy_watch_trigger(reinterpret_cast<const char*>(def + 0xc), name);
    }
}

namespace {

bool keep_or_restore(LevelScriptObj* o, void* from, s32 what) {
    if (what == 7) {
        if (f32(o->fired_at) > 0.0f && trigger_rearm(o) > 0.0f) saved_delay_keep(o->fired_at, o, 0, 0);
        return true;
    }
    if (what == 8) {
        o->fired_at = static_cast<SavedDelay*>(from)->time;
        return true;
    }
    return false;
}

void poll_add(ListHead& list, LevelScriptObj* o) {
    auto* v = static_cast<ValueNode*>(mem::pool_alloc(g_script_entity_lists.pool_c4.get()));
    v->link.prev = nullptr;
    v->value = o;
    ListHead* last = list.prev.get();
    v->link.next = &list;
    v->link.prev = last;
    list.prev = &v->link;
    last->next = &v->link;
}
void poll_remove(ListHead& list, LevelScriptObj* o) {
    for (ListHead* n = list.next.get(); n != &list; n = n->next.get()) {
        auto* v = reinterpret_cast<ValueNode*>(n);
        if (v->value.get() != o) continue;
        unlink(n);
        mem::pool_free(g_script_entity_lists.pool_c4.get(), v);
        return;
    }
}

bool entity_names(const ScriptEntity* e, const LevelScriptObj* o);

}

// @gow1 000159a4
bool entity_names_handler(const ScriptEntity* e, const LevelScriptObj* o) {
    for (int i = 0; i < 12; ++i)
        if (u32(e->_30[i]) == addr_of(o->instance.get()) && s16(u16(e->_60[i])) == s16(u16(o->rec_4a))) return true;
    return false;
}

namespace {
bool entity_names(const ScriptEntity* e, const LevelScriptObj* o) { return entity_names_handler(e, o); }
}

// @gow1 0001f78c
u32 handler_level_going(LevelScriptObj* o) {
    engine::ObjClass* c1 = g_006cffd0[engine::kClassInstance].get();
    auto* level = static_cast<engine::ObjClass*>(c1->vt->slot_50(c1, o->instance.get()));
    return u16(reinterpret_cast<engine::NodeLevel*>(level)->parent->hdr.state) & engine::kObjStateDestroy;
}

// @gow1 0001a964
u32 handler_instance_kept(LevelScriptObj* o) {
    return record_mark_instance(&g_visited_records[s16(o->record)], o->instance.get());
}

// @gow1 00019ca0
void pending_add(LevelScriptObj* o, s32 priority) {
    ScriptEntityLists& l = g_script_entity_lists;
    auto* p = static_cast<PendingObj*>(mem::pool_alloc(l.pools[13].get()));
    p->link.prev = nullptr;
    p->link.next = nullptr;
    p->obj = reinterpret_cast<ScriptObj*>(o);
    p->priority = priority;
    ListHead* at = &l.list_5394f8;
    if (priority != 0x7fffffff) {
        for (ListHead* n = l.list_5394f8.next.get(); n != &l.list_5394f8; n = n->next.get()) {
            if (priority < s32(reinterpret_cast<PendingObj*>(n)->priority)) {
                at = n;
                break;
            }
        }
    }
    ListHead* prev = at->prev.get();
    p->link.next = at;
    at->prev = &p->link;
    p->link.prev = prev;
    prev->next = &p->link;
}

// @gow1 00022c18 @gow1 00022ce4 @gow1 00022db0
void trigger_message(LevelScriptObj* o, void* from, s32 what) { keep_or_restore(o, from, what); }

// @gow1 00022e7c
void trigger_message_e7c(LevelScriptObj* o, void* from, s32 what) {
    if (what == 0) {
        if (u16(o->rec_4c) == 1) *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o->instance.get()) + 0xf0) = 2;
        return;
    }
    keep_or_restore(o, from, what);
}

// @gow1 00023ce4
void trigger_message_on2(LevelScriptObj* o, void* from, s32 what) {
    if (from && what == 2) {
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        return;
    }
    keep_or_restore(o, from, what);
}

// @gow1 00023bdc
void trigger_message_on4(LevelScriptObj* o, void* from, s32 what) {
    if (from && what == 4) {
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        return;
    }
    keep_or_restore(o, from, what);
}

// @gow1 000238a8
void trigger_message_on1(LevelScriptObj* o, void* from, s32 what) {
    ScriptEntityLists& l = g_script_entity_lists;
    auto* e = static_cast<ScriptEntity*>(from);
    if (what == 0) {
        if (u16(o->rec_4c) != 1 && u16(o->rec_4c) != 5) poll_add(l.list_539520, o);
        pending_add(o, 10000);
        return;
    }
    if (keep_or_restore(o, from, what)) return;
    if (what == 6 && !from) {
        poll_remove(l.list_539520, o);
        return;
    }
    if (what != 1) return;
    bool fire = false;
    switch (u16(o->rec_4c)) {
    case 1: fire = handler_instance_kept(o) != 0; break;
    case 2:
        fire = e && e->level && addr_of(static_cast<LevelScriptObj*>(e->level.get())->instance.get()) ==
                                    addr_of(o->instance.get());
        break;
    case 3: fire = e != nullptr; break;
    case 4: fire = e && entity_names(e, o); break;
    case 5: fire = true; break;
    default: break;
    }
    if (fire) trigger_fire(o, e);
}

// @gow1 000235f4
void trigger_message_on6(LevelScriptObj* o, void* from, s32 what) {
    ScriptEntityLists& l = g_script_entity_lists;
    auto* e = static_cast<ScriptEntity*>(from);
    if (what == 0) {
        if (u16(o->rec_4c) != 1) poll_add(l.list_539528, o);
        return;
    }
    if (keep_or_restore(o, from, what)) return;
    if (what == 6 && !from) {
        poll_remove(l.list_539528, o);
        return;
    }
    if (what != 6) return;
    bool fire = false;
    switch (u16(o->rec_4c)) {
    case 1: fire = handler_level_going(o) == 0; break;
    case 2:
        fire = e && e->level && addr_of(static_cast<LevelScriptObj*>(e->level.get())->instance.get()) ==
                                    addr_of(o->instance.get());
        break;
    case 3: fire = e != nullptr; break;
    case 4: fire = e && entity_names(e, o); break;
    default: break;
    }
    if (fire) trigger_fire(o, e);
}

namespace {
bool listener_matches(LevelScriptObj* o, ScriptEntity* e) {
    const u32 id = script_listener_id(reinterpret_cast<ScriptObj*>(o));
    return id == 0 || (e && u16(e->id) == id);
}
}

// @gow1 000231a4
void trigger_message_flow(LevelScriptObj* o, void* from, s32 what) {
    ScriptEntityLists& l = g_script_entity_lists;
    auto* e = static_cast<ScriptEntity*>(from);
    ScriptParam& cond = reinterpret_cast<ScriptParam*>(o + 1)[2];
    if (what == 0) {
        poll_add(l.list_539530, o);
        return;
    }
    if (what == 2) {
        if (!listener_matches(o, e)) return;
        if (eval(o, cond, kScriptInt) == 0) return;
        if (o->vt->enabled(o) == 0) return;
        if (script_time() < f32(o->fired_at) + trigger_rearm(o)) return;
        prompt_set(1, 0xe);
        return;
    }
    if (what == 4 || (what == 6 && from)) {
        if (!listener_matches(o, e)) return;
        if (eval(o, cond, kScriptInt) != 0) prompt_set(1, -1);
        return;
    }
    if (what == 6) {
        poll_remove(l.list_539530, o);
        return;
    }
    if (what != 5) {
        keep_or_restore(o, from, what);
        return;
    }
    const u32 id = script_listener_id(reinterpret_cast<ScriptObj*>(o));
    switch (s16(u16(o->rec_4c))) {
    case 2:
        if (!e || !entity_names(e, o)) return;
        if (id != 0 && u16(e->id) != id) return;
        break;
    case 3:
        if (!e || !e->level) return;
        if (addr_of(static_cast<LevelScriptObj*>(e->level.get())->instance.get()) != addr_of(o->instance.get()))
            return;
        break;
    case 1:
        if (id != 0 && (!e || u16(e->id) != id)) return;
        break;
    default:
        return;
    }
    trigger_fire(o, e);
}

}

namespace gowc::game {

namespace {
struct CountedTrigger : LevelScriptObj {
    ScriptParam p[10];   // 0xa8
    be<u32> count;       // 0xf8
    be<u32> drops;       // 0xfc
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(CountedTrigger, count, 0xf8);
#pragma clang diagnostic pop
GOWC_SIZE(CountedTrigger, 0x100);
}

// @gow1 00027080
void trigger_message_counted(LevelScriptObj* o, void* from, s32 what) {
    auto* t = static_cast<CountedTrigger*>(o);
    ScriptEntityLists& l = g_script_entity_lists;
    switch (what) {
    case 0:
        pending_add(o, 0x7fffffff);
        return;
    case 1:
        if (!handler_instance_kept(o)) {
            engine::ObjClass* c1 = g_006cffd0[engine::kClassInstance].get();
            script_group_reclaim(static_cast<engine::InstanceLevel*>(c1->vt->slot_50(c1, o->instance.get())));
            return;
        }
        if (eval(o, t->p[2], kScriptBool) == 0) return;
        l._fc = u32(what);
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        l._fc = 0u;
        return;
    case 6:
        t->drops = u32(t->drops) + 1;
        if (!from) return;
        if (eval(o, t->p[3], kScriptBool) == 0) return;
        l._100 = 1u;
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        l._100 = 0u;
        return;
    case 7:
        if ((f32(o->fired_at) > 0.0f && trigger_rearm(o) > 0.0f) || s32(u32(t->count)) > 0)
            saved_delay_keep(o->fired_at, o, u16(u32(t->count)), u16(u32(t->drops)));
        return;
    case 8: {
        auto* s = static_cast<SavedDelay*>(from);
        o->fired_at = s->time;
        t->count = u16(s->_12);
        t->drops = u16(s->_14);
        return;
    }
    default:
        return;
    }
}

namespace {
struct CountedTrigger11 : LevelScriptObj {
    ScriptParam p[11];   // 0xa8
    be<u32> count;       // 0x100
};
GOWC_SIZE(CountedTrigger11, 0x104);
}

// @gow1 00028df8
void trigger_message_counted11(LevelScriptObj* o, void* from, s32 what) {
    auto* t = static_cast<CountedTrigger11*>(o);
    ScriptEntityLists& l = g_script_entity_lists;
    switch (what) {
    case 0:
        pending_add(o, 0x7fffffff);
        return;
    case 1:
        if (!handler_instance_kept(o)) {
            engine::ObjClass* c1 = g_006cffd0[engine::kClassInstance].get();
            script_group_reclaim(static_cast<engine::InstanceLevel*>(c1->vt->slot_50(c1, o->instance.get())));
            return;
        }
        if (eval(o, t->p[8], kScriptBool) == 0) return;
        l._fc = u32(what);
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        l._fc = 0u;
        return;
    case 6:
        if (!from) return;
        if (eval(o, t->p[9], kScriptBool) == 0) return;
        l._100 = 1u;
        trigger_fire(o, static_cast<ScriptEntity*>(from));
        l._100 = 0u;
        return;
    case 7:
        if (!(f32(o->fired_at) > 0.0f && trigger_rearm(o) > 0.0f) && eval(o, t->p[7], kScriptInt) == 0) return;
        saved_delay_keep(o->fired_at, o, u16(u32(t->count)), 0);
        return;
    case 8: {
        auto* s = static_cast<SavedDelay*>(from);
        o->fired_at = s->time;
        t->count = u16(s->_12);
        return;
    }
    default:
        return;
    }
}

// @gow1 0001c844
void polled_message(LevelScriptObj* o, void* from, s32 what) {
    ScriptEntityLists& l = g_script_entity_lists;
    if (what == 0) {
        poll_add(l.list_539518, o);
        pending_add(o, 0x7fffffff);
        return;
    }
    if (what == 6 && !from) poll_remove(l.list_539518, o);
}

}
