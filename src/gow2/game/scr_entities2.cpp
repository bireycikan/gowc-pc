#include <cstring>
#include <cstdio>
#include <cstdlib>

#include "gowc/arena.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/script_handlers.h"
#include "gow1/mem/heap.h"
namespace gowc::engine { struct InstanceLevel; }
namespace gowc::game { void script_group_level_message2(engine::InstanceLevel* l, void* msg, u32 group); }   // 0x293e0

extern "C" {
extern gowc::u8 g_0058c6d0[0x4e4];
extern gowc::be<gowc::s32> g_00543398;
extern gowc::be<gowc::u32> g_005708a4[32];
extern gowc::be<gowc::u32> g_00572178;
extern gowc::be<gowc::u32> g_005752bc;
extern gowc::u8 g_0057524c[0x5c];
extern gowc::be<gowc::u32> g_005752b4;
extern gowc::be<gowc::u32> g_005752d8;
extern "C++" { namespace gowc::game { void scr_entities_release2(gowc::u8* o); } }   // 0x22ee0
}

namespace gowc::engine {
struct C13Part;
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);   // 0x20f384
f32 obj_time_rate2(ObjHdr* o, s32 group);                                                  // 0x24be88
void anim_player_seek2(void* anim, f32 time);                                              // 0x20e36c
void anim_player_update2(Obj* anim);                                                       // 0x20e67c
}

namespace gowc::game {
struct LevelScriptObj;
void c13_part_set_alpha2(engine::C13Part* o, f32 alpha);                  // 0x27c620
void handler_instance_keep2(LevelScriptObj* o, engine::Instance* in);     // 0x17acc
}

namespace gowc::game {

void handler_state_restore(VisitedRecord* r, LevelScriptObj* h);   // 0x17af4
u8* visited_record_of2(u32 level);                                  // 0xf4648
ListHead* level_script_groups2(u32 level);                          // 0xf46b4
ScriptEntity* script_entity_alloc2(u32);                            // 0x19674
void script_entity_add2(ScriptEntity* e);                           // 0x21254

namespace {

u8* at8(u32 a) { return ptr<u8>(a); }
u32 w32(const u8* p, u32 off) { return *reinterpret_cast<const be<u32>*>(p + off); }
u16 h16(const u8* p, u32 off) { return *reinterpret_cast<const be<u16>*>(p + off); }
void set32(u8* p, u32 off, u32 v) { *reinterpret_cast<be<u32>*>(p + off) = v; }
void set16(u8* p, u32 off, u16 v) { *reinterpret_cast<be<u16>*>(p + off) = v; }

u32 level_of(u32 in) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    return addr_of(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(in)));
}

void swap_word(u8* p) {
    u32 v;
    std::memcpy(&v, p, 4);
    v = (v >> 24) | ((v >> 8) & 0xff00) | ((v & 0xff00) << 8) | (v << 24);
    std::memcpy(p, &v, 4);
}
void swap_half(u8* p) {
    u16 v;
    std::memcpy(&v, p, 2);
    v = u16((v >> 8) | (v << 8));
    std::memcpy(p, &v, 2);
}

u8* saved_for(u8* rec, u32 k, const u8* h) {
    auto* head = reinterpret_cast<ListHead*>(rec + 0x20 + 8 * k);
    for (ListHead* n = head->next.get(); n != head; n = n->next.get()) {
        u8* s = n ? reinterpret_cast<u8*>(n) - 4 : nullptr;
        if (h16(s, 0x10) == h16(h, 0x46)) return s;
    }
    return nullptr;
}

}

// @gow2 0001bf14
void script_records_swap2(u32 at, u32 end) {
    while (at < end) {
        u8* b = at8(at);
        if (h16(b, 0x42) == 0x2b) return;
        for (u32 i = 0; i < 16; ++i) swap_word(b + 4 * i);
        for (u32 o = 0x40; o <= 0x52; o += 2) swap_half(b + o);
        const u32 n = h16(b, 0x4e);
        if (s32(u32(h16(b, 0x46))) == s32(g_00543398)) {
            if (n == 1) {
                swap_half(b + 0x54);
                swap_half(b + 0x56);
            }
        } else {
            for (u32 i = 0; i < 2 * n; ++i) swap_half(b + 0x54 + 2 * i);
            for (u32 i = 0; i < h16(b, 0x50); ++i) swap_half(b + 0x54 + 4 * n + 2 * i);
        }
        at += h16(b, 0x44);
    }
}

