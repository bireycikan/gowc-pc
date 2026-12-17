#include "gow2/engine/pc_frames2.h"   // PC: per-frame shares at an unlocked frame rate
#include "gow1/engine/c13_part.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/render/video.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include "gow1/engine/script_vm.h"
#include "gow1/game/script_entities.h"
#include "gow2/engine/coll2.h"

extern "C" {
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_005708e8;
extern gowc::be<gowc::f32> g_00575268, g_0057526c;
extern gowc::be<gowc::u32> g_005752d4;
extern gowc::be<gowc::u32> g_005752a8;
extern gowc::be<gowc::u32> g_005752ac;
extern gowc::be<gowc::u32> g_005752d8;
extern gowc::be<gowc::u32> g_00572178;
extern gowc::u8 g_0057529c[8];
extern gowc::u8 g_00575294[8];
extern gowc::u8 g_0057524c[0x5c];
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::u8 g_004b9870[0x40];
extern gowc::be<gowc::u32> g_00575248, g_00575254, g_005752b4;
extern gowc::be<gowc::u32> g_005752e4;
extern gowc::be<gowc::u32> g_00575270;
extern gowc::be<gowc::u32> g_005752b0;
extern gowc::be<gowc::f32> g_005752e8[4];
extern gowc::be<gowc::u32> g_0057523c, g_00575240, g_00575244;
extern gowc::u8 g_005706cc[];
extern gowc::u8 g_005751e8[0x18];
extern gowc::u8 g_006b9f0c[0x10];
extern gowc::be<gowc::f32> g_0057518c;
extern gowc::u8 g_00570588[0x364];
extern gowc::be<gowc::s32> g_0054ed04;
extern gowc::be<gowc::u32> g_00577e94;
extern gowc::be<gowc::u32> g_0057795c;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::s32> g_005752e0;
extern gowc::be<gowc::u16> g_005752c8;
extern gowc::be<gowc::u32> g_005752cc;
extern gowc::be<gowc::u32> g_005752d0;
extern gowc::u8 g_00543398[0xa4];             // +0x54
extern "C++" { namespace gowc::game { void scr_entities_release2(gowc::u8* o); } }   // 0x22ee0
extern gowc::be<gowc::u32> g_00577518;
extern gowc::u8 g_0058c6d0[0x4e4];
}

namespace gowc::engine {
void instance_def_release2(Instance* in);   // 0x24ea98
}

namespace gowc::engine { void instance_set_flags2(Instance* in, u32 bits); }   // 0x24c0fc
namespace gowc::engine { void instance_clear_flags2(Instance* in, u32 bits); }   // 0x24c17c

namespace gowc::game {

void save_snapshot_restore2();   // 0xcaac8

// @gow2 00017980
void script_time_set2(f32 t) { g_0057518c = t; }

// @gow2 0001bec8
void script_player_jumped2() {
    engine::instance_set_flags2(ptr<engine::Instance>(u32(g_005752a8)), 8);
    g_005752b0 = 1u;
    g_005752ac = u32(s32(render::g_video.frame));
}
void instance_set_alpha2(f32 alpha, engine::Instance* in);   // 0x1808c
u32 script_group_list2(s32 i);
s32 listener_takes2(u32 obj, u32 id);   // 0x1db04
void game_prompts_redraw2(u32 g);   // 0x31bc0
ScriptEntity* script_entity_of2(u32 instance, ListHead** groups_out);   // 0x20694

void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);
void hero_point2(engine::Vec4* out);   // 0x8a390

// @gow2 0001a33c
void script_entity_pos2(engine::Vec4* out, u32 entity) {
    if (u32(g_00575270) == entity) {
        hero_point2(out);
        return;
    }
    const u8* e = ptr<u8>(entity);
    auto rd = [](const u8* b, u32 off) { return f32(*reinterpret_cast<const be<f32>*>(b + off)); };
    const f32 x = rd(e, 8), y = rd(e, 0xc), z = rd(e, 0x10), w = rd(e, 0x14);
    const u32 joint = u16(*reinterpret_cast<const be<u16>*>(e + 0x20));
    auto* m = ptr<engine::Model>(u32(*ptr<be<u32>>(u32(*reinterpret_cast<const be<u32>*>(e + 0x18)) + 0xfc)));
    engine::Mat4 tmp;
    const engine::Mat4* j;
    if (u64(m->stamp) == u64(engine::g_xform_stamp)) {
        j = m->world_joints.get() + joint;
    } else {
        engine::model_joint_world(&tmp, m, s32(joint));
        j = &tmp;
    }
    be<f32>* o = &out->x;
    for (int c = 0; c < 4; ++c) {
        f32 t = y * f32(j->m[4 + c]);
        t = std::fmaf(x, j->m[c], t);
        t = std::fmaf(z, j->m[8 + c], t);
        o[c] = std::fmaf(w, j->m[12 + c], t);
    }
}

