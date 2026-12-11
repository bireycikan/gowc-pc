#include "gow1/fx/weather.h"

#include <cmath>
#include <initializer_list>

#include "gow1/engine/c13_part.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/object.h"
#include "gow1/fx/particle_iter.h"
#include "gow1/magic/magic.h"
#include "gow1/mem/heap.h"
#include "gow1/particle/particle_writer.h"

extern "C" {
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::be<gowc::u32> g_006d0a24;
}

namespace gowc::media {
void random_vec4(be<f32>* out);
}

namespace gowc::fx {

using engine::C13Part;
using engine::C4Obj;
using engine::Instance;
using engine::ObjClass;
using engine::ObjHdr;
using engine::Vec4;

namespace {

struct RandBox {
    be<f32> seed[4];   // 0x00
    be<f32> lo[4];     // 0x10
    be<f32> size[4];   // 0x20
};
GOWC_SIZE(RandBox, 0x30);

struct RandBoxStatic {
    u8 made;           // 0x00
    u8 _pad[7];
    RandBox box;       // 0x08
};
GOWC_SIZE(RandBoxStatic, 0x38);

}

struct WeatherJitter {
    RandBoxStatic embers;     // 0x00
    RandBoxStatic plankton;   // 0x38
    RandBoxStatic snow;       // 0x70
};
GOWC_SIZE(WeatherJitter, 0xa8);
WeatherJitter g_weather_jitter;   // @gow1 0053afa8

struct Weather {
    Vec4 pos;                  // 0x00
    Vec4 moved;                // 0x10
    Vec4 _20;                  // 0x20
    Vec4 box_lo;               // 0x30
    Vec4 box_hi;               // 0x40
    Vec4 origin;               // 0x50
    Vec4 area_lo;              // 0x60
    Vec4 area_hi;              // 0x70
    bep<const u8> def;         // 0x80
    bep<Instance> system;      // 0x84
    bep<C13Part> part;         // 0x88
    bep<C4Obj> obj;            // 0x8c
    be<f32> fade;              // 0x90
    be<f32> size;              // 0x94
};
GOWC_SIZE(Weather, 0x98);

namespace {

const be<f32>& def_f(const Weather* s, u32 off) { return *reinterpret_cast<const be<f32>*>(s->def.get() + off); }

f32 lt_pick(f32 a, f32 b) { return a < b ? a : b; }
f32 gt_pick(f32 a, f32 b) { return a > b ? a : b; }

f32 stir(f32 x) {
    const s32 n = s32(std::fmaf(x, 65536.0f, 0.5f));
    const s32 m = s32(u32(n) * 75u);
    return f32(m % 65537) * (1.0f / 65536.0f);
}

void rand_box_next(RandBox& b, f32 out[4]) {
    for (int k = 0; k < 4; ++k) out[k] = std::fmaf(f32(b.seed[k]), f32(b.size[k]), f32(b.lo[k]));
    f32 next[4];
    for (int k = 0; k < 4; ++k) next[k] = stir(b.seed[k]);
    for (int k = 0; k < 4; ++k) b.seed[k] = next[k];
}

void rand_box_set(RandBox& b, const f32 lo[4], const f32 size[4]) {
    for (int k = 0; k < 4; ++k) {
        b.lo[k] = lo[k];
        b.size[k] = size[k];
    }
}

ObjClass* class_of(ObjHdr* o) { return engine::obj_class_of(o); }
bool active(ObjHdr* o) { return u16(o->state) & engine::kObjStateActive; }
void activate(ObjHdr* o) { class_of(o)->vt->activate(class_of(o), o); }
void deactivate(ObjHdr* o) { class_of(o)->vt->deactivate(class_of(o), o); }

}

// @gow1 0009e528
Vec4* weather_gravity(Vec4* out, const Weather*) {
    out->w = 0.0f;
    out->y = -10.0f;
    out->x = 0.0f;
    out->z = 0.0f;
    return out;
}

namespace {

void writer_fill(particle::ParticleWriter& w, Weather* s, RandBox& box, bool rain_dir, const f32 dir[3]) {
    particle::writer_begin(&w, s->part.get(), s32(s->part->max_count));
    while (s32(w.count) != 0) {
        *particle::writer_field(w, w.format.get()[0], 0xfc) = f32(w.birth) + 0.0f;
        f32 p[4];
        rand_box_next(box, p);
        be<f32>* pos = particle::writer_field(w, w.format.get()[1], 0xf0);
        pos[2] = p[2];
        pos[0] = p[0];
        pos[1] = p[1];
        be<f32>* vel = particle::writer_field(w, w.format.get()[2], 0xf0);
        vel[2] = 0.0f;
        vel[0] = 0.0f;
        vel[1] = 0.0f;
        if (rain_dir) {
            be<f32>* d = particle::writer_field(w, w.format.get()[6], 0xf0);
            d[2] = dir[2];
            d[0] = dir[0];
            d[1] = dir[1];
        }
        particle::writer_advance(w);
    }
}

void box_generator(RandBox& b, const Weather* s) {
    const f32 lo[4] = {s->box_lo.x, s->box_lo.y, s->box_lo.z, s->box_lo.w};
    const f32 size[4] = {f32(s->box_hi.x) - lo[0], f32(s->box_hi.y) - lo[1], f32(s->box_hi.z) - lo[2],
                         f32(s->box_hi.w) - lo[3]};
    media::random_vec4(b.seed);
    rand_box_set(b, lo, size);
}

}

// @gow1 0009ebd8
void weather_rain_init(Weather* s) {
    RandBox box;
    box_generator(box, s);
    const u8* def = s->def.get();
    Vec4 g;
    weather_gravity(&g, s);
    const f32 dy = -f32(*reinterpret_cast<const be<f32>*>(def + 8)) + f32(g.y);
    const f32 dx = -f32(*reinterpret_cast<const be<f32>*>(def + 4)) + f32(g.x);
    const f32 dz = -f32(*reinterpret_cast<const be<f32>*>(def + 0xc)) + f32(g.z);
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    f32 dir[3] = {dx, dy, dz};
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        dir[2] = dz * inv;
        dir[0] = dx * inv;
        dir[1] = dy * inv;
    }
    particle::ParticleWriter w;
    writer_fill(w, s, box, true, dir);
}

