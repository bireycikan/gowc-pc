#include <cmath>

#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow2/game/follow_cam2.h"
#include "gow1/engine/c13_part.h"
#include "gow1/particle/particle_writer.h"

extern "C" {
extern gowc::game::FollowVols2 g_follow_vols2;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::media {
void random_vec4(be<f32>* out);
}
namespace gowc::engine {
void* find_named(const char* name);
ObjClass* c4_obj_parent_level(ObjHdr* o);
extern be<u64> g_xform_stamp;
}

namespace gowc::game {

extern const engine::C13PartFrameFn g_plankton_frame2;

namespace {

be<f32>& f(u8* p, u32 off) { return *reinterpret_cast<be<f32>*>(p + off); }
u32 w(const u8* p, u32 off) { return *reinterpret_cast<const be<u32>*>(p + off); }

struct WeatherKind2 {
    void (*init)(u8* s);                       // 0x00 / 0x04
    const engine::C13PartFrameFn* frame;       // 0x08
    const char* system;                        // 0x0c
    f32 size;                                  // 0x10
    u32 follows_camera;                        // 0x14
};
extern const WeatherKind2 g_weather_kinds2[6];

bool part_active(engine::ObjHdr* o) { return u16(o->state) & engine::kObjStateActive; }
void part_on(engine::ObjHdr* o) { engine::ObjClass* c = engine::obj_class_of(o); c->vt->activate(c, o); }
void part_off(engine::ObjHdr* o) { engine::ObjClass* c = engine::obj_class_of(o); c->vt->deactivate(c, o); }

}

// @gow2 00141c28
void weather_frame2(u32 state, engine::C4Obj*) {
    const u32 cam = u32(g_follow_vols2.state);
    if (!cam) return;
    auto* node = ptr<engine::WorldNode>(w(ptr<u8>(cam), 8));
    const u32 view = w(ptr<u8>(cam), 0xc);
    if (!node) return;
    const be<f32>* m;
    if (s16(node->joint) == engine::kJointNone) {
        m = node->local.m;
    } else {
        if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
        m = node->world.m;
    }
    f32 mm[16];
    for (u32 i = 0; i < 16; ++i) mm[i] = m[i];
    u8* s = ptr<u8>(state);
    auto* part = ptr<engine::ObjHdr>(w(s, 0x88));
    const u32 kind = w(ptr<u8>(w(s, 0x80)), 0);
    if (g_weather_kinds2[kind].follows_camera == 0) {
        f(s, 0x10) = 0.0f;
        f(s, 0) = f32(f(s, 0x50));
        f(s, 4) = f32(f(s, 0x54));
        f(s, 8) = f32(f(s, 0x58));
        f(s, 0xc) = f32(f(s, 0x5c));
        f(s, 0x14) = 0.0f;
        f(s, 0x18) = 0.0f;
        f(s, 0x1c) = 0.0f;
        f(s, 0x20) = f32(f(s, 0));
        f(s, 0x24) = f32(f(s, 4));
        f(s, 0x28) = f32(f(s, 8));
        const f32 bx = f32(f(s, 0x40)) - f32(f(s, 0x30));
        const f32 by = f32(f(s, 0x44)) - f32(f(s, 0x34));
        const f32 bz = f32(f(s, 0x48)) - f32(f(s, 0x38));
        const f32 cx = f32(f(s, 0)) - mm[12];
        const f32 cy = f32(f(s, 4)) - mm[13];
        const f32 cz = f32(f(s, 8)) - mm[14];
        const f32 diag = std::sqrt(std::fmaf(bz, bz, std::fmaf(bx, bx, by * by)));
        const f32 dist = std::sqrt(std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy)));
        const f32 t = std::fmaf(diag, -2.0f, dist) * 0.015625f;
        bool on;
        if (t <= 0.0f) {
            f(s, 0x90) = 0.0f;
            on = true;
        } else if (t < 1.0f) {
            f(s, 0x90) = t;
            on = true;
        } else {
            f(s, 0x90) = 1.0f;
            on = false;
        }
        if (on && !part_active(part)) part_on(part);
        if (!on && part_active(part)) part_off(part);
    } else {
        const f32 ahead = std::fmaf(f32(f(s, 0x94)), 0.5f, -f32(f(ptr<u8>(view), 0x388)));
        const f32 nx = mm[12] - mm[8] * ahead;
        const f32 ny = mm[13] - mm[9] * ahead;
        const f32 nw = mm[15] - mm[11] * ahead;
        const f32 nz = mm[14] - mm[10] * ahead;
        f(s, 0x10) = f32(f(s, 0)) - nx;
        f(s, 0x14) = f32(f(s, 4)) - ny;
        f(s, 0x1c) = f32(f(s, 0xc)) - nw;
        f(s, 0x18) = f32(f(s, 8)) - nz;
        f(s, 0) = nx;
        f(s, 4) = ny;
        f(s, 8) = nz;
        f(s, 0xc) = nw;
        auto half = [&](u32 a) {
            return ((f32(f(s, 0x40 + a)) - f32(f(s, 0x30 + a))) + (f32(f(s, 0x70 + a)) - f32(f(s, 0x60 + a)))) * 0.5f;
        };
        const bool out = half(0) < std::fabs(f32(f(s, 0x50)) - f32(f(s, 0))) ||
                         half(4) < std::fabs(f32(f(s, 0x54)) - f32(f(s, 4))) ||
                         half(8) < std::fabs(f32(f(s, 0x58)) - f32(f(s, 8)));
        if (out) {
            if (part_active(part)) part_off(part);
        } else {
            if (!part_active(part)) part_on(part);
        }
    }

    auto* sys = ptr<engine::Instance>(w(s, 0x84));
    sys->local.m[12] = f32(f(s, 0));
    sys->local.m[13] = f32(f(s, 4));
    sys->local.m[14] = f32(f(s, 8));
    sys->local.m[15] = f32(f(s, 0xc));
    engine::node_touch(sys);
    const u8* def = ptr<u8>(w(s, 0x80));
    const f32 dt = f32(g_0056bafc[0]) * f32(g_0056baf0);
    auto wind = [&](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(def + off)) * 16.0f; };
    f(s, 0x1c) = f32(f(s, 0x1c)) - dt * 0.0f;
    f(s, 0x10) = f32(f(s, 0x10)) - wind(4) * dt;
    f(s, 0x14) = f32(f(s, 0x14)) - wind(8) * dt;
    f(s, 0x18) = f32(f(s, 0x18)) - wind(0xc) * dt;
}