// @gow2 0001bba8
void script_entities_in_sphere2(engine::Vec4 sphere, void (*fn)(u8* instance, void* arg), void* arg) {
    const f32 x = sphere.x, y = sphere.y, z = sphere.z;
    const f32 r2 = f32(sphere.w) * f32(sphere.w);
    auto wd = [](u32 a) { return u32(*ptr<be<u32>>(a)); };
    for (s32 i = 0;; ++i) {
        const u32 list = script_group_list2(i);
        if (!list) return;
        for (u32 g = wd(list); g != list; g = wd(g)) {
            const u32 owner = wd(g + 8);
            if (!owner || !(u16(*ptr<be<u16>>(owner + 8)) & 4)) continue;
            const u32 head = g + 0x14;
            for (u32 e = wd(head); e != head; e = wd(e)) {
                const u32 in = wd(e + 0x18);
                if (!in || !(u16(*ptr<be<u16>>(in + 4)) & 4)) continue;
                engine::Vec4 p;
                script_entity_pos2(&p, e);
                const f32 dy = f32(p.y) - y, dx = f32(p.x) - x, dz = f32(p.z) - z;
                const f32 d2 = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (!(d2 >= r2)) fn(ptr<u8>(wd(e + 0x18)), arg);
            }
        }
    }
}

namespace {

struct Link {
    bep<Link> next;   // 0x00
    bep<Link> prev;   // 0x04
};
struct ValueNode2 {
    Link link;           // 0x00
    be<u32> value;       // 0x08
};
struct PendingObj2 {
    Link link;           // 0x00
    be<u32> obj;         // 0x08
};
struct ScriptTimer2 {
    Link link;           // 0x00
    be<u32> obj;         // 0x08
    be<u32> entity;      // 0x0c
    be<f32> time;        // 0x10
    be<u32> args[3];     // 0x14
};
GOWC_SIZE(ScriptTimer2, 0x20);
struct Fader {
    be<u32> id;          // 0x00
    be<f32> t;           // 0x04
    be<f32> duration;    // 0x08
    be<f32> from;        // 0x0c
    be<f32> to;          // 0x10
};
GOWC_SIZE(Fader, 0x14);

Link* link_at(u8* p) { return reinterpret_cast<Link*>(p); }
be<u32>& word_at(u32 addr, u32 off) { return *ptr<be<u32>>(addr + off); }
mem::Pool* pool(u32 w) { return ptr<mem::Pool>(w); }
void init(Link* head) {
    head->next = head;
    head->prev = head;
}
void unlink(Link* n) {
    Link* prev = n->prev.get();
    prev->next = n->next;
    Link* next = n->next.get();
    n->next = nullptr;
    next->prev = prev;
    n->prev = nullptr;
}
bool playing() {
    const s32 st = g_00577de8;
    return st == 0xb || u32(st - 2) <= 5;
}
f32 frame_step() { return f32(g_0056bafc[0]) * f32(g_0056baf0); }

Fader* faders() { return reinterpret_cast<Fader*>(g_00570588); }
be<s32>& fader_count() { return *reinterpret_cast<be<s32>*>(g_00570588 + 0x140); }

}

// @gow2 0001481c
Fader* fader_first() {
    if (s32(fader_count()) == 0) return nullptr;
    for (u32 i = 0; i != 16; ++i)
        if (u32(faders()[i].id) != 0) return &faders()[i];
    return nullptr;
}

// @gow2 00014864
s32 fader_count_get() { return fader_count(); }

// @gow2 00014874
void faders_clear() {
    for (u32 i = 0; i != 16; ++i) faders()[i].id = 0;
    fader_count() = 0;
}

// @gow2 000148a0
Fader* fader_next(Fader* f) {
    const s32 i = s32(f - faders()) + 1;
    if (i > 15) return nullptr;
    for (s32 j = i; j != 16; ++j)
        if (u32(faders()[j].id) != 0) return &faders()[j];
    return nullptr;
}

// @gow2 0001493c
Fader* fader_remove(Fader* f) {
    fader_count() = s32(fader_count()) - 1;
    f->id = 0;
    return fader_next(f);
}

// @gow2 00018150
void script_fade_update2() {
    auto* fade = g_005751e8;
    auto fw = [fade](u32 off) -> be<s32>& { return *reinterpret_cast<be<s32>*>(fade + off); };
    auto* out = reinterpret_cast<be<f32>*>(g_006b9f0c);
    if (s32(fw(0x14)) != 0) {
        const s32 frames = fw(0x10);
        const s32 frame = fw(0xc);
        // PC: at an unlocked frame rate the fade counts 60 Hz frames of game time (the part frame kept here)
        static f32 part = 0.0f;
        static s32 expect = -1;
        if (frame != expect) part = 0.0f;
        f32 alpha = frames == 0 ? 1.0f : (f32(frame) + part) / f32(frames);
        if (alpha > 1.0f) alpha = 1.0f;
        const s32 mode = fw(0x14);
        part += engine::g_pc_frames2;
        const s32 adv = s32(part);
        part -= f32(adv);
        fw(0xc) = frame + adv;
        expect = frame + adv;
        if (mode != 1) alpha = 1.0f - alpha;
        out[3] = alpha;
        out[0] = f32(*reinterpret_cast<be<f32>*>(fade + 0));
        out[1] = f32(*reinterpret_cast<be<f32>*>(fade + 4));
        out[2] = f32(*reinterpret_cast<be<f32>*>(fade + 8));
        if (s32(fw(0x10)) < frame + adv) {
            if (mode == 2) fw(0x14) = 0;
            fw(0xc) = 0;
            fw(0x10) = 0;
        }
    }
    Fader* f = fader_first();
    while (f) {
        const f32 t = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), f32(f->t));
        f->t = t;
        const f32 v = f32(f->from) + (t * (f32(f->to) - f32(f->from))) / f32(f->duration);
        if (v < 0.001f) instance_set_alpha2(0.0f, ptr<engine::Instance>(u32(f->id)));
        else if (v <= 0.999f) instance_set_alpha2(v, ptr<engine::Instance>(u32(f->id)));
        else instance_set_alpha2(1.0f, ptr<engine::Instance>(u32(f->id)));
        if (f32(f->t) >= f32(f->duration)) f = fader_remove(f);
        else f = fader_next(f);
    }
}

