#include "engine/engine/sound_ref.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/engine/sound_voice.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"
#include "gow1/scream/plugin.h"
#include "gow1/core/trig.h"
#include <cmath>

extern "C" {
using gowc::engine::ObjClass;
using gowc::engine::ObjHdr;
using gowc::engine::ObjDef;
extern gowc::be<gowc::u32> g_007eec80;
extern gowc::be<gowc::u32> g_00821cbc;
extern gowc::be<gowc::s32> g_00821cc0;
extern gowc::be<gowc::u32> g_00821cc4;
extern gowc::be<gowc::u32> g_00821e50;
extern gowc::be<gowc::u32> g_00821e58;
extern gowc::be<gowc::u32> g_008223e4;
extern gowc::u8 g_00821e74[4];
extern gowc::u8 g_00821d74[4];
}

namespace gowc::snd {
struct SoundBus {
    be<s32> level;   // 0x00
    be<s32> value;   // 0x04
};
extern SoundBus g_sound_buses[16];   // 0x821c3c
}

namespace gowc::engine {
void sound_node_start2(void* node);    // 0x2a3ec4
void c26_obj_play2(void* emitter, u32 sound);   // 0x2a3f68
void sound_node_pause2(void* node);    // 0x2a3844
void sound_node_resume2(void* node);   // 0x2a37e0
}

namespace gowc::engine {
void reverb_add2(s32 level, f32 weight);   // 0x2a66c8
f32 obj_time_rate2(ObjHdr* o, s32 group);   // 0x24be88
f32 class3_eval_dt2(u8* e);                 // 0x2267d0

void c26_server_dtor(ObjClass* c);   // 0x2a9dc0
void c26_server_destroy_self(ObjClass* c);   // 0x2a9ff8

ObjHdr* c26_record_load2(ObjClass*, void* rec, void* payload);   // 0x2a70cc
ObjHdr* sound_server_load2(ObjClass* c, void* record, void* data);

void pooled_register(ObjClass*);
bool pooled_construct(ObjClass* c, ObjHdr* o, const ObjDef*);
bool obj_class_construct(ObjClass*, ObjHdr*, const ObjDef*);
ObjHdr* obj_class_find_existing(ObjClass*, const ObjDef*);
void obj_class_slot_28(ObjClass*, ObjHdr*);
void obj_class_slot_2c(ObjClass*);
PoolRing* world_pools2(u8* l, u32 cls);
mem::Pool* world_pool_create2(u8* l, u32 cls, u32 size, u32 count, u16 grow, u32 align);

namespace {
struct C26Def2 : ObjDef {
    be<u32> _10[5];      // 0x10
    be<u32> flags;       // 0x24
    be<u32> _28[7];      // 0x28
    u8 kind;             // 0x44
    u8 _45;              // 0x45
    be<u16> _46;         // 0x46
    be<f32> a;           // 0x48
    be<f32> b;           // 0x4c
    be<u32> _50;         // 0x50
    be<u32> name_hash;   // 0x54
};
GOWC_SIZE(C26Def2, 0x58);

struct C26Obj2 : Node {
    ObjLink ring;           // 0x70
    be<f32> weight;         // 0x78
    be<f32> floor;          // 0x7c
    be<f32> scale;          // 0x80
    be<u32> d_10[4];        // 0x84
    be<u32> d_20[8];        // 0x94
    be<u32> d_40;           // 0xb4
    u8 d_44;                // 0xb8
    u8 d_45;                // 0xb9
    be<u16> d_46;           // 0xba
    be<f32> d_48;           // 0xbc
    be<f32> d_4c;           // 0xc0
    be<u32> d_50;           // 0xc4
    be<f32> _c8;            // 0xc8
    be<u16> _cc;            // 0xcc
    u8 _ce, _cf;            // 0xce
    be<u32> name_hash;      // 0xd0
    bep<mem::Pool> nodes;   // 0xd4
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C26Obj2, ring, 0x70);
GOWC_OFFSET(C26Obj2, d_20, 0x94);
GOWC_OFFSET(C26Obj2, name_hash, 0xd0);
#pragma clang diagnostic pop
GOWC_SIZE(C26Obj2, 0xd8);

// @gow2 002a391c
void c26_curve_nearest2(Vec4* out, C26Obj2* o, Vec4 at, f32 outer) {
    camera_curve_closest(out, ptr<CameraCurve>(u32(o->d_50)), at);
    const f32 dy = f32(out->y) - at.y, dx = f32(out->x) - at.x, dz = f32(out->z) - at.z;
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    o->_c8 = dist <= outer ? f32(out->w) : -1.0f;
}

struct C26Server2 : PooledServer {
    bep<mem::Pool> nodes;            // 0x4c
};
GOWC_SIZE(C26Server2, 0x50);
struct C26FirstServer2 : C26Server2 {
    be<u32> defaults;                // 0x50
};
GOWC_SIZE(C26FirstServer2, 0x54);
}

// @gow2 002a4878 @gow2 002a40fc
void c26_def_init2(void* p, f32 a, f32 b, u8 kind) {
    auto* d = static_cast<C26Def2*>(p);
    objdef_init(d, 0x15, 0);
    d->b = b;
    d->a = a;
    d->_50 = 0;
    d->kind = kind;
    d->flags = 0x400;
    for (auto& w : d->_10) w = 0;
    for (auto& w : d->_28) w = 0;
    d->_45 = 0;
    d->_46 = 0;
    d->name_hash = 0;
}

// @gow2 002a45d0 @gow2 002a4664
void c26_def_init_empty2(void* p) {
    auto* d = static_cast<C26Def2*>(p);
    objdef_init(d, 0x15, 0);
    d->_50 = 0;
    d->flags = 0x400;
    d->b = 0.0f;
    for (auto& w : d->_10) w = 0;
    d->kind = 0;
    for (auto& w : d->_28) w = 0;
    d->_45 = 0;
    d->_46 = 0;
    d->a = 0.0f;
    d->name_hash = 0;
}

// @gow2 002a4bf8
void c26_obj_mark_fixed2(ObjHdr* p) {
    auto* o = reinterpret_cast<C26Obj2*>(p);
    o->d_46 = u16(o->d_46) | 0x8000;
    for (ObjLink* l = o->ring.next.get(); l != &o->ring; l = l->next.get()) {
        auto& f = *reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(l) + 8);
        f = u16(f) | 0x8000;
    }
}

