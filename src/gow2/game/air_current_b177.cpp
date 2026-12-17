#include "gowc/types.h"
#include <cmath>
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_00576ae8[];
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
extern gowc::be<gowc::f32> g_005434a4;
}

namespace gowc::game {
namespace {
f32 fl(const void* p, u32 off) { return *reinterpret_cast<const be<f32>*>(static_cast<const u8*>(p) + off); }
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
}

// @gow2 000a49a4
void creature_glide_reset_b177(u8* c) {
    if (fl(c, 0x3e0) > fl(ptr<u8>(u32(g_00576790)), 0x364)) {
        if (u8* a = engine::vcall<u8*>(c, 13)) {
            *reinterpret_cast<be<s16>*>(a + 0xce) = s16(-1);
            *reinterpret_cast<be<u32>*>(a + 0xd8) = 0u;
            *reinterpret_cast<be<s16>*>(a + 0xd0) = s16(-1);
            *reinterpret_cast<be<s16>*>(a + 0xd2) = s16(0x66);
        }
    }
    *reinterpret_cast<be<u32>*>(c + 0x3e0) = 0u;
}

// @gow2 000fb8a0
void air_current_push_b177(u8* s, u8* node, u8* c) {
    auto* n = reinterpret_cast<engine::WorldNode*>(node);
    const be<f32>* m = n->local.m;
    if (s16(n->joint) != -1) {
        if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, u64(engine::g_xform_stamp));
        m = n->world.m;
    }
    const f32 m0 = m[0], m1 = m[1], m2 = m[2], m4 = m[4], m5 = m[5], m6 = m[6], m7 = m[7];
    const f32 m8 = m[8], m9 = m[9], m10 = m[10];
    const f32 dy = fl(c, 0x84) - f32(m[13]);
    const f32 dx = fl(c, 0x80) - f32(m[12]);
    const f32 dz = fl(c, 0x88) - f32(m[14]);
    const f32 h = std::fmaf(dz, m6, std::fmaf(dx, m4, dy * m5)) * 0.0625f;
    if (!(h >= 0.0f)) return;
    const f32 top = fl(s, 8);
    if (!(h < top)) return;
    const f32 r = fl(s, 0);
    const f32 mass = fl(ptr<u8>(word(c, 0x1c0)), 0x34);
    const f32 a = std::fmaf(dz, m10, std::fmaf(dx, m8, dy * m9));
    const f32 b = std::fmaf(dz, m2, std::fmaf(dx, m0, dy * m1));
    if (!(std::fmaf(b, b, a * a) < (r * r) * 256.0f)) return;
    const f32 v = std::fmaf(m6, fl(c, 0xe8), std::fmaf(m4, fl(c, 0xe0), m5 * fl(c, 0xe4))) / (mass * 16.0f);
    f32 lift = 0.0f;
    if (fl(s, 0xc) > v) {
        f32 at_top = f32(g_005434a4);
        if (word(c, 0x168) & 0x1000u) at_top = at_top * fl(ptr<u8>(word(c, 0x3ac)), 0x98);
        const f32 k = std::sqrt(h) / std::sqrt(top);
        const f32 base = fl(s, 4);
        lift = base - (base - at_top) * k;
    }
    if (v < 0.0f) lift = std::fmaf(v, -0.9f, lift);
    const f32 f = ((mass * (lift * (f32(g_0056bafc[0]) * f32(g_0056baf0))))) * 16.0f;
    if (!(f > 0.0f)) return;
    const engine::Vec4 push{f * m4, f * m5, f * m6, f * m7};
    if (word(c, 0x168) & 0x1000u) {
        creature_glide_reset_b177(c);
        engine::vcall<void>(c, 11, push, 1u);
    } else {
        engine::vcall<void>(c, 11, push, 0u);
    }
}

// @gow2 000fbca8
void air_current_frame_b177(u32 state, engine::C4Obj* o) {
    u8* s = ptr<u8>(state);
    u8* ob = reinterpret_cast<u8*>(o);
    if (word(ob, 0x4c) == 0 || u32(g_00577968) == 0) return;
    u8* hero = ptr<u8>(word(ptr<u8>(u32(g_00577968)), 4));
    if ((word(hero, 0x168) & 0x1000u) || word(s, 0x10)) air_current_push_b177(s, ptr<u8>(word(ob, 0x18)), hero);
    if (word(s, 0x14) == 0) return;
    for (u32 nd = word(g_00576ae8, 0); nd != addr_of(g_00576ae8); nd = word(ptr<u8>(nd), 0))
        air_current_push_b177(s, ptr<u8>(word(ob, 0x18)), ptr<u8>(word(ptr<u8>(word(ptr<u8>(nd), 8)), 4)));
}

}
