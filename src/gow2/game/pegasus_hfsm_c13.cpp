#include <cstdio>
#include <cstdlib>

#include "gowc/types.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::u8 g_00821fc8[0x414];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::engine {
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);                                   // 0xf99b4
void message_post2(ObjClass* sys, void* instance, const void* msg);      // 0x2347b4
s32 hfsm2_timer_start(Hfsm* h, u32 ms);                                  // 0x22ce8c
struct Actor;
void actor_set_164(Actor* a, f32 v);                                     // 0x62228
}

namespace gowc::game {
void ai_speeds_plain_b178(u8* a);    // 0x816ac
void ai_circle_start_b178(u8* a);   // 0x820b8
void ai_hold_start_b178(u8* a);     // 0x81b40
void pegasus_screen_dtor_c10(u8* s);    // 0x12c6c4
void ai_actor_base_destruct2(u8* o);    // 0x81f68
void pool_f9a94_b173(void* rec);        // 0xf9a94
void pool_f9f88_b173(void* rec);        // 0xf9f88
void breakable_dtor_12c6c4_c6(u8* b);   // 0x3aed6c
void breakable_dtor_826d0_c6(u8* b);    // 0x3af9ec
void actor_bind_instance2(u8* a, engine::Instance* in);                  // 0x64840
void actor_release_handle2(u8* a);                                        // 0x641a0
u32 hit_volumes_has_tag2(u8* hv, const char* name);                       // 0xe44dc
void hit_volumes_set_named2(u8* hv, u32 hash, s32 now);                   // 0xec450
void creature_hit_set_hashed2(const u8* o, u32 hash, s32 now);            // 0x81ad8
void hero_magic_level_set2(u8* player, u32 level);                        // 0x89b34
void held_target_drop_if2(u32 o);                                         // 0x818ac
void slot_nop_b173(void*);                                                // 0x816a8
void set_1f4_c7(u8* o, u32 v);                                            // 0x11f428
u8* actor_effects_start2(f32 a, f32 b, f32 c, u8* actor, s32 which);      // 0x62ae8
void actor_effects_stop2(f32 a, f32 b, f32 c, u8* actor, s32 which, u8 flag);   // 0x62934
void peg_screen_frame_c12(u8* so);                                        // 0x12a39c
void peg_mount_c12(u8* so, u32 arg, s16 mode, s16 v, u32 hash);          // 0x12bcd0
s32 peg_flight_next_path_c11(u8* r, u8* arg);                             // 0x126c48
u8* screen_obj2();                                                        // 0x11f528
u32 held_target2();                                                       // 0x11f430
void actor_tree_deactivate_10_2(u8* a);                                   // 0x66144
void actor_sleep_tree2(u8* a);                                            // 0x65c4c
u32 script_instance_end2(engine::Instance* in);                           // 0x20e44
u32 body_find_named2(u8* body, u32 hash);                                 // 0xe3bcc
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);                 // 0xec2e0

