#pragma once
#include "gowc/types.h"

namespace gowc::render {
struct VuBatch;
}
namespace gowc::engine {
struct Mat4;
struct WorldNode;

struct ChainV4 {
    f32 x, y, z, w;
};

struct BladeCurve {
    ChainV4 p0, c0, c1, p1;
};

extern const f32 kChainT020[4], kChainT033[4], kChainT045[4], kChainT058[4], kChainT070[4], kChainT078[4],
    kChainT085[4], kChainT093[4], kChainT100[4];

ChainV4 chain_at(const BladeCurve& c, const f32* w);

f32 chain_len3(f32 x, f32 y, f32 z);

void chain_shape_point(be<f32>* out, const Mat4* m, const ChainV4& v);

void blade_chain_build(render::VuBatch* strip, bool ended, bool emitting, f32 reach, const BladeCurve& c,
                       const ChainV4& tip);

struct BladeChainDraw {
    render::VuBatch* links;
    render::VuBatch* glow;
    render::VuBatch* stencil;
    s32 records, verts;
    s32 st_records, st_verts;
    const be<f32>* ground;
    const be<f32>* shadow_from;
    bool shadow;
    WorldNode* cam;
    f32 link_d, glow_d, shadow_d, seg_len;
    void (*halt)(u8* fx);
    u8* fx;
};

void blade_chain_draw(const BladeChainDraw& fx, const ChainV4& p0, const ChainV4& d0, const ChainV4& p1,
                      const ChainV4& d1);

}
