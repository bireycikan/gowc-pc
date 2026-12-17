#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>

#include "gow2/engine/pc_frames2.h"   // PC: per-frame shares at an unlocked frame rate
#include "gow1/core/quat.h"
#include "gow1/core/trig.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/channel_set.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/hero_camera.h"
#include "gow1/mem/heap.h"
#include "gow1/render/view.h"
#include "sdk/libc.h"
#include "gow2/game/follow_cam2.h"
#include "platform/pc_camera.h"
#include "gow2/engine/coll2.h"
#include "gow2/render/effects.h"

extern "C" {
gowc::game::FollowVols2 g_follow_vols2;      // @gow2 00576c6c @gow2 00577000
gowc::be<gowc::u32> g_cam_volumes_on2 = 1;   // @gow2 005434b8
gowc::be<gowc::u32> g_cam_changes2;          // @gow2 005774ec
gowc::game::CamCurveState2 g_cam_curve2;     // @gow2 005773a4
gowc::be<gowc::f32> g_cam_stick_yaw_speed2 = -1.0f;   // @gow2 005434d8
gowc::be<gowc::f32> g_cam_stick_pitch_speed2 = 1.0f;  // @gow2 005434dc
gowc::be<gowc::f32> g_cam_stick_zoom_speed2 = -4.0f;  // @gow2 005434e0
gowc::u8 b130_fade_dump(gowc::f32* out);
extern gowc::be<gowc::u32> g_00821cbc;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_pad_channels2;
extern gowc::u8 g_00822544[];
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::u32> g_0058cd98;
extern gowc::u8 g_00570588[0x364];
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_0057795c;
extern gowc::u8 g_005774f0[0x10];
extern "C++" { extern int g_eyelog_frames2;
extern int g_ptdbg2;

namespace gowc::game { gowc::f32 cam_curve_search_c12(CamCurveState2* s, gowc::f32 total, gowc::f32 a, gowc::f32 b,
    gowc::s32 n, gowc::engine::Vec4 look, gowc::engine::Vec4 back, gowc::u8 now); } }   // 0x39f718
extern "C++" { namespace gowc::game { void follow_list_point2(gowc::engine::Vec4* out, gowc::u8* list, gowc::u32 mask, gowc::u8* mode); } }   // 0x612d4
extern gowc::be<gowc::f32> g_005434ec;
extern gowc::be<gowc::u32> g_00821e50;
}

namespace gowc::engine {
void camera_construct2(void* cam, const ObjDef* def);   // 0x264594
void camera_destruct2(void* cam);                       // 0x26446c
Obj* camera_owner_anim2(const void* o);                 // 0x264228
u32 level_find_hash(u8* level, u32 hash);                // 0x2bae00
}
extern "C" gowc::u8 g_007f06e0[0xb0];

namespace gowc::render {
struct View;
void view_add_camera(View* v, engine::Camera* cam, u32 priority);     // 0x298d80
void view_remove_camera(View* v, engine::Camera* cam);                // 0x298f98
void view_set_viewport(f32 x0, f32 y0, f32 x1, f32 y1, f32 fov_scale, f32 aspect_scale, View* v);   // 0x298c1c
f32 gfx_aspect_now();                                                 // 0x2b70d4
u32 effect_find2(const char* name, engine::ObjClass* level);         // 0x278508
void mat4_mul(engine::Mat4* out, const engine::Mat4* a, const engine::Mat4* b);   // 0x2b7cc0
void mat4_inverse_rigid(engine::Mat4* out, const engine::Mat4* in);              // 0x2b86a0
struct CameraSwayFx;
engine::Vec4* view_to_camera2(engine::Vec4* out, View* v, engine::Vec4 p);      // 0x29af0c
}

namespace gowc::snd {
void sound_buses_set(s32 mask, f32 level, s32 v);   // 0x2a336c
}

namespace gowc::math {
void quat_slerp2(f32 t, f32 spins, be<f32>* out, const be<f32>* a, be<f32>* b);   // 0x2b77e0
}

namespace gowc::game {
void peg_proj_cam_c10(u8* def, u8* look, u8* mat);   // 0x122e8c
void peg_camera01_c11(u8* def, u8* look, u8* mat);   // 0x123b2c

engine::Vec4* curve_near_limits2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped);
engine::Vec4* curve_near_clamped2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped);
engine::Vec4* curve_near_range2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped);
engine::Vec4* curve_near_roll2(engine::Vec4* out, const CamCurveState2* s, f32 t0, f32 total, f32 v, f32 eps, u32 looped);
engine::Vec4* curve_near_state2(engine::Vec4* out, const CamCurveState2* s, f32 t0, f32 total, f32 v, f32 eps, u32 looped);

struct PadDesc2;
extern const PadDesc2 g_pad_desc2;                 // 0x56bf64
void follow_handle_run2(u8* handle);               // 0x61f78
void word_pair_clear(u8* p);                       // 0x56770
void camera_object_reset2();                       // 0xfee4c
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c
void camera_sway_frame2(render::CameraSwayFx* e);   // 0x10121c
void player_controls_turn2(void* set, f32 a, const u8* mat);   // 0x97548
f32 ease_hermite2(f32 t, f32 a, f32 b);            // 0x25b6d0
f32 angle_lerp_deg(f32 a, f32 b, f32 t);           // 0x5d974