namespace {
using engine::Hfsm;
using engine::HfsmMsg;
using engine::HfsmState;

be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
be<u16>& h16(void* base, u32 off) { return *reinterpret_cast<be<u16>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* actor_of(Hfsm* h) { return p8(u32(w(h, 0x2c))) + 4; }
HfsmState* cur_state(Hfsm* h) { return ptr<HfsmState>(u32(w(h, 0x30))); }
HfsmState* st(u32 base, u32 off) { return ptr<HfsmState>(base + off); }
HfsmState* to_parent(HfsmState* self, u32 off, Hfsm* h, HfsmMsg* msg) {
    HfsmState* p = ptr<HfsmState>(u32(w(self, off)));
    return p->vt->handle(p, h, msg);
}
void leave(Hfsm* h, HfsmState* next, HfsmMsg* msg) {
    HfsmState* c = cur_state(h);
    c->vt->exit(c, next, h, msg);
}
void parent_exit(HfsmState* self, u32 off, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    if (self == next) return;
    HfsmState* p = ptr<HfsmState>(u32(w(self, off)));
    p->vt->exit(p, next, h, msg);
}
f32 msg_float(const HfsmMsg* m) { return f32(f64(s64(s32(u32(m->a))))); }

void path_reset(u8* ps) {
    w(ps, 0x200) = 0u;
    w(ps, 0x1f0) = 0u;
    for (u32 o = 0x204; o <= 0x238; o += 4) w(ps, o) = 0u;
    w(ps, 0x1fc) = 1u;
    for (u32 o = 0x1cc; o <= 0x1ec; o += 4) w(ps, o) = 0u;
}

HfsmState* mount_start(HfsmState* self, Hfsm* h, u8* a) {
    u8* d = reinterpret_cast<u8*>(engine::push_pull_data(h));
    path_reset(a + 0x30c);
    peg_mount_c12(a, addr_of(h) + 4, s16(u16(h16(d, 0xc))), s16(u16(h16(d, 4))), u32(w(d, 8)));
    if (u16(h16(d, 0xc)) != 0) {
        a[0x6cc] = 0xff;
    } else {
        if (a[0x6cc] == 0xff || d[0x18] == 0xff) a[0x6cc] = d[0x18];
        const u8 lv = g_005775b8[0x87];
        hero_magic_level_set2(p8(u32(g_00577968)), lv ? lv : 1u);
        u8* c = p8(u32(w(p8(u32(g_00577968)), 4)));
        w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x4000u;
    }
    return st(u32(w(self, 4)), 0xc);
}

void class25_set_ac(u8* a, u32 v) {
    u8* in = p8(u32(w(p8(u32(w(a, 4))), 4)));
    if (!in) return;
    for (u32 l = w(in, 0xb8 + u32(g_007eec74[25]) * 4); l; l = w(p8(l), 0)) {
        const u32 c = l - 0x14;
        u8* o = p8(c ? c - 8 : 0u);
        if (((u32(w(o, 8)) >> 16) & 0xfff) <= 10) w(o, 0xac) = v;
    }
}

u32 parent_addr(HfsmState* self) { return w(self, 4); }

void path_id_set(u8* a, u16 v) {
    h16(a, 0x5ee) = 1;
    h16(a, 0x34) = v;
    set_1f4_c7(a + 0x30c, u32(s32(s16(v))));
}
u16 parent_path_id(HfsmState* self) { return h16(p8(u32(w(p8(u32(w(p8(parent_addr(self)), 0x18))), 4))), 0xe); }
be<u16>& parent_obj_e(HfsmState* self) { return h16(p8(u32(w(p8(parent_addr(self)), 4))), 0xe); }

void post(u32 instance, u16 type) {
    HfsmMsg m{};
    m.type = type;
    m.a = 0u;
    m.b = 0u;
    m.c = 0u;
    m.d = 0u;
    engine::message_post2(ptr<engine::ObjClass>(u32(w(g_00821fc8, 0x4c))), p8(instance), &m);
}

void think_and_tell(u8* a) {
    engine::vcall<void>(a, 20, 0);
    if (u32(w(a, 0x5e4)) & 1) post(w(a, 0x3c), 0x426);
}

u32 handle_object(u32 hd) {
    if (hd & 0xe0000000u) return 0u;
    u8* e = p8(u32(g_00577518) + 8 + (hd & 0x1ff) * 12);
    return u32(w(e, 0)) == hd ? u32(w(e, 8)) : 0u;
}

// PC: the leaf state an end message found (its offset in the behaviour) and the creature's template: its address
void pegdie_leaf(Hfsm* h, const char* who) {
    if (static const bool dl = std::getenv("GOWC_PEGDIE") != nullptr; !dl) return;
    const u32 beh = w(reinterpret_cast<u8*>(h), 0x2c), cur = w(reinterpret_cast<u8*>(h), 0x30);
    std::fprintf(stderr, "[pegdie] 0x412 in %s f %u hfsm %08x leaf +%x\n", who, u32(render::g_video.frame), addr_of(h), cur - beh);
}
void pegdie_template(u8* body) {
    const u32 tm = w(body, 8), blk = addr_of(engine::vcall<u8*>(body, 33));
    u8* in = p8(u32(w(body, 4)));
    std::fprintf(stderr, "[pegdie] vt %08x 3ac %08x tmpl %08x blk %08x (+%x) in %08x '%.24s' bytes", u32(w(body, 0)), u32(w(body, 0x3ac)), tm, blk, blk - tm, addr_of(in),
                 reinterpret_cast<const char*>(p8(u32(w(in, 0x1c))) + 8));
    for (u32 i = 0x30; i < 0x70 && blk; i += 4) std::fprintf(stderr, "%s%08x", (i & 0xf) ? " " : " | ", u32(w(p8(blk), i)));
    std::fprintf(stderr, " | +44 %g +48 %g\n", blk ? f32(f(p8(blk), 0x44)) : 0.0f, blk ? f32(f(p8(blk), 0x48)) : 0.0f);
}

void die_sequence(HfsmState* self, u8* a, u16 type) {
    p8(parent_addr(self))[0x58] = 0;
    w(a + 0x38, 0x16c) = u32(w(a + 0x38, 0x16c)) | 0x8000u;
    actor_tree_deactivate_10_2(p8(u32(w(a, 4))));
    actor_sleep_tree2(p8(u32(w(a, 4))));
    if (const u32 o = handle_object(w(p8(u32(w(a, 4))), 0x1b8))) post(w(p8(o), 4), type);
    script_instance_end2(ptr<engine::Instance>(u32(w(p8(u32(w(a, 4))), 4))));
}

void end_sequence(u8* a) {
    if (static const bool dl = std::getenv("GOWC_PEGDIE") != nullptr; dl) {   // PC: the template
        std::fprintf(stderr, "[pegdie] end f %u actor %08x\n", u32(render::g_video.frame), addr_of(a));
        pegdie_template(a + 0x38);
    }
    u8* body = a + 0x38;
    w(body, 0x16c) = u32(w(body, 0x16c)) | 0x8000u;
    u8* x = engine::vcall<u8*>(a, 12);
    engine::vcall<void>(x, 6, body);
    script_instance_end2(ptr<engine::Instance>(u32(w(a, 0x3c))));
}

bool hit_set_locked(u8* hv) {
    if (u32(w(hv, 0xb0)) && f32(f(p8(u32(w(hv, 0x30))), 0x170)) <= 0.0f) return true;
    return hit_volumes_has_tag2(hv, "SCR_ExplodeDeath") != 0;
}
}

// @gow2 003af400
void pegasus_behaviour_delete_c13(u8* b) {
    breakable_dtor_12c6c4_c6(b);
    pool_f9a94_b173(b);
}
// @gow2 003b0204
void pegasus_enemy_behaviour_delete_c13(u8* b) {
    breakable_dtor_826d0_c6(b);
    pool_f9f88_b173(b);
}

// @gow2 003a1d10
void ai_actor38_destruct_c13(u8* s) { ai_actor_base_destruct2(s - 0x38); }

// @gow2 00127540
void peg_path_set_c13(u8* a, u32 id, s32 kind) {
    u8* ps = a + 0x30c;
    if (std::getenv("GOWC_PEGLOG")) std::fprintf(stderr, "peg: path set %d kind %d\n", s32(id), kind);   // PC: test aid
    set_1f4_c7(ps, u32(s32(id)));
    if (kind != 1) {
        if (kind != 2) return;
        path_reset(ps);
    }
    peg_flight_next_path_c11(ps, p8(u32(w(a, 4))));
}

// @gow2 003aedb4
void peg_state_rebind_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    actor_bind_instance2(a + 0x38, ptr<engine::Instance>(u32(w(a, 0x3c))));
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003aee64
HfsmState* peg_root_handle_c13(HfsmState*, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    switch (u16(msg->type)) {
    case 0x431:
        class25_set_ac(a, 0u);
        break;
    case 0x432:
        class25_set_ac(a, 0x3f800000u);
        break;
    case 0x435:
        f(p8(u32(w(a, 0x3c))), 0x108) = msg_float(msg) > 0.0f ? 1.0f : 0.001f;
        break;
    case 0x436:
        if (msg_float(msg) > 0.0f) w(a, 0x68c) = u32(w(a, 0x68c)) | 0x400u;
        else w(a, 0x68c) = u32(w(a, 0x68c)) & ~0x400u;
        break;
    default:
        break;
    }
    return nullptr;
}

// @gow2 003af028
void peg_state_release_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    engine::vcall<void>(actor_of(h), 23);
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003af0e8
HfsmState* peg_mount_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) != 0x7c) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    return mount_start(self, h, actor_of(h));
}

