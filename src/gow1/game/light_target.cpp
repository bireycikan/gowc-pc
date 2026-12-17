#include "gow1/game/light_target.h"
#include "gow1/core/trig.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/view_camera.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/mem/heap.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"

#include <cmath>

extern "C" {
extern gowc::be<gowc::u32> g_00563a1c;
}

namespace gowc::engine {
struct LightTarget;
void light_target_view_depth(LightTarget* t, render::View* v);   // 0x142844
}

namespace gowc::game {
void fog_settings_add_vars(u8* fog, const char* dir);   // 0x1428c8

using engine::Vec4;
using render::RenderCmd;
using render::View;

LightTarget* light_target() { return ptr<LightTarget>(u32(g_00563a1c)); }

namespace {

bool vec_differs(const Vec4& a, const Vec4& b) {
    return f32(a.x) != f32(b.x) || f32(a.y) != f32(b.y) || f32(a.z) != f32(b.z) || f32(a.w) != f32(b.w);
}

// @gow1 003819f4
void light_target_dtor(RenderCmd* self) {
    auto* t = static_cast<LightTarget*>(self);
    for (auto& a : t->arenas)
        if (mem::DoubleArena* p = a.get()) p->vt->destroy(p);
    t->vt = &render::g_render_cmd_vt;
}

// @gow1 00381afc
void light_target_destroy(RenderCmd* self) {
    light_target_dtor(self);
    mem::free(self);
}

// @gow1 00142bdc
u32 light_target_pending(RenderCmd* self, View* view) {
    auto* t = static_cast<LightTarget*>(self);
    LightSet* s = t->set.get();
    engine::light_target_view_depth(reinterpret_cast<engine::LightTarget*>(t), view);
    const u32 old = t->_68;
    t->_68 = (u32(render::g_video.mode) & 8) ? (old | 1) : (old & ~1u);
    if (u32(t->_68) != old || (u32(s->flags) & 1)) {
        s->flags = u32(s->flags) & ~1u;
        t->flags = u32(t->flags) | 2;
    }
    return u32(t->flags) & 2;
}

// @gow1 001429d8
void light_target_slot_4(RenderCmd*, u32 b, void* a) {
    if (!a) return;
    fog_settings_add_vars(static_cast<u8*>(a), ptr<const char>(b));
}

struct LightTargetVt {
    void (*dtor)(RenderCmd*);
    void (*destroy)(RenderCmd*);
    void (*apply)(RenderCmd*, View*);
    u32 (*pending)(RenderCmd*, View*);
    void (*slot_4)(RenderCmd*, u32, void*);
};

s64 trunc_s64(f32 v) {
    if (std::isnan(v)) return INT64_MIN;
    if (v >= 9223372036854775808.0f) return INT64_MAX;
    if (v < -9223372036854775808.0f) return INT64_MIN;
    return s64(v);
}

void wrap_corners(be<f32>* c) {
    if (f32(c[0]) < 0.0f) {
        const f32 k = f32(u32(trunc_s64(-f32(c[0])) + 1));
        for (int i = 0; i < 4; ++i) c[i] = k + f32(c[i]);
    }
}
void wrap_corners_high(be<f32>* c) {
    if (f32(c[0]) > 8.0f) {
        const f32 k = (f32(u32(trunc_s64(c[0]))) - 8.0f) + 1.0f;
        for (int i = 0; i < 4; ++i) c[i] = f32(c[i]) - k;
    }
}

constexpr f32 kTwoPi = 6.28318405f;

// @gow1 00142ca4
void light_target_draw(RenderCmd* self, View* view) {
    auto* t = static_cast<LightTarget*>(self);
    LightSet* s = t->set.get();
    if (s32(s->stamp) != s32(render::g_video.frame)) {
        if (f32(view->zscale) != 524287.0f) {
            view->zscale = 524287.0f;
            view->dirty = 1;
        }
        return;
    }
    const u32 layered = (u32(s->flags) >> 1) & 1;
    be<f32> layers[3];
    bool on;
    if (layered) {
        layers[0] = f32(s->f4c);
        layers[1] = f32(s->f50);
        layers[2] = f32(s->f54);
        on = true;
    } else {
        layers[0] = layers[1] = layers[2] = 0.0f;
        on = f32(s->colour.w) > 0.0f;
    }
    if (reinterpret_cast<const LightTargetVt*>(t->vt.get())->pending(self, view)) t->flags = u32(t->flags) & ~2u;
    if (on) {
        be<f32> u[4] = {0.0f, 0.0f, 0.0f, 0.0f}, v[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        if (s->texture.get()) {
            engine::Camera* cam = engine::view_camera(view);
            const engine::Mat4* world = &cam->local;
            if (s16(cam->joint) != engine::kJointNone) {
                if (u64(cam->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(cam, engine::g_xform_stamp);
                world = &cam->world;
            }
            engine::Mat4 turn;
            render::mat4_mul(&turn, world, &t->xform);
            const f32 r1x = turn.m[4], r2z = turn.m[10], r2y = turn.m[9], r2x = turn.m[8];
            t->xform = *engine::camera_view(engine::view_camera(view));
            auto* scale = reinterpret_cast<be<f32>*>(&s->scale);
            const f32 k = (kTwoPi / f32(engine::view_camera(view)->fov)) * f32(*scale);
            const f32 yaw = math::atan2_xy(r2z, r2x);
            const f32 quarter = k * -0.25f;
            const f32 pitch = k * math::atan2_xy(r2z, r2y);
            const f32 du = k * yaw;
            const f32 spin = math::asin_poly(r1x) + f32(s->spin);
            const f32 su = f32(s->scroll_u);
            const f32 sv = f32(s->scroll_v);
            s->spin = spin;
            *scale = f32(*scale) + 0.0f;
            s->scroll_v = sv - (quarter + pitch / kTwoPi);
            s->scroll_u = (du / kTwoPi + quarter) + su;
            s->angle = f32(s->angle) + spin;
            const f32 cu = (((f32(s->u[0]) + f32(s->u[1])) + f32(s->u[2])) + f32(s->u[3])) * 0.25f;
            const f32 cv = (((f32(s->v[0]) + f32(s->v[1])) + f32(s->v[2])) + f32(s->v[3])) * 0.25f;
            const f32 a = s->spin;
            const f32 cos_s = math::sin_cos(a, 1), sin_s = math::sin_cos(a, 0);
            const f32 b = s->angle;
            const f32 cos_a = math::sin_cos(b, 1), sin_a = math::sin_cos(b, 0);
            for (int i = 0; i < 4; ++i) {
                const f32 off_u = std::fmaf(cos_a, f32(s->scroll_u), -(sin_a * f32(s->scroll_v)));
                const f32 dv = f32(s->v[i]) - cv;
                const f32 dui = f32(s->u[i]) - cu;
                const f32 nu = std::fmaf(cos_s, dui, -(sin_s * dv));
                const f32 nv = std::fmaf(sin_s, dui, cos_s * dv);
                s->u[i] = (cu + nu) + off_u;
                const f32 off_v = std::fmaf(sin_a, f32(s->scroll_u), cos_a * f32(s->scroll_v));
                s->v[i] = (cv + nv) + off_v;
            }
            wrap_corners(s->u);
            wrap_corners(s->v);
            wrap_corners_high(s->u);
            wrap_corners_high(s->v);
            const f32 cu2 = (((f32(s->u[0]) + f32(s->u[1])) + f32(s->u[2])) + f32(s->u[3])) * 0.25f;
            const f32 cv2 = (((f32(s->v[0]) + f32(s->v[1])) + f32(s->v[2])) + f32(s->v[3])) * 0.25f;
            const f32 sc = *scale;
            for (int i = 0; i < 4; ++i) {
                u[i] = std::fmaf(sc, f32(s->u[i]) - cu2, cu2);
                v[i] = std::fmaf(sc, f32(s->v[i]) - cv2, cv2);
            }
            f32 ang = s->angle;
            if (ang > kTwoPi) {
                ang = ang - kTwoPi;
                s->angle = ang;
            }
            if (ang < 0.0f) s->angle = ang + kTwoPi;
            s->spin = 0.0f;
            s->scroll_u = 0.0f;
            s->scroll_v = 0.0f;
        }
        render::fog_layer_draw(s->texture.get(), layered, s16(s->mode), u, v, layers, s);
    }
    if (t->set.get() != &t->own) {
        t->set = &t->own;
        t->flags = u32(t->flags) | 2;
    }
}
const LightTargetVt k_light_target_vt = {light_target_dtor, light_target_destroy, light_target_draw,
                                         light_target_pending, light_target_slot_4};   // @gow1 004d4968

mem::DoubleArena* light_arena(u32 size) {
    auto* a = static_cast<mem::DoubleArena*>(mem::alloc(sizeof(mem::DoubleArena)));
    a->vt = &mem::g_arena_vt;
    mem::double_arena_setup(a, size);
    return a;
}

}

// @gow1 00142760
void light_set_colour(LightSet* s, Vec4 colour, u32 word_38, u32 depth, s32 mode) {
    if (vec_differs(s->colour, colour)) {
        s->colour = colour;
        s->flags = u32(s->flags) | 1;
    }
    s->flags = u32(s->flags) & ~2u;
    if (u32(s->depth) != depth) {
        s->depth = depth;
        s->flags = u32(s->flags) | 1;
    }
    if (s32(s16(s->mode)) != mode) {
        s->mode = s16(mode);
        s->flags = u32(s->flags) | 1;
    }
    if (u32(s->word_38) != word_38) {
        s->word_38 = word_38;
        s->flags = u32(s->flags) | 1;
    }
    s->stamp = u32(s32(render::g_video.frame));
}

// @gow1 00142a20
void light_set_layers(f32 a, f32 b, f32 c, LightSet* s, Vec4 colour, Vec4 v10, Vec4 v20) {
    if (vec_differs(s->colour, colour)) {
        s->colour = colour;
        s->flags = u32(s->flags) | 1;
    }
    if (vec_differs(s->vec_10, v10)) {
        s->vec_10 = v10;
        s->flags = u32(s->flags) | 1;
    }
    if (vec_differs(s->vec_20, v20)) {
        s->vec_20 = v20;
        s->flags = u32(s->flags) | 1;
    }
    if (f32(s->f4c) != a) {
        s->f4c = a;
        s->flags = u32(s->flags) | 1;
    }
    if (f32(s->f50) != b) {
        s->f50 = b;
        s->flags = u32(s->flags) | 1;
    }
    if (f32(s->f54) != c) {
        s->f54 = c;
        s->flags = u32(s->flags) | 1;
    }
    s->flags = u32(s->flags) | 2;
}

// @gow1 001434dc
void light_target_create(u8* level) {
    auto* vp = static_cast<View*>(engine::find_named("The_Viewport"));
    auto* hdr = reinterpret_cast<engine::ObjHdr*>(level + 4);
    engine::ObjClass* lc = g_006cffd0[engine::obj_class(hdr->id)].get();
    lc->vt->slot_40(lc, hdr);
    const u32 mask = vp->_3b0;
    auto* t = static_cast<LightTarget*>(mem::heap_alloc(mem::heap_current(), sizeof(LightTarget), 0x10));
    t->prev = nullptr;
    t->next = nullptr;
    t->flags = 3;
    t->vt = &render::g_render_cmd_vt;
    t->mask = mask;
    t->_68 = 1;
    t->vt = reinterpret_cast<const render::RenderCmdVt*>(&k_light_target_vt);
    LightSet& s = t->own;
    s.vec_20 = Vec4{};
    s.vec_10 = Vec4{};
    s.colour = Vec4{};
    s.depth = 0x10000;
    s.word_38 = 0xffffffffu;
    s.mode = 0;
    s.scroll_u = 0.0f;
    s.scroll_v = 0.0f;
    s.spin = 0.0f;
    s.scale = 0;
    s.angle = 0.0f;
    s.u[0] = -0.5f;
    s.u[1] = -0.5f;
    s.texture = nullptr;
    s.f4c = 0.0f;
    s.u[3] = 0.5f;
    s.v[0] = -0.375f;
    s.v[1] = 0.375f;
    s.f50 = 0.5f;
    s.u[2] = 0.5f;
    s.v[2] = -0.375f;
    s.v[3] = 0.375f;
    s.f54 = 1.0f;
    s.owner = nullptr;
    t->arenas[0] = light_arena(0x21c0);
    t->arenas[1] = light_arena(0x2040);
    t->arenas[2] = light_arena(0x3c0);
    t->arenas[3] = light_arena(0x2100);
    for (u32 i = 0; i < 16; ++i) t->xform.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    if (t->set.get() != &t->own) {
        t->set = &t->own;
        t->flags = u32(t->flags) | 2;
    }
    g_00563a1c = addr_of(t);
    engine::ObjClass* world = g_006cffd0[27].get();
    world->vt->slot_44(world);
    render::draw_link(reinterpret_cast<render::DrawSystem*>(g_006cffd0[2].get()), 2, 5, 0x7100, t);
}

}