namespace {
be<u32>& w32(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
be<f32>& f32at(u8* p, u32 off) { return *reinterpret_cast<be<f32>*>(p + off); }
be<s16>& h16(u8* p, u32 off) { return *reinterpret_cast<be<s16>*>(p + off); }
engine::Mat4* mat_at(u8* p, u32 off) { return reinterpret_cast<engine::Mat4*>(p + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u32 fn_addr(void (*f)(u8*)) { return static_cast<u32>(reinterpret_cast<uintptr_t>(f)); }

void set_identity(engine::Mat4* m) {
    for (int i = 0; i < 16; ++i) m->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

engine::Camera* game_cam(u8* s) { return ptr<engine::Camera>(u32(w32(s, 8))); }

void cam_local_set2(engine::Camera* c, const engine::Mat4& m) {
    c->local = m;
    const u64 stamp = u64(engine::g_xform_stamp) + 1;
    engine::g_xform_stamp = stamp;
    c->dirty = u32(c->dirty) | 1;
    c->_f0 = 0;
    c->stamp = s16(c->joint) == -1 ? stamp : 0;
}

}

// @gow2 00056444
void blend_walk2(u8* s) {
    for (u32 b = w32(s, 0xa0); b;) b = w32(p8(b), 0);
}

// @gow2 00056700
void follow_set_mode2(u8* s, u8* mode) { w32(s, 0x15c) = addr_of(mode); }

// @gow2 0005d9e8
void cam_look_reset2(u8* l) {
    w32(l, 0xc) = 0u;
    w32(l, 0) = 0u;
    w32(l, 4) = 0u;
    w32(l, 8) = 0u;
    w32(l, 0x38) = 0u;
    f32at(l, 0x10) = -90.0f;
    f32at(l, 0x20) = 200.0f;
    w32(l, 0x14) = 0u;
    w32(l, 0x1c) = 0u;
    w32(l, 0x18) = 0u;
    w32(l, 0x24) = 0u;
    w32(l, 0x30) = 0u;
    w32(l, 0x34) = 0u;
}

// @gow2 0005b000
void cam_curve_lists2(CamCurveState2* st) {
    u8* s = reinterpret_cast<u8*>(st);
    u32 n10 = 0, n2 = 0;
    for (u32 e = w32(g_005774f0, 0); e; e = w32(p8(e), 0)) {
        const u32 fl = w32(p8(e), 0x24);
        if ((fl & 0x10) && n10 <= 1) w32(s, 0xb0 + 4 * n10++) = e;
        if ((fl & 2) && n2 <= 0x1f) w32(s, 0xb8 + 4 * n2++) = e;
    }
    w32(s, 0x13c) = n2;
    w32(s, 0x138) = n10;
    for (u32 i = n10; i <= 1; i++) w32(s, 0xb0 + 4 * i) = 0u;
    for (u32 i = n2; i <= 0x1f; i++) w32(s, 0xb8 + 4 * i) = 0u;
}

// @gow2 0005da2c
void cam_mode_reset2(u8* m) {
    f32at(m, 8) = 1.0f;
    w32(m, 0) = 0u;
    w32(m, 4) = 0u;
    f32at(m, 0x14) = 0.0f;
    f32at(m, 0xc) = 0.0f;
    f32at(m, 0x10) = 0.0f;
    f32at(m, 0x18) = 0.0f;
    f32at(m, 0x24) = 0.0f;
    f32at(m, 0x1c) = 1.0f;
    f32at(m, 0x20) = 0.0f;
    f32at(m, 0x28) = 0.0f;
    f32at(m, 0x34) = 0.0f;
    f32at(m, 0x2c) = 0.0f;
    f32at(m, 0x30) = 1.0f;
    f32at(m, 0x38) = 0.0f;
    f32at(m, 0x44) = 1.0f;
    f32at(m, 0x3c) = 0.0f;
    f32at(m, 0x40) = 0.0f;
    w32(m, 0x8c) = 0u;
    f32at(m, 0x54) = -1.0f;
    f32at(m, 0x64) = 0.0f;
    f32at(m, 0x88) = 0.05f;
    w32(m, 0x48) = 0u;
    w32(m, 0x4c) = 0u;
    w32(m, 0x50) = 0u;
    m[0x58] = 0;
    w32(m, 0x5c) = 0u;
    f32at(m, 0x60) = 0.0f;
    cam_look_reset2(m + 0x90);
}

}
namespace gowc::engine { void instance_deactivate_anims2(Instance* in); }   // 0x24cc44
namespace gowc::game {

// @gow2 0005ddcc
bool cam_mode_unuse2(u8* m) {
    const s32 n = s32(u32(w32(m, 0x48))) - 1;
    w32(m, 0x48) = u32(n);
    if (n != 0) return false;
    if (m[0x58] && w32(m, 0x4c))
        engine::instance_deactivate_anims2(ptr<engine::Instance>(u32(w32(p8(w32(m, 0x4c)), 0x18))));
    return true;
}

// @gow2 00056d6c
void blend_remove2(u8* s, u8* b) {
    const u32 ba = addr_of(b);
    if (u32(w32(s, 0xa4)) == ba) w32(s, 0xa4) = u32(w32(b, 0));
    if (u32(w32(s, 0xa0)) == ba) w32(s, 0xa0) = u32(w32(b, 0));
    if (u32(w32(s, 0xa8)) == ba) w32(s, 0xa8) = u32(w32(b, 4));
    const u32 prev = w32(b, 4);
    if (prev) w32(p8(prev), 0) = u32(w32(b, 0));
    if (const u32 next = w32(b, 0)) w32(p8(next), 4) = prev;
    u8* m = p8(w32(b, 0x14));
    if (cam_mode_unuse2(m)) {
        if (u32(w32(s, 0x15c)) == addr_of(m)) w32(s, 0x15c) = 0u;
        u8* mp = p8(w32(m, 4));
        w32(mp, 0) = u32(w32(m, 0));
        u8* mn = p8(w32(m, 0));
        w32(m, 0) = 0u;
        w32(mn, 4) = addr_of(mp);
        w32(m, 4) = 0u;
        mem::pool_free(ptr<mem::Pool>(u32(w32(s, 0x90))), m);
    }
    mem::pool_free(ptr<mem::Pool>(u32(w32(s, 0x94))), b);
}

// @gow2 00056eb0
u8* cam_mode_alloc2(u8* s) {
    blend_walk2(s);
    u8* m;
    while (!(m = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(w32(s, 0x90))))))) {
        blend_remove2(s, p8(w32(s, 0xa0)));
        blend_walk2(s);
    }
    cam_mode_reset2(m);
    w32(m, 0) = addr_of(s + 0x98);
    const u32 tail = w32(s, 0x9c);
    w32(s, 0x9c) = addr_of(m);
    w32(m, 4) = tail;
    w32(p8(tail), 0) = addr_of(m);
    return m;
}

// @gow2 0005e028
void cam_mode_from_record2(u8* m, const u8* rec) {
    u8* r = const_cast<u8*>(rec);
    w32(m, 0x54) = u32(w32(r, 0x70));
    std::memcpy(m + 0x90, rec + 0x30, 0x40);
    cam_look_to_mat(mat_at(m, 8), reinterpret_cast<const CamLook*>(m + 0x90));
}

// @gow2 0005dca8 @gow2 0005dc60
void blend_init2(u8* b, u8* mode, f32 x, f32 y, f32 z) {
    w32(b, 0x14) = addr_of(mode);
    f32at(b, 0x1c) = x;
    f32at(b, 0x24) = y;
    f32at(b, 0x28) = z;
    f32at(b, 0x20) = -1.0f;
    w32(b, 4) = 0u;
    w32(b, 8) = u32(g_cam_changes2);
    w32(b, 0xc) = 0u;
    b[0x10] = 1;
    w32(b, 0x18) = 0u;
    w32(b, 0) = 0u;
}

void hero_point2(engine::Vec4* out);   // 0x8a390

// @gow2 00060974
void cam_entity_point2(engine::Vec4* out, u32 ent, u8* mode) {
    if (mode && ent == u32(g_0057795c)) {
        std::memcpy(out, mode + 0x68, 0x10);
        return;
    }
    std::memcpy(out, p8(ent) + 0x64, 0x10);
}

// @gow2 00060958
bool follow_entry_on2(u32 e) { return s32(*ptr<be<s32>>(e + 0x48)) != 0; }

// @gow2 000612d4
void follow_list_point2(engine::Vec4* out, u8* list, u32 mask, u8* mode) {
    f32 total = 0.0f;
    f32 x = 0.0f, y = 0.0f, z = 0.0f, ww = 0.0f;
    for (u32 e = *reinterpret_cast<be<u32>*>(list); e; e = *ptr<be<u32>>(e)) {
        if (!follow_entry_on2(e) || !(mask & u32(*ptr<be<u32>>(e + 0x24)))) continue;
        const f32 wt = (f32(*ptr<be<f32>>(e + 0x20)) * f32(*ptr<be<f32>>(e + 0x5c))) * f32(*ptr<be<f32>>(e + 0x60));
        engine::Vec4 p;
        cam_entity_point2(&p, e, mode);
        y = std::fmaf(wt, f32(p.y), y);
        x = std::fmaf(wt, f32(p.x), x);
        z = std::fmaf(wt, f32(p.z), z);
        ww = std::fmaf(wt, f32(p.w), ww);
        total = total + wt;
    }
    const f32 k = 1.0f / total;
    *out = engine::Vec4{x * k, y * k, z * k, ww * k};
}

// @gow2 0005b50c
f32 cam_roll_angles2(CamCurveState2* s, engine::Vec4 pos, f32* pitch, f32* yaw) {
    u8* sb = reinterpret_cast<u8*>(s);
    auto ent = [&](s32 i) { return u32(*reinterpret_cast<be<u32>*>(sb + 0xb8 + i * 4)); };
    auto ef = [](u32 e, u32 off) { return f32(*ptr<be<f32>>(e + off)); };
    auto sf = [&](u32 off) { return f32(*reinterpret_cast<be<f32>*>(sb + off)); };
    auto m = [&](u32 k) { return f32(s->inv[k]); };
    const f32 kPi = 3.14159274f, kDeg = 180.0f, kHalf = 0.5f;
    f32 yhi[0x21], xlo[0x21], xhi[0x21], ylo[0x21];
    const s32 n = s32(u32(*reinterpret_cast<be<u32>*>(sb + 0x13c)));
    for (s32 i = n - 1; i >= 0; --i) {
        const u32 e = ent(i);
        const f32 py0 = sf(0xa0), px0 = sf(0x9c), pw0 = sf(0xa8), pz0 = sf(0xa4);
        const f32 k = ef(e, 0x5c) * ef(e, 0x60);
        engine::Vec4 p;
        cam_entity_point2(&p, e, ptr<u8>(u32(s->mode)));
        const f32 dy = std::fmaf(k, f32(p.y) - py0, py0) - f32(pos.y);
        const f32 dx = std::fmaf(k, f32(p.x) - px0, px0) - f32(pos.x);
        const f32 dz = std::fmaf(k, f32(p.z) - pz0, pz0) - f32(pos.z);
        const f32 dw = std::fmaf(k, f32(p.w) - pw0, pw0) - f32(pos.w);
        const f32 vz = std::fmaf(dw, m(14), std::fmaf(dz, m(10), std::fmaf(dx, m(2), dy * m(6))));
        const f32 nvx = -std::fmaf(dw, m(12), std::fmaf(dz, m(8), std::fmaf(dx, m(0), dy * m(4))));
        const f32 vy = std::fmaf(dw, m(13), std::fmaf(dz, m(9), std::fmaf(dx, m(1), dy * m(5))));
        const f32 ax = math::atan2_xy(nvx, -vz) / kPi * kDeg;
        const f32 ay = math::atan2_xy(-vy, -vz) / -kPi * kDeg;
        const f32 r = k * (math::atan_poly(ef(e, 0x28) / vz) / -kPi * kDeg);
        ylo[i] = ay - r;
        xlo[i] = ax - r;
        xhi[i] = ax + r;
        yhi[i] = ay + r;
        if (i != 0 && *ptr<be<u32>>(e + 0x40) == *ptr<be<u32>>(ent(i - 1) + 0x40)) continue;
        const f32 y0 = *yaw;
        const f32 ya = sf(0x84) - y0, yb = sf(0x80) - y0;
        const f32 p0 = *pitch;
        const f32 pa = p0 + sf(0x7c), pb = p0 + sf(0x78);
        if (ya > xlo[i] || yb < xhi[i]) {
            if (xhi[i] - xlo[i] > sf(0x70)) *yaw = std::fmaf((ya - xlo[i]) - (xhi[i] - yb), kHalf, y0);
            else if (ya > xlo[i]) *yaw = y0 + (ya - xlo[i]);
            else *yaw = y0 - (xhi[i] - yb);
        }
        if (pa > ylo[i] || pb < yhi[i]) {
            if (yhi[i] - ylo[i] > sf(0x74)) *pitch = std::fmaf((yhi[i] - pb) - (pa - ylo[i]), kHalf, *pitch);
            else if (pa > ylo[i]) *pitch = *pitch - (pa - ylo[i]);
            else *pitch = *pitch + (yhi[i] - pb);
        }
    }
    const f32 y0 = *yaw, p0 = *pitch;
    const f32 pa = p0 + sf(0x7c), ya = sf(0x84) - y0, pb = p0 + sf(0x78), yb = sf(0x80) - y0;
    auto out = [](f32 v) { return v > 0.0f ? v : 0.0f; };
    f32 sum = 0.0f;
    for (s32 j = 0; j < n; ++j) {
        const u32 e = ent(j);
        f32 t = out(xhi[j] - yb) + out(ya - xlo[j]);
        t = out(yhi[j] - pb) + t;
        t = out(pa - ylo[j]) + t;
        t = t * f32(double(s32(u32(*ptr<be<u32>>(e + 0x40)))));
        sum = std::fmaf(t, ef(e, 0x20), sum);
    }
    return sum;
}

// @gow2 0005ba68
engine::Vec4* cam_roll_cost2(engine::Vec4* out, const CamCurveState2* cs, f32 t) {
    auto* s = const_cast<CamCurveState2*>(cs);
    s->zero = u32(s->zero) + 1;
    out->x = std::fmaf(t, f32(s->dir[0]), f32(s->pivot[0]));
    out->y = std::fmaf(t, f32(s->dir[1]), f32(s->pivot[1]));
    out->z = std::fmaf(t, f32(s->dir[2]), f32(s->pivot[2]));
    out->w = std::fmaf(t, f32(s->dir[3]), f32(s->pivot[3]));
    f32 pitch = 0.0f, yaw = 0.0f;
    const f32 roll = cam_roll_angles2(s, *out, &pitch, &yaw);
    f32 nearest = 1000000.0f;
    const u8* sb = reinterpret_cast<const u8*>(s);
    const s32 n = s32(u32(*reinterpret_cast<const be<u32>*>(sb + 0x13c)));
    for (s32 i = 0; i < n; ++i) {
        engine::Vec4 p;
        cam_entity_point2(&p, u32(*reinterpret_cast<const be<u32>*>(sb + 0xb8 + i * 4)), ptr<u8>(u32(s->mode)));
        const f32 a = (p.y - out->y) * f32(s->inv[6]);
        const f32 b = std::fmaf(p.x - out->x, f32(s->inv[2]), a);
        const f32 c = std::fmaf(p.z - out->z, f32(s->inv[10]), b);
        const f32 d = -std::fmaf(p.w - out->w, f32(s->inv[14]), c);
        if (nearest > d) nearest = d;
    }
    f32 in = f32(s->near_) - nearest;
    if (in < 0.0f) in = 0.0f;
    out->w = t + std::fmaf(in, f32(g_005434ec), roll);
    return out;
}

namespace {

const f32 kPi2 = std::bit_cast<f32>(0x40490fdbu);

f32 cosd2(f32 d) { return math::sin_cos(d / 180.0f * kPi2, 1); }
f32 elm(const engine::Mat4& m, int i) { return m.m[i]; }
V4 rowm(const engine::Mat4& m, int r) { return {elm(m, 4 * r), elm(m, 4 * r + 1), elm(m, 4 * r + 2), elm(m, 4 * r + 3)}; }
V4 negv(const V4& v) { return {-v.x, -v.y, -v.z, -v.w}; }
f32 dot_rowm(const V4& d, const engine::Mat4& m, int r) {
    return d.w * elm(m, 4 * r + 3) + (d.z * elm(m, 4 * r + 2) + (d.x * elm(m, 4 * r) + d.y * elm(m, 4 * r + 1)));
}
f32 clamp_lo_hi(f32 x, f32 lo, f32 hi) {
    if (lo >= x) return lo < hi ? lo : hi;
    return x >= hi ? hi : x;
}
const engine::Mat4& node_world2(engine::WorldNode* n) {
    if (s16(n->joint) == -1) return n->local;
    if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
    return n->world;
}
u32 curve_segment2(const engine::CameraCurve* c, f32 t) {
    const s32 n = s32(u32(c->count));
    const be<f32>* knots = c->knots.get();
    u32 i = 0;
    while (s32(i) < n - 1 && !(f32(knots[i]) >= t)) ++i;
    return i;
}
V4 curve_point2(const engine::CameraCurve* c, f32 t) {
    const f32 t2 = t * t, t3 = t * t2;
    const engine::Mat4& s = c->segments.get()[curve_segment2(c, t)];
    const f32 w = t * elm(s, 11) + (t3 * elm(s, 3) + t2 * elm(s, 7)) + elm(s, 15);
    const f32 x = t * elm(s, 8) + (t3 * elm(s, 0) + t2 * elm(s, 4)) + elm(s, 12);
    const f32 y = t * elm(s, 9) + (t3 * elm(s, 1) + t2 * elm(s, 5)) + elm(s, 13);
    const f32 z = t * elm(s, 10) + (t3 * elm(s, 2) + t2 * elm(s, 6)) + elm(s, 14);
    const f32 k = 1.0f / w;
    return {x * k, y * k, z * k, w * k};
}
f32 curve_total(const engine::CameraCurve* c) { return c->knots.get()[u32(c->count) - 1]; }

void curve_state_fill2(CamCurveState2& cs, const u8* d, f32 p_hi, f32 p_lo, f32 y_hi, f32 y_lo, u32 roll,
                       const engine::Mat4* x, u32 curve, const V4& p) {
    cs.p_hi = p_hi;
    cs.zero = 0u;
    cs.p_lo = p_lo;
    cs.y_hi = y_hi;
    cs.y_lo = y_lo;
    cs.pitch_span = p_hi - p_lo;
    cs.yaw_span = y_hi - y_lo;
    const u32 flags = *reinterpret_cast<const be<u32>*>(d + 8);
    cs.no_800000 = (flags & 0x800000) ? 0u : 1u;
    cs.no_1000000 = (flags & 0x1000000) ? 0u : 1u;
    cs.d60 = f32(*reinterpret_cast<const be<f32>*>(d + 0x60));
    cs.roll = roll;
    engine::Mat4 inv;
    render::mat4_inverse_rigid(&inv, x);
    for (int i = 0; i < 16; ++i) cs.inv[i] = inv.m[i];
    cs.curve = curve;
    cs.pivot[0] = p.x;
    cs.pivot[1] = p.y;
    cs.pivot[2] = p.z;
    cs.pivot[3] = p.w;
}

}

// @gow2 0005e17c
void cam_mode_follow2(u8* m) {
    CamLook& L = *reinterpret_cast<CamLook*>(m + 0x90);
    engine::Mat4* X = mat_at(m, 8);
    u8* d = p8(w32(p8(w32(m, 0x4c)), 0x1c)) + 0x10;
    auto prm = [d](u32 off) { return f32(f32at(d, off)); };

    f32 hd = f32(L.dist) * (cosd2(L.tyaw) * cosd2(L.tpitch));
    const f32 half = f32(f32at(m, 0xc0)) * 0.5f;
    L.roll = 0.0f;
    const u32 flags = w32(d, 8);
    const u32 roll_on = flags & 0x400000;

    const f32 cs = math::sin_cos(half, 1);
    const f32 tn = math::sin_cos(half, 0) / cs;
    const f32 tv = tn * 0.75f;
    const f32 p_hi = math::atan_poly(tv * prm(0x2c)) / kPi2 * 180.0f;
    f32 p_lo = math::atan_poly(tv * prm(0x30)) / kPi2 * 180.0f;
    const f32 y_hi = math::atan_poly(tn * prm(0x34)) / kPi2 * -180.0f;
    f32 y_lo = math::atan_poly(tn * prm(0x38)) / kPi2 * -180.0f;
    if (!(p_hi >= p_lo)) p_lo = p_hi;
    if (!(y_hi >= y_lo)) y_lo = y_hi;

    {
        const engine::Mat4& x = *X;
        const V4 dp = {f32(L.point[0]) - elm(x, 12), f32(L.point[1]) - elm(x, 13), f32(L.point[2]) - elm(x, 14),
                       f32(L.point[3]) - elm(x, 15)};
        const V4 c = {dot_rowm(dp, x, 0), dot_rowm(dp, x, 1), dot_rowm(dp, x, 2), dot_rowm(dp, x, 3)};
        L.dist = std::sqrt(c.z * c.z + (c.x * c.x + c.y * c.y));
        if (!roll_on) {
            f32 ty, tp;
            cam_dir_angles(c, ty, tp);
            L.tyaw = ty;
            L.tpitch = tp;
            const f32 p = L.tpitch, y = L.tyaw;
            if (!(p_lo <= p) || p_hi < p || y_lo > y || !(y_hi >= y)) {
                L.tpitch = clamp_lo_hi(p, p_lo, p_hi);
                L.tyaw = clamp_lo_hi(y, y_lo, y_hi);
                cam_look_to_mat(X, &L);
            }
        } else if (f32(L.tyaw) != 0.0f || f32(L.tpitch) != 0.0f) {
            L.tyaw = 0.0f;
            L.tpitch = 0.0f;
            cam_look_to_mat(X, &L);
        }
    }
    CamCurveState2& st = g_cam_curve2;
    st.mode = addr_of(m);
    for (int i = 0; i < 4; ++i) st.point[i] = f32(L.point[i]);

    const s16 pm = h16(d, 0xc);
    const u16 ym = u16(h16(d, 0xe));
    const bool any3 = pm == 3 || ym == 3;
    const bool any2 = pm == 2 || ym == 2;
    const bool any1 = pm == 1 || ym == 1;
    const bool any0 = pm == 0 || ym == 0;
    const bool limited = prm(0x28) < 180.0f || prm(0x24) < 90.0f;

    const f32 hd2 = f32(L.dist) * (cosd2(L.tyaw) * cosd2(L.tpitch));
    const V4 r1 = rowm(*X, 1), r2 = rowm(*X, 2), r3 = rowm(*X, 3);
    const V4 P = {r3.x - hd2 * r2.x, r3.y - hd2 * r2.y, r3.z - hd2 * r2.z, r3.w - hd2 * r2.w};
    const engine::Mat4& Vw = node_world2(reinterpret_cast<engine::WorldNode*>(p8(w32(m, 0x4c))));
    const bool reset = p8(u32(g_follow_vols2.state))[0] != 0;
    f32 yaw_b = 0.0f, pitch_b = 0.0f;
    if (any1 || limited || reset) cam_dir_angles_up(negv(rowm(Vw, 2)), rowm(Vw, 1), yaw_b, pitch_b);

    V4 T = rowm(Vw, 3);
    const u32 curve_addr = w32(m, 0x50);
    if (curve_addr && any3) {
        const auto* curve = ptr<engine::CameraCurve>(curve_addr);
        f32 v = f32at(m, 0x88);
        const f32 t0 = f32at(m, 0x54);
        if (!(v >= 0.0005f) && v > -0.0005f) v = v < 0.0f ? -0.0005f : 0.0005f;
        const f32 total = curve_total(curve);
        const f32 lim = total / (f32(s32(u32(curve->count))) * 4.0f);
        if (!(v > -lim)) v = -lim;
        if (!(v < lim)) v = lim;
        engine::Vec4 out;
        if (flags & 0x1800000) {
            curve_state_fill2(st, d, p_hi, p_lo, y_hi, y_lo, roll_on, X, curve_addr, P);
            st.hd = hd;
            cam_curve_lists2(&st);
            const auto* c2 = ptr<engine::CameraCurve>(w32(m, 0x50));
            const u32 looped = u32(c2->_04) & 1;
            if (!looped) {
                const f32 s = v + t0;
                if (s < 0.0f || !(curve_total(c2) >= s)) v = v < 0.0f ? 0.5f : f32(-s32(v > 0.0f)) * 0.5f;
            }
            curve_near_state2(&out, &st, t0, curve_total(c2), v, 0.0015f, looped);
        } else {
            CurveArgs2 a;
            for (int i = 0; i < 4; ++i) a.pivot[i] = (&P.x)[i];
            a.curve = curve_addr;
            a.near_ = prm(0x18) * 16.0f;
            a.far_ = prm(0x14) * 16.0f;
            const u32 looped = u32(curve->_04) & 1;
            if (!limited) {
                curve_near_range2(&out, &a, t0, total, v, 0.0015f, looped);
            } else {
                const u32 f = w32(d, 8);
                a.pitch_lo = pitch_b - prm(0x24);
                a.pitch_hi = pitch_b + prm(0x24);
                a.yaw_lo = yaw_b - prm(0x28);
                a.yaw_hi = yaw_b + prm(0x28);
                a.tangent = f & 0x400;
                if (f & 0x200)
                    curve_near_limits2(&out, &a, t0, total, v, 0.0015f, looped);
                else
                    curve_near_clamped2(&out, &a, t0, total, v, 0.0015f, looped);
            }
        }
        const f32 found = out.w;
        const auto* c = ptr<engine::CameraCurve>(w32(m, 0x50));
        const f32 tot = curve_total(c);
        const bool looped = u32(c->_04) & 1;
        f32 t;
        if (const u32 hold = w32(m, 0x8c)) {
            t = found;
            w32(m, 0x8c) = hold - 1;
        } else {
            f32 delta = found - t0;
            if (looped) {
                const f32 ad = std::fabs(delta);
                if (!(tot * 0.5f >= ad)) delta = delta <= 0.0f ? tot - ad : ad - tot;
                t = delta * (1.0f - prm(0x3c)) + t0;
                if (t < 0.0f) t += tot;
                if (t > tot) t -= tot;
            } else {
                t = delta * (1.0f - prm(0x3c)) + t0;
            }
        }
        const f32 step = found - t;
        f32at(m, 0x88) = step;
        if (looped) {
            const f32 as = std::fabs(step);
            if (!(tot * 0.5f >= as)) f32at(m, 0x88) = step <= 0.0f ? tot - as : as - tot;
        }
        f32at(m, 0x54) = t;
        T = curve_point2(c, t);
    }

    const f32 follow = prm(0x10);
    const V4 D = {P.x - T.x, P.y - T.y, P.z - T.z, P.w - T.w};
    const V4 Dn = follow < 0.0f ? negv(D) : D;
    f32 yaw_a = 0.0f, pitch_a = 0.0f, yaw_c = 0.0f, pitch_c = 0.0f;
    if (any2 || any3) cam_dir_angles_up(Dn, r1, yaw_a, pitch_a);
    if (any0) {
        if (!reset) {
            cam_dir_angles_up({P.x - r3.x, P.y - r3.y, P.z - r3.z, P.w - r3.w}, r1, yaw_c, pitch_c);
        } else {
            yaw_c = yaw_b;
            pitch_c = pitch_b;
        }
    }
    if (pm == 1)
        L.pitch = pitch_b;
    else if (pm == 0)
        L.pitch = pitch_c;
    else if (pm == 2 || pm == 3)
        L.pitch = pitch_a;
    const s16 ys = s16(ym);
    if (ys == 1)
        L.yaw = yaw_b;
    else if (ys == 0)
        L.yaw = yaw_c;
    else if (ys == 2 || ys == 3)
        L.yaw = yaw_a;
    if (static const bool el = std::getenv("GOWC_RAILLOG") != nullptr; el && ys == 3) {
        static u32 n = 0;
        if (++n % 20 == 0)
            std::fprintf(stderr, "[rail] t %.3f step %.4f T %.1f %.1f %.1f P %.1f %.1f %.1f cam %.1f %.1f %.1f yaw a %.1f b %.1f pitch a %.1f b %.1f\n",
                         f32(f32at(m, 0x54)), f32(f32at(m, 0x88)), T.x, T.y, T.z, P.x, P.y, P.z, r3.x, r3.y, r3.z, yaw_a, yaw_b, pitch_a, pitch_b);
    }

    const bool pfree = pm == 0 || pm == 4;
    const bool yfree = ys == 0 || ys == 4;
    if (pfree || yfree) {
        f32 dp = 0.0f, dz = 0.0f, dy = 0.0f;
        u8* fs = p8(u32(g_follow_vols2.state));
        const u16 held = u16(h16(fs, 2));
        const s16 input = h16(fs, 4);
        if (held == 0 && input != 3) {
            const f32 frames = f32(g_0056baec) * 60.0f;
            const f32 sx = *reinterpret_cast<be<f32>*>(g_00822544 + 0x70);
            const f32 sy = *reinterpret_cast<be<f32>*>(g_00822544 + 0x74);
            if (pfree) {
                if (input == 0) {
                    dz = frames * (sy * f32(g_cam_stick_zoom_speed2));
                } else if (input == 2) {
                    dz = frames * (sy * f32(g_cam_stick_zoom_speed2));
                    dp = frames * (sy * f32(g_cam_stick_pitch_speed2));
                } else if (input == 1) {
                    dp = frames * (-sy * f32(g_cam_stick_pitch_speed2));
                }
            } else {
                dz = frames * (sy * f32(g_cam_stick_zoom_speed2));
            }
            if (yfree) dy = frames * (sx * f32(g_cam_stick_yaw_speed2));
        }
        f32 p = dp + f32(L.pitch);
        if (!(p > -90.0f))
            p = -90.0f;
        else if (!(p < 90.0f))
            p = 90.0f;
        hd = hd + dz;
        L.pitch = p;
        L.yaw = dy + f32(L.yaw);
    }

    const f32 ex = T.x - P.x, ey = T.y - P.y, ez = T.z - P.z;
    const f32 len = std::sqrt(ez * ez + (ex * ex + ey * ey));
    f32 dist = hd;
    if (roll_on) {
        curve_state_fill2(st, d, p_hi, p_lo, y_hi, y_lo, roll_on, X, w32(m, 0x50), P);
        cam_curve_lists2(&st);
        st.zero = 0u;
        st.dir[0] = ex / len;
        st.dir[2] = ez / len;
        st.dir[3] = (T.w - P.w) / len;
        st.dir[1] = ey / len;
        st.near_ = prm(0x18) * 16.0f;
        engine::Vec4 out;
        curve_near_roll2(&out, &st, hd, len, 0.5f, 0.01f, 0);
        dist = out.w;
    } else if (any2) {
        f32 keep = len * (1.0f - follow);
        if (!any3) {
            const f32 mx = prm(0x14) * 16.0f;
            if (!(keep < mx)) keep = mx;
            const f32 mn = prm(0x18) * 16.0f;
            if (!(keep > mn)) keep = mn;
        }
        dist = len - keep;
    } else if (any3) {
        dist = len - len * (1.0f - follow);
    }
    if (prm(0x10) < 0.0f) {
        const f32 lo = prm(0x1c) * -16.0f;
        if (!(dist > lo)) dist = lo;
        const f32 hi = prm(0x20) * -16.0f;
        if (!(dist < hi)) dist = hi;
    } else {
        const f32 mx = prm(0x1c) * 16.0f;
        if (!(dist < mx)) dist = mx;
        const f32 mn = prm(0x20) * 16.0f;
        if (!(dist > mn)) dist = mn;
    }
    dist = std::fabs(dist);

    if (!limited) {
        L.dist = dist / (cosd2(L.tpitch) * cosd2(L.tyaw));
    } else if (!(w32(m, 0x50) && any3 && (u32(w32(d, 8)) & 0x400))) {
        L.dist = dist;
        engine::Mat4 tmp;
        cam_look_to_mat(&tmp, &L);
        const f32 lo = pitch_b - prm(0x24), hi = pitch_b + prm(0x24);
        f32 pc = L.pitch;
        const V4 keep = rowm(tmp, 3);
        if (!(lo < pc)) pc = lo;
        if (!(pc < hi)) pc = hi;
        const f32 yc = cam_angle_clamp(L.yaw, yaw_b - prm(0x28), yaw_b + prm(0x28));
        engine::mat_from_angles(pc / 180.0f * kPi2, yc / 180.0f * kPi2, 0.0f, &tmp);
        tmp.m[12] = keep.x;
        tmp.m[13] = keep.y;
        tmp.m[14] = keep.z;
        tmp.m[15] = keep.w;
        cam_look_from_mat(&tmp, &L);
    } else {
        L.dist = dist;
        const auto* curve = ptr<engine::CameraCurve>(w32(m, 0x50));
        const f32 t = f32at(m, 0x54);
        const f32 t2 = t + t;
        const f32 t3 = t * (t * 3.0f);
        const engine::Mat4& S = curve->segments.get()[curve_segment2(curve, t)];
        const f32 zero = 0.0f;
        const f32 gx = elm(S, 12) * zero + ((t3 * elm(S, 0) + t2 * elm(S, 4)) + elm(S, 8));
        const f32 gy = elm(S, 13) * zero + ((t3 * elm(S, 1) + t2 * elm(S, 5)) + elm(S, 9));
        const f32 gz = elm(S, 14) * zero + ((t3 * elm(S, 2) + t2 * elm(S, 6)) + elm(S, 10));
        const f32 gw = elm(S, 15) * zero + ((t3 * elm(S, 3) + t2 * elm(S, 7)) + elm(S, 11));
        engine::Mat4 tmp;
        cam_look_to_mat(&tmp, &L);
        f32 nx = gx, ny = gy, nz = gz;
        if (const f32 l = std::sqrt(gz * gz + (gx * gx + gy * gy)); l != zero) {
            const f32 k = 1.0f / l;
            nz = gz * k;
            nx = gx * k;
            ny = gy * k;
        }
        f32 sx = gz - gy * zero, sy = gx * zero - gz * zero, sz = gy * zero - gx;
        if (const f32 l = std::sqrt(sz * sz + (sx * sx + sy * sy)); l != zero) {
            const f32 k = 1.0f / l;
            sz = sz * k;
            sx = sx * k;
            sy = sy * k;
        }
        f32 uy = sx * nz - sz * nx, ux = sz * ny - sy * nz, uz = sy * nx - sx * ny;
        if (const f32 l = std::sqrt(uz * uz + (ux * ux + uy * uy)); l != zero) {
            const f32 k = 1.0f / l;
            uz = uz * k;
            ux = ux * k;
            uy = uy * k;
        }
        const f32 fx = -elm(tmp, 8), fy = -elm(tmp, 9), fz = -elm(tmp, 10), fw = -elm(tmp, 11);
        const V4 a = {(fz * sz + (fx * sx + fy * sy)) + fw * zero, fw * zero + (fz * uz + (fx * ux + fy * uy)),
                      gw * fw + (fz * nz + (fx * nx + fy * ny)), fw + (fz * zero + (fx * zero + fy * zero))};
        f32 yaw_s, pitch_s;
        cam_dir_angles(a, yaw_s, pitch_s);
        const f32 lo = pitch_b - prm(0x24), hi = pitch_b + prm(0x24);
        f32 pc = pitch_s;
        if (!(lo < pc)) pc = lo;
        if (!(pc < hi)) pc = hi;
        const f32 yc = cam_angle_clamp(yaw_s, yaw_b - prm(0x28), yaw_b + prm(0x28));
        V4 dir;
        cam_angles_dir(yc, pc, &dir);
        const f32 bx = -dir.x, by = -dir.y, bz = -dir.z, bw = -dir.w;
        const f32 wx = (bz * nx + (bx * sx + by * ux)) + bw * zero;
        const f32 wy = bw * zero + (bz * ny + (bx * sy + by * uy));
        const f32 wz = bw * zero + (bz * nz + (bx * sz + by * uz));
        const f32 ww = bw + (gw * bz + (bx * zero + by * zero));
        f32 r0x = wz - wy * zero, r0y = wx * zero - wz * zero, r0z = wy * zero - wx;
        if (const f32 l = std::sqrt(r0z * r0z + (r0x * r0x + r0y * r0y)); l != zero) {
            const f32 k = 1.0f / l;
            r0z = r0z * k;
            r0x = r0x * k;
            r0y = r0y * k;
        }
        tmp.m[8] = wx;
        tmp.m[9] = wy;
        tmp.m[10] = wz;
        tmp.m[11] = ww;
        tmp.m[0] = r0x;
        tmp.m[1] = r0y;
        tmp.m[2] = r0z;
        tmp.m[3] = 0.0f;
        tmp.m[4] = r0z * wy - r0y * wz;
        tmp.m[5] = r0x * wz - r0z * wx;
        tmp.m[6] = r0y * wx - r0x * wy;
        tmp.m[7] = 0.0f;
        cam_look_from_mat(&tmp, &L);
    }
    cam_look_to_mat(X, &L);
    if (!roll_on) return;

    engine::Mat4 inv;
    render::mat4_inverse_rigid(&inv, X);
    for (int i = 0; i < 16; ++i) st.inv[i] = inv.m[i];
    f32 rp = 0.0f, ry = 0.0f;
    cam_roll_angles2(&st, engine::Vec4{elm(*X, 12), elm(*X, 13), elm(*X, 14), elm(*X, 15)}, &rp, &ry);
    engine::Mat4 r;
    cam_mat_from_angles(rp, -ry, 0.0f, &r);
    engine::Mat4 out;
    render::mat4_mul(&out, &r, X);
    *X = out;
    cam_look_from_mat(X, &L);
    L.roll = 0.0f;
    cam_look_to_mat(X, &L);
}

// @gow2 0005dad0
void cam_point_height2(engine::Vec4* out, u8* m, engine::Vec4 p, engine::Vec4 kept, u32 flags) {
    u8* c = p8(w32(p8(u32(g_00577968)), 4));
    const u32 cf = w32(c, 0x168);
    const f32 py = p.y;
    auto drop_to_hold = [&]() {
        f32 d = py - f32(f32at(m, 0x64));
        if (d < 0.0f) d = 0.0f;
        f32at(m, 0x60) = d;
        return d;
    };
    f32 drop = 0.0f;
    bool held = false;
    if ((cf & 0x104c) && !(cf & 0x40)) {
        if (flags & 0x800) held = true;
        else if ((flags & 0x4000) && (u32(w32(c, 0x16c)) & 0x01000000u)) held = true;
    }
    if (held) {
        s32 st = s32(u32(w32(m, 0x5c)));
        if (st == 0) {
            f32at(m, 0x64) = f32(kept.y);
            w32(m, 0x5c) = 1u;
            st = 1;
        }
        if (st == 1) {
            if ((u32(w32(c, 0x16c)) & 0x01000000u) && !(flags & 0x4000)) {
                f32at(m, 0x64) = f32(kept.y);
                w32(m, 0x5c) = 2u;
                st = 2;
            } else {
                drop = drop_to_hold();
            }
        }
        if (st == 2) {
            drop = f32(f32at(m, 0x60)) * engine::pc_decay2(0.95f);
            f32at(m, 0x60) = drop;
        } else if (st != 1) {
            drop = f32at(m, 0x60);
        }
    } else if (u32(w32(m, 0x5c)) != 0) {
        drop = drop_to_hold();
        w32(m, 0x5c) = 0u;
    } else {
        drop = f32(f32at(m, 0x60)) * engine::pc_decay2(0.9f);
        f32at(m, 0x60) = drop;
    }
    out->w = f32(p.w);
    out->z = f32(p.z);
    out->x = f32(p.x);
    out->y = py - drop;
}

// @gow2 0005fd60
void cam_mode_frame2(u8* m) {
    u8* d = p8(w32(m, 0x4c));
    if (!d) return;
    u8* d10 = p8(w32(d, 0x1c)) + 0x10;
    const u32 flags = w32(d10, 8);
    if (g_00577968) {
        engine::Vec4 q;
        cam_entity_point2(&q, g_0057795c, nullptr);
        engine::Vec4 r;
        cam_point_height2(&r, m, q, *reinterpret_cast<engine::Vec4*>(m + 0x78), u32(w32(d10, 8)));
        std::memcpy(m + 0x68, &r, 0x10);
        std::memcpy(m + 0x78, &q, 0x10);
        d = p8(w32(m, 0x4c));
    }
    if (!(flags & 0x100) && (flags & 0x40000)) {
        auto* node = reinterpret_cast<engine::WorldNode*>(d);
        const engine::Mat4* wm = &node->local;
        if (s16(node->joint) != -1) {
            if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            wm = &node->world;
        }
        const f32 oy = f32(f32at(d10, 0x58)) * 16.0f;
        const f32 ox = f32(f32at(d10, 0x54)) * 16.0f;
        const f32 oz = f32(f32at(d10, 0x5c)) * 16.0f;
        for (int c = 0; c < 4; ++c) {
            const f32 v = std::fmaf(oz, wm->m[8 + c], std::fmaf(ox, wm->m[c], oy * wm->m[4 + c]));
            f32at(m, 0x90 + 4 * c) = v + f32(wm->m[12 + c]);
        }
    } else if (u32(w32(p8(w32(d, 0x1c)), 0x18)) & 0x10000) {
        engine::Vec4 t;
        follow_list_point2(&t, g_005774f0, 1, m);
        std::memcpy(m + 0x90, &t, 0x10);
    } else if (g_00577968) {
        engine::Vec4 t;
        cam_entity_point2(&t, g_0057795c, m);
        std::memcpy(m + 0x90, &t, 0x10);
    }
    d = p8(w32(m, 0x4c));
    u8* rec = p8(w32(d, 0x1c));
    f32at(m, 0xc0) = f32(f32at(d, 0xf8));
    const char* name = reinterpret_cast<const char*>(rec + 0x78);
    if (sdk::stricmp(name, "PegCamera01") == 0) {
        peg_camera01_c11(d, m + 0x90, m + 8);
    } else if (sdk::stricmp(name, "PegProjCam") == 0) {
        peg_proj_cam_c10(d, m + 0x90, m + 8);
    } else if (u32(w32(rec, 0x18)) & 0x100) {
        cam_mode_follow2(m);
    } else {
        auto* node = reinterpret_cast<engine::WorldNode*>(d);
        const engine::Mat4* wm = &node->local;
        if (s16(node->joint) != -1) {
            if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            wm = &node->world;
        }
        *mat_at(m, 8) = *wm;
        cam_look_from_mat(mat_at(m, 8), reinterpret_cast<CamLook*>(m + 0x90));
    }
    u8* r10 = p8(w32(p8(w32(m, 0x4c)), 0x1c)) + 0x10;
    const u32 f2 = w32(r10, 8);
    const f32 k = (f2 & 0x100000) ? f32(f32at(r10, 0x40)) : f32(f32at(p8(g_00821e50), 0x24));
    const f32 dy = f32(f32at(m, 0x3c)) - f32(f32at(m, 0x94));
    const f32 dx = f32(f32at(m, 0x38)) - f32(f32at(m, 0x90));
    const f32 dz = f32(f32at(m, 0x40)) - f32(f32at(m, 0x98));
    f32 v = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))) * (1.0f - k) * 0.0625f;
    if (!(f2 & 0x80000)) {
        const f32 cap = f32at(p8(g_00821e50), 0x20);
        if (!(v < cap)) v = cap;
    }
    f32at(m, 0xc8) = v;
}