// @gow2 003af458
HfsmState* peg_flight_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    switch (u16(msg->type)) {
    case 0x7c:
    case 0x3f7:
        leave(h, self, msg);
        return mount_start(self, h, a);
    case 0x7a:
        leave(h, self, msg);
        actor_release_handle2(a + 0x38);
        return st(u32(w(self, 4)), 4);
    case 0x64:
        peg_screen_frame_c12(a);
        return nullptr;
    case 0x3fb: {
        u8* hv = p8(u32(w(p8(u32(w(a, 4))), 0x1c0)));
        if (hit_set_locked(hv)) break;
        hit_volumes_set_named2(hv, u32(msg->a), s32(u32(msg->b)));
        return nullptr;
    }
    case 0x427:
        peg_path_set_c13(a, u32(msg->a), s32(u32(msg->b)));
        return nullptr;
    default:
        break;
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003afa34
HfsmState* pegenemy_root_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    switch (u16(msg->type)) {
    case 0x423:
        f(a, 0x5ac) = msg_float(msg) * 16.0f;
        break;
    case 0x424:
        f(a, 0x594) = msg_float(msg) / 1000.0f;
        break;
    case 0x42e:
        w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~2u;
        break;
    case 0x42d:
        w(a, 0x5e4) = u32(w(a, 0x5e4)) | 2u;
        break;
    case 0x74:
        if (u32(w(self, 8)) == u32(msg->a)) f(a, 0x19c) = 1.0f;
        break;
    case 0x414:
        f(a, 0x19c) = 0.01f;
        w(self, 8) = u32(engine::hfsm2_timer_start(h, u32(msg->a)));
        break;
    case 0x42a:
        actor_effects_start2(-1.0f, 0.0f, 0.0f, a + 0x38, s32(u32(msg->a) - 1));
        break;
    case 0x42c:
        actor_effects_stop2(-1.0f, 0.0f, 0.0f, a + 0x38, s32(u32(msg->a) - 1), 1);
        break;
    case 0x3fb: {
        u8* hv = p8(u32(w(a, 0x1f8)));
        if (hit_set_locked(hv)) break;
        creature_hit_set_hashed2(a, u32(msg->a), s32(u32(msg->b)));
        break;
    }
    default:
        break;
    }
    return nullptr;
}