// @gow2 002a4c38 @gow2 002a3d34
void c26_obj_construct2(void* p, const ObjDef* def, mem::Pool* nodes) {
    auto* o = static_cast<C26Obj2*>(p);
    node_init(o, def);
    const auto* d = reinterpret_cast<const C26Def2*>(def);
    o->ring.prev = &o->ring;
    o->ring.next = &o->ring;
    o->floor = 0.0f;
    o->scale = 1.0f;
    o->weight = 0.0f;
    const auto* w = reinterpret_cast<const be<u32>*>(def);
    for (int i = 0; i < 8; ++i) o->d_20[i] = u32(w[8 + i]);
    o->d_40 = u32(w[0x10]);
    o->d_44 = d->kind;
    o->d_45 = d->_45;
    o->d_46 = u16(d->_46);
    o->d_48 = f32(d->a);
    o->d_4c = f32(d->b);
    o->d_50 = u32(d->_50);
    o->_c8 = -1.0f;
    o->_cf = 0;
    o->name_hash = 0;
    o->nodes = nodes;
    o->_cc = 0;
    o->_ce = 0;
    for (int i = 0; i < 4; ++i) o->d_10[i] = u32(w[4 + i]);
    const u32 hash = d->name_hash;
    if (hash && (u16(d->_46) & 1) && !find_hashed(hash))
        o->name_hash = frame_register_hash(current_frame(), hash, addr_of(o));
}

// @gow2 002a7068
ObjHdr* c26_obj_alloc2(ObjClass* c, const ObjDef* def) {
    auto* s = reinterpret_cast<C26Server2*>(c);
    auto* o = static_cast<C26Obj2*>(mem::pool_alloc(s->pool.get()));
    c26_obj_construct2(o, def, s->nodes.get());
    return o;
}

// @gow2 002a3708
void c26_obj_drop2(C26Obj2* o) {
    ObjLink* head = &o->ring;
    while (head->next.get() != head) {
        ObjLink* n = head->next.get();
        n->prev->next = n->next;
        n->next->prev = n->prev;
        n->next = nullptr;
        n->prev = nullptr;
        mem::pool_free(o->nodes.get(), n);
    }
}

// @gow2 002a4dc8 @gow2 002a3c9c
void c26_obj_destruct2(C26Obj2* o) {
    if (u32(o->name_hash)) frame_remove_hash(current_frame(), o->name_hash);
    c26_obj_drop2(o);
    obj_detach(o);
}

// @gow2 002a7018
void c26_obj_free2(ObjClass* c, ObjHdr* o) {
    c26_obj_destruct2(static_cast<C26Obj2*>(o));
    mem::pool_free(reinterpret_cast<C26Server2*>(c)->pool.get(), o);
}

// @gow2 002a4a74
void c26_obj_wake2(ObjHdr* o) {
    auto* head = reinterpret_cast<ObjLink*>(reinterpret_cast<u8*>(o) + 0x70);
    for (ObjLink* n = head->next.get(); n != head; n = n->next.get()) {
        const u32 h = u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(n) + 0xc));
        if (!((h >> 4) & 1)) continue;
        be<u32> handle = h;
        if (sound_handle_alive(&handle)) sound_node_start2(n);
    }
}

// @gow2 002a6fec
bool c26_obj_can_activate2(ObjClass*, ObjHdr* o) {
    c26_obj_wake2(o);
    return true;
}

// @gow2 002a497c
void c26_obj_sleep2(ObjHdr* o) {
    auto* head = reinterpret_cast<ObjLink*>(reinterpret_cast<u8*>(o) + 0x70);
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        u8* n = reinterpret_cast<u8*>(l);
        const s32 voice = s32(*reinterpret_cast<be<s32>*>(n + 0x10));
        if (!voice) continue;
        if (n[0xb]) {
            const u32 a = u32(*reinterpret_cast<be<u32>*>(g_00821e74));
            const u32 b = u32(*reinterpret_cast<be<u32>*>(g_00821d74));
            (void)a; (void)b;
        }
        const u32 h = u32(*reinterpret_cast<be<u32>*>(n + 0xc));
        if (((h >> 4) & 1) || n[0xa] == 3 || s16(*reinterpret_cast<be<s16>*>(n + 8)) < 0)
            snd::plugin_call5(0x534d5044, 0xc, u32(voice), 0, 0, 0, 0);
        *reinterpret_cast<be<u32>*>(n + 0x10) = 0u;
        n[0xa] = 0;
    }
}