// @gow1 000a1f08 @gow2-twin 001411d4 @gow1 000a1bc4
void weather_snow_init(Weather* s) {
    RandBox box;
    box_generator(box, s);
    particle::ParticleWriter w;
    writer_fill(w, s, box, false, nullptr);
}

// @gow1 000a186c
void weather_dust_init(Weather* s) {
    RandBox box;
    box_generator(box, s);
    particle::ParticleWriter w;
    writer_fill(w, s, box, false, nullptr);
    auto* def = const_cast<engine::C13Obj*>(engine::c13_def(s->part.get()));
    def->flags = u32(def->flags) | 0x2000;
}

// @gow1 000a153c
void weather_embers_init(Weather* s) {
    RandBox box;
    const f32 lo[4] = {s->box_lo.x, s->box_lo.y, s->box_lo.z, 0.0f};
    const f32 size[4] = {f32(s->box_hi.x) - lo[0], f32(s->box_hi.y) - lo[1], f32(s->box_hi.z) - lo[2], 1.0f};
    media::random_vec4(box.seed);
    rand_box_set(box, lo, size);
    particle::ParticleWriter w;
    writer_fill(w, s, box, false, nullptr);
}

// @gow1 000a0e5c
void weather_groundfog_init(Weather* s) {
    const u8* def = s->def.get();
    const f32 ax = *reinterpret_cast<const be<f32>*>(def + 0x10);
    const f32 az = *reinterpret_cast<const be<f32>*>(def + 0x18);
    const f32 hx = (ax * 0.5f) * 16.0f, lx = (ax * -0.5f) * 16.0f;
    const f32 hz = (az * 0.5f) * 16.0f, lz = (az * -0.5f) * 16.0f;
    const f32 diag = std::sqrt(std::fmaf(ax, ax, az * az)) * 16.0f;
    s->box_hi.x = hx;
    s->box_hi.y = 9.6f;
    s->box_hi.z = hz;
    s->box_hi.w = 0.0f;
    s->box_lo.x = lx;
    s->box_lo.y = 6.4f;
    s->box_lo.z = lz;
    s->box_lo.w = 0.0f;
    s->_20.x = 0.0f;
    s->_20.w = diag;
    s->_20.y = 0.0f;
    s->_20.z = 0.0f;

    const f32 lo_x = s->box_lo.x, lo_y = s->box_lo.y, lo_z = s->box_lo.z;
    const f32 sx = f32(s->box_hi.x) - lo_x, sy = f32(s->box_hi.y) - lo_y, sz = f32(s->box_hi.z) - lo_z;
    RandBox start, walk;
    box_generator(start, s);
    media::random_vec4(walk.seed);
    const f32 walk_lo[4] = {-8.0f, -1.6f, -8.0f, 0.0f};
    const f32 walk_size[4] = {16.0f, 3.2f, 16.0f, 0.0f};
    rand_box_set(walk, walk_lo, walk_size);

    f32 p[4];
    rand_box_next(start, p);
    particle::ParticleWriter w;
    particle::writer_begin(&w, s->part.get(), s32(s->part->max_count));
    while (s32(w.count) != 0) {
        *particle::writer_field(w, w.format.get()[0], 0xfc) = f32(w.birth) + 0.0f;
        for (u8 field : {u8(1), u8(2)}) {
            be<f32>* v = particle::writer_field(w, w.format.get()[field], 0xf0);
            v[2] = p[2];
            v[0] = p[0];
            v[1] = p[1];
        }
        f32 st[4];
        rand_box_next(walk, st);
        f32 y = p[1] + st[1];
        const f32 x = p[0] + st[0];
        const f32 z = p[2] + st[2];
        y = gt_pick(y, s->box_lo.y);
        y = lt_pick(y, s->box_hi.y);
        p[1] = y;
        p[0] = x;
        p[2] = z;
        f32 wx = x, wy = y, wz = z;
        if (f32(s->box_hi.x) < x) wx = x - sx;
        if (y > f32(s->box_hi.y)) wy = y - sy;
        if (z > f32(s->box_hi.z)) wz = z - sz;
        if (wx < f32(s->box_lo.x)) wx = wx + sx;
        if (wy < f32(s->box_lo.y)) wy = wy + sy;
        if (wz < f32(s->box_lo.z)) wz = wz + sz;
        bool restart = true;
        if (wx == x && wy == y && wz == z) {
            p[3] = p[3] + st[3];
            restart = !(p[3] == p[3]);
        }
        if (restart) rand_box_next(start, p);
        particle::writer_advance(w);
    }
}

