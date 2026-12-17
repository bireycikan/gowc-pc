#include <cmath>

#include "gow1/core/trig.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/object.h"
#include "gow1/render/view.h"

extern "C" {
extern gowc::be<gowc::u32> g_007f0790;
}

namespace gowc::render {

using engine::Camera;
using engine::Mat4;

f32 gfx_aspect_now();
void shadow_camera(engine::Mat4* M);

namespace {

const f32 kDefaultTan = 0.56723f;

Camera* first_camera(View* v) {
    ViewLink* head = reinterpret_cast<ViewLink*>(&v->cameras);
    if (v->cameras.next.get() == head) return nullptr;
    return v->cameras.next->camera;
}
const Mat4* camera_world(Camera* cam) {
    if (s16(cam->joint) == -1) return &cam->local;
    if (u64(cam->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(cam, engine::g_xform_stamp);
    return &cam->world;
}
be<u32>& camera_flags(Camera* cam) { return cam->dirty; }   // +0x100
void set_identity(Mat4* m) {
    for (int i = 0; i < 16; i++) m->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

}

// @gow2 00298c1c
void view_set_viewport(f32 x0, f32 y0, f32 x1, f32 y1, f32 fov_scale, f32 aspect_scale, View* v) {
    v->vp_x0 = x0;
    v->vp_y0 = y0;
    v->dirty = 1;
    v->vp_x1 = x1;
    v->vp_y1 = y1;
    v->fov_scale = fov_scale;
    v->aspect_scale = aspect_scale;
}

// @gow2 002993f8
void view_set_projection(View* v) {
    Camera* cam = first_camera(v);
    if (cam) {
        const f32 half = f32(cam->fov) * 0.5f;
        const f32 c = math::sin_cos(half, 1);
        const f32 s = math::sin_cos(half, 0);
        const f32 t = (s / c) * f32(v->fov_scale);
        v->tan_x = t;
        if (t <= 0.0f) v->tan_x = kDefaultTan;
    } else {
        v->tan_x = kDefaultTan;
    }
    const f32 ratio = (f32(v->vp_y1) - f32(v->vp_y0)) / (f32(v->vp_x1) - f32(v->vp_x0));
    const f32 a = v->aspect;
    if (a > 0.0f)
        v->tan_y = (ratio * (f32(v->tan_x) * f32(v->aspect_scale))) / a;
    else
        v->tan_y = (ratio * (f32(v->tan_x) * f32(v->aspect_scale))) / gfx_aspect_now();

    f32 n = v->near_plane, f = v->far_plane;
    const f32 tx = v->tan_x, ty = v->tan_y;
    Mat4& p = v->proj;
    p.m[0] = 1.0f / tx;  p.m[1] = 0.0f;       p.m[2] = 0.0f;                    p.m[3] = 0.0f;
    p.m[4] = 0.0f;       p.m[5] = -1.0f / ty; p.m[6] = 0.0f;                    p.m[7] = 0.0f;
    p.m[8] = 0.0f;       p.m[9] = 0.0f;       p.m[10] = (n + f) / (n - f);      p.m[11] = -1.0f;
    p.m[12] = 0.0f;      p.m[13] = 0.0f;      p.m[14] = f * (n + n) / (f - n);  p.m[15] = 0.0f;

    n = v->near_plane;
    f = v->far_plane;
    Mat4& q = v->inv_proj;
    q.m[0] = f32(v->tan_x); q.m[1] = 0.0f;              q.m[2] = 0.0f;   q.m[3] = 0.0f;
    q.m[4] = 0.0f;          q.m[5] = -f32(v->tan_y);    q.m[6] = 0.0f;   q.m[7] = 0.0f;
    q.m[8] = 0.0f;          q.m[9] = 0.0f;              q.m[10] = 0.0f;  q.m[11] = (f - n) / (f * (n + n));
    q.m[12] = 0.0f;         q.m[13] = 0.0f;             q.m[14] = -1.0f; q.m[15] = (f + n) / (f * (n * -2.0f));
}

// @gow2 00299678
void view_update(View* v) {
    Camera* cam = first_camera(v);
    view_set_projection(v);
    view_set_screen(v);
    view_set_gs_projection(v);
    if (cam) {
        Mat4 m = *camera_world(cam);
        if (u64(cam->_f0) < u64(cam->stamp)) {
            if (u32(g_007f0790) != 0) shadow_camera(&m);
            cam->_f0 = u64(cam->stamp);
            Mat4 inv;
            mat4_inverse_rigid(&inv, &m);
            cam->projection = inv;
            camera_flags(cam) = u32(camera_flags(cam)) | 1u;
        }
        v->view = cam->projection;
        v->camera_world = *camera_world(cam);
    } else {
        set_identity(&v->view);
        set_identity(&v->camera_world);
    }
    Mat4 t;
    mat4_mul(&t, &v->view, &v->proj);
    v->view_proj = t;
    mat4_mul(&t, &v->view, &v->gs_proj);
    v->view_gs_proj = t;
    mat4_mul(&t, &v->view_proj, &v->screen);
    v->view_proj_screen = t;
    mat4_mul(&t, &v->proj, &v->screen);
    v->proj_screen = t;
    view_set_planes(v);
    v->dirty = 0;
    if (cam) camera_flags(cam) = u32(camera_flags(cam)) & ~1u;
}

// @gow2 00299ff4 @gow2 0029a348
void view_construct(void* p) {
    View* v = static_cast<View*>(p);
    ViewLink* head = reinterpret_cast<ViewLink*>(&v->cameras);
    v->cameras.next = head;
    v->cameras.prev = head;
    view_set_viewport(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, v);
    v->near_plane = -10.0f;
    v->far_plane = -10000.0f;
    v->aspect = 0.0f;
    v->zscale = 524287.0f;
    Camera* cam = first_camera(v);
    if (u32(v->dirty) != 0 || (cam && (u32(camera_flags(cam)) & 3u) != 0)) view_update(v);
    v->_3a4 = 0;
    v->_3b4 = 0;
    v->_3b0 = 0x41;
    v->_3a8 = 1;
    v->_3bc = 0;
}

void view_add_camera(View* v, Camera* cam, u32 priority);   // 0x298d80

// @gow2 00299ef4 @gow2 0029a248
void view_construct_camera2(View* v, Camera* cam, u32 priority) {
    ViewLink* head = reinterpret_cast<ViewLink*>(&v->cameras);
    v->cameras.next = head;
    v->cameras.prev = head;
    view_add_camera(v, cam, priority);
    view_set_viewport(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, v);
    v->near_plane = -10.0f;
    v->far_plane = -10000.0f;
    v->aspect = 0.0f;
    v->zscale = 524287.0f;
    Camera* first = first_camera(v);
    if (u32(v->dirty) != 0 || (first && (u32(camera_flags(first)) & 3u) != 0)) view_update(v);
    v->_3a4 = 0;
    v->_3b4 = 0;
    v->_3b0 = 0x41;
    v->_3a8 = 1;
    v->_3bc = 0;
}

}

namespace gowc::render {
// @gow2 0029af0c
engine::Vec4* view_to_camera2(engine::Vec4* out, View* v, engine::Vec4 p) {
    Camera* cam = first_camera(v);
    if (u32(v->dirty) != 0 || (cam && (u32(camera_flags(cam)) & 3) != 0)) view_update(v);
    const Mat4* m = &v->view;
    const f32 x = p.x, y = p.y, z = p.z, w = p.w;
    f32 r[4];
    for (int i = 0; i < 4; i++)
        r[i] = std::fmaf(w, f32(m->m[12 + i]), std::fmaf(z, f32(m->m[8 + i]), std::fmaf(x, f32(m->m[i]), y * f32(m->m[4 + i]))));
    out->x = r[0];
    out->y = r[1];
    out->z = r[2];
    out->w = r[3];
    return out;
}

namespace {
void refresh2(View* v) {
    Camera* cam = first_camera(v);
    if (u32(v->dirty) != 0 || (cam && (u32(camera_flags(cam)) & 3) != 0)) view_update(v);
}
engine::Vec4* transform2(engine::Vec4* out, View* v, const engine::Vec4& p, const Mat4* m) {
    refresh2(v);
    const f32 x = p.x, y = p.y, z = p.z, w = p.w;
    f32 r[4];
    for (int i = 0; i < 4; i++)
        r[i] = std::fmaf(w, f32(m->m[12 + i]), std::fmaf(z, f32(m->m[8 + i]), std::fmaf(x, f32(m->m[i]), y * f32(m->m[4 + i]))));
    out->x = r[0];
    out->y = r[1];
    out->z = r[2];
    out->w = r[3];
    return out;
}
engine::Vec4* project2(engine::Vec4* out, View* v, const engine::Vec4& p, const Mat4* m) {
    engine::Vec4 t;
    transform2(&t, v, p, m);
    const f32 w = t.w;
    const f32 x = f32(t.x) / w, ww = w / w, y = f32(t.y) / w, z = f32(t.z) / w;
    out->x = x * 16.0f;
    out->y = y * 16.0f;
    out->z = z * 16.0f;
    out->w = ww * 16.0f;
    return out;
}
}

// @gow2 0029ac24
engine::Vec4* view_project2(engine::Vec4* out, View* v, engine::Vec4 p) { return project2(out, v, p, &v->proj_screen); }
// @gow2 0029a59c
engine::Vec4* view_camera_to_world2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->camera_world); }
// @gow2 0029adb0
engine::Vec4* view_unproject2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->inv_proj); }
// @gow2 0029a90c
engine::Vec4* view_clip_to_gs_screen2(engine::Vec4* out, View* v, engine::Vec4 p) { return project2(out, v, p, &v->gs_screen); }
// @gow2 0029aa98
engine::Vec4* view_clip_to_screen2(engine::Vec4* out, View* v, engine::Vec4 p) { return project2(out, v, p, &v->screen); }
// @gow2 0029b070
engine::Vec4* view_gs_clip2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->gs_proj); }
// @gow2 0029b1cc
engine::Vec4* view_clip2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->proj); }
// @gow2 0029b328
engine::Vec4* view_world_to_screen2(engine::Vec4* out, View* v, engine::Vec4 p) { return project2(out, v, p, &v->view_proj_screen); }
// @gow2 0029a0ec
engine::Vec4* view_world_to_gs_clip2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->view_gs_proj); }
// @gow2 0029a440
engine::Vec4* view_world_to_clip2(engine::Vec4* out, View* v, engine::Vec4 p) { return transform2(out, v, p, &v->view_proj); }
// @gow2 0029a6f8
engine::Vec4* view_screen_point2(f32 depth, engine::Vec4* out, View* v, engine::Vec4 p) {
    refresh2(v);
    const f32 tx = v->tan_x, n0 = v->near_plane;
    refresh2(v);
    const f32 n = v->near_plane;
    engine::Vec4 d, c;
    view_camera_to_world2(&d, v, engine::Vec4{(tx * n0) * f32(p.x), (n * f32(v->tan_y)) * -f32(p.y), -n, 0.0f});
    view_camera_to_world2(&c, v, engine::Vec4{0.0f, 0.0f, 0.0f, 1.0f});
    f32 dx = d.x, dy = d.y, dz = d.z;
    const f32 l = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (l != 0.0f) {
        const f32 k = 1.0f / l;
        dz = dz * k;
        dx = dx * k;
        dy = dy * k;
    }
    const f32 nd = -depth;
    out->x = std::fmaf(nd, dx, f32(c.x));
    out->y = std::fmaf(dy, nd, f32(c.y));
    out->z = std::fmaf(dz, nd, f32(c.z));
    out->w = std::fmaf(nd, f32(d.w), f32(c.w));
    return out;
}
}

