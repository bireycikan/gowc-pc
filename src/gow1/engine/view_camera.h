#pragma once
#include "gow1/engine/camera.h"
#include "gow1/render/view.h"

namespace gowc::engine {

inline Camera* view_camera(render::View* v) {
    auto* head = reinterpret_cast<render::ViewLink*>(&v->cameras);
    render::ViewLink* first = v->cameras.next.get();
    return first != head ? first->camera.get() : nullptr;
}

inline const Mat4* camera_view(Camera* cam) {
    const Mat4* world = &cam->local;
    if (s16(cam->joint) != kJointNone) {
        if (u64(cam->stamp) != u64(g_xform_stamp)) node_update_world(cam, g_xform_stamp);
        world = &cam->world;
    }
    if (u64(cam->_f0) < u64(cam->stamp)) {
        cam->_f0 = u64(cam->stamp);
        Mat4 inv;
        render::mat4_inverse_rigid(&inv, world);
        cam->projection = inv;
        cam->dirty = 1;
    }
    return &cam->projection;
}

}
