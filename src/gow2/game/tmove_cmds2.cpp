#include "gow1/engine/c4_object.h"

extern "C" {
extern gowc::bep<void> g_00577518;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::u8 g_0056bc90[0x30];
extern gowc::u8 g_0058da88[0x50];
}

namespace gowc::engine {
void c26_obj_play2(void* emitter, u32 sound);         // 0x2a3f68
void c26_obj_stop_sound2(void* emitter, u32 sound);   // 0x2a35b0
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
void enemy_ai_set_target2(u8* a, u32 h);              // 0x48b3c
}

namespace gowc::game {
void game_pickup_line_show2(f32 t, u8* g, s32 id);   // 0x31d20
}

namespace gowc::game {

void weapon_drop2(u8* wp, engine::Instance* piece);   // 0xd2358
void move_cmd_add2(u8* hv, u8* o);                    // 0xe4bc8
void move_cmd_remove2(u8* hv, u8* o);                 // 0xe4aa4
u8* move_cmd_find_like2(u8* hv, u8* o, u32 flags);    // 0xe4800
void creature_play_hashed2(u8* c, u32 hash);          // 0x624c0
void actor_tree_activate_20_2(u8* a);                 // 0x666a8
void actor_tree_deactivate_20_2(u8* a);               // 0x66310
void hit_volumes_clear2(u8* hv);                      // 0xe56a0
void hud_slot_set2(u32 slot, s32 v);                  // 0xb3e38
void player_hint2(void* p, u32 n);                    // 0x8a91c
void actor_template_list2(u8* a);                     // 0x620a0
s32 magic_affordable2(u8* p, f32 cost);               // 0x8a270
void hero_item_give2(u8* p, u32 item, u32 count, u32 note);   // 0x8e0a0
void player_lock_marker2(u8* p);                      // 0x9575c
void creature_set_aura2(u8* c, u32 on);               // 0x9c0d8
u8* hv_target2(u8* hv);                               // 0xe35a0
void bound_object_bring_out2(u8* s, u32 follow);      // 0x11473c
void bound_object_stop2(u8* s);                       // 0x114530

void script_entities_in_sphere2(engine::Vec4 sphere, void (*fn)(u8* instance, void* arg), void* arg);   // 0x1bba8

namespace {

be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<u16>& h16(void* base, u32 off) { return *reinterpret_cast<be<u16>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* ent = p8(addr_of(g_00577518.get()) + 8 + (h & 0x1ff) * 12);
    return u32(w(ent, 0)) == h ? p8(w(ent, 8)) : nullptr;
}

u8* creature_of(engine::C4Obj* co) { return handle_obj(w(co, 0x64)); }
u8* hv_of(u8* cr) { return p8(w(cr, 0x1c0)); }

void hold(engine::C4Obj* co, u8* hv, void (*release)(engine::C4Obj*)) {
    u8* o = reinterpret_cast<u8*>(co);
    h16(o, 0x2a) = 0xffffu;
    reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(release));
    move_cmd_add2(hv, o);
}

void post_seek(void* instance, u32 kind, u32 event) {
    be<u32> m[5] = {};
    *reinterpret_cast<be<u16>*>(m) = 0x401u;
    m[1] = kind;
    m[2] = event;
    engine::message_post2(engine::obj_class_by_index(19), instance, m);
}

}

// @gow2 000f0b84
void scr_no_shadow_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) return;
    u8* hv = hv_of(cr);
    move_cmd_remove2(hv, o);
    if (!move_cmd_find_like2(hv, o, 2)) actor_tree_activate_20_2(cr);
}

// @gow2 000f0d40
void scr_no_shadow2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) {
        h16(o, 0x2a) = 0xffffu;
        return;
    }
    u8* hv = hv_of(cr);
    if (!move_cmd_find_like2(hv, o, 2)) actor_tree_deactivate_20_2(cr);
    hold(co, hv, scr_no_shadow_release2);
}

// @gow2 000f05f0
void scr_sound_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) return;
    u8* ev = p8(w(o, 0x6c));
    u8* hv = hv_of(cr);
    move_cmd_remove2(hv, o);
    if (move_cmd_find_like2(hv, o, 2)) return;
    if (const u32 s = engine::vcall<u32>(cr, 37, u32(w(ev, 8)))) engine::c26_obj_stop_sound2(p8(w(cr, 0x1a0)), s);
}

