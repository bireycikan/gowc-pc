#include <cstdio>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/util_rng.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_0058bb38;
extern gowc::be<gowc::u32> g_00577968;
}

namespace gowc::engine {
s32 enemy_levels2(u32 any, be<u32>* out);                                  // 0x44f64
void* waypoint_find_in2(const char* name, s32 count, const be<u32>* levels);   // 0x2bd4bc
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::game {
void hud_slot_set2(u32 slot, s32 v);       // 0xb3e38
void creature_helper_c_lost2(u8* c);       // 0xa5c28
void creature_drop_rope2(u8* c, u32 stand);   // 0xac2cc
void anim_ctl_play_now2(u8* ctl, u32 hash);  // 0xce45c
void creature_release2(u8* c, u32 wake);     // 0x9e9c8

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
void done(u8* o) { *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffffu; }
}

// @gow2 000ae3f8
void creature_wall_release2(u8* c) {
    w(c, 0x368) = u32(w(c, 0x368)) | 0x10u;
    *reinterpret_cast<be<f32>*>(c + 0x324) = 4.0f;
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u;
}

// @gow2 000ae420
void creature_ceiling_release2(u8* c) { w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u; }

// @gow2 0011cd10
void scr_reset_hud2(engine::C4Obj* co) {
    hud_slot_set2(3, 0);
    done(reinterpret_cast<u8*>(co));
}

// @gow2 000f0710
void scr_clear_velocity2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) {
        for (u32 i = 0; i < 0x10; i += 4) w(c, 0xe0 + i) = 0u;
    }
    done(o);
}

// @gow2 000f0704
void scr_trig_cust_if_tar_lost2(engine::C4Obj* co) { done(reinterpret_cast<u8*>(co)); }

// @gow2 000f0820
void scr_detach_from_wall2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) creature_wall_release2(c);
    done(o);
}

// @gow2 000f0a10
void scr_detach_from_ceiling2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) creature_ceiling_release2(c);
    done(o);
}

// @gow2 000f096c
void scr_detach_from_grapple2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) creature_helper_c_lost2(c);
    done(o);
}

// @gow2 000f08c4
void scr_detach_from_rope2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) creature_drop_rope2(c, 1);
    done(o);
}

// @gow2 0012008c
void allow_off_screen_release2(engine::C4Obj* co) {
    if (u8* c = handle_obj(w(reinterpret_cast<u8*>(co), 0x64))) w(c, 0x5b8) = 0u;
}

// @gow2 00120350
void scr_allow_off_screen2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) w(c, 0x5b8) = 1u;
    done(o);
    *reinterpret_cast<bfn<void(engine::C4Obj*)>*>(o + 0x48) = allow_off_screen_release2;
}

// @gow2 000f0ab4
void scr_play_replace2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) {
        if (u8* t = p8(w(o, 0x6c))) anim_ctl_play_now2(engine::vcall<u8*>(c, 13), w(t, 0x14));
    }
    done(o);
}

// @gow2 0013fd84
void player_unfreeze2() {
    u8* c = p8(w(p8(u32(g_00577968)), 4));
    engine::HfsmMsg m{};
    m.type = 0x40c;
    engine::message_post2(engine::obj_class_by_index(19), p8(w(c, 4)), &m);
    creature_release2(c, 1);
}

// @gow2 0013fdf8
void scr_un_freeze2(engine::C4Obj*) { player_unfreeze2(); }

// @gow2 000fde28
void scr_set_flight_height2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) {
        const f32 h = *reinterpret_cast<be<f32>*>(p8(w(o, 0x6c)) + 0x10);
        *reinterpret_cast<be<f32>*>(p8(w(c, 0x1b0)) + 0x70) = h * 16.0f;
    }
    done(o);
}

// @gow2 000fdea8
void scr_enter_flight2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) {
        w(c, 0x36c) = 4u;
        w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x40u;
        w(c, 0x16c) = u32(w(c, 0x16c)) | 0x800u;
    }
    done(o);
}

// @gow2 000fdb98
void scr_exit_flight2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (u8* c = handle_obj(w(o, 0x64))) {
        w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x800u;
        w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u;
        w(c, 0x36c) = u32(w(c, 0x36c)) & ~4u;
    }
    done(o);
}

// @gow2 000f0790
void fleece_active_release2(engine::C4Obj* co) {
    const u32 n = u32(g_0058bb38) - 1;
    g_0058bb38 = n;
    if (n) return;
    u8* c = handle_obj(w(reinterpret_cast<u8*>(co), 0x64));
    if (c && (u32(w(c, 0x16c)) & 0x200000u)) g_00577658 = u32(g_00577658) & ~0x20000u;
}

// @gow2 000f11a4
void scr_fleece_is_active2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (!(u32(*reinterpret_cast<be<u16>*>(o + 0x2c)) & 0x4000)) {
        *reinterpret_cast<be<u16>*>(o + 0x2c) = 0x4000u;
        *reinterpret_cast<bfn<void(engine::C4Obj*)>*>(o + 0x48) = fleece_active_release2;
        g_0058bb38 = u32(g_0058bb38) + 1;
    }
    u8* c = handle_obj(w(o, 0x64));
    if (c && (u32(w(c, 0x16c)) & 0x200000u)) g_00577658 = u32(g_00577658) | 0x20000u;
}

// @gow2 000fdc38
void scr_teleport2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* c = handle_obj(w(o, 0x64));
    u8* t = p8(w(o, 0x6c));
    char name[0x28];
    std::snprintf(name, sizeof name, "Site%d", s32(s16(u16(*reinterpret_cast<be<u16>*>(t + 0x14)))));
    be<u32> levels[10] = {};
    const s32 n = engine::enemy_levels2(1, levels);
    u8* wp = static_cast<u8*>(engine::waypoint_find_in2(name, n, levels));
    const s32 k = engine::rng_below(&engine::g_rng, w(p8(w(wp, 0x20)), 0x2c));
    engine::Vec4 p;
    engine::waypoint_point(&p, wp, u16(k));
    engine::Mat4 m{};
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
    const f32 deg = *reinterpret_cast<be<f32>*>(t + 0x18);
    engine::mat_rotate_y(&m, deg / 360.0f * 6.28318548f);
    m.m[15] = 1.0f;
    m.m[12] = f32(p.x);
    m.m[13] = f32(p.y);
    m.m[14] = f32(p.z);
    if (c) engine::vcall<void>(c, 5, &m);
    done(o);
}

}