namespace {

V4 curve_point_fma2(const engine::CameraCurve* c, f32 t) {
    const engine::Mat4& s = c->segments.get()[curve_segment2(c, t)];
    const f32 t2 = t * t, t3 = t * t2;
    const f32 w = std::fmaf(t, elm(s, 11), std::fmaf(t3, elm(s, 3), t2 * elm(s, 7))) + elm(s, 15);
    const f32 x = std::fmaf(t, elm(s, 8), std::fmaf(t3, elm(s, 0), t2 * elm(s, 4))) + elm(s, 12);
    const f32 y = std::fmaf(t, elm(s, 9), std::fmaf(t3, elm(s, 1), t2 * elm(s, 5))) + elm(s, 13);
    const f32 z = std::fmaf(t, elm(s, 10), std::fmaf(t3, elm(s, 2), t2 * elm(s, 6))) + elm(s, 14);
    const f32 k = 1.0f / w;
    return {x * k, y * k, z * k, w * k};
}

f32 curve_range_cost2(const CurveArgs2* a, f32 d) {
    if (d < f32(a->near_)) return f32(a->near_) - d;
    const f32 r = d - f32(a->far_);
    return r >= 0.0f ? r : 0.0f;
}

void norm3(f32& x, f32& y, f32& z) {
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        x *= k;
        y *= k;
        z *= k;
    }
}

}