// @gow2 000f1088
void scr_sound2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) {
        h16(o, 0x2a) = 0xffffu;
        return;
    }
    u8* hv = hv_of(cr);
    if (!move_cmd_find_like2(hv, o, 2)) creature_play_hashed2(cr, w(p8(w(o, 0x6c)), 8));
    hold(co, hv, scr_sound_release2);
}

// @gow2 000f0c6c
void scr_no_player_bars_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) return;
    u8* hv = hv_of(cr);
    move_cmd_remove2(hv, o);
    if (!u32(g_00577968)) return;
    if (!move_cmd_find_like2(hv, o, 2)) g_00577658 = u32(g_00577658) | 0x40u;
}

// @gow2 000f1260
void scr_no_player_bars2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) {
        h16(o, 0x2a) = 0xffffu;
        return;
    }
    u8* hv = hv_of(cr);
    if (u32(g_00577968) && !move_cmd_find_like2(hv, o, 2)) g_00577658 = u32(g_00577658) & ~0x40u;
    hold(co, hv, scr_no_player_bars_release2);
}

// @gow2 000f0c4c
void scr_no_player_jumping2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    f(p8(u32(g_00577968)), 0x10) = f32(f(p8(w(o, 0x6c)), 0x10));
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 000f0fec
void scr_delay_targeting2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* hv = hv_of(cr);
        u8* ev = p8(w(o, 0x6c));
        if (hv && ev) {
            const f32 t = f(ev, 0x10);
            f(hv, 0x60) = t;
            f(hv, 0x58) = t;
            f(hv, 0x5c) = -1.0f;
        }
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0012e2a4
void scr_send_break_event2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) {
        h16(o, 0x2a) = 0xffffu;
        return;
    }
    be<u32> msg[5] = {};
    *reinterpret_cast<be<u16>*>(msg) = 0x3f1u;
    const u32 list = w(p8(w(cr, 4)), 0xb4);
    if (list && u32(w(p8(list), 0)) != list) {
        for (u32 n = w(p8(list), 0); n != list;) {
            u8* in = p8(w(p8(n), 8));
            n = w(p8(n), 0);
            w(in, 0xec) = u32(w(in, 0xec)) & ~0x300u;
            if (engine::vcall<u8*>(cr, 14)) weapon_drop2(engine::vcall<u8*>(cr, 14), reinterpret_cast<engine::Instance*>(in));
            engine::message_post2(engine::obj_class_by_index(19), in, msg);
        }
    }
    creature_set_aura2(cr, 0);
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 001348a4
void scr_seek_site2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ai = p8(w(cr, 0x1b0));
        u8* ev = p8(w(o, 0x6c));
        u8* owner = p8(w(ai, 4));
        post_seek(p8(w(owner, 4)), 7, addr_of(ev));
        if (!(ev[0x14] & 1)) hit_volumes_clear2(p8(w(p8(w(ai, 4)), 0x1c0)));
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 00114dfc
void scr_icarus_wings_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co))
        if (move_cmd_find_like2(hv_of(cr), o, 2)) return;
    g_0058da88[0x4e] = 0;
    bound_object_stop2(g_0058da88);
}

// @gow2 00114fe4
void scr_icarus_wings_visual2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    const bool held = cr && move_cmd_find_like2(hv_of(cr), o, 2);
    reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(scr_icarus_wings_release2));
    if (cr && !held) {
        bound_object_bring_out2(g_0058da88, 1);
        g_0058da88[0x4e] = 1;
    }
    h16(o, 0x2a) = 0xffffu;
}

namespace {
void post_seek_h(void* instance, u32 kind, u32 event, u32 h) {
    be<u32> m[5] = {};
    *reinterpret_cast<be<u16>*>(m) = 0x401u;
    m[1] = kind;
    m[2] = event;
    m[3] = h;
    engine::message_post2(engine::obj_class_by_index(19), instance, m);
}
u32 first_plain_handle(u8* in) {
    const u32 head = w(in, 0xf4);
    if (!head) return 0;
    for (u32 n = w(p8(head), 0); n != head; n = w(p8(n), 0))
        if (!(u32(w(p8(n), 8)) & 0xe0000000u)) return w(p8(n), 8);
    return 0;
}
struct SeekAiQuery {
    engine::Vec4 pos;   // 0x00
    be<u32> best;       // 0x10
    be<s32> kind;       // 0x14
    be<f32> best_d;     // 0x18
};
static_assert(sizeof(SeekAiQuery) == 0x1c);
}