// @gow2 002a38a4
void c26_node_kill2(u8* n) {
    if (const u32 voice = u32(*reinterpret_cast<be<u32>*>(n + 0x10))) {
        snd::plugin_call5(0x534d5044, 0xc, voice, 1, 0, 0, 0);
        n[0xa] = 0;
        *reinterpret_cast<be<u32>*>(n + 0x10) = 0u;
    }
    *reinterpret_cast<be<u16>*>(n + 8) = u16(*reinterpret_cast<be<u16>*>(n + 8)) & u16(~0x1000);
}

// @gow2 002a4b10
void c26_obj_kill_all2(ObjHdr* o) {
    auto* head = reinterpret_cast<ObjLink*>(reinterpret_cast<u8*>(o) + 0x70);
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        u8* n = reinterpret_cast<u8*>(l);
        if (n[0xb] || u32(*reinterpret_cast<be<u32>*>(n + 0x10)) == 0xffffffffu) {
            snd::plugin_call5(0x534d5044, 0x1a, 0x22b, 0, 0, 0, 0);
            if (u32(*reinterpret_cast<be<u32>*>(n + 0x10)) == 0xffffffffu) continue;
        }
        c26_node_kill2(n);
    }
}

// @gow2 002a6f38
bool c26_obj_can_deactivate2(ObjClass*, ObjHdr* o) {
    c26_obj_sleep2(o);
    return true;
}

// @gow2 002a6f64
void c26_level_wake2(ObjClass* l) {
    for (ObjLink* link = l->active.get(); link; link = link->next.get()) c26_obj_wake2(obj_from_active_link(link));
}

namespace {
struct SoundNode2 {
    ObjLink link;      // 0x00
    be<u16> flags;     // 0x08
    u8 state;          // 0x0a
    u8 busy;           // 0x0b
    be<u32> handle;    // 0x0c
    be<s32> voice;     // 0x10
};
GOWC_SIZE(SoundNode2, 0x14);

struct SmpdVoice2 {
    be<s32> voice;     // 0x00
    u8 send[4];        // 0x04
    be<s16> vol_l;     // 0x08
    be<s16> vol_r;     // 0x0a
    be<s16> pan_l;     // 0x0c
    be<s16> pan_r;     // 0x0e
    be<s16> pitch;     // 0x10
    be<s16> fx;        // 0x12
    be<u32> flags;     // 0x14
};
GOWC_SIZE(SmpdVoice2, 0x18);
}

// @gow2 002a3540
void c26_obj_stop_loops2(void* emitter) {
    auto* o = static_cast<C26Obj2*>(emitter);
    ObjLink* head = &o->ring;
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        auto* n = reinterpret_cast<SoundNode2*>(l);
        if ((u32(n->handle) >> 4) & 1) {
            if (n->state != 4 && n->state != 0) n->state = 3;
            n->flags = u16(u16(n->flags) & ~0x1000u);
        }
        n->flags = u16(u16(n->flags) & ~0x1000u);
    }
}

// @gow2 002a3430 @gow2 002a33bc
void sound_node_init2(SoundNode2* n, const SoundRef* sound, u32 emitter_flags) {
    n->link.prev = nullptr;
    n->link.next = nullptr;
    n->busy = 0;
    n->flags = 0;
    n->state = 0;
    n->handle = u32(sound->handle);
    n->voice = 0;
    if (emitter_flags & 0x4000) n->flags = 0x4000;
    if (emitter_flags & 0x10) n->flags = u16(u16(n->flags) | 0x1000);
    if (emitter_flags & 0x8000) n->flags = u16(u16(n->flags) | 0x8000);
}

// @gow2 002a3ec4
void sound_node_start2(void* node) {
    auto* n = static_cast<SoundNode2*>(node);
    if (sound_handle_alive(&n->handle)) {
        n->state = 1;
        if ((u32(n->handle) >> 4) & 1) n->flags = u16(u16(n->flags) | 0x1000);
        return;
    }
    n->handle = 0xffffffffu;
}

// @gow2 002a35b0
void c26_obj_stop_sound2(void* emitter, u32 sound) {
    auto* o = static_cast<C26Obj2*>(emitter);
    ObjLink* head = &o->ring;
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        auto* n = reinterpret_cast<SoundNode2*>(l);
        if (u32(n->handle) != u32(*ptr<be<u32>>(sound + 4))) continue;
        if (n->state != 4 && n->state != 0) n->state = 3;
        n->flags = u16(u16(n->flags) & ~0x1000u);
    }
}