// @gow2 0005c2f8
engine::Vec4* curve_cost_range2(engine::Vec4* out, const CurveArgs2* a, f32 t) {
    const V4 p = curve_point_fma2(ptr<engine::CameraCurve>(u32(a->curve)), t);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    out->w = p.w;
    const f32 dy = f32(a->pivot[1]) - p.y, dx = f32(a->pivot[0]) - p.x, dz = f32(a->pivot[2]) - p.z;
    out->w = curve_range_cost2(a, std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))));
    return out;
}

// @gow2 0005c4ac
engine::Vec4* curve_cost_limits2(engine::Vec4* out, const CurveArgs2* a, f32 t) {
    const auto* c = ptr<engine::CameraCurve>(u32(a->curve));
    f32 tx = 0.0f, ty = 0.0f, tz = 1.0f, tw = 0.0f;
    if (u32(a->tangent)) {
        const engine::Mat4& s = c->segments.get()[curve_segment2(c, t)];
        const f32 t2x = t + t, t23 = t * (t * 3.0f);
        tw = std::fmaf(elm(s, 15), 0.0f, std::fmaf(t23, elm(s, 3), t2x * elm(s, 7)) + elm(s, 11));
        tx = std::fmaf(elm(s, 12), 0.0f, std::fmaf(t23, elm(s, 0), t2x * elm(s, 4)) + elm(s, 8));
        ty = std::fmaf(elm(s, 13), 0.0f, std::fmaf(t23, elm(s, 1), t2x * elm(s, 5)) + elm(s, 9));
        tz = std::fmaf(elm(s, 14), 0.0f, std::fmaf(t23, elm(s, 2), t2x * elm(s, 6)) + elm(s, 10));
    }
    const V4 p = curve_point_fma2(c, t);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    out->w = p.w;
    const f32 dy = f32(a->pivot[1]) - p.y, dx = f32(a->pivot[0]) - p.x, dz = f32(a->pivot[2]) - p.z;
    const f32 dw = f32(a->pivot[3]) - p.w;
    const f32 range = curve_range_cost2(a, std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy))));
    f32 nx = tx, ny = ty, nz = tz;
    norm3(nx, ny, nz);
    f32 sx = tz - ty * 0.0f, sy = std::fmaf(tx, 0.0f, -(tz * 0.0f)), sz = ty * 0.0f - tx;
    norm3(sx, sy, sz);
    f32 ux = std::fmaf(sz, ny, -(sy * nz)), uy = std::fmaf(sx, nz, -(sz * nx)), uz = std::fmaf(sy, nx, -(sx * ny));
    norm3(ux, uy, uz);
    const f32 along = std::fmaf(tw, dw, std::fmaf(dz, nz, std::fmaf(dx, nx, dy * ny)));
    const f32 side = std::fmaf(dz, sz, std::fmaf(dx, sx, dy * sy)) + dw * 0.0f;
    const f32 up = dw * 0.0f + std::fmaf(dz, uz, std::fmaf(dx, ux, dy * uy));
    const f32 pitch = math::atan2_xy(up, std::sqrt(std::fmaf(side, side, along * along))) / kPi2 * 180.0f;
    const f32 yaw = math::atan2_xy(-side, -along) / kPi2 * 180.0f;
    const f32 ey = cam_angle_excess(yaw, a->yaw_lo, a->yaw_hi);
    f32 ep;
    if (pitch < f32(a->pitch_lo)) {
        ep = f32(a->pitch_lo) - pitch;
    } else {
        ep = pitch - f32(a->pitch_hi);
        if (!(ep > 0.0f)) ep = 0.0f;
    }
    const f32 s = (ep + ey) * 100.0f;
    out->w = range > s ? range : s;
    return out;
}

// @gow2 0005c9b8
engine::Vec4* curve_cost_clamped2(engine::Vec4* out, const CurveArgs2* a, f32 t) {
    const auto* c = ptr<engine::CameraCurve>(u32(a->curve));
    f32 tx = 0.0f, ty = 0.0f, tz = 1.0f, tw = 0.0f;
    if (u32(a->tangent)) {
        const engine::Mat4& s = c->segments.get()[curve_segment2(c, t)];
        const f32 t2x = t + t, t23 = t * (t * 3.0f);
        tw = std::fmaf(elm(s, 15), 0.0f, std::fmaf(t23, elm(s, 3), t2x * elm(s, 7)) + elm(s, 11));
        tx = std::fmaf(elm(s, 12), 0.0f, std::fmaf(t23, elm(s, 0), t2x * elm(s, 4)) + elm(s, 8));
        ty = std::fmaf(elm(s, 13), 0.0f, std::fmaf(t23, elm(s, 1), t2x * elm(s, 5)) + elm(s, 9));
        tz = std::fmaf(elm(s, 14), 0.0f, std::fmaf(t23, elm(s, 2), t2x * elm(s, 6)) + elm(s, 10));
    }
    const V4 p = curve_point_fma2(c, t);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    out->w = p.w;
    const f32 dy = f32(a->pivot[1]) - p.y, dx = f32(a->pivot[0]) - p.x, dz = f32(a->pivot[2]) - p.z;
    const f32 dw = f32(a->pivot[3]) - p.w;
    f32 nx = tx, ny = ty, nz = tz;
    norm3(nx, ny, nz);
    f32 sx = tz - ty * 0.0f, sy = std::fmaf(tx, 0.0f, -(tz * 0.0f)), sz = ty * 0.0f - tx;
    norm3(sx, sy, sz);
    f32 ux = std::fmaf(sz, ny, -(sy * nz)), uy = std::fmaf(sx, nz, -(sz * nx)), uz = std::fmaf(sy, nx, -(sx * ny));
    norm3(ux, uy, uz);
    const f32 along = std::fmaf(tw, dw, std::fmaf(dz, nz, std::fmaf(dx, nx, dy * ny)));
    const f32 side = std::fmaf(dz, sz, std::fmaf(dx, sx, dy * sy)) + dw * 0.0f;
    const f32 up = dw * 0.0f + std::fmaf(dz, uz, std::fmaf(dx, ux, dy * uy));
    f32 pitch = math::atan2_xy(up, std::sqrt(std::fmaf(side, side, along * along))) / kPi2 * 180.0f;
    const f32 yaw = math::atan2_xy(-side, -along) / kPi2 * 180.0f;
    if (!(pitch > f32(a->pitch_lo))) pitch = f32(a->pitch_lo);
    if (!(pitch < f32(a->pitch_hi))) pitch = f32(a->pitch_hi);
    V4 dir;
    cam_angles_dir(cam_angle_clamp(yaw, a->yaw_lo, a->yaw_hi), pitch, &dir);
    const f32 wx = std::fmaf(nx, dir.z, std::fmaf(sx, dir.x, ux * dir.y)) + dir.w * 0.0f;
    const f32 wy = std::fmaf(ny, dir.z, std::fmaf(sy, dir.x, uy * dir.y)) + dir.w * 0.0f;
    const f32 wz = std::fmaf(nz, dir.z, std::fmaf(sz, dir.x, uz * dir.y)) + dir.w * 0.0f;
    const f32 proj = std::fmaf(dz, wz, std::fmaf(dx, wx, dy * wy));
    out->w = curve_range_cost2(a, proj);
    return out;
}

// @gow2 0005cf8c
engine::Vec4* curve_camera_at2(engine::Vec4* out, CurveArgs2* a, f32 t, f32 yaw, f32 pitch, engine::Vec4 look) {
    const V4 p = curve_point_fma2(ptr<engine::CameraCurve>(u32(a->curve)), t);
    const f32 ry = yaw / 180.0f * kPi2;
    const f32 rp = pitch / 180.0f * kPi2;
    const f32 dy = look.y - p.y, dx = look.x - p.x, dz = look.z - p.z;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    const f32 dist = len * (math::sin_cos(ry, 1) * math::sin_cos(rp, 1));
    f32 nx = dx, ny = dy, nz = dz;
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        nz = dz * k;
        ny = dy * k;
        nx = dx * k;
    }
    f32 sx = dz - dy * 0.0f, sy = std::fmaf(dx, 0.0f, -(dz * 0.0f)), sz = dy * 0.0f - dx;
    norm3(sx, sy, sz);
    f32 ux = std::fmaf(sz, ny, -(sy * nz)), uy = std::fmaf(nz, sx, -(sz * nx)), uz = std::fmaf(sy, nx, -(sx * ny));
    norm3(ux, uy, uz);
    engine::Mat4 frame;
    const f32 fr[16] = {sx, sy, sz, 0.0f, ux, uy, uz, 0.0f, nx, ny, nz, look.w - p.w, 0.0f, 0.0f, 0.0f, 1.0f};
    for (int i = 0; i < 16; ++i) frame.m[i] = fr[i];
    engine::Mat4 r;
    engine::mat_from_angles(rp, ry, 0.0f, &r);
    engine::Mat4 rt;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) rt.m[4 * i + j] = r.m[4 * j + i];
    engine::Mat4 m;
    render::mat4_mul(&m, &rt, &frame);
    a->pivot[0] = std::fmaf(dist, elm(m, 8), p.x);
    a->pivot[1] = std::fmaf(dist, elm(m, 9), p.y);
    a->pivot[2] = std::fmaf(dist, elm(m, 10), p.z);
    a->pivot[3] = std::fmaf(dist, elm(m, 11), p.w);
    out->x = a->pivot[0];
    out->y = a->pivot[1];
    out->z = a->pivot[2];
    out->w = a->pivot[3];
    return out;
}

// @gow2 0005b14c
void cam_curve_view2(engine::Vec4* out, CamCurveState2* s, f32 t, f32 yaw, f32 pitch, engine::Vec4 look) {
    curve_camera_at2(out, reinterpret_cast<CurveArgs2*>(s), t, yaw, pitch, look);
    const V4 p = curve_point_fma2(ptr<engine::CameraCurve>(u32(s->curve)), t);
    const f32 cw = out->w;
    f32 nx = p.x - out->x, ny = p.y - out->y, nz = p.z - out->z;
    norm3(nx, ny, nz);
    f32 sx = nz - ny * 0.0f, sy = std::fmaf(nx, 0.0f, -(nz * 0.0f)), sz = ny * 0.0f - nx;
    norm3(sx, sy, sz);
    f32 ux = std::fmaf(sz, ny, -(nz * sy)), uy = std::fmaf(nz, sx, -(sz * nx)), uz = std::fmaf(sy, nx, -(sx * ny));
    norm3(ux, uy, uz);
    const f32 fr[16] = {sx, sy, sz, 0.0f, ux, uy, uz, 0.0f, nx, ny, nz, p.w - cw, p.x, p.y, p.z, p.w};
    engine::Mat4 m, inv;
    for (int i = 0; i < 16; ++i) m.m[i] = fr[i];
    render::mat4_inverse_rigid(&inv, &m);
    for (int i = 0; i < 16; ++i) s->inv[i] = f32(inv.m[i]);
}

// @gow2 0005bc4c
engine::Vec4* cam_curve_state_cost2(engine::Vec4* out, const CamCurveState2* cs, f32 t) {
    auto* s = const_cast<CamCurveState2*>(cs);
    const be<f32>* k = &g_005434ec;
    auto kf = [&](int i) { return f32(k[i]); };
    auto gf = [](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(&g_cam_curve2) + off)); };
    s->zero = u32(s->zero) + 1;
    const engine::Vec4 look{f32(s->point[0]), f32(s->point[1]), f32(s->point[2]), f32(s->point[3])};
    engine::Vec4 cam;
    cam_curve_view2(&cam, s, t, 0.0f, 0.0f, look);
    s->pivot[0] = cam.x;
    s->pivot[1] = cam.y;
    s->pivot[2] = cam.z;
    s->pivot[3] = cam.w;
    const V4 p = curve_point_fma2(ptr<engine::CameraCurve>(u32(s->curve)), t);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
    out->w = p.w;
    const u8* sb = reinterpret_cast<const u8*>(s);
    const u32 e0 = u32(*reinterpret_cast<const be<u32>*>(sb + 0xb0));
    const u32 e1 = u32(*reinterpret_cast<const be<u32>*>(sb + 0xb4));
    auto iv = [&](int i) { return f32(s->inv[i]); };
    auto side = [&](f32 dx, f32 dy, f32 dz, f32 dw) {
        return -std::fmaf(dw, iv(12), std::fmaf(dz, iv(8), std::fmaf(dx, iv(0), dy * iv(4))));
    };
    auto depth = [&](f32 dx, f32 dy, f32 dz, f32 dw) {
        return -std::fmaf(dw, iv(14), std::fmaf(dz, iv(10), std::fmaf(dx, iv(2), dy * iv(6))));
    };
    f32 cost = 0.0f;
    if (e0 && e1) {
        u8* mode = ptr<u8>(u32(s->mode));
        engine::Vec4 a, b;
        cam_entity_point2(&a, e0, mode);
        cam_entity_point2(&b, e1, mode);
        const f32 ra = f32(*ptr<be<f32>>(e0 + 0x28)), rb = f32(*ptr<be<f32>>(e1 + 0x28));
        f32 base = 0.0f;
        const f32 d60 = f32(s->d60);
        if (d60 != 0.0f && !(u32(s->no_800000) && u32(s->no_1000000))) {
            const f32 dy = a.y - b.y, dx = a.x - b.x, dz = a.z - b.z, dw = a.w - b.w;
            const f32 ang = std::fabs(math::atan2_xy(side(dx, dy, dz, dw), depth(dx, dy, dz, dw))) / kPi2 * 180.0f;
            f32 ahead = d60 - ang;
            if (!(ahead > 0.0f)) ahead = 0.0f;
            f32 back = d60 - (180.0f - ang);
            if (!(back > 0.0f)) back = 0.0f;
            if (u32(s->no_1000000)) ahead = 0.0f;
            if (u32(s->no_800000)) back = 0.0f;
            base = (ahead + back) * kf(1);
        }
        const f32 ady = a.y - p.y, adx = a.x - p.x, adz = a.z - p.z, adw = a.w - p.w;
        const f32 da = depth(adx, ady, adz, adw);
        const f32 ya = math::atan2_xy(side(adx, ady, adz, adw), da) / -kPi2 * 180.0f;
        const f32 wa = math::atan_poly(ra / da) / kPi2 * 180.0f;
        const f32 bdy = b.y - p.y, bdx = b.x - p.x, bdz = b.z - p.z, bdw = b.w - p.w;
        const f32 db = depth(bdx, bdy, bdz, bdw);
        const f32 yb = math::atan2_xy(side(bdx, bdy, bdz, bdw), db) / -kPi2 * 180.0f;
        const f32 wb = math::atan_poly(rb / db) / kPi2 * 180.0f;
        const f32 ahi = ya + wa, bhi = yb + wb, alo = ya - wa, blo = yb - wb;
        const f32 hi = bhi > ahi ? bhi : ahi;
        const f32 lo = blo < alo ? blo : alo;
        f32 ov = bhi - alo;
        if (!(ov < ahi - blo)) ov = ahi - blo;
        if (!(ov > 0.0f)) ov = 0.0f;
        if (u32(s->no_800000) && da < db) ov = 0.0f;
        if (u32(s->no_1000000) && da > db) ov = 0.0f;
        ov = ov * gf(0x140);
        if (!u32(s->roll)) {
            cost = base + (ov + 0.0f);
        } else {
            f32 ex = (hi - lo) - f32(s->yaw_span);
            if (!(ex > 0.0f)) ex = 0.0f;
            cost = base + std::fmaf(ex, kf(2), ov);
        }
    }
    f32 pitch = 0.0f, yaw = 0.0f;
    const f32 roll = cam_roll_angles2(s, *out, &pitch, &yaw);
    out->w = std::fmaf(roll, gf(0x144), cost);
    return out;
}

