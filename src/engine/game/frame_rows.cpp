#include "engine/game/frame_rows.h"

#include <cmath>

namespace gowc::engine {

namespace {
struct V3 {
    f32 x, y, z;
};
V3 norm3(f32 x, f32 y, f32 z) {
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (len == 0.0f) return V3{x, y, z};
    const f32 inv = 1.0f / len;
    return V3{x * inv, y * inv, z * inv};
}
}

void frame_from_forward(be<f32>* m) {
    const f32 m8 = m[8], m9 = m[9], m10 = m[10];
    const V3 rt = norm3(m9 * 0.0f - m10, std::fmaf(m10, 0.0f, -(m8 * 0.0f)), m8 - m9 * 0.0f);
    const f32 rx = rt.x, ry = rt.y, rz = rt.z;
    const V3 u = norm3(std::fmaf(ry, m10, -(rz * m9)), std::fmaf(rz, m8, -(rx * m10)), std::fmaf(rx, m9, -(ry * m8)));
    m[4] = u.x;
    m[5] = u.y;
    m[6] = u.z;
    m[7] = 0.0f;
    const f32 ux = u.x, uy = u.y, uz = u.z;
    const V3 r = norm3(std::fmaf(uy, m10, -(uz * m9)), std::fmaf(uz, m8, -(ux * m10)), std::fmaf(ux, m9, -(uy * m8)));
    m[0] = r.x;
    m[1] = r.y;
    m[2] = r.z;
    m[3] = 0.0f;
}

void frame_face_flat(be<f32>* m, f32 nx, f32 nz) {
    f32 fx = nx, fy = 0.0f, fz = nz;
    const f32 len = std::sqrt(std::fmaf(nz, nz, std::fmaf(nx, nx, 0.0f)));
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        fz = nz * inv;
        fx = nx * inv;
        fy = inv * 0.0f;
    }
    m[8] = fx;
    m[9] = fy;
    m[10] = fz;
    m[11] = 0.0f;
    frame_from_forward(m);
}

}
