#include "platform/pc_camera.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include "platform/settings.h"

namespace gowc::platform::pc_camera {
namespace {

namespace st = gowc::platform::settings;

constexpr float kPi = 3.14159265f;

struct V3 { float x, y, z; };
V3 row(const float* m, int r) { return {m[r * 4], m[r * 4 + 1], m[r * 4 + 2]}; }
void set_row(float* m, int r, V3 v) { m[r * 4] = v.x, m[r * 4 + 1] = v.y, m[r * 4 + 2] = v.z; }
V3 add(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
V3 sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
V3 mul(V3 a, float k) { return {a.x * k, a.y * k, a.z * k}; }
float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
float len(V3 a) { return std::sqrt(dot(a, a)); }
V3 norm(V3 a) {
    const float l = len(a);
    return l > 1e-12f ? mul(a, 1.0f / l) : a;
}
void orthonormal(float* m) {
    const V3 z = norm(row(m, 2));
    const V3 x = norm(cross(row(m, 1), z));
    const V3 y = cross(z, x);
    set_row(m, 0, x), set_row(m, 1, y), set_row(m, 2, z);
}
bool finite(const float* m) {
    for (int i = 0; i < 16; ++i)
        if (!std::isfinite(m[i])) return false;
    return true;
}

}

bool gameplay(float m[16], float* fov, const float* focus, float weight) {
    if (!finite(m) || !std::isfinite(*fov)) return false;
    weight = std::isfinite(weight) ? std::clamp(weight, 0.0f, 1.0f) : 1.0f;
    float orig[16], orig_fov = *fov;
    std::memcpy(orig, m, sizeof orig);
    bool changed = false;
    const int dist = st::get(st::kCameraDistance);
    if (focus && dist != 100) {
        const V3 f{focus[0], focus[1], focus[2]};
        set_row(m, 3, add(f, mul(sub(row(m, 3), f), float(dist) / 100.0f)));
        changed = true;
    }
    const int fov_pct = st::get(st::kCameraFov);
    if (fov_pct != 100 && *fov > 0.0f && *fov < kPi) {
        const float t = std::tan(*fov * 0.5f) * float(fov_pct) / 100.0f;
        *fov = 2.0f * std::atan(t);
        changed = true;
    }
    if (changed && weight < 1.0f) {
        for (int i = 0; i < 16; ++i) m[i] = orig[i] + (m[i] - orig[i]) * weight;
        orthonormal(m);
        *fov = orig_fov + (*fov - orig_fov) * weight;
        changed = weight > 0.0f;
        if (!changed) std::memcpy(m, orig, sizeof orig), *fov = orig_fov;
    }
    return changed;
}

}