// @gow2 0001a120
void group_log2(const char* what, u32 g);
void script_group_claim2(u32 level) {
    ListHead* groups = level_script_groups2(w32(at8(level), 0x88));
    if (std::getenv("GOWC_GRPLOG")) {
        const u32 ld = w32(at8(level), 0x7c);
        std::fprintf(stderr, "[grp] claim level %08x [%.24s] key %08x list %p\n", level, ld ? ptr<const char>(ld + 0x34) : "?",
                     w32(at8(level), 0x98), static_cast<void*>(groups));
    }
    if (!groups) return;
    for (ListHead* n = groups->next.get(); n != groups; n = n->next.get()) {
        auto* g = reinterpret_cast<ScriptGroup*>(n);
        if (u32(g->key) != w32(at8(level), 0x98)) continue;
        group_log2("claimed", addr_of(g));
        if (!g->owner) {
            g->owner = ptr<ScriptGroupOwner>(level);
            engine::instance_level_set_callback(ptr<engine::InstanceLevel>(level), bfn<void(engine::InstanceLevel*, void*, u32)>::to_addr(script_group_level_message2),
                                                addr_of(g));
        }
        return;
    }
}

void script_group_activate2(ScriptGroup* g);   // 0x1916c

// @gow2 0001a1d4
void script_group_reclaim2(u32 level) {
    ListHead* groups = level_script_groups2(w32(at8(level), 0x88));
    if (std::getenv("GOWC_GRPLOG") && level) {
        const u32 ld = w32(at8(level), 0x7c);
        std::fprintf(stderr, "[grp] reclaim level %08x [%.24s] key %08x\n", level, ld ? ptr<const char>(ld + 0x34) : "?", w32(at8(level), 0x98));
    }
    if (!groups) return;
    const u32 key = w32(at8(level), 0x98);
    for (ListHead* n = groups->next.get(); n != groups; n = n->next.get()) {
        auto* g = reinterpret_cast<ScriptGroup*>(n);
        if (u32(g->key) != key) continue;
        u32 owner = addr_of(g->owner.get());
        if (owner == 0) {
            auto* cur = reinterpret_cast<engine::LevelClass*>(
                engine::base_level(engine::obj_class_by_index(engine::kClassInstance)));
            engine::InstanceLevel* found =
                engine::instance_level_find(cur, ptr<engine::ObjClass>(w32(at8(level), 0x88)), key);
            g->owner = reinterpret_cast<ScriptGroupOwner*>(found);
            if (!found) return;
            owner = addr_of(found);
        } else if (owner != level) {
            continue;
        }
        engine::instance_level_set_callback(ptr<engine::InstanceLevel>(owner),
                                            bfn<void(engine::InstanceLevel*, void*, u32)>::to_addr(script_group_level_message2),
                                            addr_of(g));
        group_log2("reclaimed", addr_of(g));
        if (g->owner && !u32(g->active)) script_group_activate2(g);
        return;
    }
}

void script_handler_forget2(u8* o);   // 0x1c2b0
u32 object_level2(u32 obj);

// @gow2 000f4c0c
void record_handler_clear2(u8* r, u8* h) {
    const u32 a = u32(*reinterpret_cast<be<u32>*>(r + 0x74));
    if (!a) return;
    *ptr<be<u32>>(a + u32(h16(h, 0x46)) * 4) = 0u;
}

// @gow2 00022ee0
void scr_entities_release2(u8* o) {
    const u32 in = u32(*reinterpret_cast<be<u32>*>(o + 0x18));
    if (in) {
        if (u8* r = visited_record_of2(object_level2(in))) {
            const u32 st = u32(*reinterpret_cast<be<u32>*>(o + 0x50));
            u32 n = st >> 16;
            u32 i = u32(s32(s16(u16(st))));
            for (; (n & 0xffff) != 0; ++i) {
                const u32 h = *ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(r + 0x74)) + i * 4);
                if (!h) continue;
                script_handler_forget2(ptr<u8>(h));
                record_handler_clear2(r, ptr<u8>(h));
                engine::vcall<void>(ptr<u8>(h), 2);
                n = n - 1;
            }
        }
    }
    *reinterpret_cast<be<u32>*>(o + 0x50) = 0u;
}