// @gow2 00134ac4
void seek_ai_found2(u8* in, void* arg) {
    auto* q = static_cast<SeekAiQuery*>(arg);
    u8* o = handle_obj(first_plain_handle(in));
    if (!o || !w(o, 0x1c0)) return;
    const u32 rp = u32(w(o, 8)) + 8;
    const u32 off = w(p8(rp), 0);
    if (!off) return;
    const u32 t = off + rp;
    if (!t) return;
    if (s32(q->kind) != s32(s8(p8(t)[0xc]))) return;
    const f32 dy = f32(q->pos.y) - f32(f(o, 0x84));
    const f32 dx = f32(q->pos.x) - f32(f(o, 0x80));
    const f32 dz = f32(q->pos.z) - f32(f(o, 0x88));
    const f32 d = dz * dz + (dx * dx + dy * dy);
    if (u32(q->best) != 0) {
        if (!(f32(q->best_d) > d)) return;
    } else {
        q->best_d = d;
    }
    q->best = addr_of(o);
}

namespace {
u32 seek_ai_nearest(u8* cr, u8* ev) {
    SeekAiQuery q;
    q.pos = engine::Vec4{f(cr, 0x80), f(cr, 0x84), f(cr, 0x88), f(cr, 0x8c)};
    q.best_d = f(g_0056bc90, 0x28);
    q.best = 0u;
    q.kind = s32(s8(ev[0x24]));
    const engine::Vec4 sphere{f(cr, 0x80), f(cr, 0x84), f(cr, 0x88), f32(f(ev, 0x28)) * 16.0f};
    script_entities_in_sphere2(sphere, seek_ai_found2, &q);
    return q.best;
}
}

// @gow2 001349a0
void scr_seek_target2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ev = p8(w(o, 0x6c));
        u8* ai = p8(w(cr, 0x1b0));
        if (hv_target2(p8(w(cr, 0x1c0)))) post_seek_h(p8(w(p8(w(ai, 4)), 4)), 9, addr_of(ev), w(p8(w(cr, 0x1c0)), 0x48));
        if (!(ev[0x14] & 1)) hit_volumes_clear2(p8(w(p8(w(ai, 4)), 0x1c0)));
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 00134fec
void scr_seek_ai2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ev = p8(w(o, 0x6c));
        u8* ai = p8(w(cr, 0x1b0));
        if (const u32 best = seek_ai_nearest(cr, ev)) {
            engine::enemy_ai_set_target2(ai, first_plain_handle(p8(w(p8(best), 4))));
            post_seek_h(p8(w(p8(w(ai, 4)), 4)), 9, addr_of(ev), first_plain_handle(p8(w(p8(best), 4))));
        }
        if (!(ev[0x14] & 1)) hit_volumes_clear2(p8(w(p8(w(ai, 4)), 0x1c0)));
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 00134e68
void scr_retarget_ai2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ev = p8(w(o, 0x6c));
        u8* ai = p8(w(cr, 0x1b0));
        const u32 best = seek_ai_nearest(cr, ev);
        engine::enemy_ai_set_target2(ai, best ? first_plain_handle(p8(w(p8(best), 4))) : 0u);
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 00134d5c
void scr_cancel_seek_ai2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ai = p8(w(cr, 0x1b0));
        w(ai, 0x64) = u32(w(ai, 0x64)) & ~1u;
        be<u32> m[5] = {};
        *reinterpret_cast<be<u16>*>(m) = 0x3f4u;
        m[1] = w(ai, 0x54);
        engine::message_post2(engine::obj_class_by_index(19), p8(w(cr, 4)), m);
        post_seek(p8(w(cr, 4)), 0, 0);
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0013473c
void scr_ignore_hit_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ai = p8(w(cr, 0x1b0));
        w(ai, 0x64) = u32(w(ai, 0x64)) & ~0x80u;
        move_cmd_remove2(p8(w(cr, 0x1c0)), o);
    }
}