u8* visited_record_of2(u32 level);   // 0xf4648

// @gow2 00014cd8
s32 entity_trigger_note2(u32 entity, u32 key, s16 sub, u32 now) {
    u8* e = ptr<u8>(entity);
    s32 free_slot = -1;
    for (s32 i = 0; i < 12; ++i) {
        const u32 k = *reinterpret_cast<be<u32>*>(e + 0x30 + 4 * u32(i));
        if (k == key && s16(u16(*reinterpret_cast<be<u16>*>(e + 0x60 + 2 * u32(i)))) == sub) {
            *reinterpret_cast<be<u32>*>(e + 0x78 + 4 * u32(i)) = now;
            return 0;
        }
        if (free_slot < 0 && k == 0) free_slot = i;
    }
    *reinterpret_cast<be<u32>*>(e + 0x78 + 4 * free_slot) = now;
    *reinterpret_cast<be<u32>*>(e + 0x30 + 4 * free_slot) = key;
    *reinterpret_cast<be<u16>*>(e + 0x60 + 2 * free_slot) = u16(sub);
    return 1;
}

// @gow2 0001fdd4
u32 trigger_listeners2(u32 key, s32 sub, s32 first) {
    auto& next = *reinterpret_cast<be<s16>*>(g_00543398 + 0x54);
    if (first) {
        g_005752c8 = 0;
        next = -1;
        u8* o = nullptr;
        for (u32 l = *ptr<be<u32>>(key + 0xb8 + u32(g_007eec74[4]) * 4); l; l = *ptr<be<u32>>(l)) {
            if (u32(*ptr<be<u32>>(l - 0x14 + 0x48)) == bfn<void(u8*)>::to_addr(scr_entities_release2)) {
                o = ptr<u8>(l - 0x14);
                break;
            }
        }
        if (o) {
            const u32 range = *reinterpret_cast<be<u32>*>(o + 0x50);
            next = s16(u16(range));
            g_005752c8 = u16(s32(range) >> 16);
            engine::ObjClass* c1 = engine::obj_class_by_index(1);
            auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(key)));
            g_005752cc = addr_of(visited_record_of2(*reinterpret_cast<be<u32>*>(lvl + 0x88)));
        }
    }
    s16 at = next;
    u16 left = g_005752c8;
    while (left != 0) {
        const u32 h = *ptr<be<u32>>(u32(*ptr<be<u32>>(u32(g_005752cc) + 0x74)) + u32(s32(at)) * 4);
        ++at;
        if (!h) continue;
        --left;
        if (s32(s16(u16(*ptr<be<u16>>(h + 0x4a)))) == s32(s16(sub))) {
            next = at;
            g_005752c8 = left;
            return h;
        }
    }
    next = at;
    g_005752c8 = left;
    return 0;
}

// @gow2 00020154
// PC: GOWC_TRIGLOG=<part> prints each listener named <part> that a trigger query or sweep reaches
static const char* trig_log_part() {
    static const char* p = std::getenv("GOWC_TRIGLOG");
    return p;
}
static void trig_log(const char* what, u32 e, u32 o, s32 takes) {
    const char* part = trig_log_part();
    const char* n = ptr<LevelScriptObj>(o)->name.get();
    if (!part || !n || !std::strstr(n, part)) return;
    std::fprintf(stderr, "triglog %s %s entity %08x id %u takes %d t %.2f\n", what, n, e,
                 u32(u16(*ptr<be<u16>>(e + 0x22))), takes, f32(g_00575268));
}

void trigger_entered2(u32 e, u32 key, s32 sub) {
    const s16 s = s16(sub);
    bool noted = false;
    for (u32 o = trigger_listeners2(key, s, 1); o; o = trigger_listeners2(key, s, 0)) {
        if (trig_log_part()) trig_log("point", e, o, listener_takes2(o, *ptr<be<u16>>(e + 0x22)));
        if (!listener_takes2(o, *ptr<be<u16>>(e + 0x22))) continue;
        if (!noted) {
            noted = true;
            if (entity_trigger_note2(e, key, s, g_005708e8) == 0) return;
        }
        if (trig_log_part())   // PC: whether message 2 goes out; takes = d0 * 16 + flags & 0xf
            trig_log(u32(g_005752d0) == 0 && !(u32(*ptr<be<u32>>(e + 0x28)) & 1) ? "point-msg2" : "point-held", e, o,
                     s32(u32(g_005752d0)) * 16 + s32(u32(*ptr<be<u32>>(e + 0x28)) & 0xf));
        if (u32(g_005752d0) == 0 && !(u32(*ptr<be<u32>>(e + 0x28)) & 1)) {
            auto* so = ptr<ScriptObj>(o);
            so->vt->message(so, ptr<void>(e), 2);
        }
    }
}

bool entity_names_handler2(const void* e, const LevelScriptObj* o);   // 0x14d9c