// @gow2 002a34bc @gow2 002a492c
u32 c26_obj_find_sound2(void* emitter, u32 sound) {
    auto* o = static_cast<C26Obj2*>(emitter);
    ObjLink* head = &o->ring;
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        if (u32(reinterpret_cast<SoundNode2*>(l)->handle) == u32(*ptr<be<u32>>(sound + 4))) return addr_of(l);
    }
    return 0;
}

// @gow2 002a350c
s32 c26_obj_has_sound2(void* emitter, u32 sound) { return c26_obj_find_sound2(emitter, sound) != 0 ? 1 : 0; }

// @gow2 002a3bb0
void c26_obj_stop_named2(void* emitter, const char* name) {
    if (void* s = find_named(name)) c26_obj_stop_sound2(emitter, addr_of(s));
}

// @gow2 002a91ac
u32 named_sound_find2(const char* name) {
    if (!name || !name[0]) return 0;
    if (const u32 d = addr_of(find_named(name))) {
        if (u32(*ptr<be<u16>>(d + 2)) == 0x15) return d;
    }
    auto level_class = [] {
        const u32 c = addr_of(obj_class_by_index(22));
        const u32 e = u32(*ptr<be<u32>>(c + 0x24)) + u32(*ptr<be<u32>>(c + 0x44)) * 12;
        const u32 link = *ptr<be<u32>>(u32(*ptr<be<u32>>(e)) + u32(*ptr<be<u32>>(c + 0xd4)) * 4);
        return ptr<LevelClass>(link ? link - 4 : 0);
    };
    u32 found = 0;
    for (ObjClass* l = level_class_first(level_class()); l;) {
        found = frame_find(ptr<void>(u32(*ptr<be<u32>>(addr_of(l) + 0x4c))), name);
        if (found && sound_is_ref(ptr<SoundRef>(found))) found = 0;
        l = level_class_next(level_class());
        if (found) break;
    }
    return found;
}

// @gow2 002a935c
u32 hashed_sound_find2(u32 hash) {
    if (!hash) return 0;
    if (const u32 d = addr_of(find_hashed(hash))) {
        if (u32(*ptr<be<u16>>(d + 2)) == 0x15) return d;
    }
    auto level_class = [] {
        const u32 c = addr_of(obj_class_by_index(22));
        const u32 e = u32(*ptr<be<u32>>(c + 0x24)) + u32(*ptr<be<u32>>(c + 0x44)) * 12;
        const u32 link = *ptr<be<u32>>(u32(*ptr<be<u32>>(e)) + u32(*ptr<be<u32>>(c + 0xd4)) * 4);
        return ptr<LevelClass>(link ? link - 4 : 0);
    };
    u32 found = 0;
    for (ObjClass* l = level_class_first(level_class()); l;) {
        found = frame_find_hash(ptr<void>(u32(*ptr<be<u32>>(addr_of(l) + 0x4c))), hash);
        if (found && sound_is_ref(ptr<SoundRef>(found))) found = 0;
        l = level_class_next(level_class());
        if (found) break;
    }
    return found;
}

// @gow2 002a368c
void c26_obj_set_switch2(void* emitter, s32 i, s32 v) {
    u8* o = static_cast<u8*>(emitter);
    auto& fl = *reinterpret_cast<be<u16>*>(o + 0xba);
    fl = u16(u16(fl) | 0x100);
    *reinterpret_cast<be<s32>*>(o + 0xa0 + u32(i) * 4 + 4) = v;
}

// @gow2 002a3f68
void c26_obj_play2(void* emitter, u32 sound) {
    auto* o = static_cast<C26Obj2*>(emitter);
    if (sound == 0) {
        c26_obj_stop_loops2(o);
        return;
    }
    auto* s = ptr<SoundRef>(sound);
    if (sound_is_ref(s)) sound_ref_resolve(s);
    if (!u32(s->handle)) return;
    auto* n = static_cast<SoundNode2*>(mem::pool_alloc(o->nodes.get()));
    if (!n) return;
    sound_node_init2(n, s, u16(o->d_46));
    sound_node_start2(n);
    ObjLink* last = o->ring.prev.get();
    n->link.next = &o->ring;
    o->ring.prev = &n->link;
    n->link.prev = last;
    last->next = &n->link;
    o->_ce = u8(o->_ce + 1);
}

// @gow2 002a40a0
void c26_obj_play_named2(void* emitter, const char* name) {
    if (const u32 s = named_sound_find2(name)) c26_obj_play2(emitter, s);
}

namespace {
struct SmpdStart2 {
    SmpdVoice2 p;      // 0x00
    be<u32> handle;    // 0x18
    be<u32> mode;      // 0x1c
};
GOWC_SIZE(SmpdStart2, 0x20);

struct C26ListenerNode2 {
    ObjLink link;      // 0x00
    be<u32> _08;       // 0x08
    be<u32> owner;     // 0x0c
    Mat4 m[3];         // 0x10
};
GOWC_SIZE(C26ListenerNode2, 0xd0);

constexpr u32 kSmpd = 0x534d5044;
u32 c26_sound2(const C26Obj2* o, s32 i) { return *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0x80 + i * 4); }
s32 clamp_level(s32 v) { return v <= 0 ? 0 : (v <= 0x3ff ? v : 0x400); }
}

