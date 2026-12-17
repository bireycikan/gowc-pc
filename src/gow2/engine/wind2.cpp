#include <cmath>
#include <cstdint>
#include <cstring>

#include "gow1/render/video.h"
#include "engine/engine/c13_motion.h"
#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow2/engine/coll2.h"
#include "gow2/engine/wind2.h"
#include "gow2/game/c4_handle2.h"

extern "C" {
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::engine {
void message_system_watch(ObjClass*, Instance*);   // 0x2337d0
}

namespace gowc::game {

struct WindSource {
    be<f32> x, y, z;          // 0x00
    be<f32> radius;           // 0x0c
    engine::Vec4 force;       // 0x10
    be<u32> flags;            // 0x20
    be<s32> id;               // 0x24
    be<u32> start;            // 0x28
    be<u32> end;              // 0x2c
};
GOWC_SIZE(WindSource, 0x30);

struct WindGust {
    be<u32> type;             // 0x00
    be<u32> mode;             // 0x04
    be<f32> amp;              // 0x08
    be<f32> t;                // 0x0c
    be<f32> value;            // 0x10
    be<f32> life;             // 0x14
    be<u32> key;              // 0x18
};
GOWC_SIZE(WindGust, 0x1c);

struct WindState {
    be<u32> count;            // 0x000
    WindSource src[4];        // 0x004
    be<u32> next_id;          // 0x0c4
    be<u32> gust_count;       // 0x0c8
    WindGust gusts[7];        // 0x0cc
    u8 _190[0x1c];            // 0x190
    be<u32> ready;            // 0x1ac
};
GOWC_SIZE(WindState, 0x1b0);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(WindState, gust_count, 0xc8);
GOWC_OFFSET(WindState, gusts, 0xcc);
GOWC_OFFSET(WindState, ready, 0x1ac);
#pragma clang diagnostic pop

WindState g_wind;   // @gow2 006b9d5c

namespace {
template <class T> T& fld(u8* p, u32 off) { return *reinterpret_cast<T*>(p + off); }
}

// @gow2 00233ed0
void wind_gust_update2(WindGust* g, f32 dt) {
    if (u32(g->mode) != 1) return;
    const f32 t = dt + f32(g->t);
    g->t = t;
    if (u32(g->type) != 0) return;
    f32 a = math::sin_cos(t * 0.97f, 1);
    const f32 b = math::sin_cos(f32(g->t) * 1.33f, 0);
    const f32 c = math::sin_cos(f32(g->t) + f32(g->t), 1);
    a = a + b;
    g->value = math::sin_cos(a + c, 0) * f32(g->amp);
}

// @gow2 002337d4
void wind_gusts_frame2(u8*) {
    const f32 dt = f32(g_0056bafc[0]) * f32(g_0056baf0);
    for (u32 i = u32(g_wind.gust_count) - 1; i < u32(g_wind.gust_count); --i) {
        WindGust& g = g_wind.gusts[i];
        const f32 life = f32(g.life) - dt;
        g.life = life;
        if (life >= 0.0f) {
            wind_gust_update2(&g, dt);
            continue;
        }
        g_wind.gust_count = u32(g_wind.gust_count) - 1;
        for (u32 j = i; j < u32(g_wind.gust_count); ++j) g_wind.gusts[j] = g_wind.gusts[j + 1];
    }
}

// @gow2 00233930
void wind_source_remove2(s32 id) {
    const u32 n = g_wind.count;
    if (n == 0) return;
    u32 i = 0;
    if (s32(g_wind.src[0].id) != id) {
        for (i = 1; i < n && s32(g_wind.src[i].id) != id; ++i) {
        }
        if (i == n) return;
    }
    g_wind.count = n - 1;
    for (; i < u32(g_wind.count); ++i) g_wind.src[i] = g_wind.src[i + 1];
}

// @gow2 00233720
s32 wind_source_add2(be<u32>* id) {
    const u32 n = g_wind.count;
    if (n > 2) return 0;
    g_wind.count = n + 1;
    WindSource& s = g_wind.src[n];
    s.flags = 0;
    s.id = s32(u32(g_wind.next_id));
    *id = g_wind.next_id;
    g_wind.next_id = u32(g_wind.next_id) + 1;
    return 1;
}

namespace {
WindSource* wind_source_find(s32 id) {
    const u32 n = g_wind.count;
    for (u32 i = 0; i < n; ++i)
        if (s32(g_wind.src[i].id) == id) return &g_wind.src[i];
    return nullptr;
}
}

// @gow2 00233dd4
s32 wind_source_add_timed2(s32 frames, be<u32>* id) {
    if (!wind_source_add2(id)) return 0;
    WindSource* s = wind_source_find(s32(u32(*id)));
    if (!s) return 0;
    s->flags = u32(s->flags) | 0x8000u;
    const u32 start = u32(::gowc::render::g_video.frame) + 1;
    s->start = start;
    s->end = start + u32(frames);
    return 1;
}

// @gow2 00233cfc
void wind_source_set2(s32 id, engine::Vec4 at, engine::Vec4 force) {
    WindSource* s = wind_source_find(id);
    if (!s) return;
    s->radius = at.w;
    s->x = at.x;
    s->y = at.y;
    s->z = at.z;
    s->flags = (u32(s->flags) & 0xf000u) | 1u;
    s->force.w = force.w;
    s->force.x = force.x;
    s->force.y = force.y;
    s->force.z = force.z;
}

// @gow2 00233a7c
void wind_init2() {
    if (u32(g_wind.ready) != 0) return;
    g_wind.gust_count = 0;
    engine::ObjHdr* h = c4_handle_create2(0x1000, reinterpret_cast<void*>(wind_gusts_frame2));
    fld<bfn<void(engine::ObjClass*, engine::Instance*)>>(reinterpret_cast<u8*>(h), 0x48) = engine::message_system_watch;
    engine::ObjClass* c = engine::obj_class_of(h);
    c->vt->activate(c, h);
    g_wind.ready = 1;
}

// @gow2 00233fb0
WindGust* wind_gust_get2(f32 life, u32 type, u32 , u32 mode, const engine::ForceEntry* key) {
    wind_init2();
    const u32 k = u32(reinterpret_cast<std::uintptr_t>(key));
    const u32 n = g_wind.gust_count;
    WindGust* g;
    if (n == 0) {
        g = &g_wind.gusts[0];
        g_wind.gust_count = 1;
    } else {
        for (u32 i = 0; i < n; ++i) {
            if (u32(g_wind.gusts[i].key) == k) {
                g_wind.gusts[i].life = life;
                return &g_wind.gusts[i];
            }
        }
        if (n > 6) return nullptr;
        g = &g_wind.gusts[n];
        g_wind.gust_count = n + 1;
    }
    g->type = type;
    g->mode = mode;
    g->key = k;
    g->t = engine::rng_next(&engine::g_rng) * 100.531f;
    g->amp = u32(g->mode) == 1 ? f32(key->b.w) : 1.0f;
    wind_gust_update2(g, 0.0f);
    g->life = life;
    return g;
}

// @gow2 00234118
void wind_at2(u32 type, engine::Vec4 p, engine::Vec4* out) {
    CollHitList2 hits;
    const s32 n = coll_level_point_query2(4, 0, p, 1, &hits);
    out->w = 0.0f;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    for (s32 i = 0; i < n; ++i) {
        const u32 owner = hits.e[i].owner;
        if (owner == 0 || type != 1) continue;
        for (u32 node = *ptr<be<u32>>(owner + 0xb8 + u32(g_007eec74[25]) * 4); node != 0;
             node = *ptr<be<u32>>(node)) {
            u8* f = ptr<u8>(node - 0x1c);
            if (((u32(fld<be<u32>>(f, 8)) >> 16) & 0xfff) != 0xc) continue;
            if ((u32(fld<be<u32>>(f, 0x78)) & 0xf) != 6) continue;
            engine::ForceEntry e;
            engine::force_entry_make(f, &e);
            const WindGust* g = wind_gust_get2(0.1f, 0, 0, 1, &e);
            const f32 w = e.b.w;
            const f32 k = g ? w + f32(g->value) : w;
            out->x = e.b.x * k + f32(out->x);
            out->y = e.b.y * k + f32(out->y);
            out->z = e.b.z * k + f32(out->z);
            out->w = w * k + f32(out->w);
        }
    }
    const u32 now = u32(gowc::render::g_video.frame);
    for (u32 i = u32(g_wind.count) - 1; i < u32(g_wind.count); --i) {
        WindSource& s = g_wind.src[i];
        if ((u32(s.flags) & 0xffff0fff) != type) continue;
        if (u32(s.flags) & 0x8000) {
            if (u32(s.start) > now) continue;
            if (!(now < u32(s.end))) {
                wind_source_remove2(s.id);
                continue;
            }
        }
        const f32 dx = f32(p.x) - f32(s.x), dy = f32(p.y) - f32(s.y), dz = f32(p.z) - f32(s.z);
        if (f32(s.radius) > std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)))) {
            out->w = f32(out->w) + f32(s.force.w);
            out->z = f32(out->z) + f32(s.force.z);
            out->y = f32(out->y) + f32(s.force.y);
            out->x = f32(out->x) + f32(s.force.x);
        }
    }
    out->w = 0.0f;
}

namespace {
// @gow2 00233788
f32 wind_axis_scale2(f32 v, f32 low, f32 high) {
    if (std::fabs(v) > 0.0001f) {
        if (v * low > 0.0f && v < low) return low / v;
        if (v > high) return high / v;
    }
    return 1.0f;
}
}

// @gow2 00233bd0
engine::Vec4* wind_limit2(engine::Vec4* out, engine::Vec4 v, engine::Vec4 low, engine::Vec4 high) {
    f32 x = v.x, y = v.y, z = v.z, w = v.w;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    for (s32 axis = 0; axis < 3; ++axis) {
        const f32 c = axis == 0 ? x : axis == 1 ? y : z;
        const f32 k = wind_axis_scale2(c, axis == 0 ? f32(low.x) : axis == 1 ? f32(low.y) : f32(low.z),
                                       axis == 0 ? f32(high.x) : axis == 1 ? f32(high.y) : f32(high.z));
        x = x * k;
        y = y * k;
        z = z * k;
        w = w * k;
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = w;
    }
    return out;
}

}
