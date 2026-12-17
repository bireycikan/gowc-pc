#include "gow1/engine/model_obj.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "gow1/engine/level_set.h"
#include "gow1/engine/world_level.h"
#include "gow1/render/view.h"

namespace gowc::engine {

// @gow1 00192fb0 @gow2 00288f5c
Mat4* model_matrix_fix(Mat4* m, u64 bits) {
    const f32 s0 = g_model_pass.scale;
    if (bits & kModelMaskScaleOnly) {
        m->m[0] = s0;
        m->m[1] = 0.0f;
        m->m[2] = 0.0f;
        m->m[3] = 0.0f;
        m->m[4] = 0.0f;
        m->m[5] = f32(g_model_pass.scale);
        m->m[7] = 0.0f;
        m->m[6] = 0.0f;
        m->m[8] = 0.0f;
        m->m[11] = 0.0f;
        m->m[10] = f32(g_model_pass.scale);
        m->m[9] = 0.0f;
    }
    if (bits & kModelMaskBillboard) {
        static const bool scale_log = std::getenv("GOWC_SCALELOG") != nullptr;
        if (scale_log && !(f32(g_model_pass.scale) < 1e4f))
            std::fprintf(stderr, "scalelog fix: scale %g bits %016llx t %g %g %g\n", f32(g_model_pass.scale),
                         (unsigned long long)bits, f32(m->m[12]), f32(m->m[13]), f32(m->m[14]));
        Mat4 t;
        for (u32 i = 4; i < 16; ++i) t.m[i] = m->m[i];
        auto M = [&](u32 i) { return f32(m->m[i]); };
        t.m[2] = std::fmaf(M(4), M(13), -(M(5) * M(12)));
        t.m[0] = std::fmaf(M(14), M(5), -(M(6) * M(13)));
        t.m[1] = std::fmaf(M(6), M(12), -(M(14) * M(4)));
        t.m[3] = 0.0f;
        Mat4 o;
        mat4_orthonormalize(&o, &t);
        for (u32 row = 0; row < 3; ++row) {
            const f32 s = g_model_pass.scale;
            for (u32 c = 0; c < 4; ++c) m->m[row * 4 + c] = s * f32(o.m[row * 4 + c]);
        }
    }
    return m;
}

// @gow1 001a21e8 @gow2 00298e44
u32 sphere_in_view(f32 x, f32 y, f32 z, f32 r, const render::View* v) {
    const f32 back = z - r;
    const f32 nearp = v->near_plane;
    if (back >= nearp) return 0x80000000u;
    const f32 front = z + r;
    const f32 farp = v->far_plane;
    if (front <= farp) return 0x80000000u;
    if (back < farp && farp * 0.5f > front) return 0x80000000u;
    if (std::fmaf(z, v->planes[0].z, r) <= std::fabs(x * f32(v->planes[0].x))) return 0x80000000u;
    if (std::fmaf(z, v->planes[1].z, r) <= std::fabs(y * f32(v->planes[1].y))) return 0x80000000u;
    if (nearp < front) return 0x20;
    if (std::fmaf(z, v->planes[2].z, -r) <= std::fabs(x * f32(v->planes[2].x))) return 2;
    return std::fmaf(z, v->planes[3].z, -r) <= std::fabs(y * f32(v->planes[3].y)) ? 8 : 0;
}

}
