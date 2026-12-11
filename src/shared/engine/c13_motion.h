#pragma once
#include <cmath>

#include "gow1/engine/object.h"

namespace gowc::engine {

using ForceSphereFn = void(f32 t, Vec4* out, Vec4 a, Vec4 b, u8* pos_src, u8* vel_src, u8* pos_dst, u8* vel_dst,
                           s32 pos_qw, s32 vel_qw, s32 n);
using ForceChainFn = void(Vec4 a, Vec4 b, u8* pos_src, u8* vel_src, u8* scratch, s32 pos_qw, s32 vel_qw, s32 n);
using ForceChainEndFn = void(f32 t, Vec4* out, Vec4 a, Vec4 b, u8* pos_src, u8* vel_src, u8* pos_dst,
                             u8* vel_dst, u8* scratch, s32 pos_qw, s32 vel_qw, s32 n);

struct ForceEntry {
    Vec4 a;                               // 0x00
    Vec4 b;                               // 0x10
    bfn<ForceSphereFn> old_fn;            // 0x20
    bfn<ForceSphereFn> new_fn;            // 0x24
    bfn<ForceChainFn> chain_first;        // 0x28
    bfn<ForceChainFn> chain_mid;          // 0x2c
    bfn<ForceChainEndFn> end_old;         // 0x30
    bfn<ForceChainEndFn> end_new;         // 0x34
};
GOWC_SIZE(ForceEntry, 0x38);

s32 force_entry_make(u8* f, ForceEntry* out);

void particles_place_new(f32 t, Vec4* out, u8* pos_src, u8* vel_src, u8* pos_dst, u8* vel_dst, s32 pos_qw,
                         s32 vel_qw, s32 n);
void particles_move(f32 step, Vec4* out, u8* pos_src, u8* vel_src, u8* pos_dst, u8* vel_dst, s32 pos_qw,
                    s32 vel_qw, s32 n);

struct Sphere {
    f32 x, y, z, r;
};

inline Sphere sphere_of(const Vec4& v) { return {v.x, v.y, v.z, v.w}; }

inline Sphere sphere_merge(const Sphere& a, const Sphere& b) {
    const f32 dy = a.y - b.y, dx = a.x - b.x, dz = a.z - b.z;
    const f32 d = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (a.r + d <= b.r) return b;
    if (d + b.r <= a.r) return a;
    f32 nx = dx, ny = dy, nz = dz;
    if (d != 0.0f) {
        const f32 inv = 1.0f / d;
        nz = dz * inv;
        nx = dx * inv;
        ny = dy * inv;
    }
    const f32 t = ((a.r - b.r) + d) * 0.5f;
    const f32 r = (d + (a.r + b.r)) * 0.5f;
    return {std::fmaf(nx, t, b.x), std::fmaf(ny, t, b.y), std::fmaf(nz, t, b.z), r};
}

inline s32 field_stride(const u8* fmt, u8 code) { return (code & 3) < 2 ? fmt[9 + (code & 3)] : 0; }

}