// @gow2 002a3a2c
bool c26_anim_says_stop2(C26Obj2* o) {
    const u32 owner = *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o) + 0x18);
    if (owner == 0) return false;
    const u32 l = *ptr<be<u32>>(owner + 0xb8 + u32(g_007eec80) * 4);
    if (l == 0 || l == 0x14) return false;
    u8* anim = ptr<u8>(l - 0x14);
    f32 dt = f32(*reinterpret_cast<be<f32>*>(anim + 0x2c)) *
             obj_time_rate2(reinterpret_cast<ObjHdr*>(anim), s16(u16(*reinterpret_cast<be<u16>*>(anim + 0x2a))));
    u16 f = o->d_46;
    if (f & 8) {
        if (dt == 0.0f) return true;
        const f32 r = std::fabs(f32(*reinterpret_cast<be<f32>*>(anim + 0x2c)) / 10.0f);
        s32 fx = 0x7fff;
        if (!(r < 1.0f)) fx = s32(r * 32767.0f);
        o->d_20[3] = u32(fx);
    } else {
        const u32 t = *reinterpret_cast<be<u32>*>(anim + 0x20);
        if (t != 0 && t != 4) {
            if (u8* e = anim_first_busy(ptr<u8>(t - 4))) dt = class3_eval_dt2(e);
            f = o->d_46;
        }
    }
    if ((f & 0x40) && dt < 0.0f) return true;
    if (f & 0x80) return dt > 0.0f;
    return false;
}

