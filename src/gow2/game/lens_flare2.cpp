#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/render/render_cmd.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"

namespace gowc::render {
void flare_draw(const u8* flare, const be<f32>* lo, const be<f32>* hi, f32 alpha, const be<f32>* centre, f32 hw,
                f32 hh);   // 0x246bc4
engine::Vec4* view_to_camera2(engine::Vec4* out, View* v, engine::Vec4 p);         // 0x29af0c
engine::Vec4* view_world_to_screen2(engine::Vec4* out, View* v, engine::Vec4 p);   // 0x29b328
}

namespace gowc::engine {
void* find_named(const char* name);   // 0x2b27b4
}

namespace gowc::game {

using engine::Vec4;

namespace {

u8* rp(const u8* p, u32 off) { return ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(p + off))); }
f32 rf(const u8* p, u32 off) { return f32(*reinterpret_cast<const be<f32>*>(p + off)); }

s32 ftoi(f32 v) {
    if (!(v == v)) return std::numeric_limits<s32>::min();
    if (v >= 2147483647.0f) return std::numeric_limits<s32>::max();
    if (v <= -2147483648.0f) return std::numeric_limits<s32>::min();
    return s32(v);
}

}

// @gow2 001154a4
Vec4* lens_flare_point2(Vec4* out, u8* f) {
    u8* o = rp(f, 0x1c);
    u8* owner = rp(o, 0x18);
    if (auto* m = reinterpret_cast<engine::Model*>(rp(owner, 0xfc))) {
        engine::Mat4 w;
        engine::model_joint_world(&w, m, s32(u32(*reinterpret_cast<const be<u16>*>(o + 0x2e))));
        out->x = w.m[12];
        out->y = w.m[13];
        out->z = w.m[14];
        out->w = w.m[15];
    } else {
        out->x = rf(owner, 0x50);
        out->y = rf(owner, 0x54);
        out->z = rf(owner, 0x58);
        out->w = rf(owner, 0x5c);
    }
    return out;
}

// @gow2 00115918
void lens_flare_cmd_apply2(u8* f, render::View* v) {
    Vec4 p;
    lens_flare_point2(&p, f);
    Vec4 cam;
    render::view_to_camera2(&cam, v, p);
    const f32 z = cam.z;
    if (f32(v->near_plane) < z) return;
    if (!(f32(v->far_plane) <= z)) return;
    Vec4 s;
    render::view_world_to_screen2(&s, v, p);

    const s32 r = ftoi(rf(f, 0x24) * 0.5f) << 4;
    const s32 sx = ftoi(f32(s.x));
    const s32 w16 = s32(u32(render::g_video.render_w)) << 4;
    const s32 h16 = s32(u32(render::g_video.render_h)) << 4;
    const u64 xyoffset = u64(*reinterpret_cast<const be<u64>*>(rp(reinterpret_cast<const u8*>(v), 0x3b8) + 0x58));
    const s32 x0 = s32(u32(xyoffset));
    const s32 y0 = s32(u32(xyoffset >> 32));
    const s32 xmin = x0 + 0x10, xmax = x0 + w16 - 0x10;
    if (sx + r < xmin) return;
    if (sx - r > xmax) return;
    const s32 sy = ftoi(f32(s.y));
    const s32 ymin = y0 + 0x10, ymax = y0 + h16 - 0x10;
    if (sy + r < ymin) return;
    if (sy - r > ymax) return;

    const s32 b = ftoi(rf(f, 0x28) * 0.5f);
    const s32 b16 = b << 4;
    const s32 left = std::max(xmin, std::min(xmax, sx - b16));
    const s32 right = std::max(xmin, std::min(xmax, sx + b16));
    const s32 top = std::max(ymin, std::min(ymax, sy - b16));
    const s32 bottom = std::max(ymin, std::min(ymax, sy + b16));
    s32 n = right - left;
    if (n > bottom - top) n = bottom - top;
    if (n <= 0) return;

    const f32 fw = f32(w16), fh = f32(h16);
    const f32 zz = 1.0f - (f32(ftoi(f32(s.z))) * 0.0625f - 524288.0f) * 1.9073486328125e-06f;
    const be<f32> lo[4] = {f32(left - x0) * 2.0f / fw - 1.0f, f32(top - y0) * -2.0f / fh + 1.0f, zz, 1.0f};
    const be<f32> hi[4] = {f32(right - x0) * 2.0f / fw - 1.0f, f32(bottom - y0) * -2.0f / fh + 1.0f, zz, 1.0f};
    const be<f32> centre[4] = {f32(sx - x0) * 2.0f / fw - 1.0f, f32(sy - y0) * -2.0f / fh + 1.0f, zz, 1.0f};
    const f32 alpha = f32(s32((n * 0xc0) / (b << 5))) * 0.0078125f;
    const f32 r2 = f32(r) + f32(r);
    render::flare_draw(rp(f, 0x20), lo, hi, alpha, centre, r2 / fw, r2 / fh);
}