namespace {

f32 limit_step(f32 size, f32 m) { return -lt_pick(size, -lt_pick(size, m)); }

struct BoxFrame {
    f32 lo[3], hi[3], size[3];
    f32 step[4];
    f32 alo[3], ahi[3];
};

BoxFrame box_frame(const Weather* s, const f32 m[4]) {
    BoxFrame f;
    const Vec4* lo = &s->box_lo;
    const Vec4* hi = &s->box_hi;
    f.lo[0] = lo->x, f.lo[1] = lo->y, f.lo[2] = lo->z;
    f.hi[0] = hi->x, f.hi[1] = hi->y, f.hi[2] = hi->z;
    for (int k = 0; k < 3; ++k) f.size[k] = f.hi[k] - f.lo[k];
    const f32 sw = f32(hi->w) - f32(lo->w);
    for (int k = 0; k < 3; ++k) f.step[k] = limit_step(f.size[k], m[k]);
    f.step[3] = limit_step(sw, m[3]);
    const f32 p[3] = {s->pos.x, s->pos.y, s->pos.z};
    const f32 alo[3] = {s->area_lo.x, s->area_lo.y, s->area_lo.z};
    const f32 ahi[3] = {s->area_hi.x, s->area_hi.y, s->area_hi.z};
    for (int k = 0; k < 3; ++k) {
        f.alo[k] = alo[k] - p[k];
        f.ahi[k] = ahi[k] - p[k];
    }
    return f;
}

void wrap(const BoxFrame& f, const f32 in[3], f32 out[3]) {
    for (int k = 0; k < 3; ++k) {
        out[k] = in[k];
        if (in[k] > f.hi[k]) out[k] = in[k] - f.size[k];
    }
    for (int k = 0; k < 3; ++k) {
        if (out[k] < f.lo[k]) out[k] = out[k] + f.size[k];
    }
}
bool in_area(const BoxFrame& f, const f32 p[3], f32 w) {
    f32 c[3];
    for (int k = 0; k < 3; ++k) c[k] = f.alo[k] < p[k] ? p[k] : f.alo[k];
    f32 cw = gt_pick(w, -100.0f);
    for (int k = 0; k < 3; ++k) c[k] = lt_pick(c[k], f.ahi[k]);
    cw = lt_pick(cw, 100.0f);
    return c[0] == p[0] && c[1] == p[1] && c[2] == p[2] && cw == w;
}

void drift(Weather* s, f32 step, C13Part* part, const f32 m[4]) {
    const BoxFrame f = box_frame(s, m);
    BlockIter it;
    block_iter_begin(&it, part, step);
    while (it.block) {
        const be<f32>* p = block_iter_read(it, it.format[1], 0xf0);
        const f32 moved[3] = {f32(p[0]) + f.step[0], f32(p[1]) + f.step[1], f32(p[2]) + f.step[2]};
        const f32 w = f32(p[3]) + f.step[3];
        f32 q[3];
        wrap(f, moved, q);
        *block_iter_write(it, it.format[0], 0xfc) = in_area(f, q, w) ? 0.5f : -1.0f;
        be<f32>* out = block_iter_write(it, it.format[1], 0xf0);
        out[2] = q[2];
        out[0] = q[0];
        out[1] = q[1];
        block_iter_next(it);
    }
}

void drift_jittered(Weather* s, f32 step, C13Part* part, const f32 m[4], RandBoxStatic& jitter,
                    const f32 jitter_lo[4], const f32 jitter_size[4], const f32 vlo[4], const f32 vhi[4],
                    bool alpha_from_w, f32 alpha) {
    const BoxFrame f = box_frame(s, m);
    if (!jitter.made) {
        media::random_vec4(jitter.box.seed);
        rand_box_set(jitter.box, jitter_lo, jitter_size);
        jitter.made = 1;
    }
    BlockIter it;
    block_iter_begin(&it, part, step);
    while (it.block) {
        const be<f32>* p = block_iter_read(it, it.format[1], 0xf0);
        const be<f32>* v = block_iter_read(it, it.format[2], 0xf0);
        f32 j[4];
        rand_box_next(jitter.box, j);
        f32 nv[4];
        for (int k = 0; k < 4; ++k) nv[k] = gt_pick(f32(v[k]) + j[k], vlo[k]);
        for (int k = 0; k < 4; ++k) nv[k] = lt_pick(nv[k], vhi[k]);
        const f32 moved[3] = {f32(p[0]) + (nv[0] + f.step[0]), f32(p[1]) + (nv[1] + f.step[1]),
                              f32(p[2]) + (nv[2] + f.step[2])};
        const f32 w = f32(p[3]) + (nv[3] + f.step[3]);
        f32 q[3];
        wrap(f, moved, q);
        const f32 a = in_area(f, q, w) ? (alpha_from_w ? nv[3] : alpha) : -1.0f;
        *block_iter_write(it, it.format[0], 0xfc) = a;
        be<f32>* out = block_iter_write(it, it.format[1], 0xf0);
        out[2] = q[2];
        out[0] = q[0];
        out[1] = q[1];
        be<f32>* ov = block_iter_write(it, it.format[2], 0xf0);
        ov[2] = nv[2];
        ov[0] = nv[0];
        ov[1] = nv[1];
        block_iter_next(it);
    }
}

}

