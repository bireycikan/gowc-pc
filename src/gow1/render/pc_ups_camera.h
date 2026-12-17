// PC: hook (no PS3 counterpart): the frame's camera for DLSS / FSR, whose history is reset when the camera jumps
#pragma once
#include "gow1/render/view.h"
#include "platform/rsx/upscale.h"

namespace gowc::render {

inline void pc_ups_camera(const View* v) {
    const auto* head = reinterpret_cast<const ViewLink*>(&v->cameras);
    if (v->cameras.next.get() == head) return;
    if ((u32(v->_3b0) & 0x800000aau) != 0) return;
    float m[16];
    for (int i = 0; i < 16; ++i) m[i] = f32(v->camera_world.m[i]);
    const float area = (f32(v->vp_x1) - f32(v->vp_x0)) * (f32(v->vp_y1) - f32(v->vp_y0));
    rsx::ups::camera(m, f32(v->tan_x), area, f32(v->tan_y), -f32(v->near_plane), -f32(v->far_plane));
}

}