// @gow2 002a50e4
void c26_obj_frame2(C26Obj2* o) {
    if (!node_joint_visible(o)) return;
    const s16 cc = s16(u16(o->_cc));
    const f32 old_floor = o->floor;
    const f32 old_weight = o->weight;
    const f32 old_scale = o->scale;
    o->floor = 0.0f;
    o->weight = 0.0f;
    o->scale = 1.0f;
    const u32 playing = cc ? c26_sound2(o, cc) : 0u;
    s32 want = s32(u32(o->d_20[0]));
    if (u32(g_008223e4) == 0) {
        u16 flags = o->d_46;
        u32 next = 0;
        bool stop = false;
        if (flags & 0xc8) {
            stop = c26_anim_says_stop2(o);
            flags = o->d_46;
        }
        if (stop) {
            want = 0;
        } else if (want != 0) {
            next = c26_sound2(o, want);
        }
        if (flags & 0x20) o->d_20[0] = *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(o->def.get()) + 0x20);
        if (playing != next) {
            o->_cc = u16(want);
            c26_obj_play2(o, next);
        }
    }
    o->_ce = 0;
    ObjLink* ring = &o->ring;
    if (ring->next.get() == ring) return;

    SmpdVoice2 p;
    s32 vol_a = 0, vol_b = 0;
    if ((u16(o->d_46) & 4) && !(old_weight > 0.0f)) {
        p.pan_l = 0;
        p.pan_r = 0;
    } else {
        const u32 vw = o->d_20[1], pw = o->d_20[2];
        vol_a = s32(vw & 0xffff);
        s32 pan_a = s32(pw & 0xffff), pan_b;
        if (u32(o->d_44) - 1 > 2) {
            pan_b = s32(pw >> 16);
            vol_b = s32(vw >> 16);
        } else {
            const f32 inner = f32(o->d_48) * 16.0f;
            const f32 outer = std::fmaf(f32(o->d_4c), 16.0f, inner);
            const auto* lis = ptr<C26ListenerNode2>(u32(g_00821cbc));
            const f32 lx = lis->m[1].m[12], ly = lis->m[1].m[13], lz = lis->m[1].m[14], lw = lis->m[1].m[15];
            Vec4 at;
            if (u32(o->d_50) == 0) {
                Mat4 w;
                gowc::engine::node_get_world(reinterpret_cast<gowc::engine::Node*>(o), &w);
                at.x = f32(w.m[12]);
                at.y = f32(w.m[13]);
                at.z = f32(w.m[14]);
                at.w = f32(w.m[15]);
            } else {
                Vec4 l;
                l.x = lx;
                l.y = ly;
                l.z = lz;
                l.w = lw;
                c26_curve_nearest2(&at, o, l, outer);
            }
            const f32 x = at.x, y = at.y, z = at.z, ww = at.w;
            f32 fade = 0.0f, level = 0.0f;
            if (u32(o->d_50) == 0 || !(f32(o->_c8) < 0.0f)) {
                const f32 dy = y - ly, dx = x - lx, dz = z - lz;
                const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
                fade = 1.0f;
                if (!(inner > dist)) {
                    fade = 0.0f;
                    if (outer > dist) fade = (outer - dist) / (outer - inner);
                }
                level = f32(s32(fade * f32(vol_a) * f32(s32(u32(lis->_08)))) >> 10);
            }
            if (!(u16(o->d_46) & 4) && !(fade > old_weight)) fade = old_weight;
            const f32 fl = old_floor * 1024.0f;
            if (!(fl < level)) level = fl;
            vol_a = s32(level * old_scale);
            if (vol_a <= 0) {
                pan_b = 0;
            } else if (o->d_44 == 1 || o->d_44 == 3) {
                const Mat4& inv = lis->m[2];
                const f32 rz = -std::fmaf(ww, f32(inv.m[14]), std::fmaf(z, f32(inv.m[10]),
                                          std::fmaf(x, f32(inv.m[2]), y * f32(inv.m[6]))));
                const f32 rx = std::fmaf(ww, f32(inv.m[12]), std::fmaf(z, f32(inv.m[8]),
                                         std::fmaf(x, f32(inv.m[0]), y * f32(inv.m[4]))));
                f32 a = math::atan2_xy(rx, rz) / 3.14159274f * 180.0f;
                if (o->d_44 == 3) a = a * (1.0f - fade);
                pan_a = s32(a);
                pan_b = pan_a;
            } else {
                pan_b = pan_a;
            }
            if (fade > 0.0f && (u16(o->d_46) & 2)) {
                s32 lvl = s32(u32(o->d_40));
                if (o->d_45) {
                    const u32 sg = g_00821e50;
                    const s32 first = s32(*ptr<be<s32>>(sg));
                    const u32 table = first ? u32(first >> 12) + sg : 0u;
                    lvl = s16(*ptr<be<s16>>(table + (u32(o->d_45) - 1) * 8 + 4));
                }
                reverb_add2(lvl, fade);
            }
            vol_b = 0;
        }
        s32 pa = pan_a % 360;
        if (pa != 0 && pan_a <= 0) pa += 360;
        p.pan_l = s16(pa);
        s32 pb = pan_b % 360;
        if (pb != 0 && pan_b <= 0) pb += 360;
        p.pan_r = s16(pb);
    }
    s32 fx = s32(u32(o->d_20[3]));
    if (!(fx > -0x8000)) fx = -0x8000;
    else if (fx > 0x7ffe) fx = 0x7fff;
    p.fx = s16(fx);
    for (u32 i = 0; i < 4; ++i) p.send[i] = u8(u32(o->d_20[4 + i]));
    p.flags = (u16(o->d_46) & 0x100) ? 0xfc2eu : 0xc2eu;

    for (ObjLink* l = ring->next.get(); l != ring;) {
        auto* n = reinterpret_cast<SoundNode2*>(l);
        l = l->next.get();
        const bool live = (s32(n->voice) != 0 || n->state == 1 || (u16(n->flags) & 0x1000)) &&
                          sound_handle_alive(&n->handle);
        if (!live) {
            if (n->busy == 0) {
                ObjLink* prev = n->link.prev.get();
                prev->next = n->link.next;
                ObjLink* after = n->link.next.get();
                n->link.next = nullptr;
                after->prev = prev;
                n->link.prev = nullptr;
                mem::pool_free(o->nodes.get(), n);
            }
            continue;
        }
        const u32 bus = u32(n->handle) & 0xf;
        s32 pitch = (bus == 1 || bus == 0xb) ? 0 : s32(g_00821cc0);
        const u16 of = o->d_46;
        s32 vl = vol_a, vr = vol_b;
        if (!(of & 0x200)) {
            const snd::SoundBus& b = snd::g_sound_buses[bus];
            vl = (vol_a * s32(b.level)) >> 10;
            pitch += s32(b.value);
            vr = (s32(b.level) * vol_b) >> 10;
        }
        p.vol_l = s16(clamp_level(vl));
        p.vol_r = s16(clamp_level(vr));
        p.pitch = s16(pitch);
        if ((u16(n->flags) & 0x800) != (of & 0x800)) {
            if (of & 0x800) sound_node_pause2(n);
            else sound_node_resume2(n);
        }
        if (!sound_handle_alive(&n->handle)) {
            n->handle = 0u;
            o->_ce = u8(o->_ce + 1);
            continue;
        }
        s32 m = s16(p.vol_l) < 0 ? 0 : s16(p.vol_l);
        if (!(s16(p.vol_r) < m)) m = s16(p.vol_r);
        const s16 loud = s16(m);
        const bool audible = loud > 0 || ((u16(n->flags) >> 14) & 1);
        if (n->busy != 0) {
            g_00821cc4 = u32(g_00821cc4) + 1;
            o->_ce = u8(o->_ce + 1);
            continue;
        }
        enum Step { kStop, kStep, kStart, kDone };
        Step next;
        if (s32(n->voice) != 0) {
            const u8 st = n->state;
            if (!audible && st == 2) {
                n->state = 3;
                next = kStop;
            } else if (st == 0) {
                next = kDone;
            } else if (st == 1 || st == 3) {
                next = kStop;
            } else if (audible || st == 4) {
                next = kStep;
            } else {
                next = kStop;
            }
        } else if ((u16(n->flags) & 0x1000) && audible) {
            n->state = 1;
            next = kStart;
        } else {
            next = kStep;
        }
        if (next == kStop) {
            const s32 a = loud < 0 ? -s32(loud) : s32(loud);
            snd::plugin_call5(kSmpd, 0xc, u32(s32(n->voice)), u32(a - 1) >> 31, 0, 0, 0);
            n->voice = 0;
            next = kStep;
        }
        if (next == kStep) {
            const u8 st = n->state;
            bool update = false;
            if (st == 2 || st == 4) {
                update = true;
            } else if (st == 3) {
                n->state = 4;
                update = true;
            } else if (st == 1) {
                if (audible) next = kStart;
                else if (!(u16(n->flags) & 0x1000)) n->state = 0;
            }
            if (update) {
                if (s32(n->voice) != 0) {
                    n->busy = u8(u32(g_00821e58));
                    p.voice = s32(n->voice);
                    const s32 v = snd::plugin_call(kSmpd, 0xb, 0x18, addr_of(&p));
                    n->voice = v;
                    n->busy = 0;
                } else {
                    n->state = 0;
                }
            }
        }
        if (next == kStart) {
            if (!sound_handle_alive(&n->handle)) {
                if (!(u16(n->flags) & 0x1000)) n->state = 0;
            } else {
                const u16 f = n->flags;
                u32 mode = ((u32(f) >> 11) & 1) << 1;
                n->voice = -1;
                n->busy = u8(u32(g_00821e58));
                if (s16(f) < 0) mode |= 1;
                p.voice = -1;
                SmpdStart2 sp;
                sp.p = p;
                sp.handle = u32(n->handle);
                sp.mode = mode;
                const s32 v = snd::plugin_call(kSmpd, 0xa, 0x20, addr_of(&sp));
                n->voice = v;
                n->busy = 0;
                n->state = 2;
                if (!((u32(n->handle) >> 4) & 1)) n->flags = u16(u16(n->flags) & ~0x1000u);
            }
        }
        o->_ce = u8(o->_ce + 1);
    }
    if (u16(o->d_46) & 0x400) o->d_20[1] = 0u;
}