// @gow1 0009efcc
void weather_rain_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    Vec4 g;
    weather_gravity(&g, s);
    const f32 dt = g_0052b750;
    const f32 m[4] = {std::fmaf(f32(g.x) * 16.0f, dt, s->moved.x), std::fmaf(f32(g.y) * 16.0f, dt, s->moved.y),
                      std::fmaf(f32(g.z) * 16.0f, dt, s->moved.z), std::fmaf(f32(g.w) * 16.0f, dt, s->moved.w)};
    drift(s, step, part, m);
}

// @gow1 0009fbc4
void weather_dust_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    const f32 m[4] = {s->moved.x, s->moved.y, s->moved.z, s->moved.w};
    drift(s, step, part, m);
}

// @gow1 0009f474
void weather_embers_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    const f32 dt = g_0052b750;
    const f32 still = dt * 0.0f;
    const f32 m[4] = {still + f32(s->moved.x), std::fmaf(dt, -4.0f, s->moved.y), still + f32(s->moved.z),
                      still + f32(s->moved.w)};
    static const f32 jlo[4] = {-0.015f, -0.015f, -0.015f, -0.15f};
    static const f32 jsize[4] = {0.03f, 0.03f, 0.03f, 0.3f};
    static const f32 vlo[4] = {-0.15f, -0.15f, -0.15f, 0.0f};
    static const f32 vhi[4] = {0.15f, 0.15f, 0.15f, 1.0f};
    drift_jittered(s, step, part, m, g_weather_jitter.embers, jlo, jsize, vlo, vhi, true, 0.0f);
}

