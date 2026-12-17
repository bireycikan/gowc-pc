#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/engine/model.h"
#include "gow1/core/trig.h"
#include "gow1/engine/util_rng.h"
#include <cmath>

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_0057795c;
}
namespace gowc::game { void hold_record_set_b177(gowc::u8* o, gowc::u32 rec); }   // 0x8886c

namespace gowc::engine {
void anim_player_update2(Obj* anim);                                   // 0x20e67c
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
void mat_from_angles(f32 x, f32 y, f32 z, Mat4* out);                 // 0x2b8f94
f32 obj_time_rate2(ObjHdr* o, s32 group);                             // 0x24be88
}

namespace gowc::game {
void ai_parts_release2(u8* o);   // 0x81e4c
s32 target_in_screen_reach2(u8* t);   // 0x816f8
u8* screen_obj2();                                   // 0x11f528
void screen_turbulence_toggle2(u8* s);               // 0x11fa40
void hero_magic_level_set2(u8* player, u32 level);   // 0x89b34
void record_24_set2(u8* o, u32 p);                   // 0x888fc
void cam_shake_add2(const engine::Mat4* m);          // 0x58c60
void follow_entry_position2(engine::Vec4* out, u8* e);   // 0x61444
u32 held_target2();                                  // 0x11f430
f32 stance_frame2(u8* s, f32 seek, f32 b, f32 c, f32 d, f32 e, f32 ff, f32 g, f32 h, s32 on);   // 0xcedd0
void hit_volumes_reset2(u8* hv);                     // 0xe5704
void anim_ctl_reset2(u8* ac);                        // 0xcf5a4
void hit_volumes_frame2(u8* hv);                     // 0xef69c

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* curve() { return p8(u32(g_00576790)) + 0x1d0; }

u8* handle_obj38(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    if (u32(w(e, 0)) != h) return nullptr;
    const u32 o = w(e, 8);
    return o ? p8(o - 0x38) : nullptr;
}
u32 self_rel(u8* p) {
    const u32 v = w(p, 0);
    return v ? v + addr_of(p) : 0u;
}
f32 speed_share(bool* up) {
    u8* c = curve();
    u8* s = screen_obj2();
    const f32 v = f32(f(s, 0x4e8)) * f32(f(s, 0x698));
    const f32 d = std::fmaf(v, 0.0625f, -f32(f(c, 0x60)));
    *up = d > 0.0f;
    return d / (f32(f(c, *up ? 0x68 : 0x70)) - f32(f(c, 0x60)));
}
void post(u8* in, u16 type, u32 a) {
    engine::InstanceEvent ev{};
    ev.type = type;
    ev.a = a;
    ev.b = 0u;
    ev.c = 0u;
    ev.d = 0u;
    engine::message_post2(engine::obj_class_by_index(19), in, &ev);
}
u16 rider_want() {
    const u32 t = held_target2();
    return (t && target_in_screen_reach2(p8(t))) ? 2 : 1;
}

}

// @gow2 0011f494
void screen_joint_xy_c9(u8* out, u8* o) {
    u8* model = p8(w(p8(w(o, 4)), 0xfc));
    u8* x = p8(engine::vcall<u32>(o, 13));
    u8* m = p8(u32(w(model, 0x50)) + u32(s32(s16(at<be<s16>>(x, 0xea)))) * 64);
    f(out, 0x30) = f32(f(m, 0x30));
    w(out, 0x3c) = 0u;
    f(out, 0x34) = f32(f(m, 0x34));
    w(out, 0x38) = 0u;
}

// @gow2 0011f534
f32 screen_speed_curve_c9() {
    u8* c = curve();
    bool up;
    const f32 t = speed_share(&up);
    const f32 end = f(c, up ? 0x64 : 0x6c);
    if (t > 1.0f) return end;
    const f32 a = f(c, 0x5c);
    return std::fmaf(t, end - a, a);
}

// @gow2 0011f5c4
f32 screen_speed_scale_c9() {
    u8* c = curve();
    bool up;
    const f32 t = speed_share(&up);
    const f32 end = f(c, up ? 0x148 : 0x14c);
    if (t > 1.0f) return end;
    return std::fmaf(t, end - 1.0f, 1.0f);
}

// @gow2 0011f650
void screen_speed_values_c9(be<f32>* a, be<f32>* b, be<f32>* c, be<f32>* d, u8* src) {
    bool up;
    const f32 t = speed_share(&up);
    const u32 o = up ? 0x24u : 0x34u;
    const f32 ea = f(src, o + 4), eb = f(src, o), ec = f(src, o + 0xc), ed = f(src, o + 8);
    if (!(t <= 1.0f)) {
        *a = ea;
        *b = eb;
        *c = ec;
        *d = ed;
        return;
    }
    f32 s = f(src, 0x10);
    *a = std::fmaf(t, ea - s, s);
    s = f(src, 0xc);
    *b = std::fmaf(t, eb - s, s);
    s = f(src, 0x18);
    *c = std::fmaf(t, ec - s, s);
    s = f(src, 0x14);
    *d = std::fmaf(t, ed - s, s);
}