// @gow2 0001ff90
s32 followed_sweep_report2() {
    const u32 e = coll_query2().data;
    const CollHit2& hit = coll_hit2();
    const u32 key = u32(hit.shape) ? u32(*ptr<be<u32>>(u32(hit.shape) + 0x18)) : 0u;
    const s16 sub = s16(u16(*ptr<be<u16>>(u32(hit.material) + 2)));
    for (s32 what : {2, 4}) {
        for (u32 o = trigger_listeners2(key, sub, 1); o; o = trigger_listeners2(key, sub, 0)) {
            if (trig_log_part()) trig_log(what == 2 ? "sweep" : "sweep-out", e, o, listener_takes2(o, *ptr<be<u16>>(e + 0x22)));
            if (!listener_takes2(o, *ptr<be<u16>>(e + 0x22))) continue;
            if (entity_names_handler2(ptr<void>(e), ptr<LevelScriptObj>(o))) continue;
            auto* so = ptr<ScriptObj>(o);
            so->vt->message(so, ptr<void>(e), what);
        }
    }
    return engine::kCollContinue;
}

namespace {

u32 handler_param2(u32 o, u32 off, u32 kind) {
    auto& at = *ptr<be<s32>>(o + off);
    auto& v = *ptr<be<u32>>(o + off + 4);
    if (s32(at) != -1) {
        g_00572178 = o;
        auto* code = ptr<be<u32>>(o + 0x60);
        v = engine::script_eval(code, u32(*code) + u32(s32(at)), kind);
    }
    return v;
}

// @gow2 0001ed44
u32 handler_may_run2(u32 o) { return handler_param2(o, 0x80, engine::kScriptBool); }

// @gow2 00025e64
[[maybe_unused]] u32 handler_string2(u32 o) { return handler_param2(o, 0x90, engine::kScriptString); }

// @gow2 0001edb0
void timer_run2(u32 obj, u32 entity) {
    if (static const char* fl = std::getenv("GOWC_FIRELOG"); fl && std::strstr(ptr<LevelScriptObj>(obj)->name.get(), fl))
        std::fprintf(stderr, "[timer] %s may %d\n", ptr<LevelScriptObj>(obj)->name.get(), s32(handler_may_run2(obj)));   // PC: test log
    if (s32(handler_may_run2(obj)) == 0) return;
    handler_param2(obj, 0x88, engine::kScriptNone);
    auto* so = ptr<ScriptObj>(obj);
    so->vt->run(so, ptr<ScriptEntity>(entity));
}

// @gow2 00021028
void script_call_run2(Link* n) {
    const u32 call = addr_of(n);
    const u32 h = word_at(call, 0x18);
    const u32 slot = u32(g_00577518) + 8 + (h & 0x1ff) * 12;
    u32 in = 0;
    if (u32(word_at(slot, 0)) == h) in = word_at(slot, 4);
    ScriptEntity* ent = script_entity_of2(in, nullptr);
    g_005752d8 = addr_of(ent);
    Link* list = link_at(g_0057524c + 0x40);
    static const bool calllog = std::getenv("GOWC_CALLLOG") != nullptr;
    bool show = false;
    if (calllog) {
        static u32 last[4] = {~0u, 0, 0, 0};
        const u32 cur[4] = {u32(u16(*ptr<be<u16>>(call + 8))), u32(word_at(call, 0xc)), u32(word_at(call, 0x10)),
                            u32(word_at(call, 0x14))};
        if (std::memcmp(cur, last, sizeof cur) != 0) {
            std::memcpy(last, cur, sizeof cur);
            std::fprintf(stderr, "[call] ev %x args %x %x %x inst %08x:", cur[0], cur[1], cur[2], cur[3], in);
            show = true;
        }
    }
    for (Link* p = list->next.get(); p != list; p = p->next.get()) {
        const u32 o = reinterpret_cast<ValueNode2*>(p)->value;
        auto& at = *ptr<be<s32>>(o + 0xa0);
        auto& id = *ptr<be<u32>>(o + 0xa4);
        if (s32(at) != -1) {
            g_00572178 = o;
            auto* code = ptr<be<u32>>(o + 0x60);
            id = engine::script_eval(code, u32(*code) + u32(s32(at)), 1);
        }
        if (u32(id) != u32(u16(*ptr<be<u16>>(call + 8)))) continue;
        if (show) std::fprintf(stderr, " %s", ptr<LevelScriptObj>(o)->name.get());
        g_0057523c = word_at(call, 0xc);
        g_00575240 = word_at(call, 0x10);
        g_00575244 = word_at(call, 0x14);
        auto* so = ptr<ScriptObj>(o);
        so->vt->message(so, ent, 5);
    }
    if (show) std::fprintf(stderr, "\n");
}

// @gow2 00021d94
s32 trigger_left2(u32 e, be<u32>* key, be<s16>* sub, u32 now, s32 first) {
    if (first) g_005752e0 = 0;
    else if (s32(g_005752e0) > 11) return 0;
    for (;;) {
        const s32 i = g_005752e0;
        const u32 k = word_at(e, 0x30 + 4 * i);
        if (k != 0 && u32(word_at(e, 0x78 + 4 * i)) != now) {
            *key = k;
            if (u16(*ptr<be<u16>>(k + 4)) & 4) {
                engine::ObjClass* c1 = engine::obj_class_by_index(1);
                auto* lvl = static_cast<const u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(k)));
                if (u16(*reinterpret_cast<const be<u16>*>(lvl + 8)) & 4) {
                    auto* part = ptr<be<u16>>(e + 0x60 + 2 * i);
                    *sub = s16(u16(*part));
                    *part = 0xffff;
                    word_at(e, 0x30 + 4 * i) = 0u;
                    g_005752e0 = i + 1;
                    return 1;
                }
            }
        }
        g_005752e0 = i + 1;
        if (i + 1 > 11) return 0;
    }
}

}

