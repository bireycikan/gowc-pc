#include <cmath>

#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/render/view.h"

namespace gowc::engine {
struct ObjClass;
void anim_player_seek2(void* anim, f32 time);   // 0x20e36c
void anim_player_update2(Obj* anim);            // 0x20e67c
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);   // 0x20f384
}

extern "C" {
extern gowc::u8 g_007f2e3c[8];
}

namespace gowc::engine {

namespace {
u32 word(u32 a) { return *ptr<be<u32>>(a); }
f32 fl(const u8* p, u32 off) { return f32(*reinterpret_cast<const be<f32>*>(p + off)); }
void setf(u8* p, u32 off, f32 v) { *reinterpret_cast<be<f32>*>(p + off) = v; }
}

// @gow2 0027f814
void render_viewports_zoom_c15(ObjClass*, u32 mode, f32 scale) {
    const u32 head = addr_of(g_007f2e3c);
    for (u32 l = word(head); l != head; l = word(l)) {
        auto* v = ptr<render::View>(word(l + 8));
        const f32 x0 = std::fmaf(f32(v->vp_x0) - 0.5f, scale, 0.5f);
        const f32 y0 = std::fmaf(scale, f32(v->vp_y0) - 0.5f, 0.5f);
        const f32 x1 = std::fmaf(scale, f32(v->vp_x1) - 0.5f, 0.5f);
        const f32 y1 = std::fmaf(scale, f32(v->vp_y1) - 0.5f, 0.5f);
        render::view_set_viewport(x0, y0, x1, y1, 1.0f, 1.0f, v);
        v->_3a4 = mode;
    }
}

// @gow2 00283048
void anim_list_restart_c15(u8* o) {
    const u32 list = word(addr_of(o) + 0xd0);
    const s32 count = s32(word(list + 4));
    for (s32 i = 0; i < count; ++i) {
        const u32 l = word(addr_of(o) + 0xd0);
        const u32 e = word(word(l + 8) + u32(i) * 4);
        auto* anim = ptr<Obj>(word(e + 0x4c));
        if (!anim) continue;
        anim_play_clip2(-1.0f, anim, 0, nullptr, 0, 1, 0);
        anim_player_seek2(anim, 0.0f);
        setf(reinterpret_cast<u8*>(anim), 0x2c, 1.0f);
        anim_player_update2(anim);
    }
}

// @gow2 002b8174
void mat4_axis_rotation_full_c15(Mat4* out, const f32* axis, f32 angle) {
    const f32 z = axis[2], y = axis[1], x = axis[0];
    const f32 c = math::sin_cos(angle, 1);
    const f32 s = math::sin_cos(angle, 0);
    const f32 t = 1.0f - c;
    const f32 sz = z * s, sx = x * s, sy = y * s;
    const f32 xt = x * t, yt = y * t, zt = z * t;
    const f32 xy = y * xt, xz = z * xt, yz = z * yt;
    out->m[3] = 0.0f;
    out->m[0] = std::fmaf(x, xt, c);
    out->m[4] = xy - sz;
    out->m[1] = xy + sz;
    out->m[2] = xz - sy;
    out->m[5] = std::fmaf(y, yt, c);
    out->m[6] = yz + sx;
    out->m[7] = 0.0f;
    out->m[8] = xz + sy;
    out->m[9] = yz - sx;
    out->m[10] = std::fmaf(z, zt, c);
    out->m[11] = 0.0f;
    out->m[12] = 0.0f;
    out->m[15] = 1.0f;
    out->m[14] = 0.0f;
    out->m[13] = 0.0f;
}

// @gow2 002b853c
f32 mat4_inverse_affine_det_c15(const Mat4* in, Mat4* out) {
    const f32 a = in->m[0], b = in->m[1], c = in->m[2];
    const f32 d = in->m[4], e = in->m[5], f = in->m[6];
    const f32 g = in->m[8], h = in->m[9], k = in->m[10];
    const f32 tx = in->m[12], ty = in->m[13], tz = in->m[14];
    auto fmsub = [](f32 x, f32 y, f32 z) { return std::fmaf(x, y, -z); };
    f32 r00 = fmsub(k, e, h * f), r01 = fmsub(h, c, k * b), r02 = fmsub(f, b, e * c);
    f32 r10 = fmsub(g, f, k * d), r11 = fmsub(k, a, g * c), r12 = fmsub(d, c, f * a);
    f32 r20 = fmsub(h, d, g * e), r21 = fmsub(g, b, h * a), r22 = fmsub(e, a, d * b);
    const f32 det = std::fmaf(r20, c, std::fmaf(r00, a, r10 * b));
    const f32 inv = 1.0f / det;
    r00 *= inv, r01 *= inv, r02 *= inv;
    r10 *= inv, r11 *= inv, r12 *= inv;
    r20 *= inv, r21 *= inv, r22 *= inv;
    const f32 zero = inv * 0.0f;
    out->m[4] = r10, out->m[0] = r00, out->m[1] = r01, out->m[2] = r02, out->m[3] = zero;
    out->m[7] = zero, out->m[5] = r11, out->m[6] = r12;
    out->m[8] = r20, out->m[9] = r21, out->m[11] = zero, out->m[10] = r22;
    out->m[12] = -std::fmaf(tz, r20, std::fmaf(tx, r00, ty * r10));
    out->m[15] = 1.0f;
    out->m[13] = -std::fmaf(tz, r21, std::fmaf(tx, r01, ty * r11));
    out->m[14] = -std::fmaf(tz, r22, std::fmaf(tx, r02, ty * r12));
    return det;
}

// @lib gow2 004f4ea8 not

}