// @gow2 00134c20
void scr_ignore_hit_response2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* hv = p8(w(cr, 0x1c0));
        u8* ai = p8(w(cr, 0x1b0));
        if (u8* old = move_cmd_find_like2(hv, o, 2)) {
            w(old, 0x48) = 0u;
            move_cmd_remove2(hv, old);
        }
        w(ai, 0x64) = u32(w(ai, 0x64)) | 0x80u;
        move_cmd_add2(hv, o);
    }
    h16(o, 0x2a) = 0xffffu;
    reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(scr_ignore_hit_release2));
}

// @gow2 001347e0
void scr_cancel_seek_site2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        u8* ai = p8(w(cr, 0x1b0));
        w(ai, 0x64) = u32(w(ai, 0x64)) & ~1u;
        post_seek(p8(w(cr, 4)), 0, 0);
    }
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0012faf4
void scr_first_time_msg2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* ev = p8(w(o, 0x6c));
    if (const u32 pl = g_00577968) player_hint2(p8(pl), u32(s32(f32(f(ev, 0x10)) + 0.5f)));
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0012fb64
void scr_add_pickup2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* ev = p8(w(o, 0x6c));
    if (const u32 pl = g_00577968) hero_item_give2(p8(pl), ev[0x14], 1, 0);
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0012fbc4
void scr_commend2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* ev = p8(w(o, 0x6c));
    if (const u32 g = g_005761f4) gowc::game::game_pickup_line_show2(f(ev, 0x10), ptr<u8>(g), s32(u32(w(o, 0x74))));
    h16(o, 0x2a) = 0xffffu;
}

// @gow2 0012fabc
void scr_update_reticle2(engine::C4Obj* co) {
    (void)co;
    if (const u32 pl = g_00577968) player_lock_marker2(p8(pl));
}

// @gow2 0012f9ec
void scr_flash_sprite_release2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* cr = creature_of(co)) {
        if (u8* hv = hv_of(cr)) {
            move_cmd_remove2(hv, o);
            if (move_cmd_find_like2(hv, o, 2)) return;
        }
    }
    hud_slot_set2(4, 0);
}

// @gow2 0012fc24
void scr_flash_sprite2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* cr = creature_of(co);
    if (!cr) {
        h16(o, 0x2a) = 0xffffu;
        return;
    }
    move_cmd_add2(hv_of(cr), o);
    reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(scr_flash_sprite_release2));
    hud_slot_set2(4, s32(u32(w(p8(w(o, 0x6c)), 0x14))));
    h16(o, 0x2a) = 0xffffu;
}

}
namespace gowc::orb { void actor_orbs_trickle2(u8* c, u32 target); }   // 0x62d3c
namespace gowc::game {

// @gow2 000f0e7c
void scr_suck_player_orbs2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* player = p8(u32(g_00577968));
    if (!player) return;
    if (!(u16(h16(o, 0x2c)) & 0x4000)) {
        h16(o, 0x2c) = 0x4000u;
        actor_template_list2(p8(w(player, 4)));
    }
    u8* cr = creature_of(co);
    if (!cr) return;
    if (!magic_affordable2(player, 0.01f)) return;
    u32 target = 0;
    const u32 head = w(p8(w(cr, 4)), 0xf4);
    if (head) {
        for (u32 n = w(p8(head), 0); n != head; n = w(p8(n), 0)) {
            if (!(u32(w(p8(n), 8)) & 0xe0000000u)) {
                target = w(p8(n), 8);
                break;
            }
        }
    }
    orb::actor_orbs_trickle2(p8(w(player, 4)), target);
}
}