// @gow2 00014c04 @gow2 00014b58
void entity_release2(u32 e) {
    if (u32(word_at(e, 0x2c))) {
        const u32 head = addr_of(g_00570588 + 0x144);
        for (u32 n = word_at(head, 0); n != head; n = word_at(n, 0))
            if (u32(word_at(n, 0xc)) == e) word_at(n, 0xc) = 0u;
    }
    if (const u32 o = word_at(e, 0x1c)) {
        auto* so = ptr<ScriptObj>(o);
        so->vt->release(so);
    }
}

namespace {

// @gow2 0001f718
void entity_end_notify2(u32 e) {
    const u32 in = word_at(e, 0x18);
    if (!in || !u32(word_at(e, 0x24))) return;
    engine::ObjClass* c1 = engine::obj_class_by_index(1);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(in)));
    if (u16(*ptr<be<u16>>(u32(*reinterpret_cast<be<u32>*>(lvl + 0x88)) + 8)) & 2) return;
    auto* so = ptr<ScriptObj>(u32(word_at(e, 0x24)));
    so->vt->message(so, ptr<void>(e), 6);
}

void entity_frame2(u32 e) {
    const u32 f = word_at(e, 0x28);
    const u32 in = word_at(e, 0x18);
    if (!(f & 0x10) && !(f & 2) && in && (u16(*ptr<be<u16>>(in + 4)) & 4)) {
        engine::Vec4 pos;
        script_entity_pos2(&pos, e);
        {   // PC: GOWC_TRIGNEAR="x y z r" logs entities whose trigger point is within r of (x, y, z)
            static const char* near_env = std::getenv("GOWC_TRIGNEAR");
            static f32 nx = 0, ny = 0, nz = 0, nr = -1;
            static u32 tick = 0;
            if (near_env && nr < 0 && std::sscanf(near_env, "%f %f %f %f", &nx, &ny, &nz, &nr) != 4) nr = 0;
            if (near_env && nr > 0) {
                const f32 dx = f32(pos.x) - nx, dy = f32(pos.y) - ny, dz = f32(pos.z) - nz;
                if (dx * dx + dy * dy + dz * dz < nr * nr && (++tick % 20) == 0)
                    std::fprintf(stderr, "trignear entity %08x id %u at %.0f %.0f %.0f\n", e,
                                 u32(u16(*ptr<be<u16>>(e + 0x22))), f32(pos.x), f32(pos.y), f32(pos.z));
            }
        }
        CollHitList2 hits;
        const s32 n = coll_level_point_query2(3, 0xff9ce00fu, pos, 0, &hits);
        for (s32 i = 0; i < n; ++i) trigger_entered2(e, hits.e[i].owner, s32(u32(hits.e[i].mat_id)));
        be<u32> key;
        be<s16> sub;
        for (s32 first = 1; trigger_left2(e, &key, &sub, g_005708e8, first); first = 0) {
            for (s32 first_obj = 1;; first_obj = 0) {
                const u32 o = trigger_listeners2(key, s16(sub), first_obj);
                if (!o) break;
                if (listener_takes2(o, *ptr<be<u16>>(e + 0x22))) {
                    auto* so = ptr<ScriptObj>(o);
                    so->vt->message(so, ptr<void>(e), 4);
                }
            }
        }
    }
    u32 fl = word_at(e, 0x28);
    if (fl & 1) word_at(e, 0x28) = fl &= ~1u;
    if (fl & 2) {
        entity_end_notify2(e);
        word_at(e, 0x28) = (u32(word_at(e, 0x28)) & ~2u) | 4;
    }
}

}

void c13_part_set_alpha2(engine::C13Part* o, f32 alpha);   // 0x27c620

namespace {
const be<u32>* alpha_classes2() { return reinterpret_cast<const be<u32>*>(g_004b9870); }
u32 first_child_link2(engine::Instance* in, u32 cls) {
    return *ptr<be<u32>>(addr_of(in) + 0xb8 + u32(g_007eec74[cls]) * 4);
}
}

// @gow2 00014760
void fader_set2(f32 t, f32 duration, f32 from, f32 to, engine::Instance* in) {
    Fader* free_one = nullptr;
    Fader* f = nullptr;
    for (s32 i = 0; i < 16; ++i) {
        Fader* x = faders() + i;
        if (u32(x->id) == addr_of(in)) {
            f = x;
            break;
        }
        if (free_one == nullptr && u32(x->id) == 0) free_one = x;
    }
    if (f == nullptr) f = free_one;
    if (f == nullptr) return;
    if (u32(f->id) == 0) {
        f->id = addr_of(in);
        fader_count() = s32(fader_count()) + 1;
    }
    f->t = t;
    f->duration = duration;
    f->from = from;
    f->to = to;
}