// @gow1 0009fff4
void weather_plankton_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    const f32 m[4] = {s->moved.x, s->moved.y, s->moved.z, s->moved.w};
    static const f32 jlo[4] = {-0.005f, -0.005f, -0.005f, 0.0f};
    static const f32 jsize[4] = {0.01f, 0.01f, 0.01f, 0.0f};
    static const f32 vlo[4] = {-0.05f, -0.05f, -0.05f, 0.0f};
    static const f32 vhi[4] = {0.05f, 0.05f, 0.05f, 0.0f};
    drift_jittered(s, step, part, m, g_weather_jitter.plankton, jlo, jsize, vlo, vhi, false, 0.5f);
}

// @gow1 000a070c
void weather_snow_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    const f32 dt = g_0052b750;
    const f32 still = dt * 0.0f;
    const f32 m[4] = {still + f32(s->moved.x), std::fmaf(dt, -24.0f, s->moved.y), still + f32(s->moved.z),
                      still + f32(s->moved.w)};
    static const f32 jlo[4] = {-0.05f, -0.05f, -0.05f, 0.0f};
    static const f32 jsize[4] = {0.1f, 0.1f, 0.1f, 0.0f};
    static const f32 vlo[4] = {-0.15f, 0.0f, -0.15f, 0.0f};
    static const f32 vhi[4] = {0.15f, 0.0f, 0.15f, 0.0f};
    drift_jittered(s, step, part, m, g_weather_jitter.snow, jlo, jsize, vlo, vhi, false, 0.0f);
}

// @gow1 0009e924
void weather_groundfog_frame(f32 step, u32 arg, C13Part* part) {
    Weather* s = ptr<Weather>(arg);
    const u32 player = u32(g_player_obj);
    if (!player) return;
    const u32 hero = u32(*ptr<be<u32>>(player + 4));
    if (!hero) return;
    const be<f32>* vel = ptr<be<f32>>(hero + 0xd8);
    const be<f32>* at = ptr<be<f32>>(u32(*ptr<be<u32>>(hero + 4)) + 0x50);
    const f32 px = s->pos.x, py = s->pos.y, pz = s->pos.z;
    const f32 rz = f32(at[2]) - pz;
    const f32 rx = f32(at[0]) - px;
    const f32 ry = f32(at[1]) - py;
    const f32 speed = std::sqrt(std::fmaf(vel[2], vel[2], std::fmaf(vel[0], vel[0], f32(vel[1]) * f32(vel[1]))));
    const f32 k = speed / 0.02f;
    f32 push;
    if (k > 0.2f) {
        push = k < 1.0f ? 0.0625f / k : 0.0625f;
    } else {
        push = 0.0625f / 0.2f;
    }
    const f32 alpha = 1.0f - f32(s->fade);
    BlockIter it;
    block_iter_begin(&it, part, step);
    while (it.block) {
        const be<f32>* p = block_iter_read(it, it.format[1], 0xf0);
        be<f32>* a = block_iter_write(it, it.format[0], 0xfc);
        const be<f32>* rest = block_iter_read(it, it.format[2], 0xf0);
        const f32 x = p[0], y = p[1], z = p[2];
        const f32 dy = y - ry, dx = x - rx, dz = z - rz;
        const f32 rest_z = rest[2], rest_x = rest[0], rest_y = rest[1];
        *a = alpha;
        be<f32>* out = block_iter_write(it, it.format[1], 0xf0);
        const f32 d = push * std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        const f32 oy = 0.0f / d + y;
        const f32 oz = dz / d + z;
        const f32 ox = dx / d + x;
        out[1] = std::fmaf(rest_y - oy, 0.02f, oy);
        out[2] = std::fmaf(rest_z - oz, 0.02f, oz);
        out[0] = std::fmaf(rest_x - ox, 0.02f, ox);
        block_iter_next(it);
    }
}