// @gow2 000f498c
void record_handler_set2(u8* r, u8* h, u16 count) {
    if (h16(r, 0x72) == 0) {
        set16(r, 0x72, count);
        auto* a = static_cast<be<u32>*>(mem::alloc(u32(count) << 2));
        set32(r, 0x74, addr_of(a));
        for (s32 i = 0; i < s32(h16(r, 0x72)); ++i) a[i] = 0;
    }
    ptr<be<u32>>(w32(r, 0x74))[h16(h, 0x46)] = addr_of(h);
}

void script_timer_add2(u32 obj, u32 e, f32 time);   // 0x191ec

u32 script_group_list2(s32 i);   // 0xf3fd4

// @gow2 00017cfc
u32 script_entity_find2(u32 id, u32 node) {
    for (s32 i = 0;; ++i) {
        const u32 list = script_group_list2(i);
        if (!list) return 0;
        auto* groups = ptr<ListHead>(list);
        for (ListHead* n = groups->next.get(); n != groups; n = n->next.get()) {
            auto* g = reinterpret_cast<ScriptGroup*>(n);
            for (ListHead* m = g->entities.next.get(); m != &g->entities; m = m->next.get()) {
                auto* e = reinterpret_cast<ScriptEntity*>(m);
                if (u32(u16(e->id)) != id || !e->instance) continue;
                if (u32(*ptr<be<u16>>(u32(*ptr<be<u32>>(addr_of(e->instance.get()) + 0x1c)) + 0x20)) == node) return addr_of(e);
            }
        }
    }
}

// @gow2 00019324
void handler_timer_restore2(u8* r, u8* h) {
    u8* s = saved_for(r, 3, h);
    if (!s) return;
    u32 e = 0;
    if (h16(s, 0x12) != 0xffff && h16(s, 0x14) != 0xffff) e = script_entity_find2(h16(s, 0x12), h16(s, 0x14));
    script_timer_add2(addr_of(h), e, f32(*reinterpret_cast<const be<f32>*>(s + 0xc)));
    saved_drop(reinterpret_cast<SavedObj*>(s));
}

// @gow2 0001c1ac
void scr_entities_enter2(u8* o) {
    const u32 in = w32(o, 0x18);
    if (!(h16(at8(in), 4) & engine::kObjStateActive)) return;
    u8* world = at8(w32(at8(level_of(in)), 0x88));
    if (!(h16(world, 8) & engine::kObjStateDestroy)) {
        u8* v = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(g_005752b4))));
        auto* list = reinterpret_cast<ListHead*>(g_0057524c + 0x48);
        auto* link = reinterpret_cast<ListHead*>(v);
        set32(v, 4, 0);
        set32(v, 8, in);
        ListHead* last = list->prev.get();
        link->next = list;
        list->prev = link;
        link->prev = last;
        last->next = link;
    }
    set32(o, 0x38, 0);
}

