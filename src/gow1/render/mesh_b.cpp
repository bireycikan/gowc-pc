#include <cmath>

#include "gowc/types.h"

extern "C" {
extern gowc::u8 g_00810638[];
}

namespace gowc::render {

namespace {
void box_corner(const be<f32>* box, u32 k, f32& x, f32& y, f32& z) {
    x = (k & 4) ? f32(box[0]) : f32(box[3]);
    y = (k & 2) ? f32(box[1]) : f32(box[4]);
    z = (k & 1) ? f32(box[2]) : f32(box[5]);
}
}

// @gow1 002d39b0 @gow2 001f6450
be<f32>* bounds_project(be<f32>* out, const be<f32>* box, const be<f32>* m) {
    const auto* empty = reinterpret_cast<const be<u32>*>(g_00810638 + 0x18);
    auto* o = reinterpret_cast<be<u32>*>(out);
    o[2] = u32(empty[2]);
    o[3] = u32(empty[3]);
    o[0] = u32(empty[0]);
    o[1] = u32(empty[1]);
    o[4] = u32(empty[4]);
    o[5] = u32(empty[5]);
    for (u32 k = 0; k < 8; ++k) {
        f32 x, y, z;
        box_corner(box, k, x, y, z);
        const f32 w0 = std::fmaf(x, m[3], y * f32(m[7]));
        const f32 x0 = std::fmaf(x, m[0], y * f32(m[4]));
        const f32 y0 = std::fmaf(x, m[1], y * f32(m[5]));
        const f32 z0 = std::fmaf(x, m[2], y * f32(m[6]));
        const f32 w = std::fmaf(z, m[11], w0) + f32(m[15]);
        const f32 px0 = std::fmaf(z, m[8], x0) + f32(m[12]);
        const f32 py0 = std::fmaf(z, m[9], y0) + f32(m[13]);
        const f32 pz0 = std::fmaf(z, m[10], z0) + f32(m[14]);
        const f32 inv = 1.0f / w;
        const f32 px = px0 * inv, pz = pz0 * inv, py = py0 * inv;
        if (f32(out[0]) > px) out[0] = px;
        if (!(py >= f32(out[1]))) out[1] = py;
        if (!(pz >= f32(out[2]))) out[2] = pz;
        if (f32(out[3]) < px) out[3] = px;
        if (!(f32(out[4]) >= py)) out[4] = py;
        if (!(f32(out[5]) >= pz)) out[5] = pz;
    }
    return out;
}

// @gow1 002d3c60 @gow2 001f6700
be<f32>* bounds_face_transform(be<f32>* out, const be<f32>* box, const be<f32>* m, s32 face) {
    static constexpr s32 kOtherAxes[3][2] = {{1, 2}, {0, 2}, {0, 1}};   // 0x479ed0
    const s32 axis = face >> 1;
    const u32 side = u32(face) & 1;
    const s32 u = kOtherAxes[axis][0], v = kOtherAxes[axis][1];
    f32 c[3] = {0.0f, 0.0f, 0.0f};
    c[axis] = box[side * 3 + u32(axis)];
    c[u] = box[u];
    c[v] = box[v];
    const auto* empty = reinterpret_cast<const be<u32>*>(g_00810638 + 0x18);
    auto* o = reinterpret_cast<be<u32>*>(out);
    o[0] = u32(empty[0]);
    o[1] = u32(empty[1]);
    o[2] = u32(empty[2]);
    o[3] = u32(empty[3]);
    o[4] = u32(empty[4]);
    o[5] = u32(empty[5]);
    for (u32 k = 0; k < 4; ++k) {
        if (k != 0) {
            c[u] = box[(k & 2) ? u + 3 : u];
            c[v] = box[(k & 1) ? v + 3 : v];
        }
        const f32 px = std::fmaf(c[2], m[6], std::fmaf(c[0], m[0], c[1] * f32(m[3]))) + f32(m[9]);
        const f32 py = std::fmaf(c[2], m[7], std::fmaf(c[0], m[1], c[1] * f32(m[4]))) + f32(m[10]);
        const f32 pz = std::fmaf(c[2], m[8], std::fmaf(c[0], m[2], c[1] * f32(m[5]))) + f32(m[11]);
        if (px < f32(out[0])) out[0] = px;
        if (!(py >= f32(out[1]))) out[1] = py;
        if (!(pz >= f32(out[2]))) out[2] = pz;
        if (f32(out[3]) < px) out[3] = px;
        if (f32(out[4]) < py) out[4] = py;
        if (k != 3 ? f32(out[5]) < pz : !(f32(out[5]) >= pz)) out[5] = pz;
    }
    return out;
}

}