namespace {

const engine::C13PartFrameFn g_rain_frame = {weather_rain_frame};
const engine::C13PartFrameFn g_snow_frame = {weather_snow_frame};
const engine::C13PartFrameFn g_plankton_frame = {weather_plankton_frame};
const engine::C13PartFrameFn g_dust_frame = {weather_dust_frame};
const engine::C13PartFrameFn g_embers_frame = {weather_embers_frame};
const engine::C13PartFrameFn g_groundfog_frame = {weather_groundfog_frame};

struct WeatherKind {
    void (*init)(Weather* s);                  // 0x00 / 0x04
    const engine::C13PartFrameFn* frame;       // 0x08
    const char* system;                        // 0x0c
    f32 size;                                  // 0x10
    u32 follows_camera;                        // 0x14
};

}

const WeatherKind g_weather_kinds[6] = {   // @gow1 0052cdb8
    {weather_rain_init, &g_rain_frame, "gorain", 20.0f, 1},
    {weather_snow_init, &g_snow_frame, "gosnow", 20.0f, 1},
    {weather_snow_init, &g_plankton_frame, "goplankton", 14.0f, 1},
    {weather_dust_init, &g_dust_frame, "godust", 20.0f, 1},
    {weather_embers_init, &g_embers_frame, "goembers", 20.0f, 1},
    {weather_groundfog_init, &g_groundfog_frame, "gogroundfog", 10.0f, 0},
};