// @gow2 001209c8
s32 screen_gate_near_c9(engine::Vec4 p) {
    u8* s = screen_obj2();
    const f32 nx = -f32(f(s, 0x478)), nz = -f32(f(s, 0x480)), ny = -f32(f(s, 0x47c));
    const f32 ax = f(s, 0x468), az = f(s, 0x470), ay = f(s, 0x46c);
    const f32 dy = f32(f(s, 0x48c)) - f32(p.y), dx = f32(f(s, 0x488)) - f32(p.x), dz = f32(f(s, 0x490)) - f32(p.z);
    const f32 cz = std::fmaf(ny, ax, -(nx * ay));
    const f32 cy = std::fmaf(nx, az, -(nz * ax));
    const f32 cx = std::fmaf(nz, ay, -(ny * az));
    const f32 v = std::fmaf(cz, dz, std::fmaf(cx, dx, cy * dy));
    return f32(f(s, 0x4e0)) > std::fabs(v) ? 1 : 0;
}

// @gow2 00120c78
void screen_turbulence_shake_c9(u8* src) {
    be<f32> r0, s0, r1, s1;
    screen_speed_values_c9(&r0, &s0, &r1, &s1, src);
    const f32 two_pi = 6.28318548f;
    f32 a = math::sin_cos((f32(f(screen_obj2(), 0x6a0)) * two_pi) * f32(r0), 1);
    const f32 b = math::sin_cos((f32(f(screen_obj2(), 0x6a0)) * two_pi) * f32(r1), 1);
    a = a * f32(s0);
    const f32 c = b * f32(s1);
    engine::Mat4 m;
    engine::mat_from_angles((a / 180.0f) * 3.14159274f, (c / 180.0f) * 3.14159274f, 0.0f, &m);
    m.m[14] = 0.0f;
    m.m[12] = 0.0f;
    m.m[13] = 0.0f;
    m.m[15] = 1.0f;
    cam_shake_add2(&m);
}

// @gow2 00120fbc
void rider_release_c9(u8* o) {
    ai_parts_release2(o);
    auto* h = ptr<engine::ObjHdr>(u32(w(o, 0x5fc)));
    if (u16(h->state) & 4) {
        engine::ObjClass* c = engine::obj_class_of(h);
        c->vt->deactivate(c, h);
        h = ptr<engine::ObjHdr>(u32(w(o, 0x5fc)));
    }
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->destroy(c, h);
    w(o, 0x5fc) = 0u;
}

// @gow2 001206d4
void scr_pegasus_flight_c9(engine::C4Obj* co) {
    u8* s = reinterpret_cast<u8*>(co);
    u8* o = handle_obj38(w(s, 0x64));
    u8* rec = p8(w(s, 0x6c));
    if (o) {
        hold_record_set_b177(o + 0x568, self_rel(rec + 0x14));
        post(p8(w(o, 0x3c)), 0x401, 0u);
    }
    at<be<s16>>(s, 0x2a) = -1;
}

// @gow2 001207d0
void scr_pegasus_lock_on_c9(engine::C4Obj* co) {
    u8* s = reinterpret_cast<u8*>(co);
    u8* o = handle_obj38(w(s, 0x64));
    u8* rec = p8(w(s, 0x6c));
    w(screen_obj2(), 0x6a4) = 0u;
    if (o) {
        record_24_set2(o + 0x568, self_rel(rec + 0x14));
        post(p8(w(o, 0x3c)), 0x401, 6u);
    }
    at<be<s16>>(s, 0x2a) = -1;
}

// @gow2 001208e4
void scr_mount_pegasus_c9(engine::C4Obj* co) {
    u8* s = screen_obj2();
    u8* player = p8(u32(g_00577968));
    if (s) {
        if (!(u32(w(s, 0x68c)) & 0x800)) screen_turbulence_toggle2(s);
        const u8 kept = s[0x6cc];
        w(s, 8) = u32(w(player, 8));
        const u8 lv = g_005775b8[0x87];
        if (kept == 0xff || lv == 0xff) s[0x6cc] = lv;
        const u8 n = g_005775b8[0x87];
        hero_magic_level_set2(player, n > 0 ? u32(n) : 1u);
        u8* hero = p8(w(player, 4));
        w(hero, 0x16c) = u32(w(hero, 0x16c)) | 0x10000000u;
    }
    at<be<s16>>(reinterpret_cast<u8*>(co), 0x2a) = -1;
}