// @gow2 0001798c
f32 instance_alpha2(engine::Instance* in) {
    for (const be<u32>* c = alpha_classes2(); u32(*c) != 0; ++c) {
        if (const u32 link = first_child_link2(in, *c)) return *ptr<be<f32>>(link - 0x14 + 0xbc);
    }
    return 0.0f;
}

// @gow2 0001808c
void instance_set_alpha2(f32 alpha, engine::Instance* in) {
    for (const be<u32>* c = alpha_classes2() + 4; u32(*c) != 0; ++c) {
        for (u32 link = first_child_link2(in, *c); link != 0; link = *ptr<be<u32>>(link))
            c13_part_set_alpha2(ptr<engine::C13Part>(link - 0x14), alpha);
    }
}

// @gow2 00017a10
void instance_fade2(f32 time, f32 to, engine::Instance* in) {
    fader_set2(0.0f, time, instance_alpha2(in), to, in);
}

namespace {

void groups_frame2() {
    Link* gone_defs = link_at(g_0057529c);
    for (s32 k = 0;; ++k) {
        auto* list = ptr<Link>(script_group_list2(k));
        if (!list) break;
        for (Link* g = list->next.get(); g != list; g = g->next.get()) {
            const u32 grp = reinterpret_cast<ValueNode2*>(g)->value;
            if (!grp || !(u16(*ptr<be<u16>>(grp + 8)) & 4)) continue;
            Link* ents = reinterpret_cast<Link*>(reinterpret_cast<u8*>(g) + 0x14);
            for (Link* n = ents->next.get(); n != ents;) {
                Link* nx = n->next.get();
                const u32 e = addr_of(n);
                g_005752d8 = e;
                const u32 f = word_at(e, 0x28);
                if (f & 4) {
                    if (f & 8) {
                        auto* v = static_cast<ValueNode2*>(mem::pool_alloc(pool(g_005752b4)));
                        v->link.prev = nullptr;
                        v->value = word_at(e, 0x18);
                        v->link.next = gone_defs;
                        Link* last = gone_defs->prev.get();
                        gone_defs->prev = &v->link;
                        v->link.prev = last;
                        last->next = &v->link;
                    }
                    unlink(n);
                    entity_release2(e);
                    mem::pool_free(pool(g_00575200[2]), n);   // 0x18654
                } else {
                    entity_frame2(e);
                }
                n = nx;
            }
        }
    }

    const u32 fo = g_00575270;
    if (fo && u32(g_0057795c) != 0 && !(u32(word_at(fo, 0x28)) & 0x10)) {
        engine::Vec4 pos;
        script_entity_pos2(&pos, fo);
        if (trig_log_part()) {   // PC: the followed entity's sweep, every 30th frame
            static u32 n = 0;
            if (++n % 30 == 0)
                std::fprintf(stderr, "triglog follow %08x id %u %.0f %.0f %.0f skip %u t %.2f\n", fo,
                             u32(u16(*ptr<be<u16>>(fo + 0x22))), f32(pos.x), f32(pos.y), f32(pos.z),
                             u32(g_005752b0), f32(g_00575268));
        }
        if (u32(g_005752b0) != 0) {
            g_005752b0 = 0;
        } else {
            const u32 lvl = g_006b9ce8;
            word_at(lvl, 0x105c) = word_at(lvl, 0x1048);
            CollQuery2& q = coll_query2();
            q.data = fo;
            q._20 = 0;
            q._00 = 0xff9ce00fu;
            q.report = followed_sweep_report2;
            q.mask = 0;
            q.flags = 0;
            q._10[0] = 0;
            q._10[1] = 0;
            q._10[2] = 0;
            engine::Vec4 from;
            from.x = g_005752e8[0];
            from.y = g_005752e8[1];
            from.z = g_005752e8[2];
            from.w = g_005752e8[3];
            level_hit_segment2(lvl, from, pos);
            word_at(u32(g_006b9ce8), 0x105c) = word_at(u32(g_006b9ce8), 0x103c);
        }
        g_005752e8[0] = pos.x;
        g_005752e8[1] = pos.y;
        g_005752e8[2] = pos.z;
        g_005752e8[3] = pos.w;
    }
}

void countdowns_frame2() {
    u8* v = g_005706cc;
    auto value = [v](s32 i) -> be<f32>& { return *reinterpret_cast<be<f32>*>(v + 0x8 + 4 * i); };
    auto total = [v](s32 i) -> be<f32>& { return *reinterpret_cast<be<f32>*>(v + 0x18 + 4 * i); };
    bool shown = false;
    for (s32 i = 0; i <= 3; ++i) {
        const u8 fl = v[0x28 + i];
        if (fl == 0) continue;
        if (!(fl & 2)) value(i) = f32(value(i)) - frame_step();
        const f32 left = value(i);
        if (left <= 0.0f) {
            value(i) = 0.0f;
            v[0x28 + i] = 0;
            total(i) = 0.0f;
            script_event_post2(0x41a, u32(i + 1), 0, 0, g_005752a8);
            continue;
        }
        if (!(fl & 4)) continue;
        const u32 game = g_005761f4;
        const s32 gone = 100 - s32((left * 100.0f) / f32(total(i)) + 0.5f);
        const s32 secs = s32(left + 0.5f);
        u32 mode;
        if (u32(word_at(game, 0x1f9c)) == 0 && u32(word_at(game, 0x1fa0)) == 0 && u32(word_at(game, 0x1fa4)) == 0)
            mode = s32(g_00577de8) == 0xb ? 1 : 0;
        else
            mode = 0;
        shown = true;
        if (u32(word_at(game, 0x2014)) == mode && s32(word_at(game, 0x44)) == gone && s32(word_at(game, 0x48)) == secs)
            continue;
        word_at(game, 0x44) = u32(gone);
        word_at(game, 0x48) = u32(secs);
        word_at(game, 0x2014) = mode;
        word_at(game, 0x358) = mode;
        game_prompts_redraw2(game);
    }
    if (shown) return;
    const u32 game = g_005761f4;
    if (u32(word_at(game, 0x2014)) != 0 || u32(word_at(game, 0x44)) != 0 || u32(word_at(game, 0x48)) != 0) {
        word_at(game, 0x2014) = 0;
        word_at(game, 0x358) = 0;
        word_at(game, 0x44) = 0;
        word_at(game, 0x48) = 0;
        game_prompts_redraw2(game);
    }
}

}