// @gow2 0001e148
void instance_state_restore2(u8* r, u32 in) {
    auto* list = reinterpret_cast<ListHead*>(r + 0x28);
    auto* inst = ptr<engine::Instance>(in);
    const u16 node_id = h16(at8(w32(at8(in), 0x1c)), 0x20);
    SavedInstance* s = nullptr;
    for (ListHead* n = list->next.get();; n = n->next.get()) {
        if (n == list) return;
        s = reinterpret_cast<SavedInstance*>(n ? reinterpret_cast<u8*>(n) - 4 : nullptr);
        if (u16(s->node_id) == node_id) break;
    }

    auto first = [&](u32 cls) -> u8* {
        const u32 l = w32(at8(in), 0xb8 + 4 * u32(engine::child_slot(cls)));
        return l ? at8(l - 0x14) : nullptr;
    };
    auto next = [](u8* o) -> u8* {
        const u32 l = w32(o, 0x14);
        return l ? at8(l - 0x14) : nullptr;
    };
    auto active = [](u8* o) { return (h16(o, 4) & engine::kObjStateActive) != 0; };
    auto class_of = [](u8* o) { return engine::obj_class_by_index(h16(o, 2)); };
    auto deactivate = [&](u8* o) {
        engine::ObjClass* c = class_of(o);
        c->vt->deactivate(c, reinterpret_cast<engine::ObjHdr*>(o));
    };
    auto activate = [&](u8* o) {
        engine::ObjClass* c = class_of(o);
        c->vt->activate(c, reinterpret_cast<engine::ObjHdr*>(o));
    };

    const u32 stopped = u16(s->stopped);
    if (stopped) {
        static constexpr u32 k_stopped[] = {0x17, 0xf, 0x19, 0x20, 0x15, 0x14, 4};   // 0x4b98c0
        for (u32 i = 0; i < 7; ++i) {
            if (!((stopped >> i) & 1)) continue;
            const u32 cls = k_stopped[i];
            for (u8* o = first(cls); o; o = next(o)) {
                if (cls == 4 && w32(o, 0x48) == bfn<void(u8*)>::to_addr(scr_entities_release2)) continue;
                if (active(o)) deactivate(o);
            }
        }
        if (stopped & 0xff00) {
            for (u8* o = first(16); o; o = next(o)) {
                if (!active(o)) continue;
                u32 bit;
                switch (engine::vcall<u32>(at8(w32(o, 0x44)), 2)) {
                case 0: bit = 0x100; break;
                case 1: bit = 0x800; break;
                case 2: bit = 0x200; break;
                case 3: bit = 0x400; break;
                case 5: bit = 0x1000; break;
                default: continue;
                }
                if (stopped & bit) deactivate(o);
            }
        }
    }

    const u32 joints = s->joints;
    if (joints != 0xffffffffu) {
        u8* model = at8(w32(at8(in), 0xfc));
        if (const u32 flags = w32(model, 0x58)) {
            s32 n = s16(h16(model, 0x60));
            if (n > 0x20) n = 0x20;
            for (s32 j = 0; j < n; ++j) set32(at8(flags), 4 * u32(j), (joints & (1u << j)) ? 1u : 0u);
            engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
            *reinterpret_cast<be<u64>*>(model + 0x40) = 0;
        }
    }

    if (s->scale != 0xff) {
        static constexpr u32 k_scale[] = {0x17, 0xf, 0x20};   // 0x4b98e0
        for (u32 cls : k_scale)
            for (u8* o = first(cls); o; o = next(o))
                c13_part_set_alpha2(reinterpret_cast<engine::C13Part*>(o), f32(s->scale) / 255.0f);
    }

    if (u8* anim = first(engine::kClassAnim)) {
        if (s->anim_paused) {
            if (!active(anim)) activate(anim);
        } else if (active(anim)) {
            deactivate(anim);
        }
        auto* a = reinterpret_cast<engine::Obj*>(anim);
        if (s16(s->clip) >= 0) {
            be<u32> started[0x80];
            const u32 n = engine::anim_play_clip2(-1.0f, a, u32(s32(s16(s->clip))), started, 0x80, 1, 0);
            for (u32 i = 0; i < n; ++i)
                if (const u32 o = started[i]) engine::vcall<void>(at8(o), 7);
        }
        const f32 rate = s->anim_rate;
        *reinterpret_cast<be<f32>*>(anim + 0x2c) = rate;
        const f32 step = engine::obj_time_rate2(reinterpret_cast<engine::ObjHdr*>(anim), s16(h16(anim, 0x2a)));
        engine::anim_player_seek2(anim, f32(s->anim_time) - rate * step);
        engine::anim_player_clear_eval_flags(a, 7);
        engine::anim_player_set_eval_flags(a, s->anim_flags);
        engine::anim_player_update2(a);
    }

    if (u8* f = first(0x15)) {
        u32 count = 1;
        for (u8* o = next(f); o && count < 13; o = next(o)) ++count;
        u8 modes[13];
        u32 v = s->sounds;
        for (s32 i = s32(count) - 1; i >= 0; --i) {
            modes[i] = u8(v % 5);
            v /= 5;
        }
        s->sounds = v;
        u32 i = 0;
        for (u8* o = f; o && i < 13; o = next(o), ++i) {
            const u32 m = modes[i];
            if (w32(o, 0x94) == m && m != 0) set16(o, 0xcc, 0);
            set32(o, 0x94, m);
        }
    }

    handler_instance_keep2(nullptr, inst);
    saved_drop(s);
}

// @gow2 00022a48
void scr_entities_instance_message2(engine::Instance* in, u32 msg, u32) {
    if (*ptr<be<u16>>(msg) != 0x78) return;
    instance_state_restore2(visited_record_of2(w32(at8(level_of(addr_of(in))), 0x88)), addr_of(in));
    engine::instance_set_callback(in, nullptr, 0);
}