namespace {

using CurveCost2 = engine::Vec4* (*)(engine::Vec4* out, const CurveArgs2* a, f32 t);

f32 curve_search_samples2(CurveArgs2* a, f32 total, s32 n, engine::Vec4 look, f32 yaw, f32 pitch, engine::Vec4 back,
                          u8 now, CurveCost2 cost) {
    f32 best_t = 0.0f;
    if (n < 0) return best_t;
    const f32 bx = -f32(back.x), by = -f32(back.y), bz = -f32(back.z);
    f32 best = 0.0f;
    s32 best_i = -1;
    const f32 fn = f32(f64(n));
    for (s32 i = 0; i <= n; ++i) {
        const f32 t = (f32(f64(i)) * total) / fn;
        engine::Vec4 cam, pt;
        curve_camera_at2(&cam, a, t, yaw, pitch, look);
        cost(&pt, a, t);
        f32 score = pt.w;
        if (now) {
            f32 dx = f32(cam.x) - f32(pt.x), dy = f32(cam.y) - f32(pt.y), dz = f32(cam.z) - f32(pt.z);
            norm3(dx, dy, dz);
            score = std::fmaf(std::fmaf(dz, bz, std::fmaf(dx, bx, dy * by)), 100.0f, score);
        }
        if (best_i < 0 || score < best) {
            best = score;
            best_i = i;
            best_t = t;
        }
    }
    return best_t;
}

}

// @gow2 0039fc40
f32 curve_search_limits2(CurveArgs2* a, f32 total, s32 n, engine::Vec4 look, f32 yaw, f32 pitch, engine::Vec4 back,
                         u8 now) {
    return curve_search_samples2(a, total, n, look, yaw, pitch, back, now, curve_cost_limits2);
}

// @gow2 0039f9b0
f32 curve_search_range2(CurveArgs2* a, f32 total, s32 n, engine::Vec4 look, f32 yaw, f32 pitch, engine::Vec4 back,
                        u8 now) {
    return curve_search_samples2(a, total, n, look, yaw, pitch, back, now, curve_cost_range2);
}

namespace {

// @gow2 0005d944
f32 curve_wrap2(f32 t, f32 total) {
    if (t > total) {
        do t = t - total; while (total < t);
    }
    if (t >= 0.0f) return t;
    do t = t + total; while (t < 0.0f);
    return t;
}

using CurveCostAny2 = engine::Vec4* (*)(engine::Vec4* out, const void* a, f32 t);

int sign_of(f32 x) { return x < 0.0f ? -1 : x > 0.0f ? 1 : 0; }

engine::Vec4* curve_near2(engine::Vec4* out, const void* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped,
                          CurveCostAny2 cost) {
    f32 next = t0 + v;
    if (next > total && !looped) {
        v = -v;
        next = t0 + v;
    }
    f32 step = (!(total >= next) && !looped) ? -v : v;
    const f32 eps2 = eps * eps;
    f32 best_t = t0;
    bool grow = true;
    f32 k = 2.0f;
    cost(out, a, t0);
    for (;;) {
        const f32 cand = step + best_t;
        f32 t;
        if (looped) {
            t = curve_wrap2(cand, total);
        } else {
            t = cand;
            if (!(cand > 0.0f)) t = 0.0f;
            if (!(t < total)) t = total;
        }
        engine::Vec4 c;
        cost(&c, a, t);
        const f32 ox = out->x, oy = out->y, oz = out->z, ow = out->w;
        const f32 cw = c.w;
        const int sb = sign_of(best_t - t0), sd = sign_of(step);
        bool worse;
        if (cw > ow) worse = true;
        else if (cw != ow) worse = false;
        else worse = sb == sd || sb == 0;
        if (!worse) {
            step = step * k;
            out->w = cw;
            best_t = cand;
            out->x = c.x;
            out->y = c.y;
            out->z = c.z;
        } else {
            step = step * -0.3f;
            if (grow) {
                grow = false;
                k = 1.0f;
            }
        }
        const f32 dy = oy - f32(c.y), dx = ox - f32(c.x), dz = oz - f32(c.z);
        const f32 d2 = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (!(d2 > eps2)) break;
        if (!(std::fabs(step) > 0.0f)) break;
    }
    f32 r = best_t;
    if (looped) {
        r = curve_wrap2(r, total);
    } else {
        if (!(r > 0.0f)) r = 0.0f;
        if (!(r < total)) r = total;
    }
    out->w = r;
    return out;
}

template <class A>
CurveCostAny2 any_cost(engine::Vec4* (*f)(engine::Vec4*, const A*, f32)) {
    return reinterpret_cast<CurveCostAny2>(f);
}

}

// @gow2 0039fed0
engine::Vec4* curve_near_limits2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, a, t0, total, v, eps, looped, any_cost<CurveArgs2>(curve_cost_limits2));
}

// @gow2 003a0138
engine::Vec4* curve_near_clamped2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, a, t0, total, v, eps, looped, any_cost<CurveArgs2>(curve_cost_clamped2));
}

// @gow2 003a03a0
engine::Vec4* curve_near_range2(engine::Vec4* out, const CurveArgs2* a, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, a, t0, total, v, eps, looped, any_cost<CurveArgs2>(curve_cost_range2));
}

// @gow2 003a0608
engine::Vec4* curve_near_roll2(engine::Vec4* out, const CamCurveState2* s, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, s, t0, total, v, eps, looped, any_cost<CamCurveState2>(cam_roll_cost2));
}

// @gow2 003a0870
engine::Vec4* curve_near_state2(engine::Vec4* out, const CamCurveState2* s, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, s, t0, total, v, eps, looped, any_cost<CamCurveState2>(cam_curve_state_cost2));
}

namespace {
engine::Vec4* seg_lerp_cost2(engine::Vec4* out, const u8* seg, f32 t) {
    const auto* p = reinterpret_cast<const be<f32>*>(seg);
    const f32 x0 = p[0], y0 = p[1], z0 = p[2], w0 = p[3];
    out->y = std::fmaf(t, f32(p[5]) - y0, y0);
    out->z = std::fmaf(t, f32(p[6]) - z0, z0);
    out->w = std::fmaf(t, f32(p[7]) - w0, w0);
    out->x = std::fmaf(t, f32(p[4]) - x0, x0);
    return out;
}
}

// @gow2 003a0ad8
engine::Vec4* curve_near_segment_c16(engine::Vec4* out, const u8* seg, f32 t0, f32 total, f32 v, f32 eps, u32 looped) {
    return curve_near2(out, seg, t0, total, v, eps, looped, any_cost<u8>(seg_lerp_cost2));
}

// @gow2 0005d3f0
f32 cam_curve_start2(u8* def, u32 curve_addr, const u8* look, engine::Vec4 back, u8 now) {
    u8* d10 = p8(w32(def, 0x1c)) + 0x10;
    const engine::Mat4& w = node_world2(reinterpret_cast<engine::WorldNode*>(def));
    f32 yaw_v, pitch_v;
    cam_dir_angles_up(negv(rowm(w, 2)), rowm(w, 1), yaw_v, pitch_v);
    const f32 half = f32(f32at(def, 0xf8)) * 0.5f;
    const auto* curve = ptr<engine::CameraCurve>(curve_addr);
    const s32 n4 = s32(u32(curve->count)) << 2;
    const f32 total = curve->knots.get()[u32(curve->count) - 1];
    const f32 near_ = f32(f32at(d10, 0x18)) * 16.0f;
    const f32 far_ = f32(f32at(d10, 0x14)) * 16.0f;
    const f32 prange = f32at(d10, 0x24), yrange = f32at(d10, 0x28);
    const u32 flags = w32(d10, 8);
    const f32 tn = math::sin_cos(half, 0) / math::sin_cos(half, 1);
    const f32 tv = tn * 0.75f;
    const f32 p_hi = math::atan_poly(tv * f32(f32at(d10, 0x2c))) / kPi2 * 180.0f;
    f32 p_lo = math::atan_poly(tv * f32(f32at(d10, 0x30))) / kPi2 * 180.0f;
    const f32 y_hi = math::atan_poly(tn * f32(f32at(d10, 0x34))) / kPi2 * -180.0f;
    f32 y_lo = math::atan_poly(tn * f32(f32at(d10, 0x38))) / kPi2 * -180.0f;
    if (!(p_hi >= p_lo)) p_lo = p_hi;
    if (!(y_hi >= y_lo)) y_lo = y_hi;
    const auto& L = *reinterpret_cast<const CamLook*>(look);
    f32 tp = f32(L.tpitch);
    if (!(p_lo < tp)) tp = p_lo;
    if (!(tp < p_hi)) tp = p_hi;
    f32 ty = f32(L.tyaw);
    if (!(y_lo < ty)) ty = y_lo;
    if (!(ty < y_hi)) ty = y_hi;
    if (flags & 0x1800000) {
        CamCurveState2& st = g_cam_curve2;
        st.y_lo = y_lo;
        st.zero = 0u;
        st.p_hi = p_hi;
        st.p_lo = p_lo;
        st.y_hi = y_hi;
        st.yaw_span = y_hi - y_lo;
        st.pitch_span = p_hi - p_lo;
        st.no_800000 = (flags & 0x800000) ? 0u : 1u;
        st.no_1000000 = (flags & 0x1000000) ? 0u : 1u;
        st.d60 = f32(f32at(d10, 0x60));
        st.curve = curve_addr;
        st.roll = (flags >> 22) & 1;
        cam_curve_lists2(&st);
        cam_curve_search_c12(&st, total, 0.0f, 0.0f, n4, *reinterpret_cast<const engine::Vec4*>(look), back, now);
    }
    engine::Vec4 at;
    std::memcpy(&at, look, 0x10);
    CurveArgs2 a;
    for (auto& v : a.pivot) v = 0.0f;
    a.curve = curve_addr;
    a.near_ = near_;
    a.far_ = far_;
    if (yrange < 180.0f || prange < 90.0f) {
        a.pitch_lo = pitch_v - prange;
        a.pitch_hi = pitch_v + prange;
        a.yaw_lo = yaw_v - yrange;
        a.yaw_hi = yaw_v + yrange;
        a.tangent = flags & 0x400;
        return curve_search_limits2(&a, total, n4 << 2, at, ty, tp, back, now);
    }
    return curve_search_range2(&a, total, n4, at, ty, tp, back, now);
}

// @gow2 000602f4
void cam_mode_start2(f32 w, u8* m, u8* def, const u8* look, u32 group, u32 , u32 now) {
    std::memcpy(m + 0x90, look, 0x40);
    w32(m, 0x4c) = addr_of(def);
    w32(m, 0x50) = group;
    f32at(m, 0x54) = w;
    engine::Vec4 p = {0.0f, 0.0f, 0.0f, 0.0f};
    if (g_00577968) cam_entity_point2(&p, g_0057795c, nullptr);
    std::memcpy(m + 0x78, &p, 0x10);
    std::memcpy(m + 0x68, &p, 0x10);
    u8* d = p8(w32(m, 0x4c));
    u8* d10 = p8(w32(d, 0x1c)) + 0x10;
    const u32 flags = w32(d10, 8);
    if (g_00577968) {
        engine::Vec4 q;
        cam_entity_point2(&q, g_0057795c, nullptr);
        engine::Vec4 r;
        cam_point_height2(&r, m, q, *reinterpret_cast<engine::Vec4*>(m + 0x78), u32(w32(d10, 8)));
        std::memcpy(m + 0x68, &r, 0x10);
        std::memcpy(m + 0x78, &q, 0x10);
        d = p8(w32(m, 0x4c));
    }
    if (!(flags & 0x100) && (flags & 0x40000)) {
        auto* node = reinterpret_cast<engine::WorldNode*>(d);
        const engine::Mat4* wm = &node->local;
        if (s16(node->joint) != -1) {
            if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            wm = &node->world;
        }
        const f32 oy = f32(f32at(d10, 0x58)) * 16.0f;
        const f32 ox = f32(f32at(d10, 0x54)) * 16.0f;
        const f32 oz = f32(f32at(d10, 0x5c)) * 16.0f;
        for (int c = 0; c < 4; ++c) {
            const f32 v = std::fmaf(oz, wm->m[8 + c], std::fmaf(ox, wm->m[c], oy * wm->m[4 + c]));
            f32at(m, 0x90 + 4 * c) = v + f32(wm->m[12 + c]);
        }
    } else if (u32(w32(p8(w32(d, 0x1c)), 0x18)) & 0x10000) {
        engine::Vec4 t;
        follow_list_point2(&t, g_005774f0, 1, m);
        std::memcpy(m + 0x90, &t, 0x10);
    } else if (g_00577968) {
        engine::Vec4 t;
        cam_entity_point2(&t, g_0057795c, m);
        std::memcpy(m + 0x90, &t, 0x10);
    }
    cam_look_to_mat(mat_at(m, 8), reinterpret_cast<const CamLook*>(m + 0x90));
    u8* dd = p8(w32(def, 0x1c)) + 0x10;
    m[0x58] = 0;
    w32(m, 0xc0) = 0u;
    f32at(m, 0xc4) = f32(f32at(dd, 4));
    if ((u32(w32(def, 0x100)) & 2) && !(u16(*ptr<be<u16>>(addr_of(engine::camera_owner_anim2(def)) + 4)) & 4) &&
        (u32(w32(dd, 8)) & 0x1000)) {
        engine::anim_player_restart(engine::camera_owner_anim2(def));
        engine::instance_activate_anims(ptr<engine::Instance>(u32(w32(def, 0x18))));
        m[0x58] = 1;
    }
    if (const u32 grp = w32(m, 0x50); grp && f32(f32at(m, 0x54)) < 0.0f &&
                                      (u16(h16(dd, 0xc)) == 3 || u16(h16(dd, 0xe)) == 3)) {
        const engine::Vec4 back = {-f32(f32at(m, 0x28)), -f32(f32at(m, 0x2c)), -f32(f32at(m, 0x30)), -f32(f32at(m, 0x34))};
        f32at(m, 0x54) = cam_curve_start2(p8(w32(m, 0x4c)), grp, m + 0x90, back, u8(now));
        w32(m, 0x8c) = u8(now) ? 1u : 3u;
    }
    cam_mode_frame2(m);
    cam_mode_frame2(m);
}