// @gow2 00021f2c
void script_entities_frame2() {
    g_005752d4 = 0;
    g_005708e8 = u32(s32(render::g_video.frame));
    if (playing()) g_00575268 = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), f32(g_00575268));

    const u32 player = g_005752a8;
    if (player && (u16(*ptr<be<u16>>(player + 0xf0)) & 8)) {
        const u32 until = g_005752ac;
        if (until != 0 && until < u32(g_005708e8)) {
            g_005752ac = 0;
            engine::instance_clear_flags2(ptr<engine::Instance>(player), 8);
        }
    }

    g_005752d8 = 0;
    Link* gone_defs = link_at(g_0057529c);
    for (Link* n = gone_defs->next.get(); n != gone_defs;) {
        Link* nx = n->next.get();
        engine::instance_def_release2(ptr<engine::Instance>(u32(reinterpret_cast<ValueNode2*>(n)->value)));
        mem::pool_free(pool(g_005752b4), n);
        n = nx;
    }
    gone_defs->next = gone_defs;
    gone_defs->prev = gone_defs;

    Link* gone_levels = link_at(g_00575294);
    if (gone_levels->next.get() != gone_levels) {
        Link* pending = link_at(g_0057524c);
        for (Link* n = pending->next.get(); n != pending;) {
            Link* nx = n->next.get();
            const u32 o = reinterpret_cast<PendingObj2*>(n)->obj;
            const u32 level = word_at(o, 0x5c);
            bool gone = false;
            for (Link* l = gone_levels->next.get(); l != gone_levels; l = l->next.get())
                if (u32(reinterpret_cast<ValueNode2*>(l)->value) == level) {
                    gone = true;
                    break;
                }
            if (gone) {
                if (u32(g_005752e4) != 0) {
                    g_00575268 = f32(g_0057526c);
                    script_time_set2(g_0057526c);
                }
                g_00572178 = o;
                auto* so = ptr<ScriptObj>(o);
                so->vt->message(so, nullptr, 1);
                g_00572178 = 0;
                unlink(n);
                mem::pool_free(pool(g_00575248), n);
            }
            n = nx;
        }
        if (u32(g_005752e4) != 0) {
            g_00575268 = f32(g_0057526c);
            g_005752e4 = 0;
            script_time_set2(g_0057526c);
            save_snapshot_restore2();
            const u32 pe = addr_of(script_entity_of2(g_005752a8, nullptr));
            // PC: a GOWC_START_LEVEL start takes its start save at the level's start point before the zones there have
            static const bool direct = std::getenv("GOWC_START_LEVEL") != nullptr;
            extern bool g_gowc_start_save2;
            const u32 held = (direct && g_gowc_start_save2) ? 0u : 1u;
            word_at(pe, 0x28) = (u32(word_at(pe, 0x28)) & ~0x10u) | held;
        }
        if (s32(g_0054ed04) != 0) g_00577e94 = 0;
        for (Link* n = gone_levels->next.get(); n != gone_levels;) {
            Link* nx = n->next.get();
            mem::pool_free(pool(g_005752b4), n);
            n = nx;
        }
        gone_levels->prev = gone_levels;
        gone_levels->next = gone_levels;
    }

    if (playing()) groups_frame2();

    Link* calls = link_at(g_0057524c + 0xc);
    Link* timers = link_at(g_005706cc);
    for (s32 round = 0;; ++round) {
        g_005752d8 = 0;
        g_00572178 = 0;
        for (Link* n = calls->next.get(); n != calls;) {
            Link* nx = n->next.get();
            script_call_run2(n);
            mem::pool_free(pool(g_00575254), n);
            n = nx;
        }
        init(calls);
        for (Link* n = timers->next.get(); n != timers && f32(reinterpret_cast<ScriptTimer2*>(n)->time) <= f32(g_00575268);
             n = timers->next.get()) {
            auto* t = reinterpret_cast<ScriptTimer2*>(n);
            unlink(n);
            g_005752d8 = t->entity;
            g_0057523c = t->args[0];
            g_00575240 = t->args[1];
            g_00575244 = t->args[2];
            timer_run2(t->obj, t->entity);
            if (const u32 e = t->entity) word_at(e, 0x2c) = u32(word_at(e, 0x2c)) - 1;
            mem::pool_free(pool(g_00575200[14]), t);
        }
        g_00572178 = 0;
        g_005752d8 = 0;
        if (calls->next.get() == calls || round == 9) break;
    }

    if (playing()) countdowns_frame2();
    script_fade_update2();
}