namespace {

render::DrawSystem* draw_system() { return reinterpret_cast<render::DrawSystem*>(engine::class_by_type(2)); }
be<u32>& wf(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }

void lens_flare_cmd_dtor2(render::RenderCmd* c);
void lens_flare_cmd_destroy2(render::RenderCmd* c);
void lens_flare_cmd_apply_slot2(render::RenderCmd* c, render::View* v) { lens_flare_cmd_apply2(reinterpret_cast<u8*>(c), v); }
const render::RenderCmdVt k_lens_flare_vt2 = {lens_flare_cmd_dtor2, lens_flare_cmd_destroy2, lens_flare_cmd_apply_slot2,
                                              render::render_cmd_pending};   // @gow2 00512b28

void lens_flare_unlink2(u8* f) {
    render::draw_unlink(draw_system(), 2, 5, reinterpret_cast<render::RenderCmd*>(f));
    wf(f, 0x2c) = 0u;
}

// @gow2 001156f4 @gow2 00115d70
void lens_flare_cmd_dtor2(render::RenderCmd* c) {
    c->vt = &k_lens_flare_vt2;
    if (u32(wf(reinterpret_cast<u8*>(c), 0x2c))) lens_flare_unlink2(reinterpret_cast<u8*>(c));
    c->vt = &render::g_render_cmd_vt;
}

// @gow2 00115df4
void lens_flare_cmd_destroy2(render::RenderCmd* c) {
    lens_flare_cmd_dtor2(c);
    mem::free(c);
}

// @gow2 00115678
void lens_flare_enter2(engine::C4Obj* o) {
    u8* f = ptr<u8>(u32(wf(reinterpret_cast<u8*>(o), 0x50)));
    if (!f || u32(wf(f, 0x2c))) return;
    render::draw_link(draw_system(), 2, 5, 0, reinterpret_cast<render::RenderCmd*>(f));
    wf(f, 0x2c) = 1u;
}

// @gow2 00115778
void lens_flare_leave2(engine::C4Obj* o) {
    u8* f = ptr<u8>(u32(wf(reinterpret_cast<u8*>(o), 0x50)));
    if (!f || !u32(wf(f, 0x2c))) return;
    lens_flare_unlink2(f);
}

}

// @gow2 00115550 @gow2 001157f0
void lens_flare_state2(u32 state, engine::C4Obj* co, u32 words) {
    u8* f = ptr<u8>(state);
    u8* o = reinterpret_cast<u8*>(co);
    auto* c = reinterpret_cast<render::RenderCmd*>(f);
    c->next = nullptr;
    c->prev = nullptr;
    c->vt = &render::g_render_cmd_vt;
    c->flags = 3;
    c->mask = 1;
    c->vt = &k_lens_flare_vt2;
    wf(f, 0x2c) = 0u;
    wf(f, 0x18) = words;
    wf(f, 0x1c) = addr_of(o);
    char name[0x40];
    std::snprintf(name, sizeof name, "MAT_%s", ptr<const char>(words + 8));   // @lib gow2 00373638 sprintf
    u8* mat = static_cast<u8*>(engine::find_named(name));
    if (!mat) return;
    const u32 tex = wf(ptr<u8>(u32(wf(mat, 0x54))), 0x44);
    wf(f, 0x20) = tex;
    if (!tex) return;
    wf(f, 0x24) = u32(*ptr<be<u32>>(words + 0));
    wf(f, 0x28) = u32(*ptr<be<u32>>(words + 4));
    render::draw_link(draw_system(), 2, 5, 0, c);
    wf(f, 0x2c) = 1u;
    wf(o, 0x44) = bfn<void(engine::C4Obj*)>::to_addr(lens_flare_leave2);
    wf(o, 0x50) = state;
    wf(o, 0x38) = bfn<void(engine::C4Obj*)>::to_addr(lens_flare_enter2);
}

}