// @gow2 00056994
u8* blend_push2(u8* s, u8* mode, u8* def, f32 x, f32 y, f32 z, u8* changed) {
    s32 users = s32(u32(w32(mode, 0x48)));
    if (users == 0) {
        const u32 group = w32(p8(w32(def, 0x1c)), 0x94);
        f32 w = -1.0f;
        if (group) {
            for (u32 n = w32(s, 0x98); n != addr_of(s + 0x98); n = w32(p8(n), 0)) {
                u8* other = p8(n);
                if (u32(w32(other, 0x50)) == group && f32(f32at(other, 0x54)) > 0.0f) {
                    w32(mode, 0x8c) = u32(w32(other, 0x8c));
                    w = f32at(other, 0x54);
                    break;
                }
            }
        }
        cam_mode_start2(w, mode, def, s + 0x10, group, 0, x > 0.0f);
        users = s32(u32(w32(mode, 0x48)));
    }
    w32(mode, 0x48) = u32(users + 1);
    bool same = false;
    if (const u32 last = w32(s, 0xa8)) {
        u8* ld = p8(w32(p8(w32(p8(w32(p8(last), 0x14)), 0x4c)), 0x1c));
        u8* md = p8(w32(p8(w32(mode, 0x4c)), 0x1c));
        same = (u32(w32(ld, 0x18)) & 0x200000) && (u32(w32(md, 0x18)) & 0x200000) &&
               u32(w32(ld, 0x60)) == u32(w32(md, 0x60)) && p8(last)[0x10];
    }
    if (!same) {
        *changed = 1;
        g_cam_changes2 = u32(g_cam_changes2) + 1;
    }
    u8* b = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(w32(s, 0x94)))));
    blend_init2(b, mode, x, y, z);
    u32 prev = 0;
    if (const u32 last = w32(s, 0xa8)) {
        w32(p8(last), 0) = addr_of(b);
        prev = w32(s, 0xa8);
    } else {
        w32(s, 0xa0) = addr_of(b);
    }
    w32(b, 4) = prev;
    w32(s, 0xa8) = addr_of(b);
    blend_walk2(s);
    script_event_post2(0x40d, u32(w32(def, 0x1c)) + 0x78, 0, 0, 0);
    return b;
}

// @gow2 0005665c
void follow_volume_add2(u32 obj, f32 w) {
    FollowVols2& g = g_follow_vols2;
    const s32 n = g.count;
    for (s32 i = 0; i < n; ++i) {
        if (u32(g.vols[i].obj) == obj) {
            g.vols[i].weight = w + f32(g.vols[i].weight);
            return;
        }
    }
    g.count = n + 1;
    g.vols[n].mode = 0u;
    g.vols[n].obj = obj;
    g.vols[n].weight = w;
}

// @gow2 00057028
void* cam_def_find2(const char* name) {
    if (sdk::strnicmp(name, "RCM_", 4) != 0) {
        char rcm[0x20];
        std::memcpy(rcm, "RCM_", 5);
        std::strncpy(rcm + 4, name, 0x1b);
        rcm[0x1f] = 0;
        return engine::find_named(rcm);
    }
    return engine::find_named(name);
}

// @gow2 00056650
void hero_cam_set_volumes2(u32 on) { g_cam_volumes_on2 = on; }

// @gow2 00059704
void follow_volume_add_named2(const char* name, s32 kind, f32 w) {
    void* def = cam_def_find2(name);
    if (!def) return;
    follow_volume_add2(addr_of(def), w);
    if (kind != 1) return;
    u8* s = p8(g_follow_vols2.state);
    s[0xe4] = u8(kind);
    set_identity(mat_at(p8(g_follow_vols2.state), 0xe8));
}

// @gow2 000597ec
void follow_cam_reset2(u8* s, const u8* rec) {
    g_follow_vols2.kept_count = 0;
    s[0xe4] = 0;
    f32at(s, 0x128) = 0.0f;
    w32(s, 0xac) = 0u;
    f32at(s, 0xb0) = 0.0f;
    set_identity(mat_at(s, 0x50));
    for (u32 off = 0xc4; off <= 0xd0; off += 4) f32at(s, off) = 0.0f;
    s[0x1e8] = 0;
    while (const u32 b = w32(s, 0xa0)) blend_remove2(s, p8(b));
    w32(s, 0xa8) = 0u;
    w32(s, 0xa4) = 0u;
    cam_look_reset2(s + 0x10);
    blend_walk2(s);
    bool pushed = false;
    if (std::getenv("GOWC_EYELOG"))
        std::fprintf(stderr, "[camreset] rec %p volumes %u blends %d first %.24s level %.24s\n", static_cast<const void*>(rec),
                     rec ? u32(w32(const_cast<u8*>(rec), 0)) : 9u, rec ? s32(u32(w32(const_cast<u8*>(rec), 4))) : -1,
                     rec ? reinterpret_cast<const char*>(rec + 0x10) : "-", rec ? reinterpret_cast<const char*>(rec + 0x28) : "-");
    if (rec) {
        u8* r = const_cast<u8*>(rec);
        g_cam_volumes_on2 = u32(w32(r, 0));
        if (s32(u32(w32(r, 4))) > 0) {
            engine::ObjClass* c22 = engine::class_by_type(22);
            f32 best = -1.0f;
            s32 i = 0;
            u8* e = r + 0x10;
            do {
                ++i;
                std::memcpy(s + 0x12c, e, 0x18);
                u8* cls = reinterpret_cast<u8*>(engine::class_by_type(22));
                const u32 idx = w32(cls, 0x44);
                u8* entry = p8(w32(p8(u32(w32(cls, 0x24)) + idx * 12), 0));
                const u32 lw = w32(entry, 4 * u32(w32(cls, 0xd4)));
                auto* lc = lw ? ptr<engine::LevelClass>(lw - 4) : nullptr;
                u8* level = reinterpret_cast<u8*>(engine::level_class_find(lc, reinterpret_cast<const char*>(e + 0x18)));
                if (std::getenv("GOWC_EYELOG"))
                    std::fprintf(stderr, "[camreset]   %.24s in %.24s: level %p def %p\n", reinterpret_cast<const char*>(e),
                                 reinterpret_cast<const char*>(e + 0x18), static_cast<void*>(level),
                                 level ? engine::find_named(reinterpret_cast<const char*>(e)) : nullptr);
                if (level) {
                    auto* lh = reinterpret_cast<engine::ObjHdr*>(level + 4);
                    engine::ObjClass* lcls = engine::class_by_type(engine::obj_class(u32(lh->id)));
                    lcls->vt->slot_40(lcls, lh);
                    if (void* def = engine::find_named(reinterpret_cast<const char*>(e))) {
                        u8* m = cam_mode_alloc2(s);
                        pushed = true;
                        u8 changed = 0;
                        u8* b = blend_push2(s, m, static_cast<u8*>(def), 0.0f, 0.0f, 0.0f, &changed);
                        f32at(b, 0xc) = f32at(e, 0x74);
                        cam_mode_from_record2(m, e);
                        const f32 pri = f32at(e, 0x74);
                        if (best < pri) {
                            best = pri;
                            follow_set_mode2(s, m);
                        }
                    }
                    c22->vt->slot_44(c22);
                }
                e += 0x80;
            } while (s32(u32(w32(r, 4))) > i);
        }
        follow_handle_run2(nullptr);
    }
    if (!pushed) {
        g_cam_volumes_on2 = 1u;
        follow_volume_add_named2("follow", 1, 0.0f);
    }
    s[0] = 1;
    camera_object_reset2();
}

// @gow2 00059b70
void hero_cam_follow_place2(const engine::Mat4* from, const engine::Mat4* to, const char* volume) {
    follow_handle_run2(nullptr);
    if (!u32(g_follow_vols2.state)) return;
    if (volume && volume[0]) follow_cam_reset2(p8(g_follow_vols2.state), nullptr);
    u8* s = p8(g_follow_vols2.state);
    s[0xe4] = 1;
    engine::Mat4 inv;
    render::mat4_inverse_rigid(&inv, from);
    render::mat4_mul(reinterpret_cast<engine::Mat4*>(s + 0xe8), to, &inv);
}

// @gow2 0005a14c @gow2 00059eb4
void follow_cam_construct2(u8* s) {
    w32(s, 8) = 0u;
    w32(s, 0xc) = 0u;
    w32(s, 0x9c) = addr_of(s + 0x98);
    w32(s, 0x98) = addr_of(s + 0x98);
    f32at(s, 0xc0) = 1.0f;
    f32at(s, 0xbc) = 0.0f;
    f32at(s, 0xb8) = 0.0f;
    f32at(s, 0xb4) = 0.0f;
    w32(s, 0x15c) = 0u;
    w32(s, 0x160) = 0u;
    w32(s, 0x164) = 0u;
    word_pair_clear(s + 0x1ec);
    h16(s, 4) = 1;
    h16(s, 2) = 1;
    set_identity(mat_at(s, 0x1a8));
    g_follow_vols2.state = addr_of(s);
    w32(s, 0xa0) = 0u;
    w32(s, 0xa8) = 0u;
    w32(s, 0xa4) = 0u;
    w32(s, 0x90) = addr_of(mem::pool_create(mem::heap_current(), 0xd0, 8, 0, 0x10));
    w32(s, 0x94) = addr_of(mem::pool_create(mem::heap_current(), 0x2c, 0x40, 0, 8));
    engine::Camera* cam = engine::camera_alloc();
    engine::camera_construct2(cam, reinterpret_cast<const engine::ObjDef*>(g_007f06e0));
    w32(s, 8) = addr_of(cam);
    engine::ObjClass* c9 = engine::class_by_type(9);
    auto* mgr = ptr<engine::ObjClass>(c9->vt->slot_48(c9));
    mgr->vt->construct(mgr, reinterpret_cast<engine::ObjHdr*>(cam), nullptr);
    auto* ch = reinterpret_cast<engine::ObjHdr*>(game_cam(s));
    engine::ObjClass* cc = engine::obj_class_of(ch);
    cc->vt->activate(cc, ch);
    u8* vp = static_cast<u8*>(engine::find_named("The_Viewport"));
    w32(s, 0xc) = addr_of(vp);
    w32(vp, 0x3b4) = 0x45u;
    render::view_add_camera(ptr<render::View>(u32(w32(s, 0xc))), game_cam(s), 0x200);
    const u32 told = g_00821cbc;
    w32(s, 0x160) = told;
    w32(p8(told), 0xc) = u32(w32(s, 8));
    std::memcpy(s + 0x12c, "None", 5);
    follow_cam_reset2(s, nullptr);
}

// @gow2 00056f68 @gow2 00058128
void follow_cam_destruct2(u8* s) {
    render::view_remove_camera(ptr<render::View>(u32(w32(s, 0xc))), game_cam(s));
    if (const u32 pl = g_00577968)
        engine::instance_remove_child(ptr<engine::Instance>(u32(w32(p8(w32(p8(pl), 4)), 4))),
                                      reinterpret_cast<engine::Obj*>(game_cam(s)));
    auto* ch = reinterpret_cast<engine::ObjHdr*>(game_cam(s));
    engine::ObjClass* cc = engine::obj_class_of(ch);
    cc->vt->deactivate(cc, ch);
    if (engine::Camera* cam = game_cam(s)) engine::camera_destruct2(cam);
    g_follow_vols2.state = 0u;
}

// @gow2 0005672c
engine::ChannelSet* follow_pad_channels2() {
    if (const u32 pl = g_00577968) return ptr<engine::ChannelSet>(u32(w32(p8(pl), 8)));
    return ptr<engine::ChannelSet>(u32(g_pad_channels2));
}

// @gow2 000581e8
void follow_cam_restore_local2(u8* s) {
    if (!u32(w32(s, 0x164))) return;
    w32(s, 0x164) = 0u;
    cam_local_set2(game_cam(s), *mat_at(s, 0x168));
}

// @gow2 0005859c
void follow_cam_keep_local2(u8* s) {
    w32(s, 0x164) = 1u;
    std::memcpy(s + 0x168, &game_cam(s)->local, sizeof(engine::Mat4));
}

// @gow2 00056784
void cam_shake_start2(u8* slot, u32 def) {
    w32(slot, 0) = def;
    w32(slot, 4) = 0u;
}

// @gow2 00057f44
bool cam_shake_frame2(u8* slot, engine::Mat4* out, f32 k) {
    if (!w32(slot, 0)) return false;
    const u8* d = p8(w32(slot, 0));
    const f32 t = std::fmaf(f32(g_0056bafc[0]), f32(g_0056baf0), f32(f32at(slot, 4)));
    f32at(slot, 4) = t;
    const f32 len = *reinterpret_cast<const be<f32>*>(d + 8);
    if (len > 0.0f) {
        if (t >= len) {
            w32(slot, 0) = 0u;
            return false;
        }
        k = k * ((len - t) / len);
    }
    auto rd = [&](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(p8(w32(slot, 0)) + off)); };
    constexpr f32 kTwoPi = 6.2831855f;   // 0x40c90fdb
    f32 x = k * rd(0xc);
    const f32 cx = math::sin_cos(f32(f32at(slot, 4)) * kTwoPi * rd(0x10), 1);
    f32 y = k * rd(0x14);
    x = x * cx;
    const f32 cy = math::sin_cos(f32(f32at(slot, 4)) * kTwoPi * rd(0x18), 1);
    f32 lift = k * rd(0x1c);
    y = y * cy;
    const f32 cl = math::sin_cos(f32(f32at(slot, 4)) * kTwoPi * rd(0x20), 1);
    y = y / 180.0f;
    x = x / 180.0f;
    lift = lift * cl;
    engine::mat_from_angles(x * 3.1415927f, y * 3.1415927f, 0.0f, out);
    lift = lift * 16.0f;
    out->m[12] = 0.0f;
    out->m[15] = 1.0f;
    out->m[14] = 0.0f;
    out->m[13] = lift;
    return true;
}

// @gow2 00058c60
void cam_shake_add2(const engine::Mat4* m) {
    u8* s = p8(g_follow_vols2.state);
    if (!s) return;
    engine::Mat4 r;
    render::mat4_mul(&r, m, mat_at(s, 0x1a8));
    *mat_at(s, 0x1a8) = r;
    p8(g_follow_vols2.state)[0x1e8] = 1;
}

// @gow2 00058d78
void follow_cam_shake2(u8* s) {
    engine::Camera* cam = game_cam(s);
    engine::Mat4 m;
    if (cam_shake_frame2(s + 0x1ec, &m, 1.0f)) cam_shake_add2(&m);
    if (!s[0x1e8]) return;
    engine::Mat4 r;
    render::mat4_mul(&r, mat_at(s, 0x1a8), &cam->local);
    cam_local_set2(game_cam(s), r);
    set_identity(mat_at(s, 0x1a8));
    s[0x1e8] = 0;
}

// @gow2 000152b0
bool fader_count_due2() {
    const u32 n = *reinterpret_cast<const be<u32>*>(g_00570588 + 0x35c);
    const u32 end = *reinterpret_cast<const be<u32>*>(g_00570588 + 0x360);
    return n + 1 >= end;
}

// @gow2 0005dd78
engine::ObjClass* cam_mode_level2(u8* m) {
    engine::ObjClass* c9 = engine::class_by_type(9);
    auto* lvl = static_cast<u8*>(c9->vt->slot_50(c9, ptr<engine::ObjHdr>(u32(w32(m, 0x4c)))));
    return ptr<engine::ObjClass>(u32(w32(lvl, 0x44)));
}

// @gow2 000564c8
u32 follow_player_bits2() {
    if (!g_00577968) return 0xff;
    u8* in = p8(w32(p8(g_00577968), 4));
    u32 bits = 0;
    if (const u32 t = w32(p8(w32(in, 0x1c4)), 0xc)) bits = p8(t)[0x1a8] != 0 ? 1 : 0;
    const u32 st = w32(in, 0x168);
    if (st & 3) bits |= 2;
    if ((st & 0x400) || (st & 0x8000)) bits |= 4;
    if ((st & 0x20) || (st & 0x10) || (st & 0x800)) bits |= 8;
    if ((st & 0x40) || (st & 0x4000) || (st & 0x1000)) bits |= 0x10;
    if (st & 0x380) bits |= 0x20;
    if (st & 4) bits |= 0x40;
    if (st & 8) bits |= 0x80;
    return bits;
}