// @gow2 00121088
void screen_follow_aim_c9(u8* o) {
    u8* x = p8(w(o, 4));
    u8* e = p8(u32(g_0057795c));
    auto* model = ptr<engine::Model>(u32(w(p8(w(x, 4)), 0xfc)));
    u8* r = p8(engine::vcall<u32>(x, 13));
    const s16 j = s16(at<be<s16>>(r, 0xea));
    w(e, 0x14) = 0u;
    w(e, 8) = 0u;
    w(e, 0xc) = 0u;
    w(e, 0x10) = 0u;
    engine::Vec4 t;
    follow_entry_position2(&t, e);
    if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
    u8* m = reinterpret_cast<u8*>(model->world_joints.get()) + u32(s32(j)) * 64;
    const f32 ay = f(o, 0x48c), ax = f(o, 0x488), aw = f(o, 0x494), az = f(o, 0x490);
    f32 y = std::fmaf(f32(f(m, 0x34)) - ay, 0.5f, ay);
    f32 x0 = std::fmaf(f32(f(m, 0x30)) - ax, 0.5f, ax);
    f32 z = std::fmaf(f32(f(m, 0x38)) - az, 0.5f, az);
    f32 ww = std::fmaf(f32(f(m, 0x3c)) - aw, 0.5f, aw);
    y = y - f32(t.y);
    x0 = x0 - f32(t.x);
    z = z - f32(t.z);
    ww = ww - f32(t.w);
    f32 reach = std::sqrt(std::fmaf(z, z, std::fmaf(x0, x0, y * y))) * 0.5f;
    if (reach < 16.0f) reach = 16.0f;
    f(e, 8) = x0;
    f(e, 0x14) = ww;
    f(e, 0xc) = y;
    f(e, 0x10) = z;
    f(e, 0x28) = reach;
}

// @gow2 00121250
void screen_timer_step_c9(u8* o) {
    if (!(f32(f(o, 0x680)) > 0.0f)) return;
    const f32 step = engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(p8(w(o, 4)), 4))), 0);
    f(o, 0x680) = f32(f(o, 0x680)) - step;
}

// @gow2 001212a8
void screen_rider_stance_c9(engine::Vec4* out, u8* o) {
    u8* x = p8(w(o, 4));
    out->w = 0.0f;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (!engine::vcall<u32>(x, 13)) return;
    u8* s = p8(engine::vcall<u32>(x, 13));
    u8* head = p8(w(x, 0x1c0)) + 0xa8;
    u32 all = 8;
    for (u8* e = p8(w(head, 0)); e != head; e = p8(w(e, 0))) all &= p8(w(p8(w(e, 8)), 0x6c))[4];
    s32 want = -1;
    if (all == 0 || u16(at<be<u16>>(s, 0xd0)) == 5) {
        bool ended = true;
        if (const u32 ev = w(s, 0xac)) {
            f32 len = 0.0f;
            if (const u32 c = w(p8(ev), 0x3c)) len = f(p8(c), 0x14);
            ended = f32(f(p8(ev), 0xc)) / len > 0.95f;
        }
        if (ended) want = rider_want();
    } else {
        const f32 t = f32(f(o, 0x67c)) - engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(x, 4))), 0);
        f(o, 0x67c) = t;
        want = 4;
        if (!(u32(w(o, 0x68c)) & 4)) {
            if (t <= 0.0f) {
                const f32 r = engine::rng_next(&engine::g_rng);
                f(o, 0x67c) = ((r + r) - 1.0f) + 4.0f;
                want = 5;
            } else {
                want = rider_want();
            }
        }
    }
    if (want >= 0) {
        at<be<u16>>(s, 0xd2) = u16(want);
        w(s, 0xd8) = 0u;
    }
    s32 on = 1;
    if (const u32 mv = w(p8(w(x, 0x1c0)), 0xb0)) on = (p8(w(p8(mv), 0x6c))[4] >> 3) & 1;
    const f32 g = f32(f(o, 0x4e8)) * f32(f(o, 0x698));
    stance_frame2(s, -1.0f, -f32(f(o, 0x668)), f(o, 0x664), 0.0f, 0.0f, 0.0f, g, f(x, 0x160), on);
    out->x = f(s, 0x78);
    out->y = f(s, 0x7c);
    out->z = f(s, 0x80);
    out->w = f(s, 0x84);
}

// @gow2 001215ec
void screen_rider_place_c9() {
    hit_volumes_reset2(p8(w(screen_obj2(), 0x1f8)));
    anim_ctl_reset2(p8(w(screen_obj2(), 0x5d8)));
    u8* s = screen_obj2();
    w(s, 0x6c8) = 0u;
    if (u32(w(s, 0x68c)) & 0x800) {
        w(screen_obj2(), 0x68c) = u32(w(screen_obj2(), 0x68c)) & ~0x800u;
        screen_turbulence_toggle2(screen_obj2());
    }
    engine::Vec4 v;
    screen_rider_stance_c9(&v, screen_obj2());
    hit_volumes_frame2(p8(w(screen_obj2(), 0x1f8)));
    engine::anim_player_update2(ptr<engine::Obj>(u32(w(p8(w(screen_obj2(), 0x5d8)), 0x90))));
}

}