// @gow2 000215d0
void scr_entities_run2(u8* o) {
    const u32 in = w32(o, 0x18);
    const u32 level = level_of(in);
    u8* world = at8(w32(at8(level), 0x88));
    u32 found;
    const s32 entity_count = engine::level_find_s(world, "EntityCount", &found);
    g_005752d8 = 0;
    u8* r = visited_record_of2(addr_of(world));
    u32 at = w32(o, 0x54) + w32(o, 0x5c);
    const u32 end = at + w32(o, 0x58);
    set32(o, 0x50, 0);
    script_records_swap2(at, end);
    if (at >= end) {
        g_00572178 = 0;
    } else {
        u32 made = 0;
        s16 first = -1;
        while (at < end) {
            u8* rec = at8(at);
            be<f32> xform[16];
            std::memcpy(xform, rec, sizeof(xform));
            const u32 n = h16(rec, 0x4e);
            const u32 pairs = at + 0x54;
            const u32 links = pairs + 4 * n;
            const u32 block = links + 2 * h16(rec, 0x50);
            if (s32(u32(h16(rec, 0x46))) == s32(g_00543398)) {
                u16 id = 0;
                if (n == 1) {
                    be<u32> code = 0;
                    const u32 off = h16(rec, 0x56);
                    engine::script_code_set(&code, block);
                    g_00572178 = 0;
                    id = u16(engine::script_eval(&code, off + u32(code), engine::kScriptInt));
                }
                script_group_claim2(level);
                ScriptEntity* e = script_entity_alloc2(0xa8);
                engine::Vec4 p;
                p.x = f32(xform[12]);
                p.y = f32(xform[13]);
                p.z = f32(xform[14]);
                p.w = f32(xform[15]);
                script_entity_construct(e, ptr<engine::Instance>(in), p, h16(rec, 0x40), id, nullptr);
                script_entity_add2(e);
            } else {
                const u32 name = block + h16(rec, 0x52);
                const u32 make = g_005708a4[h16(rec, 0x46)];
                auto* hobj = reinterpret_cast<LevelScriptObj* (*)()>(static_cast<std::uintptr_t>(make))();
                u8* h = reinterpret_cast<u8*>(hobj);
                set16(h, 0x48, h16(rec, 0x46));
                set32(h, 0x58, name);
                set16(h, 0x46, h16(rec, 0x48));
                const u32 rbase = addr_of(g_0058c6d0 + 0x3ec);
                const s16 ri = addr_of(r) == rbase ? 0 : addr_of(r) == rbase + 0x7c ? 1 : -1;
                set16(h, 0x4e, u16(ri));
                std::memcpy(h + 4, xform, sizeof(xform));
                set16(h, 0x44, h16(rec, 0x40));
                set32(h, 0x5c, in);
                set16(h, 0x4a, h16(rec, 0x4a));
                set16(h, 0x4c, h16(rec, 0x4c));
                engine::script_code_set(reinterpret_cast<be<u32>*>(h + 0x60), block);
                set16(h, 0x50, h16(rec, 0x50));
                if (h16(rec, 0x50) != 0) set32(h, 0x54, links);
                g_00572178 = addr_of(h);
                hobj->vt->init(hobj, ptr<const be<u16>>(pairs), h16(rec, 0x4e));
                record_handler_set2(r, h, u16(entity_count));
                if (first < 0) first = s16(h16(h, 0x46));
                ++made;
                g_005752bc = name + u32(std::strlen(ptr<const char>(name))) + 1;
                hobj->vt->message(hobj, nullptr, 0);
                handler_state_restore(reinterpret_cast<VisitedRecord*>(r), hobj);
                handler_timer_restore2(r, h);
            }
            at += h16(rec, 0x44);
        }
        g_00572178 = 0;
        if ((made & 0xffff) != 0) {
            set32(o, 0x50, ((made & 0xffff) << 16) | (u32(s32(first)) & 0xffff));
            set32(o, 0x38, bfn<void()>::to_addr(reinterpret_cast<void (*)()>(scr_entities_enter2)));
            set32(o, 0x48, bfn<void(u8*)>::to_addr(scr_entities_release2));
            engine::instance_set_callback(ptr<engine::Instance>(in),
                                          scr_entities_instance_message2, 0);
        }
    }
    set16(o, 0x2a, 0xffff);
    set32(o, 0x3c, 0);
    set16(o, 4, u16(h16(o, 4) | 1));
}

}