namespace {
CamVol2* vol_find(CamVol2* v, s32 n, u32 obj) {
    for (s32 i = 0; i < n; ++i)
        if (u32(v[i].obj) == obj) return &v[i];
    return nullptr;
}
u32 def_flags(u32 obj) { return w32(p8(w32(p8(obj), 0x1c)), 0x18); }
u32 mode_obj(u8* blend) { return w32(p8(w32(blend, 0x14)), 0x4c); }
}

// @gow2 00056be4
void follow_volumes_at2(u8* , engine::Vec4 p) {
    CollHitList2 hits;
    const s32 count = coll_level_point_query2(2, 0, p, 1, &hits);
    for (s32 i = 0; i < count; ++i) {
        const CollHitEntry2& e = hits.e[i];
        const u32 o = engine::level_find_hash(ptr<u8>(u32(e.group)), u32(e.mat_id));
        if (o) follow_volume_add2(o, (f32(e.depth) + f32(e.sum)) * f32(e.scale));
    }
    if (static const bool vl = std::getenv("GOWC_CAMVOLLOG") != nullptr; vl) {
        static u64 last = ~0ull;
        u64 sig = u64(count);
        for (s32 i = 0; i < count; ++i) sig = sig * 1000003u + u32(hits.e[i].mat_id);
        if (sig != last) {
            last = sig;
            std::fprintf(stderr, "[camvol] at %.1f %.1f %.1f: %d volumes", f32(p.x), f32(p.y), f32(p.z), count);
            for (s32 i = 0; i < count; ++i) {
                const CollHitEntry2& e = hits.e[i];
                const u32 o = engine::level_find_hash(ptr<u8>(u32(e.group)), u32(e.mat_id));
                const u32 d = o ? u32(w32(p8(o), 0x1c)) : 0u;
                std::fprintf(stderr, " %08x/%08x %s w %g", u32(e.group), u32(e.mat_id), d ? reinterpret_cast<const char*>(p8(d) + 0x74) : "-",
                             (f32(e.depth) + f32(e.sum)) * f32(e.scale));
            }
            std::fprintf(stderr, "\n");
            CollHitList2 again;
            g_ptdbg2 = 1;
            coll_level_point_query2(2, 0, p, 1, &again);
            g_ptdbg2 = 0;
        }
    }
}

// @gow2 00057414
void follow_volumes_weigh2(u8* s) {
    FollowVols2& g = g_follow_vols2;
    constexpr s32 kNone = INT32_MIN;
    blend_walk2(s);
    s32 best = kNone;
    u32 bits;
    s32 n;
    if (h16(s, 2) == 0) {
        g.count = 1;
        g.vols[0].obj = u32(g.follow_obj);
        g.vols[0].mode = 0u;
        g.vols[0].weight = 0.0f;
        std::memcpy(s + 0xd4, s + 0xc4, 0x10);
        bits = follow_player_bits2();
        n = g.count;
    } else {
        if (u32(g_cam_volumes_on2) && g_00577968) {
            engine::Vec4 p;
            hero_point2(&p);
            f32at(s, 0xc4) = f32(p.x);
            f32at(s, 0xc8) = f32(p.y);
            f32at(s, 0xcc) = f32(p.z);
            f32at(s, 0xd0) = f32(p.w);
            follow_volumes_at2(s, *reinterpret_cast<engine::Vec4*>(s + 0xc4));
        }
        std::memcpy(s + 0xd4, s + 0xc4, 0x10);
        bits = follow_player_bits2();
        n = g.count;
    }
    if (n > 0) {
        for (s32 i = 0; i < n; ++i) {
            blend_walk2(s);
            CamVol2& v = g.vols[i];
            u8* d = p8(w32(p8(v.obj), 0x1c));
            v.priority = s32(u32(w32(d, 0x60)));
            v.a = f32(f32at(d, 0x54));
            v.b = f32(f32at(d, 0x58));
            v.c = f32(f32at(d, 0x5c));
            if (!(bits & u32(w32(d, 0x18)))) {
                v.priority = kNone;
                continue;
            }
            d = p8(w32(p8(v.obj), 0x1c));
            const s32 subs = s32(u32(w32(d, 0x8c)));
            u8* sub = p8(w32(d, 0x90));
            for (s32 j = 0; j < subs; ++j, sub += 0x28) {
                if (sdk::stricmp(reinterpret_cast<const char*>(sub), reinterpret_cast<const char*>(s + 0x12c)) != 0) continue;
                v.a = f32(f32at(sub, 0x18));
                v.b = f32(f32at(sub, 0x1c));
                v.c = f32(f32at(sub, 0x20));
                if (w32(sub, 0x24)) v.priority = kNone;
                break;
            }
            if (s32(v.priority) >= best) best = v.priority;
        }
    }
    if (best == kNone) g.count = 0;
    const s32 kc0 = g.kept_count;
    if (kc0 != 0 ? best != s32(g.kept[0].priority) : best != kNone) {
        g.kept_count = 0;
    } else if (kc0 > 0) {
        const s32 asked = g.count;
        s32 kc = kc0;
        for (s32 j = 0; j < kc; ++j) {
            const CamVol2* v = asked > 0 ? vol_find(g.vols, asked, g.kept[j].obj) : nullptr;
            if (v && s32(v->priority) != kNone) continue;
            for (s32 k = j + 1; k < kc; ++k) g.kept[k - 1] = g.kept[k];
            --kc;
            --j;
        }
        g.kept_count = kc;
    }
    if (const s32 asked = g.count; asked > 0) {
        s32 kc = g.kept_count;
        for (s32 i = 0; i < asked; ++i) {
            const CamVol2& v = g.vols[i];
            if (s32(v.priority) != best) continue;
            CamVol2* k = kc > 0 ? vol_find(g.kept, kc, v.obj) : nullptr;
            if (!k) k = &g.kept[kc++];
            *k = v;
        }
        g.kept_count = kc;
    }
    const s32 kc = g.kept_count;
    s32 first = 0;
    if (kc > 0) {
        bool in_group = false;
        for (s32 j = 0; j < kc; ++j) {
            if (!(def_flags(g.kept[j].obj) & 0x200000)) {
                first = j;
                in_group = false;
            } else if (!in_group) {
                first = j;
                in_group = true;
            }
        }
    }
    f32 a = 0.0f, b = 0.0f, c = 0.0f;
    u32 chosen = 0;
    if (first < kc) {
        f32 w = -1.0f;
        for (s32 j = first; j < kc; ++j) {
            blend_walk2(s);
            const CamVol2& e = g.kept[j];
            if (f32(e.weight) > w) {
                w = e.weight;
                chosen = e.obj;
                c = e.c;
                a = e.a;
                b = e.b;
            }
        }
    }
    u8 changed = 0;
    if (kc > first) {
        for (s32 j = first; s32(g.kept_count) > j; ++j) {
            CamVol2& e = g.kept[j];
            blend_walk2(s);
            e.mode = 0u;
            if (const u32 from = w32(s, 0xa4)) {
                for (u32 x = from; x; x = w32(p8(x), 0))
                    if (p8(x)[0x10] && mode_obj(p8(x)) == u32(e.obj)) e.mode = u32(w32(p8(x), 0x14));
            }
            if (!u32(e.mode)) {
                const u32 stop = w32(s, 0xa4);
                u32 x = w32(s, 0xa0);
                for (; x != stop; x = w32(p8(x), 0))
                    if (mode_obj(p8(x)) == u32(e.obj)) break;
                bool fresh = true;
                if (x != stop) {
                    u8* m = p8(w32(p8(x), 0x14));
                    e.mode = addr_of(m);
                    blend_push2(s, m, p8(e.obj), a, b, c, &changed);
                    fresh = !u32(e.mode);
                }
                if (fresh) {
                    blend_walk2(s);
                    u8* m = cam_mode_alloc2(s);
                    e.mode = addr_of(m);
                    blend_push2(s, m, p8(e.obj), a, b, c, &changed);
                    blend_walk2(s);
                }
            }
            if (u32(e.obj) == chosen && u32(w32(s, 0x15c)) != u32(e.mode)) {
                follow_set_mode2(s, p8(e.mode));
                std::memcpy(s + 0x144, s + 0x12c, 0x18);
                char name[0x18];
                std::strncpy(name, reinterpret_cast<const char*>(p8(w32(p8(chosen), 0x1c)) + 0x74), 0x18);
                name[0x17] = 0;
                std::memcpy(s + 0x12c, name, 0x18);
                if (static const bool el = std::getenv("GOWC_EYELOG") != nullptr; el) {
                    engine::Vec4 hp{};
                    if (g_00577968) hero_point2(&hp);
                    std::fprintf(stderr, "[camdef] %s (was %.24s) at hero %.1f %.1f %.1f, %d volumes asked\n", name,
                                 reinterpret_cast<const char*>(s + 0x144), f32(hp.x), f32(hp.y), f32(hp.z), s32(g.count));
                    u8* dd = p8(w32(p8(chosen), 0x1c)) + 0x10;
                    std::fprintf(stderr, "[camdef]   flags %08x pitch mode %d yaw mode %d follow %g far %g near %g range %g %g curve %08x\n",
                                 u32(w32(dd, 8)), s32(h16(dd, 0xc)), s32(h16(dd, 0xe)), f32(f32at(dd, 0x10)), f32(f32at(dd, 0x14)),
                                 f32(f32at(dd, 0x18)), f32(f32at(dd, 0x24)), f32(f32at(dd, 0x28)), u32(w32(p8(e.mode), 0x50)));
                }
            }
        }
    }
    if (u32 x = w32(s, 0xa0)) {
        const s32 asked = g.count;
        for (;;) {
            w32(s, 0xa4) = 0u;
            bool live = !(def_flags(mode_obj(p8(x))) & 0x200000);
            u32 end = x;
            for (u32 y = x;;) {
                if (!live && asked > 0 && vol_find(g.vols, asked, mode_obj(p8(y)))) live = true;
                end = w32(p8(y), 0);
                if (!end || u32(w32(p8(end), 8)) != u32(w32(p8(x), 8))) break;
                y = end;
            }
            for (u32 y = x; y != end; y = w32(p8(y), 0)) {
                u8* yb = p8(y);
                if (!yb[0x10]) continue;
                const CamVol2* v = asked > 0 ? vol_find(g.vols, asked, mode_obj(yb)) : nullptr;
                if (v) {
                    f32at(yb, 0xc) = f32(v->weight);
                    if (live) w32(s, 0xa4) = x;
                } else if (live) {
                    w32(yb, 0xc) = 0u;
                    w32(s, 0xa4) = x;
                } else if (def_flags(mode_obj(yb)) & 0x200000) {
                    yb[0x10] = 0;
                }
            }
            if (!end) break;
            x = end;
        }
    }
    if (changed && !u32(g.hold) && !u32(g_00576758)) {
        player_controls_turn2(follow_pad_channels2(), a, s[0xe4] ? s + 0xe8 : nullptr);
        s[0xe4] = 0;
    }
    if (const s32 h = g.hold) g.hold = h - 1;
    g.count = s32(g.next_count);
    blend_walk2(s);
}

// @gow2 000565f8
f32 follow_frame_time2() { return g_0056baec; }

// @gow2 0005dcf0
void cam_look_lerp2(f32 t, const u8* a, const u8* b, u8* out) {
    const f32 ya = *reinterpret_cast<const be<f32>*>(a + 0x10), yb = *reinterpret_cast<const be<f32>*>(b + 0x10);
    for (u32 i = 0; i < 0x40; i += 4) {
        const f32 x = *reinterpret_cast<const be<f32>*>(a + i);
        const f32 y = *reinterpret_cast<const be<f32>*>(b + i);
        f32at(out, i) = t * (y - x) + x;
    }
    f32at(out, 0x10) = angle_lerp_deg(ya, yb, t);
}

// @gow2 0039e610
bool cam_looks_blend2(u8* out, u32 first) {
    const u8* cur = nullptr;
    bool mixed = false;
    u8 tmp[0x40];
    f32 total = 0.0f;
    for (u32 b = first; b; b = w32(p8(b), 0)) {
        const f32 w = f32at(p8(b), 0x18);
        total = total + w;
        const u8* look = p8(w32(p8(b), 0x14)) + 0x90;
        if (!cur) {
            cur = look;
            continue;
        }
        cam_look_lerp2(w / total, cur, look, tmp);
        mixed = true;
        cur = tmp;
    }
    std::memcpy(out, cur, 0x40);
    return mixed;
}

// @gow2 00058644
void follow_modes_frame2(u8* s) {
    blend_walk2(s);
    f32 left = 1.0f;
    for (u32 bb = w32(s, 0xa8); bb;) {
        u8* last = p8(bb);
        u8* first = last;
        f32 sum = f32at(last, 0xc);
        for (u32 p = w32(last, 4); p && u32(w32(first, 8)) == u32(w32(p8(p), 8)); p = w32(first, 4)) {
            first = p8(p);
            sum = sum + f32(f32at(first, 0xc));
        }
        if (sum <= 0.0f) {
            sum = 1.0f;
            f32at(first, 0xc) = 1.0f;
        }
        f32 time = f32at(first, 0x20);
        if (time < 0.0f) {
            time = 0.0f;
            f32at(first, 0x20) = 0.0f;
        }
        const f32 now = follow_frame_time2() + time;
        f32at(first, 0x20) = now;
        f32 k = 1.0f;
        if (now < f32(f32at(first, 0x1c)))
            k = ease_hermite2(now / f32(f32at(first, 0x1c)), f32at(first, 0x24), f32at(first, 0x28));
        k = k * left;
        const u32 stop = w32(first, 4);
        left = left - k;
        const f32 per = k / sum;
        u32 cur = bb;
        u32 nx = w32(last, 4);
        for (;;) {
            u8* b = p8(cur);
            const f32 w = f32at(b, 0xc);
            if (w > 0.0f) {
                f32at(b, 0x20) = f32(f32at(first, 0x20));
                f32at(b, 0x1c) = f32(f32at(first, 0x1c));
                f32at(b, 0x18) = per * w;
            } else {
                blend_remove2(s, b);
            }
            if (stop == nx) break;
            cur = nx;
            nx = w32(p8(cur), 4);
        }
        if (left <= 0.0f) {
            for (u32 x = stop; x;) {
                const u32 p = w32(p8(x), 4);
                blend_remove2(s, p8(x));
                x = p;
            }
            break;
        }
        bb = stop;
    }
    blend_walk2(s);
    for (u32 n = w32(s, 0x98); n != addr_of(s + 0x98); n = w32(p8(n), 0)) cam_mode_frame2(p8(n));
    for (u32 b = w32(s, 0xa0); b; b = w32(p8(b), 0)) {
        const u32 fx = w32(p8(w32(p8(w32(p8(b), 0x14)), 0x4c)), 0x114);
        if (fx) render::render_effect_key_add(ptr<render::RenderEffect>(u32(w32(p8(fx), 8))), 2, fx, f32at(p8(b), 0x18));
    }
    u8* look = s + 0x10;
    const bool mixed = cam_looks_blend2(look, w32(s, 0xa0));
    if (!mixed && f32(f32at(s, 0xb0)) <= 0.0f) {
        *mat_at(s, 0x50) = *mat_at(p8(w32(p8(w32(s, 0xa8)), 0x14)), 8);
        return;
    }
    f32 c = 0.0f, sn = 0.0f;
    for (u32 b = w32(s, 0xa0); b; b = w32(p8(b), 0)) {
        const f32 w = f32at(p8(b), 0x18);
        const f32 a = f32(f32at(p8(w32(p8(b), 0x14)), 0xa0)) / 180.0f * kPi2;
        c = w * math::sin_cos(a, 1) + c;
        sn = w * math::sin_cos(a, 0) + sn;
    }
    f32at(s, 0x20) = math::atan2_xy(sn, c) / kPi2 * 180.0f;
    if (static const bool el = std::getenv("GOWC_EYELOG") != nullptr; el && g_eyelog_frames2 > 0) {
        --g_eyelog_frames2;
        auto fl = [](const u8* p, u32 off) { return f32(*reinterpret_cast<const be<f32>*>(p + off)); };
        const u8* cut = p8(w32(s, 0xac));
        std::fprintf(stderr, "[cutlook] amount %g mixed %d h2 %u fl2000 %u own %.1f %.1f %.1f %.1f %.1f | cut %08x %.1f %.1f %.1f %.1f %.1f\n",
                     f32(f32at(s, 0xb0)), int(mixed), u32(u16(h16(s, 2))), (u32(g_follow_vols2.flags) & 0x2000) ? 1u : 0u,
                     fl(look, 0), fl(look, 4), fl(look, 8), fl(look, 0x10), fl(look, 0x14), addr_of(cut),
                     cut ? fl(cut, 0) : 0.0f, cut ? fl(cut, 4) : 0.0f, cut ? fl(cut, 8) : 0.0f, cut ? fl(cut, 0x10) : 0.0f, cut ? fl(cut, 0x14) : 0.0f);
    }
    if (f32(f32at(s, 0xb0)) > 0.0f && u16(h16(s, 2)) != 0 && (u32(g_follow_vols2.flags) & 0x2000))
        cam_look_lerp2(f32at(s, 0xb0), look, p8(w32(s, 0xac)), look);
    cam_look_to_mat(mat_at(s, 0x50), reinterpret_cast<const CamLook*>(look));
}