// @gow2 003afc64
void pegenemy_path_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    path_reset(actor_of(h) + 0x30c);
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003afd40
void pegenemy_5e4_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~0x20u;
    parent_exit(self, 8, next, h, msg);
}

// @gow2 003afdb8
void pegenemy_nop_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    slot_nop_b173(actor_of(h));
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003afe5c
void pegenemy_drop_exit_c13(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    held_target_drop_if2(addr_of(actor_of(h)));
    parent_exit(self, 4, next, h, msg);
}

// @gow2 003aff94
HfsmState* pegenemy_think_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    if (u16(msg->type) == 0x64) {
        u8* a = actor_of(h);
        u8* hv = p8(u32(w(p8(u32(w(a, 4))), 0x1c0)));
        engine::vcall<void>(a, 20, 0);
        const u32 cur = w(hv, 0xb0);
        const u32 p = w(self, 4);
        bool post;
        if (cur) {
            post = true;
            if (p) {
                const u32 rel = w(p8(p), 0);
                const u32 named = rel ? rel + p : 0u;
                post = named != u32(w(p8(cur), 0x6c));
            }
        } else {
            post = p == 0;
        }
        if (post) {
            HfsmMsg m{};
            m.type = 0x3f7;
            m.a = 0u;
            m.b = 0u;
            m.c = 0u;
            m.d = 0u;
            engine::message_post2(ptr<engine::ObjClass>(u32(w(g_00821fc8, 0x4c))), p8(u32(w(h, 0x1c))), &m);
            return nullptr;
        }
    }
    return to_parent(self, 8, h, msg);
}