namespace {

u8* p8(u32 a) { return ptr<u8>(a); }
be<u32>& wr(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }

engine::ObjHdr* child_of_class(u8* in, u32 cls) {
    const u32 link = w(in, 0xb8 + u32(g_007eec74[cls]) * 4);
    return link ? ptr<engine::ObjHdr>(link - 0x14) : nullptr;
}

bool hdr_active(engine::ObjHdr* o) { return u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 4)) & 4; }

// @gow2 0014116c
void weather_nothing2(engine::C4Obj*) {}

// @gow2 00142590
void weather_part_off2(engine::C4Obj* o) {
    auto* lvl = reinterpret_cast<u8*>(engine::c4_obj_parent_level(reinterpret_cast<engine::ObjHdr*>(o)));
    if (u16(*reinterpret_cast<be<u16>*>(lvl + 8)) & 2) return;
    auto* part = ptr<engine::ObjHdr>(w(p8(w(reinterpret_cast<u8*>(o), 0x50)), 0x88));
    if (hdr_active(part)) part_off(part);
}

f32 stir(f32 x) {
    const s32 n = s32(std::fmaf(x, 65536.0f, 0.5f));
    const s32 m = s32(u32(n) * 75u);
    return f32(m % 65537) * (1.0f / 65536.0f);
}

// @gow2 001411d4
void weather_plankton_init2(u8* s) {
    f32 lo[4], size[4];
    for (u32 k = 0; k < 4; ++k) {
        lo[k] = f(s, 0x30 + k * 4);
        size[k] = f32(f(s, 0x40 + k * 4)) - lo[k];
    }
    be<f32> seed[4];
    media::random_vec4(seed);
    auto* part = ptr<engine::C13Part>(w(s, 0x88));
    particle::ParticleWriter wr;
    particle::writer_begin(&wr, part, s32(part->max_count));
    s32 n = wr.count;
    while (n != 0) {
        const u8* fmt = wr.format.get();
        *particle::writer_field(wr, fmt[0], 0xfc) = f32(wr.birth) + 0.0f;
        f32 p[4];
        for (u32 k = 0; k < 4; ++k) p[k] = std::fmaf(f32(seed[k]), size[k], lo[k]);
        for (u32 k = 0; k < 4; ++k) seed[k] = stir(seed[k]);
        be<f32>* pos = particle::writer_field(wr, fmt[1], 0xf0);
        pos[2] = p[2];
        pos[0] = p[0];
        pos[1] = p[1];
        be<f32>* vel = particle::writer_field(wr, fmt[2], 0xf0);
        vel[2] = 0.0f;
        vel[0] = 0.0f;
        vel[1] = 0.0f;
        n = particle::writer_advance(wr);   // @lib gow2 0036ade0
    }
}