// @gow1 0009db70
void weather_frame(Weather* s, C4Obj*) {
    const u32 cam = u32(g_hero_cam);
    if (!cam) return;
    auto* node = ptr<engine::WorldNode>(u32(*ptr<be<u32>>(cam + 8)));
    const u32 cam_state = u32(*ptr<be<u32>>(cam + 0xc));
    if (!node) return;
    const be<f32>* m;
    if (s16(node->joint) == engine::kJointNone) {
        m = node->local.m;
    } else {
        if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
        m = node->world.m;
    }
    ObjHdr* part = s->part.get();
    const WeatherKind& kind = g_weather_kinds[u32(*reinterpret_cast<const be<u32>*>(s->def.get()))];
    if (kind.follows_camera == 0) {
        s->moved.x = 0.0f;
        s->pos.x = s->origin.x;
        s->pos.y = s->origin.y;
        s->pos.z = s->origin.z;
        s->pos.w = s->origin.w;
        s->moved.y = 0.0f;
        s->moved.z = 0.0f;
        s->moved.w = 0.0f;
        s->_20.x = f32(s->pos.x);
        s->_20.y = f32(s->pos.y);
        s->_20.z = f32(s->pos.z);
        const f32 bx = f32(s->box_hi.x) - f32(s->box_lo.x);
        const f32 by = f32(s->box_hi.y) - f32(s->box_lo.y);
        const f32 bz = f32(s->box_hi.z) - f32(s->box_lo.z);
        const f32 cx = f32(s->pos.x) - f32(m[12]);
        const f32 cy = f32(s->pos.y) - f32(m[13]);
        const f32 cz = f32(s->pos.z) - f32(m[14]);
        const f32 diag = std::sqrt(std::fmaf(bz, bz, std::fmaf(bx, bx, by * by)));
        const f32 dist = std::sqrt(std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy)));
        const f32 f = std::fmaf(diag, -2.0f, dist) * 0.015625f;
        bool on;
        if (!(f > 0.0f)) {
            s->fade = 0.0f;
            on = true;
        } else if (f < 1.0f) {
            s->fade = f;
            on = true;
        } else {
            s->fade = 1.0f;
            on = false;
        }
        if (on && !active(part)) activate(part);
        if (!on && active(part)) deactivate(part);
    } else {
        const f32 ahead = std::fmaf(f32(s->size), 0.5f, -f32(*ptr<be<f32>>(cam_state + 0x388)));
        const f32 nx = f32(m[12]) - f32(m[8]) * ahead;
        const f32 ny = f32(m[13]) - f32(m[9]) * ahead;
        const f32 nw = f32(m[15]) - f32(m[11]) * ahead;
        const f32 nz = f32(m[14]) - f32(m[10]) * ahead;
        s->moved.x = f32(s->pos.x) - nx;
        s->moved.y = f32(s->pos.y) - ny;
        s->moved.w = f32(s->pos.w) - nw;
        s->moved.z = f32(s->pos.z) - nz;
        s->pos.x = nx;
        s->pos.y = ny;
        s->pos.z = nz;
        s->pos.w = nw;
        const bool out =
            ((f32(s->box_hi.x) - f32(s->box_lo.x)) + (f32(s->area_hi.x) - f32(s->area_lo.x))) * 0.5f <
                std::fabs(f32(s->origin.x) - f32(s->pos.x)) ||
            ((f32(s->box_hi.y) - f32(s->box_lo.y)) + (f32(s->area_hi.y) - f32(s->area_lo.y))) * 0.5f <
                std::fabs(f32(s->origin.y) - f32(s->pos.y)) ||
            ((f32(s->box_hi.z) - f32(s->box_lo.z)) + (f32(s->area_hi.z) - f32(s->area_lo.z))) * 0.5f <
                std::fabs(f32(s->origin.z) - f32(s->pos.z));
        if (out) {
            if (active(part)) deactivate(part);
        } else {
            if (!active(part)) activate(part);
        }
    }

    Instance* sys = s->system.get();
    sys->local.m[15] = f32(s->pos.w);
    sys->local.m[13] = f32(s->pos.y);
    sys->local.m[14] = f32(s->pos.z);
    sys->local.m[12] = f32(s->pos.x);
    engine::node_touch(sys);
    const u8* def = s->def.get();
    const f32 dt = g_0052b750;
    s->moved.w = f32(s->moved.w) - dt * 0.0f;
    s->moved.x = f32(s->moved.x) - (f32(*reinterpret_cast<const be<f32>*>(def + 4)) * 16.0f) * dt;
    s->moved.y = f32(s->moved.y) - (f32(*reinterpret_cast<const be<f32>*>(def + 8)) * 16.0f) * dt;
    s->moved.z = f32(s->moved.z) - (f32(*reinterpret_cast<const be<f32>*>(def + 0xc)) * 16.0f) * dt;
}

// @gow1 0009e0ac
void weather_obj_leave(C4Obj* o) {
    if (u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<gowc::u8*>(gowc::engine::c4_obj_parent_level(reinterpret_cast<gowc::engine::ObjHdr*>(o))) + 8)) & 2) return;
    ObjHdr* part = static_cast<Weather*>(o->type_state.get())->part.get();
    if (active(part)) deactivate(part);
}

// @gow1 0009db08 @gow2-twin 0014116c
void weather_obj_enter(C4Obj*) {}