// @gow2 002a5c40
void c26_server_update_all2(ObjClass* c) {
    for (ObjLink* l = c->active.get(); l;) {
        ObjHdr* h = obj_from_active_link(l);
        l = l->next.get();
        const u16 st = h->state;
        if (st & 0x10) continue;
        if (st & 3) {
            c->vt->deactivate(c, h);
            continue;
        }
        c26_obj_frame2(static_cast<C26Obj2*>(h));
    }
}

// @gow2 002a6e98
void c26_level_sleep2(ObjClass* l) {
    for (ObjLink* link = l->active.get(); link;) {
        ObjHdr* o = obj_from_active_link(link);
        c26_obj_kill_all2(o);
        c26_obj_sleep2(o);
        link = link->next.get();
    }
}

// @gow2 002a6f00
bool c26_level_can_deactivate2(ObjClass*, ObjHdr* o) {
    c26_level_sleep2(o ? sub_of_hdr(o) : nullptr);
    return true;
}

// @gow2 002a6fb4
bool c26_level_can_activate2(ObjClass*, ObjHdr* o) {
    c26_level_wake2(o ? sub_of_hdr(o) : nullptr);
    return true;
}

const ObjClassVt g_c26_server_vt2 = {
    c26_server_dtor, c26_server_destroy_self, pooled_register, c26_server_update_all2, obj_class_shutdown, obj_class_create, obj_class_activate,
    obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(c26_record_load2), obj_class_slot_2c, obj_class_pause_all,
    obj_class_resume_all, obj_class_slot_38, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44, obj_class_slot_48,
    c26_obj_alloc2, reinterpret_cast<void* (*)(ObjClass*, ObjHdr*)>(obj_class_slot_28), c26_obj_free2, pooled_construct,
    reinterpret_cast<bool (*)(ObjClass*)>(obj_class_construct), c26_obj_can_deactivate2, c26_obj_can_activate2, obj_class_find_existing,
};
extern const ObjClassVt g_c26_first_server_vt2 = [] {
    ObjClassVt vt = g_c26_server_vt2;
    vt.slot_28 = reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(sound_server_load2);
    return vt;
}();

namespace {
PoolRing* c26_ring(u8* w) {
    const u32 outer = u32(*reinterpret_cast<be<u32>*>(w + 0x1c0));
    return outer ? world_pools2(ptr<u8>(outer), 0x15) : ptr<PoolRing>(u32(*reinterpret_cast<be<u32>*>(w + 0x100)));
}
u8* world_level_now() {
    ObjClass* wc = world_class();
    return ptr<u8>(wc->vt->slot_48(wc));
}
}

// @gow2 002a806c @gow2 002a88dc
void c26_server_construct2(C26Server2* s, const ObjDef* def) {
    pooled_server_init(s, def, &g_c26_server_vt2, 0);
    if (PoolRing* ring = c26_ring(world_level_now())) {
        PoolRing* n = ring->next;
        s->pool = n->pool;
        s->nodes = n->next->pool;
    }
}

// @gow2 002a8208 @gow2 002a83e4
void c26_first_server_construct2(C26FirstServer2* s, const ObjDef* def) {
    c26_server_construct2(s, def);
    s->vt = &g_c26_first_server_vt2;
    s->hdr.id = u32(s->hdr.id) | 0x20000000u;
    s->defaults = 0;
    u8* w = world_level_now();
    if (c26_ring(w)) return;
    s->pool = world_pool_create2(w, 0x15, 0xd8, 0, 0x10, 0x10);
    s->nodes = world_pool_create2(w, 0x15, 0x14, 0, 0x10, 8);
    C26Def2 d;
    c26_def_init2(&d, 0.0f, 0.0f, 0);
    d._46 = u16(d._46) | 0x400;
    for (int i = 0; i < 4; ++i) {
        ObjHdr* o = c26_obj_alloc2(s, &d);
        obj_class_activate(s, o);
        auto* link = o ? reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o) + 0x14) : nullptr;
        *link = u32(s->defaults);
        s->defaults = addr_of(link);
    }
}