namespace gowc::engine {
struct C13Part;
bool part_update_world2(C13Part* p, u64 stamp);   // 0x28d048
u64 c13_space_stamp2();                           // 0x28bf70
}

namespace gowc::render {
// @gow2 002de97c @gow2 002de2e8
void view_object_packet2(DrawXformPacket* out, View* view, engine::WorldNode* node) {
    u8* nb = reinterpret_cast<u8*>(node);
    const u64 flags = u64(*reinterpret_cast<be<u64>*>(nb + 0xc0));
    const u32 def54 = u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(node->def.get()) + 0x54));
    auto update = [&]() {
        if (u64(node->stamp) != u64(engine::g_xform_stamp))
            engine::part_update_world2(reinterpret_cast<engine::C13Part*>(node), engine::g_xform_stamp);
    };
    if (flags & 0x0010000000000000ull) {
        update();
        out->matrix = node->world;
    } else {
        Camera* cam = first_camera(view);
        if (cam) {
            Mat4 m = *camera_world(cam);
            if (u64(cam->_f0) < u64(cam->stamp)) {
                if (u32(g_007f0790) != 0) shadow_camera(&m);
                cam->_f0 = u64(cam->stamp);
                Mat4 inv;
                mat4_inverse_rigid(&inv, &m);
                cam->projection = inv;
                camera_flags(cam) = u32(camera_flags(cam)) | 1u;
            }
            out->matrix = cam->projection;
        } else {
            set_identity(&out->matrix);
        }
        if (flags & 0x4000000000000000ull) {
            out->matrix.m[12] = 0.0f;
            out->matrix.m[13] = 0.0f;
            out->matrix.m[14] = 0.0f;
            out->matrix.m[15] = 1.0f;
        }
        if ((def54 & 0x30) || engine::c13_space_stamp2() != 0) {
            update();
            Mat4 t;
            mat4_mul(&t, &node->world, &out->matrix);
            out->matrix = t;
        }
    }
    out->plane1 = view->planes[1];
    out->plane0 = view->planes[0];
    out->near_plane = view->near_plane;
    out->far_plane = view->far_plane;
}
}