// @gow1 0009e150 @gow1 0009e54c
void weather_construct(Weather* s, C4Obj* o, const u8* def) {
    s->def = def;
    s->moved.x = 0.0f;
    s->pos.x = 0.0f;
    s->pos.y = 0.0f;
    s->pos.z = 0.0f;
    s->pos.w = 0.0f;
    s->moved.w = 0.0f;
    s->moved.y = 0.0f;
    s->moved.z = 0.0f;
    s->fade = 0.0f;
    s->obj = o;
    Instance* owner = o->owner.get();
    s->system = owner;
    if (u32 link = addr_of(owner->children[engine::child_slot(15)].get())) {
        auto* model = ptr<ObjHdr>(link - 0x14);
        if (active(model)) deactivate(model);
    }

    const WeatherKind& kind = g_weather_kinds[u32(*reinterpret_cast<const be<u32>*>(def))];
    Instance* sys = nullptr;
    if (auto* named = static_cast<ObjHdr*>(engine::find_named(kind.system))) {
        ObjClass* c = class_of(named);
        ObjHdr* made = c->vt->create(c, reinterpret_cast<const engine::ObjDef*>(named));
        activate(made);
        sys = reinterpret_cast<Instance*>(made);
    }
    s->system = sys;
    const u32 link = addr_of(sys->children[engine::child_slot(19)].get());
    C13Part* part = link ? ptr<C13Part>(link - 0x14) : nullptr;
    s->part = part;
    part->frame_arg = addr_of(s);
    part->frame_fn = kind.frame;
    engine::instance_add_child(o->owner.get(), sys);
    sys->joint = engine::kJointNone;
    engine::node_touch(s->system.get());

    const f32 size = kind.size * 16.0f;
    const f32 lo = size * -0.5f;
    s->size = size;
    s->box_lo.x = lo;
    s->box_lo.z = lo;
    s->box_lo.w = 0.0f;
    s->box_lo.y = lo;
    const f32 hi = f32(s->size) * 0.5f;
    s->box_hi.x = hi;
    s->box_hi.z = hi;
    s->box_hi.w = 0.0f;
    s->box_hi.y = hi;

    const u8* d = s->def.get();
    const f32 hx = (f32(*reinterpret_cast<const be<f32>*>(d + 0x10)) * 16.0f) * 0.5f;
    const f32 hy = (f32(*reinterpret_cast<const be<f32>*>(d + 0x14)) * 16.0f) * 0.5f;
    const f32 hz = (f32(*reinterpret_cast<const be<f32>*>(d + 0x18)) * 16.0f) * 0.5f;
    const be<f32>* at = &s->obj->owner->local.m[12];
    const f32 ox = at[0], oy = at[1], oz = at[2], ow = at[3];
    s->origin.x = ox;
    s->origin.y = oy;
    s->origin.z = oz;
    s->origin.w = ow;
    s->area_lo.x = ox - hx;
    s->area_lo.w = ow + 0.0f;
    s->area_lo.y = oy - hy;
    s->area_lo.z = oz - hz;
    s->area_hi.x = hx + f32(s->origin.x);
    s->area_hi.y = hy + f32(s->origin.y);
    s->area_hi.z = hz + f32(s->origin.z);
    s->area_hi.w = f32(s->origin.w) + 0.0f;

    kind.init(s);
    o->_38 = bfn<void(C4Obj*)>::to_addr(weather_obj_leave);
    o->enter = reinterpret_cast<void*>(weather_obj_enter);
}

namespace {

bool c4_runs(C4Obj* o) {
    if (!(u16(o->state) & 4)) return false;
    Instance* owner = o->owner.get();
    return !owner || !(u16(owner->state) & 1);
}

}

// @gow1 0035a458 @gow1 00353f10
void scr_weather_release(C4Obj* o) {
    if (void* s = o->type_state.get()) mem::free_checked(s);
    o->type_state = nullptr;
}

// @gow1 0035a4a0
void scr_weather_run(C4Obj* o) { weather_frame(static_cast<Weather*>(o->type_state.get()), o); }

// @gow1 0035a4ac
void scr_weather_first_run(C4Obj* o) {
    if (!o->type_state) {
        const u8* def = o->data.get() + u32(o->data_offset);
        auto* s = static_cast<Weather*>(mem::alloc(sizeof(Weather)));
        weather_construct(s, o, def);
        o->type_state = s;
    }
    o->release = scr_weather_release;
    if (!c4_runs(o)) return;
    o->run = scr_weather_run;
    if (s16(o->delay) < 0) return;
    weather_frame(static_cast<Weather*>(o->type_state.get()), o);
}

}