// @gow2 002a8a78
ObjHdr* c26_server_make2(ObjClass*, const ObjDef* def) {
    u8* w = world_level_now();
    auto& first = *reinterpret_cast<be<u32>*>(w + 0x188);
    if (u32(first)) {
        auto* s = static_cast<C26Server2*>(mem::alloc(sizeof(C26Server2)));
        c26_server_construct2(s, def);
        return s ? &s->hdr : nullptr;
    }
    auto* s = static_cast<C26FirstServer2*>(mem::alloc(sizeof(C26FirstServer2)));
    c26_first_server_construct2(s, def);
    first = addr_of(s);
    return s ? &s->hdr : nullptr;
}

// @gow2 002a3c0c
void c26_obj_bind_channel2(Obj* obj) {
    auto* o = reinterpret_cast<C26Obj2*>(obj);
    if (u16(o->d_46) & 0x20) return;
    u8* ch = node_find_channel(o);
    if (!ch) return;
    o->d_46 = u16(u16(o->d_46) | 0x20);
    **reinterpret_cast<bep<bep<be<u32>>>*>(ch + 0x60) = o->d_20;
    **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = 9;
}

// @gow2 002a36b8
void c26_obj_set_send2(u8* o, s32 volume, u32 send) {
    const u32 shift = send << 4;
    auto& w = *reinterpret_cast<be<u32>*>(o + 0x98);
    w = (u32(w) & (0xffff0000u >> shift)) | (u32(volume) << shift);
}

// @gow2 002a41b0
void c26_obj_pause2(u8* o) {
    o[0xcf] = u8(o[0xcf] + 1);
    if (s8(o[0xcf]) != 1) return;
    auto& flags = *reinterpret_cast<be<u16>*>(o + 0xba);
    flags = u16(u16(flags) | 0x800);
    auto* head = reinterpret_cast<ObjLink*>(o + 0x70);
    for (ObjLink* n = head->next.get(); n != head; n = n->next.get()) sound_node_pause2(n);
}

// @gow2 002a4280
void c26_obj_stop2(u8* o) {
    auto* head = reinterpret_cast<ObjLink*>(o + 0x70);
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        u8* n = reinterpret_cast<u8*>(l);
        if (n[0xa] != 4 && n[0xa] != 0) n[0xa] = 3;
        auto& f = *reinterpret_cast<be<u16>*>(n + 8);
        f = u16(u16(f) & ~0x1000u);
    }
}

// @gow2 002a3844
void sound_node_pause2(void* node) {
    auto* n = static_cast<SoundNode2*>(node);
    if (s32(n->voice) == -1) return;
    n->flags = u16(u16(n->flags) | 0x800);
    snd::plugin_call5(kSmpd, 0x18, u32(s32(n->voice)), 1, 0, 0, 0);
}

// @gow2 002a37e0
void sound_node_resume2(void* node) {
    auto* n = static_cast<SoundNode2*>(node);
    if (s32(n->voice) == -1) return;
    n->flags = u16(u16(n->flags) & ~0x800u);
    snd::plugin_call5(kSmpd, 0x18, u32(s32(n->voice)), 0, 0, 0, 0);
}

// @gow2 002a42d0
void c26_obj_resume2(u8* o) {
    o[0xcf] = u8(o[0xcf] - 1);
    if (s8(o[0xcf]) != 0) return;
    auto& flags = *reinterpret_cast<be<u16>*>(o + 0xba);
    flags = u16(u16(flags) & ~0x800u);
    auto* head = reinterpret_cast<ObjLink*>(o + 0x70);
    for (ObjLink* n = head->next.get(); n != head; n = n->next.get()) sound_node_resume2(n);
}

// @gow2 002a4240
void c26_obj_clear_1000_2(u8* o) {
    auto& flags = *reinterpret_cast<be<u16>*>(o + 0xba);
    flags = u16(u16(flags) & ~0x1000u);
    auto* head = reinterpret_cast<ObjLink*>(o + 0x70);
    for (ObjLink* n = head->next.get(); n != head; n = n->next.get()) {
        auto& nf = *reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(n) + 8);
        nf = u16(u16(nf) & ~0x1000u);
    }
}

// @gow2 002a7a48
u32 c26_server_emitter_for2(u32 server, u32 sound) {
    const u32 head = *ptr<be<u32>>(server + 0x50);
    for (u32 l = head; l; l = *ptr<be<u32>>(l)) {
        if (c26_obj_has_sound2(ptr<u8>(l - 0x14), sound) & 0xff) return l - 0x14;
    }
    for (u32 l = head; l; l = *ptr<be<u32>>(l)) {
        u8* em = ptr<u8>(l - 0x14);
        if (s8(em[0xce]) <= 0) {
            c26_obj_play2(em, sound);
            c26_obj_clear_1000_2(em);
            return l - 0x14;
        }
    }
    return 0;
}

}