// @gow2 003b025c
HfsmState* pegenemy_order_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    if (u16(msg->type) == 0x64) {
        engine::vcall<void>(a, 20, 0);
        return nullptr;
    }
    if (u16(msg->type) == 0x401) {
        switch (u32(msg->a)) {
        case 0:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            leave(h, self, msg);
            ai_speeds_plain_b178(a);
            return st(parent_addr(self), 0x2c);
        case 2:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            parent_obj_e(self) = u16(u32(msg->b));
            leave(h, self, msg);
            path_id_set(a, parent_path_id(self));
            return st(parent_addr(self), 0x14);
        case 8:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            leave(h, self, msg);
            ai_circle_start_b178(a);
            return st(parent_addr(self), 0x24);
        default:
            break;
        }
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003b0494
HfsmState* pegenemy_top_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    const u16 type = msg->type;
    if (type == 0x3f0) {
        leave(h, self, msg);
        w(a + 0x38, 0x16c) = u32(w(a + 0x38, 0x16c)) | 0x8000u;
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(a + 0x38), 0.0f);
        return st(parent_addr(self), 0x44);
    }
    if (type == 0x405) {
        leave(h, self, msg);
        die_sequence(self, a, type);
        return st(parent_addr(self), 0x54);
    }
    if (type == 0x412) {
        pegdie_leaf(h, "top");
        leave(h, self, msg);
        end_sequence(a);
        return st(parent_addr(self), 0x4c);
    }
    if (type != 0x3f7) return to_parent(self, 4, h, msg);
    leave(h, self, msg);
    const u32 s10 = parent_addr(self) + 0x10;
    u8* ask = p8(u32(w(p8(s10), 4)));
    if (ask[0xc] && u32(w(ask, 4))) {
        u8* s18 = p8(parent_addr(self) + 0x18);
        ask[0xc] = 0;
        u8* x = p8(u32(w(p8(u32(w(s18, 8))), 4)));
        u8* hv = p8(u32(w(p8(u32(w(a, 4))), 0x1c0)));
        w(s18, 4) = body_find_named2(hv, w(x, 4));
        w(a, 0x5e4) = u32(w(a, 0x5e4)) | 0x20u;
        if (u32(w(s18, 4))) hit_volumes_set2(-1.0f, hv, p8(u32(w(s18, 4))), 1);
        return reinterpret_cast<HfsmState*>(s18);
    }
    const s16 mode = s16(u16(h16(reinterpret_cast<u8*>(engine::push_pull_data(h)), 0xc)));
    if (mode == 2) {
        path_id_set(a, h16(p8(u32(w(p8(u32(w(p8(s10), 0x18))), 4))), 0xe));
        return st(s10, 0x14);
    }
    if (mode == 6) {
        w(a, 0x5e4) = u32(w(a, 0x5e4)) | 1u;
        if (screen_obj2() && !held_target2()) {
            ai_hold_start_b178(a);
            return st(s10, 0x1c);
        }
    }
    if (u16(h16(reinterpret_cast<u8*>(engine::push_pull_data(h)), 0xc)) == 8) {
        ai_circle_start_b178(a);
        return st(s10, 0x24);
    }
    ai_speeds_plain_b178(a);
    return st(s10, 0x2c);
}