// @gow2 0001fc8c
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance) {
    if (static const char* ml = std::getenv("GOWC_MOVELOG"); ml && (event == 0x40b || event == 0x417)) {
        const char* nm = "?";
        static char buf[1024];
        std::strncpy(buf, ml, sizeof buf - 1);
        for (char* t = std::strtok(buf, ","); t; t = std::strtok(nullptr, ","))
            if (engine::name_hash(t, 0) == arg) { nm = ml + (t - buf); break; }
        char one[64] = {};
        for (u32 i = 0; i < 63 && nm[i] && nm[i] != ','; ++i) one[i] = nm[i];
        std::fprintf(stderr, "[move] %s %08x inst %08x %s\n", event == 0x40b ? "start" : "end", arg, instance, one);
    }
    if (s32(*reinterpret_cast<be<s32>*>(g_0058c6d0)) == 0) return;
    u32 target = 0;
    if (instance) {
        engine::ObjClass* c = engine::obj_class_by_index(1);
        u8* level = static_cast<u8*>(c->vt->slot_50(c, ptr<engine::ObjHdr>(instance)));
        const u32 owner = *reinterpret_cast<be<u32>*>(level + 0x88);
        if (u16(*ptr<be<u16>>(owner + 8)) & 2) return;
        if (const u32 list = word_at(instance, 0xf4); list && u32(word_at(list, 0)) != list)
            target = word_at(word_at(list, 0), 8);
    }
    auto* call = static_cast<u8*>(mem::pool_alloc(pool(g_00575254)));
    Link* link = reinterpret_cast<Link*>(call);
    link->prev = nullptr;
    *reinterpret_cast<be<u32>*>(call + 0x18) = target;
    *reinterpret_cast<be<u16>*>(call + 8) = u16(event);
    *reinterpret_cast<be<u32>*>(call + 0xc) = arg;
    *reinterpret_cast<be<u32>*>(call + 0x10) = a;
    *reinterpret_cast<be<u32>*>(call + 0x14) = b;
    Link* head = link_at(g_0057524c + 0xc);
    Link* last = head->prev.get();
    link->next = head;
    head->prev = link;
    link->prev = last;
    last->next = link;
}

// @gow2 0001959c
void script_event_queue2(u32 event, u32 arg, u32 a, u32 b) {
    auto* call = static_cast<u8*>(mem::pool_alloc(pool(g_00575254)));
    Link* link = reinterpret_cast<Link*>(call);
    link->prev = nullptr;
    *reinterpret_cast<be<u32>*>(call + 0x18) = 0u;
    *reinterpret_cast<be<u16>*>(call + 8) = u16(event);
    *reinterpret_cast<be<u32>*>(call + 0xc) = arg;
    *reinterpret_cast<be<u32>*>(call + 0x10) = a;
    *reinterpret_cast<be<u32>*>(call + 0x14) = b;
    Link* head = link_at(g_0057524c + 0xc);
    Link* last = head->prev.get();
    link->next = head;
    head->prev = link;
    link->prev = last;
    last->next = link;
}

// @gow2 000191ec
void script_timer_add2(u32 obj, u32 e, f32 time) {
    if (e) word_at(e, 0x2c) = u32(word_at(e, 0x2c)) + 1;
    auto* t = static_cast<ScriptTimer2*>(mem::pool_alloc(pool(g_00575200[14])));
    t->link.next = nullptr;
    t->link.prev = nullptr;
    t->obj = obj;
    t->entity = e;
    t->time = time;
    t->args[0] = u32(g_0057523c);
    t->args[1] = u32(g_00575240);
    t->args[2] = u32(g_00575244);
    Link* timers = link_at(g_005706cc);
    Link* at = timers;
    for (Link* n = timers->next.get(); n != timers; n = n->next.get()) {
        if (f32(reinterpret_cast<ScriptTimer2*>(n)->time) > time) {
            at = n;
            break;
        }
    }
    Link* prev = at->prev.get();
    t->link.next = at;
    at->prev = &t->link;
    t->link.prev = prev;
    prev->next = &t->link;
}

u32 object_level2(u32 obj);
void script_groups_forget_level2(u32 level);   // 0x21ca0
void level_records_release2(u32 level);        // 0xf60b4

// @gow2 00022af0
void script_level_release2(engine::ObjClass* level) {
    const u32 lv = addr_of(level);
    script_groups_forget_level2(lv);
    u8* head = g_0057524c + 0xc;
    for (u32 n = word_at(addr_of(head), 0); n != addr_of(head);) {
        const u32 next = word_at(n, 0);
        const u32 h = word_at(n, 0x18);
        const u32 e = u32(g_00577518) + (h & 0x1ff) * 12 + 8;
        const u32 obj = word_at(e, 4);
        if (u32(word_at(e, 0)) == h && obj && object_level2(obj) == lv) {
            unlink(ptr<Link>(n));
            mem::pool_free(pool(g_00575254), ptr<u8>(n));
        }
        n = next;
    }
    for (Fader* f = fader_first(); f;) {
        if (object_level2(u32(f->id)) == lv) f = fader_remove(f);
        else f = fader_next(f);
    }
    level_records_release2(lv);
}

}