// @gow2 00056840
void follow_water_sound2(u8* s) {
    f32 lvl = f32at(s, 0x128);
    if (u32(g_follow_vols2.flags) & 0x8000)
        lvl = lvl + follow_frame_time2();
    else
        lvl = lvl - follow_frame_time2();
    f32at(s, 0x128) = lvl;
    const f32 top = f32at(p8(g_00821e50), 0x1c);
    if (!(lvl > 0.0f)) lvl = 0.0f;
    if (!(lvl < top)) lvl = top;
    f32at(s, 0x128) = lvl;
    const f32 k = lvl / top;
    u8* g = p8(g_00821e50);
    const s32 v = s32(k * f32(s16(h16(g, 0x14))));
    snd::sound_buses_set(0x39, k * (f32(f32at(g, 0x10)) - 1.0f) + 1.0f, v);
    g = p8(g_00821e50);
    snd::sound_buses_set(2, k * (f32(f32at(g, 0x18)) - 1.0f) + 1.0f, 0);
    snd::sound_buses_set(0x400, 1.0f, v);
}

// @gow2 00058f80
void follow_cam_update2(u8* s) {
    FollowVols2& g = g_follow_vols2;
    bool weighed;
    if (s[0xe4] || s[0]) {
        weighed = true;
        follow_volumes_weigh2(s);
    } else {
        weighed = fader_count_due2();
        if (weighed) follow_volumes_weigh2(s);
    }
    follow_modes_frame2(s);
    u8* def10 = p8(w32(p8(w32(p8(w32(s, 0x15c)), 0x4c)), 0x1c)) + 0x10;
    g.flags_last = u32(g.flags);
    engine::Mat4 turn;
    set_identity(&turn);
    g.flags = u32(w32(def10, 8));
    if (h16(s, 2) != 1 && h16(s, 4) != 3) {
        const s16 pitch = h16(def10, 0xc);
        if (pitch != 0 && pitch != 4) engine::mat_rotate_x(&turn, f32(*reinterpret_cast<be<f32>*>(g_00822544 + 0x74)) * -0.5235988f);
        const s16 yaw = h16(def10, 0xe);
        if (yaw != 0 && yaw != 4) engine::mat_rotate_y(&turn, f32(*reinterpret_cast<be<f32>*>(g_00822544 + 0x70)) * -0.5235988f);
    }
    be<f32> rows[12];
    for (int i = 0; i < 12; ++i) rows[i] = turn.m[i];
    be<f32> q[4], from[4], eased[4];
    math::mat3_to_quat(q, rows);
    for (int i = 0; i < 4; ++i) from[i] = f32at(s, 0xb4 + 4 * i);
    math::quat_slerp2(engine::pc_ease2(0.1f), 0.0f, eased, from, q);
    const f32 x = eased[0], y = eased[1], z = eased[2], w = eased[3];
    f32at(s, 0xc0) = w;
    f32at(s, 0xb4) = x;
    f32at(s, 0xb8) = y;
    f32at(s, 0xbc) = z;
    {
        const f32 x2 = x + x, y2 = y + y, z2 = z + z;
        const f32 xx = x * x2, yy = y * y2, zz = z * z2;
        const f32 xw = x2 * w, zw = z2 * w, xz = x * z2, yw = y2 * w, xy = x * y2, yz = y * z2;
        turn.m[11] = 0.0f;
        turn.m[3] = 0.0f;
        turn.m[7] = 0.0f;
        turn.m[8] = xz + yw;
        turn.m[4] = xy - zw;
        turn.m[9] = yz - xw;
        turn.m[1] = zw + xy;
        turn.m[2] = xz - yw;
        turn.m[6] = yz + xw;
        turn.m[0] = 1.0f - (zz + yy);
        turn.m[10] = 1.0f - (yy + xx);
        turn.m[5] = 1.0f - (zz + xx);
    }
    engine::Mat4 cm;
    render::mat4_mul(&cm, &turn, mat_at(s, 0x50));
    engine::Camera* cam = game_cam(s);
    {
        // PC: the camera options - field of view, distance, nudge, the debug free camera (platform/pc_camera.h
        float m[16], f = f32(f32at(s, 0x40));
        for (int i = 0; i < 16; ++i) m[i] = f32(cm.m[i]);
        const float focus[3] = {f32(f32at(s, 0x10)), f32(f32at(s, 0x14)), f32(f32at(s, 0x18))};
        const float cut = w32(s, 0xac) ? f32(f32at(s, 0xb0)) : 0.0f;
        if (platform::pc_camera::gameplay(m, &f, focus, 1.0f - cut)) {
            engine::Mat4 pc;
            for (int i = 0; i < 16; ++i) pc.m[i] = m[i];
            cam_local_set2(cam, pc);
            cam = game_cam(s);
            cam->fov = f;
        } else {
            cam_local_set2(cam, cm);
            cam = game_cam(s);
            cam->fov = f32(f32at(s, 0x40));
        }
    }
    cam->dirty = u32(cam->dirty) | 1;
    const f32 fs = f32at(s, 0x44);
    f32 base, slope;
    if (u32(g._724) | u32(g._728)) {
        base = 1.3333333f;     // 0x3faaaaaa
        slope = -0.33333325f;  // 0xbeaaaaa8
    } else {
        base = render::gfx_aspect_now() / 1.3333334f;   // 0x3faaaaab
        slope = 1.0f - base;
    }
    render::view_set_viewport(0.0f, 0.0f, 1.0f, 1.0f, std::fmaf(fs, slope, base), 1.0f, ptr<render::View>(u32(w32(s, 0xc))));
    const f32 px = cm.m[12], py = cm.m[13], pz = cm.m[14];
    f32 dy = py - f32(f32at(s, 0x14));
    f32 dx = px - f32(f32at(s, 0x10));
    f32 dz = pz - f32(f32at(s, 0x18));
    const f32 dist = f32(f32at(s, 0x48)) * 16.0f;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        dz = dz * inv;
        dx = dx * inv;
        dy = dy * inv;
    }
    u8* told = p8(w32(s, 0x160));
    const f32 ox = std::fmaf(dist, dx, f32(f32at(s, 0x10)));
    const f32 oy = std::fmaf(dist, dy, f32(f32at(s, 0x14)));
    const f32 oz = std::fmaf(dist, dz, f32(f32at(s, 0x18)));
    std::memcpy(told + 0x10, &cm, 0x30);
    f32at(told, 0x40) = ox;
    f32at(told, 0x44) = oy;
    f32at(told, 0x48) = oz;
    f32at(told, 0x4c) = 1.0f;
    w32(p8(w32(s, 0x160)), 0xc) = 0u;
    follow_water_sound2(s);
    const u32 now = g.flags, changed = now ^ u32(g.flags_last);
    if (now & changed & 0x20000)
        g.water_fx = render::effect_find2("FSE_UnderwaterEffect", cam_mode_level2(p8(w32(s, 0x15c))));
    else if (changed & ~now & 0x20000)
        g.water_fx = 0u;
    if ((u32(g.flags) & 0x20000) && u32(g.water_fx)) {
        const u32 fx = g.water_fx;
        render::render_effect_key_add(ptr<render::RenderEffect>(u32(w32(p8(fx), 8))), 0, fx, 1.0f);
    }
    if (g_00577968 && !weighed) follow_volumes_weigh2(s);
    {
        static const int every = [] { const char* e = std::getenv("GOWC_CAMLOG"); return e ? std::atoi(e) : 0; }();
        static int cnt = 0;
        if (every && ++cnt % every == 0) {
            u8* md = p8(w32(s, 0x15c));
            u8* dd = p8(w32(p8(w32(md, 0x4c)), 0x1c));
            f32 fc[5];
            b130_fade_dump(fc);
            std::printf("[cam] %d pos %.1f %.1f %.1f fwd %.2f %.2f %.2f fov %.3f focus %.1f %.1f %.1f def %08x fl %08x blends %08x fade %g (%.2f %.2f %.2f %.2f)\n",
                        cnt, f32(cm.m[12]), f32(cm.m[13]), f32(cm.m[14]), f32(cm.m[8]), f32(cm.m[9]), f32(cm.m[10]), f32(f32at(s, 0x40)), f32(f32at(s, 0x10)),
                        f32(f32at(s, 0x14)), f32(f32at(s, 0x18)), addr_of(dd), u32(g.flags), u32(w32(s, 0xa0)), fc[4], fc[0], fc[1], fc[2], fc[3]);
            if (u32 e = g_0057795c) std::printf("[cam]  ent %08x %.1f %.1f %.1f\n", e, f32(f32at(p8(e), 0x64)), f32(f32at(p8(e), 0x68)), f32(f32at(p8(e), 0x6c)));
            std::fflush(stdout);
        }
    }
    s[0] = 0;
    s[0xe4] = 0;
    camera_sway_frame2(ptr<render::CameraSwayFx>(u32(g_0058cd98)));
}

// PC: photo mode's camera (platform/pc_camera.h), from the playing frame while the world is held: the follow camera's
void pc_photo_camera_frame2() {
    u8* s = ptr<u8>(u32(g_follow_vols2.state));
    engine::Camera* c = s ? game_cam(s) : nullptr;
    if (!c || s16(c->joint) != -1) {
        platform::pc_camera::photo_abort();
        return;
    }
    float m[16], f = f32(c->fov);
    for (int i = 0; i < 16; ++i) m[i] = f32(c->local.m[i]);
    if (!platform::pc_camera::photo_frame(m, &f)) return;
    engine::Mat4 pc;
    for (int i = 0; i < 16; ++i) pc.m[i] = m[i];
    cam_local_set2(c, pc);
    c->fov = f;
    c->dirty = u32(c->dirty) | 1;
}

// @gow2 000596b0
void follow_cam_frame2(u8* s) {
    follow_cam_restore_local2(s);
    engine::channel_set_set_desc(follow_pad_channels2(), &g_pad_desc2);
    follow_cam_update2(s);
    follow_cam_keep_local2(s);
    follow_cam_shake2(s);
}

namespace {
// @gow2 0039f61c
void follow_handle_tick2(u8* o) { follow_cam_frame2(p8(w32(o, 0x50))); }

// @gow2 0039da08
void follow_handle_release2(u8* o) {
    if (const u32 st = w32(o, 0x50)) {
        follow_cam_destruct2(p8(st));
        mem::free(p8(st));
    }
    w32(o, 0x50) = 0u;
}
}

// @gow2 0039f628
void follow_cam_handle_run2(u8* o) {
    if (!w32(o, 0x50)) {
        auto* st = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), 0x1f4, 0x10));
        follow_cam_construct2(st);
        w32(o, 0x50) = addr_of(st);
    }
    w32(o, 0x48) = fn_addr(follow_handle_release2);
    if (!(u16(*reinterpret_cast<be<u16>*>(o + 4)) & 4)) return;
    if (const u32 in = w32(o, 0x18); in && (u16(*ptr<be<u16>>(in + 4)) & 1)) return;
    w32(o, 0x3c) = fn_addr(follow_handle_tick2);
    if (h16(o, 0x2a) < 0) return;
    follow_cam_frame2(p8(w32(o, 0x50)));
}

}

namespace gowc::game {

// @gow2 00097218
void pad_channels_hold_reset2(u8* p) {
    const f32 a = f32(*reinterpret_cast<be<f32>*>(p + 0xb8));
    const f32 d = f32(*reinterpret_cast<be<f32>*>(p + 0xc4));
    const f32 c = f32(*reinterpret_cast<be<f32>*>(p + 0xc0));
    *reinterpret_cast<be<u32>*>(p + 0x118) = 0u;
    const f32 src = f32(*ptr<be<f32>>(u32(*reinterpret_cast<be<u32>*>(p + 4)) + 0x40));
    const f32 b = f32(*reinterpret_cast<be<f32>*>(p + 0xbc));
    *reinterpret_cast<be<f32>*>(p + 0x11c) = src;
    *reinterpret_cast<be<f32>*>(p + 0x120) = a;
    *reinterpret_cast<be<f32>*>(p + 0x12c) = d;
    *reinterpret_cast<be<f32>*>(p + 0x124) = b;
    *reinterpret_cast<be<f32>*>(p + 0x128) = c;
}

// @gow2 000573c4
void cam_controls_hold2(s32 frames) {
    if (!u32(g_00577968)) return;
    pad_channels_hold_reset2(reinterpret_cast<u8*>(follow_pad_channels2()));
    g_follow_vols2.hold = frames;
}

// @gow2 0004475c
void controls_lock_set2(s32 which, s32 on) {
    auto* v = reinterpret_cast<be<s32>*>(&g_00576758);
    v[0] = 0;
    v[1 + which] = on;
    if (s32(v[2]) != 0 || s32(v[1]) != 0) {
        v[0] = 1;
        return;
    }
    cam_controls_hold2(2);
}

// @gow2 0008a670
s32 sphere_in_view2(engine::Vec4 s) {
    const u32 st = g_follow_vols2.state;
    if (!st) return 0;
    auto* v = ptr<render::View>(u32(*ptr<be<u32>>(st + 0xc)));
    if (!v) return 0;
    const f32 r = s.w;
    engine::Vec4 c;
    render::view_to_camera2(&c, v, engine::Vec4{f32(s.x), f32(s.y), f32(s.z), 1.0f});
    const f32 x = c.x, y = c.y, z = c.z;
    if (z - r >= f32(v->near_plane)) return 0;
    if (r + z <= f32(v->far_plane)) return 0;
    if (z * f32(v->planes[0].z) <= std::fabs(x * f32(v->planes[0].x)) - r) return 0;
    return z * f32(v->planes[1].z) <= std::fabs(y * f32(v->planes[1].y)) - r ? 0 : 1;
}

}

namespace gowc::game {
u32 object_level2(u32 obj);
void follow_list_level_gone2(u8* list, u32 level);   // 0x60e00

// @gow2 00059cf4
void follow_cam_level_gone2(u8* s, u32 level) {
    if (const u32 cam = w32(s, 8)) {
        if (const u32 o = w32(p8(cam), 0x18); o && object_level2(o) == level) w32(s, 8) = 0u;
    }
    follow_list_level_gone2(g_005774f0, level);
    for (u32 b = w32(s, 0xa0); b;) {
        u8* bl = p8(b);
        const u32 next = w32(bl, 0);
        const u32 mode = w32(bl, 0x14);
        if (object_level2(w32(p8(w32(p8(mode), 0x4c)), 0x18)) == level) {
            if (mode == u32(w32(s, 0x15c))) {
                follow_cam_reset2(s, nullptr);
                return;
            }
            blend_walk2(s);
            blend_remove2(s, bl);
            blend_walk2(s);
        }
        b = next;
    }
}

// @gow2 00059e98
void follow_cam_level_gone_any2(engine::ObjClass* level) {
    if (const u32 s = g_follow_vols2.state) follow_cam_level_gone2(p8(s), addr_of(level));
}

}