// @gow2 003b09cc
HfsmState* pegenemy_ready_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    const u16 type = msg->type;
    if (type == 0x64) {
        think_and_tell(a);
        return nullptr;
    }
    if (type == 0x426) {
        w(a, 0x5e4) = u32(w(a, 0x5e4)) | 1u;
        if (!screen_obj2()) return to_parent(self, 4, h, msg);
        if (f32(f(screen_obj2(), 0x6a4)) > 0.0f) return to_parent(self, 4, h, msg);
        if (held_target2()) return to_parent(self, 4, h, msg);
        leave(h, self, msg);
        ai_hold_start_b178(a);
        return st(parent_addr(self), 0x1c);
    }
    if (type == 0x401) {
        switch (u32(msg->a)) {
        case 8:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            leave(h, self, msg);
            ai_circle_start_b178(a);
            return st(parent_addr(self), 0x24);
        case 6:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) | 1u;
            return nullptr;
        case 0:
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            return nullptr;
        case 2:
            parent_obj_e(self) = u16(u32(msg->b));
            leave(h, self, msg);
            path_id_set(a, parent_path_id(self));
            return st(parent_addr(self), 0x14);
        default:
            break;
        }
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003b0cd8
HfsmState* pegenemy_hold_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    if (u16(msg->type) == 0x64) {
        engine::vcall<void>(a, 20, 0);
        return nullptr;
    }
    if (u16(msg->type) == 0x401) {
        const u32 order = msg->a;
        if (order == 6 || order == 0) {
            if (order == 6) w(a, 0x5e4) = u32(w(a, 0x5e4)) | 1u;
            else w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            leave(h, self, msg);
            ai_speeds_plain_b178(a);
            return st(parent_addr(self), 0x2c);
        }
        if (order == 2) {
            w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            parent_obj_e(self) = u16(u32(msg->b));
            leave(h, self, msg);
            path_id_set(a, parent_path_id(self));
            return st(parent_addr(self), 0x14);
        }
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003b0ed0
HfsmState* pegenemy_path_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    const u16 type = msg->type;
    if (type == 0x411) {
        path_id_set(a, parent_obj_e(self));
        return nullptr;
    }
    if (type == 0x64) {
        think_and_tell(a);
        return nullptr;
    }
    if (type == 0x401) {
        const u32 order = msg->a;
        if (order == 6 || order == 0) {
            if (order == 6) w(a, 0x5e4) = u32(w(a, 0x5e4)) | 1u;
            else w(a, 0x5e4) = u32(w(a, 0x5e4)) & ~1u;
            leave(h, self, msg);
            ai_speeds_plain_b178(a);
            return st(parent_addr(self), 0x2c);
        }
        if (order == 2) {
            path_id_set(a, u16(u32(msg->b)));
            parent_obj_e(self) = u16(u32(msg->b));
            leave(h, self, msg);
            path_id_set(a, parent_path_id(self));
            return st(parent_addr(self), 0x14);
        }
        if (order == 8) {
            leave(h, self, msg);
            ai_circle_start_b178(a);
            return st(parent_addr(self), 0x24);
        }
    }
    if (type == 0x427) {
        path_id_set(a, u16(u32(msg->b)));
        parent_obj_e(self) = u16(u32(msg->b));
        return nullptr;
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003b1258
HfsmState* pegenemy_fall_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    const u16 type = msg->type;
    if (type == 0x64) {
        engine::vcall<void>(a, 20, 0);
        u8* x = engine::vcall<u8*>(a, 12);
        const u32 fx_done = engine::vcall<u32>(x, 5, a + 0x38);
        if (static const bool dl = std::getenv("GOWC_PEGDIE") != nullptr; dl)   // PC: the falling state's effect clock
            std::fprintf(stderr, "[pegdie] fall f %u actor %08x fx %08x fl %08x clock %.2f start %.2f len %.2f done %u\n",
                         u32(render::g_video.frame), addr_of(a), addr_of(x), x ? u32(w(x, 0x18)) : 0u, x ? f32(f(x, 0x14)) : 0.0f,
                         x ? f32(f(x, 0x20)) : 0.0f, x ? f32(f(x, 0x24)) : 0.0f, fx_done);
        if (!fx_done) return to_parent(self, 4, h, msg);
        leave(h, self, msg);
        die_sequence(self, a, 0x405);
        return st(parent_addr(self), 0x54);
    }
    if (type == 0x405) {
        leave(h, self, msg);
        die_sequence(self, a, type);
        return st(parent_addr(self), 0x54);
    }
    return to_parent(self, 4, h, msg);
}

// @gow2 003b1664
HfsmState* pegenemy_dying_handle_c13(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    u8* a = actor_of(h);
    const u16 type = msg->type;
    if (type == 0x64) {
        u8* hv = p8(u32(w(p8(u32(w(a, 4))), 0x1c0)));
        const u32 cur = w(hv, 0xb0);
        bool end = false;
        if (cur && f32(f(p8(u32(w(hv, 0x30))), 0x170)) <= 0.0f && (p8(u32(w(p8(cur), 0x6c)))[4] & 1)) {
            u8* pl = p8(u32(w(p8(cur), 4)));
            f32 len = 0.0f;
            if (u32(w(pl, 0x3c))) len = f(p8(u32(w(pl, 0x3c))), 0x14);
            const f32 r = f32(f(pl, 0xc)) / len;
            if (!(r <= 0.0f) && (!(r < 1.0f) || r > 0.99f)) end = true;
        }
        if (!end) {
            engine::vcall<void>(a, 20, 0);
            return nullptr;
        }
        leave(h, self, msg);
        end_sequence(a);
        return st(parent_addr(self), 0x4c);
    }
    if (type == 0x405) {
        leave(h, self, msg);
        die_sequence(self, a, type);
        return st(parent_addr(self), 0x54);
    }
    if (type == 0x412) {
        pegdie_leaf(h, "dying");
        leave(h, self, msg);
        end_sequence(a);
        return st(parent_addr(self), 0x4c);
    }
    return to_parent(self, 4, h, msg);
}

}