const WeatherKind2 g_weather_kinds2[6] = {   // @gow2 0056c4f0
    {nullptr, nullptr, nullptr, 0.0f, 1},
    {nullptr, nullptr, nullptr, 0.0f, 1},
    {weather_plankton_init2, &g_plankton_frame2, "goplankton", 14.0f, 1},
    {nullptr, nullptr, nullptr, 0.0f, 1},
    {nullptr, nullptr, nullptr, 0.0f, 1},
    {nullptr, nullptr, nullptr, 0.0f, 1},
};

}

// @gow2 00142634 @gow2 00142170
void weather_state2(u32 state, engine::C4Obj* co, u32 words) {
    u8* s = p8(state);
    u8* o = reinterpret_cast<u8*>(co);
    u8* def = p8(words);
    for (u32 i = 0; i < 8; ++i) f(s, i * 4) = 0.0f;
    f(s, 0x90) = 0.0f;
    wr(s, 0x80) = words;
    wr(s, 0x8c) = addr_of(o);
    u8* in = p8(w(o, 0x18));
    wr(s, 0x84) = addr_of(in);
    if (engine::ObjHdr* own = child_of_class(in, 15); own && hdr_active(own)) part_off(own);
    const u32 kind = w(def, 0);
    const WeatherKind2& k = g_weather_kinds2[kind];
    const char* name = k.system;
    // PC: a kind with no name has nothing to find
    if (!name || !engine::find_named(name)) {
        *reinterpret_cast<be<s16>*>(o + 0x2a) = -1;
        return;
    }
    u8* sys = nullptr;
    if (auto* d = static_cast<engine::ObjHdr*>(engine::find_named(name))) {
        engine::ObjClass* c = engine::obj_class_of(d);
        engine::ObjHdr* made = c->vt->create(c, reinterpret_cast<const engine::ObjDef*>(d));
        engine::ObjClass* c2 = engine::obj_class_of(made);
        c2->vt->activate(c2, made);
        sys = reinterpret_cast<u8*>(made);
    }
    wr(s, 0x84) = addr_of(sys);
    engine::ObjHdr* part = child_of_class(sys, 17);
    wr(s, 0x88) = addr_of(part);
    if (part) {
        wr(reinterpret_cast<u8*>(part), 0x184) = state;
        wr(reinterpret_cast<u8*>(part), 0x180) = addr_of(k.frame);
    }
    engine::instance_add_child(ptr<engine::Instance>(w(o, 0x18)), ptr<engine::Obj>(w(s, 0x84)));
    u8* si = p8(w(s, 0x84));
    *reinterpret_cast<be<s16>*>(si + 0x60) = -1;
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    *reinterpret_cast<be<u64>*>(si + 0x68) =
        s16(u16(*reinterpret_cast<be<u16>*>(si + 0x60))) == -1 ? u64(engine::g_xform_stamp) : 0u;
    const f32 size = k.size * 16.0f;
    f(s, 0x94) = size;
    const f32 lo = size * -0.5f, hi = f32(f(s, 0x94)) * 0.5f;
    f(s, 0x30) = lo; f(s, 0x34) = lo; f(s, 0x38) = lo; f(s, 0x3c) = 0.0f;
    f(s, 0x40) = hi; f(s, 0x44) = hi; f(s, 0x48) = hi; f(s, 0x4c) = 0.0f;
    u8* d80 = p8(w(s, 0x80));
    const f32 ax = f32(f(d80, 0x10)) * 16.0f * 0.5f, ay = f32(f(d80, 0x14)) * 16.0f * 0.5f,
              az = f32(f(d80, 0x18)) * 16.0f * 0.5f;
    u8* oin = p8(w(p8(w(s, 0x8c)), 0x18));
    const f32 x = f(oin, 0x50), y = f(oin, 0x54), z = f(oin, 0x58), ww = f(oin, 0x5c);
    f(s, 0x50) = x; f(s, 0x54) = y; f(s, 0x58) = z; f(s, 0x5c) = ww;
    f(s, 0x60) = x - ax; f(s, 0x64) = y - ay; f(s, 0x68) = z - az; f(s, 0x6c) = ww + 0.0f;
    f(s, 0x70) = ax + x; f(s, 0x74) = ay + y; f(s, 0x78) = az + z; f(s, 0x7c) = ww + 0.0f;
    k.init(p8(state));
    wr(o, 0x44) = bfn<void(engine::C4Obj*)>::to_addr(weather_part_off2);
    wr(o, 0x38) = bfn<void(engine::C4Obj*)>::to_addr(weather_nothing2);
}

}