#include "gow1/core/trig.h"
#include "gow1/engine/model.h"
#include "gow1/render/view.h"
namespace gowc::game {
s32 model_find_joint2(engine::Model* m, u32 hash);    // 0x256c6c
void stance_pending_blend2(u8* s);                    // 0xce9fc
namespace {
engine::Vec4 aim_point1(u8* o) {
    engine::Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(o)->get();
    reinterpret_cast<void (*)(engine::Vec4*, u8*, u32)>(vt[32])(&v, o, 1);
    return v;
}
}

// @gow2 000efefc
f32 aim_amount2(f32 lo, f32 hi, u8* a, u8* target, u32 lr, u32 hash) {
    engine::Instance* in = ptr<engine::Instance>(u32(w(a, 4)));
    u8* n = reinterpret_cast<u8*>(in);
    const u8* src = n + 0x20;
    if (s16(h16(n, 0x60)) != -1) {
        if (u64(*reinterpret_cast<be<u64>*>(n + 0x68)) != u64(engine::g_xform_stamp))
            engine::node_update_world(reinterpret_cast<engine::WorldNode*>(n), engine::g_xform_stamp);
        src = n + 0x70;
    }
    engine::Mat4 m = *reinterpret_cast<const engine::Mat4*>(src);
    engine::Vec4 p;
    if (hash) {
        engine::Model* md = in->model.get();
        const s32 j = model_find_joint2(md, hash);
        if (j < 0) {
            p = aim_point1(a);
        } else {
            engine::Mat4 jw;
            if (u64(*reinterpret_cast<be<u64>*>(reinterpret_cast<u8*>(md) + 0x40)) == u64(engine::g_xform_stamp))
                jw = md->world_joints.get()[j];
            else
                engine::model_joint_world(&jw, md, j);
            p = engine::Vec4{jw.m[12], jw.m[13], jw.m[14], jw.m[15]};
        }
    } else {
        p = aim_point1(a);
    }
    m.m[12] = p.x; m.m[13] = p.y; m.m[14] = p.z; m.m[15] = p.w;
    f32 ang;
    if (target) {
        const engine::Vec4 t = aim_point1(target);
        engine::Mat4 inv;
        render::mat4_inverse_affine(&inv, &m);
        const f32 x = t.x, y = t.y, z = t.z, ww = t.w;
        const f32 lx = ww * f32(inv.m[12]) + (z * f32(inv.m[8]) + (x * f32(inv.m[0]) + y * f32(inv.m[4])));
        const f32 ly = ww * f32(inv.m[13]) + (z * f32(inv.m[9]) + (x * f32(inv.m[1]) + y * f32(inv.m[5])));
        const f32 nz = -(ww * f32(inv.m[14]) + (z * f32(inv.m[10]) + (x * f32(inv.m[2]) + y * f32(inv.m[6]))));
        ang = lr ? math::atan2_xy(lx, nz) : math::atan2_xy(ly, nz);
    } else {
        ang = math::atan2_xy(0.0f, 1.0f);
    }
    if (!(ang > lo)) ang = lo;
    if (!(ang < hi)) ang = hi;
    return (ang - lo) / (hi - lo) * 2.0f - 1.0f;
}

// @gow2 000f031c
void scr_aim2(engine::C4Obj* co, u8* play, u32 lr, f32 lo, f32 hi, u32 hash) {
    u8* a = creature_of(co);
    if (!a) return;
    u8* hv = hv_of(a);
    u8* st = engine::vcall<u8*>(a, 13);
    u8* target = handle_obj(w(hv, 0x48));
    const f32 old = f(st, 0xf8);
    if (!(u32(h16(co, 0x2c)) & 0x4000)) {
        h16(co, 0x2c) = 0x4000u;
        f(st, 0xf8) = aim_amount2(lo, hi, a, target, lr, hash);
        w(st, 0xfc) = 0x40000u;
        f(st, 0xf4) = -1.0f;
    }
    u8* pl = p8(w(play, 4));
    f32 len = 0.0f;
    if (u32 clip = w(pl, 0x3c)) len = f(p8(clip), 0x14);
    f32 t = f(pl, 0xc) / len * 2.0f - 1.0f;
    if (!(t > -1.0f)) t = -1.0f;
    else if (!(t < 1.0f)) t = 1.0f;
    const f32 amt = aim_amount2(lo, hi, a, target, lr, hash);
    f(st, 0xf4) = t;
    w(st, 0xfc) = 0x40000u;
    f(st, 0xf8) = (amt - old) * 0.1f + old;
    stance_pending_blend2(st);
}

namespace {
void scr_aim_from(engine::C4Obj* co, u32 lr) {
    u8* ev = p8(w(co, 0x6c));
    scr_aim2(co, p8(w(co, 0x68)), lr, f(ev, 0x18) / 180.0f * 3.14159274f, f(ev, 0x1c) / 180.0f * 3.14159274f, w(ev, 0x14));
}
}

// @gow2 000f05b8
void scr_aim_left_right2(engine::C4Obj* co) { scr_aim_from(co, 1); }
// @gow2 000f06cc
void scr_aim_down_up2(engine::C4Obj* co) { scr_aim_from(co, 0); }
}
