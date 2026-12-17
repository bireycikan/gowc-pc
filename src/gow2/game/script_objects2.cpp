#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/stencil_volume.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/coll2.h"
#include "gow2/game/follow_cam2.h"
#include "gow2/render/effects.h"

#include <bit>
#include <cmath>
#include <initializer_list>

extern "C" {
extern gowc::be<gowc::u32> g_007eecf4;
extern gowc::be<gowc::u32> g_007eec78;
extern gowc::be<gowc::u32> g_0057683c;
extern gowc::be<gowc::u32> g_006b9ce8;
}

namespace gowc::engine { void c13_part_set_layer_mode2(u8* o, s32 mode); }   // 0x27c3e4

namespace gowc::game {

using engine::Vec4;

namespace {

template <class T> T& fld(u8* p, u32 off) { return *reinterpret_cast<T*>(p + off); }

bool c4_runs2(u8* o) {
    if (!(u16(fld<be<u16>>(o, 4)) & 4)) return false;
    const u32 owner = fld<be<u32>>(o, 0x18);
    return owner == 0 || !(u16(*ptr<be<u16>>(owner + 4)) & 1);
}

// @gow2 000d51bc
void effect_set_grounded2(u8* e, s32 on) {
    auto& f = fld<be<u32>>(e, 0x1c);
    f = on ? (u32(f) | 0x40000u) : (u32(f) & ~0x40000u);
}

// @gow2 00135268
s32 shadow_ray_report2() {
    const u32 f = *ptr<be<u32>>(u32(coll_hit2().material) + u32(g_0057683c));
    return (f & 0x100) ? engine::kCollContinue : 0;
}

u8* shadow_of2(u32 in) {
    const u32 link = *ptr<be<u32>>(in + 0xb8 + u32(g_007eecf4) * 4);
    if (link == 0 || link == 0x14) return nullptr;
    return ptr<u8>(link - 0x14);
}

}

// @gow2 001352a0
void shadow_set_ground2(u32 in, Vec4 at, u8* extra, u8* actor) {
    u8* sh = shadow_of2(in);
    if (!sh) return;
    const u32 cam_state = u32(g_follow_vols2.state);
    if (cam_state == 0) return;
    const u32 cam = *ptr<be<u32>>(cam_state + 8);
    if (cam == 0) return;
    const f32 x = at.x, y = at.y, z = at.z, w = at.w;
    s32 hit = 0;
    f32 px = x, py = y, pz = z, d = 0.0f;
    f32 lx = 0.0f, ly = 0.0f, lz = 0.0f, lw = 0.0f;
    if (u32(fld<be<u32>>(sh, 0x12c)) != 0) {
        lx = fld<be<f32>>(sh, 0xfc);
        ly = fld<be<f32>>(sh, 0x100);
        lz = fld<be<f32>>(sh, 0x104);
        lw = fld<be<f32>>(sh, 0x108);
        f32 dy = y - ly, dx = x - lx, dz = z - lz;
        const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            dz = dz * inv;
            dx = dx * inv;
            dy = dy * inv;
        }
        const f32 cy = y - f32(*ptr<be<f32>>(cam + 0x54));
        const f32 cx = x - f32(*ptr<be<f32>>(cam + 0x50));
        const f32 cz = z - f32(*ptr<be<f32>>(cam + 0x58));
        d = std::sqrt(std::fmaf(cz, cz, std::fmaf(cx, cx, cy * cy))) * 0.0625f;
        const f32 reach = engine::stencil_volume_far(reinterpret_cast<const engine::StencilVolume*>(sh));
        f32 ray = 128.0f;
        bool cast = true;
        if (!(d <= reach)) {
            const f32 k = std::fmaf(reach, 1.1f, -d) / (reach * 0.1f);
            if (k <= 0.0f) cast = false;
            ray = k * 128.0f;
        }
        if (cast) {
            CollQuery2& q = coll_query2();
            q._00 = 0xfe14e008u;
            q._20 = 0;
            q.mask = 0x4d330042u;
            q.report = shadow_ray_report2;
            q.flags = 2;
            q._10[1] = in;
            q._10[0] = 0;
            q._10[2] = 0;
            q.data = 0;
            const Vec4 to{std::fmaf(dx, ray, x), std::fmaf(dy, ray, y), std::fmaf(dz, ray, z), std::fmaf(ray, w - lw, w)};
            if (level_hit_segment2(u32(g_006b9ce8), at, to) != 0) {
                const CollHit2& h = coll_hit2();
                hit = 1;
                py = h.normal.y;
                px = h.normal.x;
                pz = h.normal.z;
                d = -std::fmaf(pz, f32(h.point.z), std::fmaf(px, f32(h.point.x), py * f32(h.point.y)));
            } else if (actor && (u32(fld<be<u32>>(actor, 0x168)) & 3)) {
                const u32 node = fld<be<u32>>(actor, 4);
                const f32 nz = fld<be<f32>>(actor, 0x238), ny = fld<be<f32>>(actor, 0x234), nx = fld<be<f32>>(actor, 0x230);
                u32 m = node + 0x20;
                if (s16(*ptr<be<s16>>(node + 0x60)) != -1) {
                    if (u64(*ptr<be<u64>>(node + 0x68)) != u64(engine::g_xform_stamp))
                        engine::node_update_world(ptr<engine::WorldNode>(node), engine::g_xform_stamp);
                    m = node + 0x70;
                }
                const f32 mx = *ptr<be<f32>>(m + 0x30), my = *ptr<be<f32>>(m + 0x34), mz = *ptr<be<f32>>(m + 0x38);
                hit = 1;
                px = nx;
                py = ny;
                pz = nz;
                d = -std::fmaf(nz, mz, std::fmaf(nx, mx, ny * my));
            }
        }
    }
    const s32 mode = (actor && (u32(fld<be<u32>>(actor, 0x16c)) & 0x200000)) ? 2 : 1;
    auto mark = [&](u8* s) {
        fld<be<s32>>(s, 0x13c) = mode;
        const u32 f = fld<be<u32>>(s, 0x138);
        fld<be<u32>>(s, 0x138) = hit ? (f | 1u) : (f & ~1u);
        fld<be<f32>>(s, 0xdc) = px;
        fld<be<f32>>(s, 0xe0) = py;
        fld<be<f32>>(s, 0xe4) = pz;
        fld<be<f32>>(s, 0xe8) = d;
    };
    mark(sh);
    if (extra) {
        for (u32 o = 0; o <= 4; o += 4) {
            const u32 r = fld<be<u32>>(extra, o + 4);
            if (r == 0 || *ptr<u8>(u32(*ptr<be<u32>>(r + 4)) + 0x20) != 1) continue;
            u8* e = ptr<u8>(r);
            effect_set_grounded2(e, hit);
            fld<be<f32>>(e, 0xe4) = px;
            fld<be<f32>>(e, 0xe8) = py;
            fld<be<f32>>(e, 0xec) = pz;
            fld<be<f32>>(e, 0xf0) = d;
            fld<be<f32>>(e, 0xf4) = lx;
            fld<be<f32>>(e, 0xf8) = ly;
            fld<be<f32>>(e, 0xfc) = lz;
            fld<be<f32>>(e, 0x100) = lw;
        }
    }
    for (u32 l = *ptr<be<u32>>(in + 0xb8 + u32(g_007eec78) * 4); l != 0; l = *ptr<be<u32>>(l))
        if (u8* s = shadow_of2(l - 0x14)) mark(s);
}

// @gow2 00135864
void shadow_at_joint2(void*, u8* o) {
    const u32 in = fld<be<u32>>(o, 0x18);
    const u32 seen = *ptr<be<u32>>(in + u32(g_007eecf4) * 4 + 0xb8);
    if (seen == 0 || seen == 0x14) return;
    auto& mode = *ptr<be<u32>>(in + 0xec);
    if (u32(mode) & 0x80000) return;
    if (u32(mode) == 0) mode = 4;
    auto* m = ptr<engine::Model>(u32(*ptr<be<u32>>(in + 0xfc)));
    const u16 j = fld<be<u16>>(o, 0x2e);
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    const u32 w = u32(*ptr<be<u32>>(addr_of(m) + 0x54)) + u32(j) * 0x40;
    shadow_set_ground2(in, *ptr<Vec4>(w + 0x30), nullptr, nullptr);
}

namespace {

// @gow2 003b6748
void scr_shadow_release2(u8* o) {
    if (u32(fld<be<u32>>(o, 0x50)) != 0) mem::free_checked(ptr<void>(u32(fld<be<u32>>(o, 0x50))));
    fld<be<u32>>(o, 0x50) = 0;
}

// @gow2 003b6790
void scr_shadow_run2(u8* o) { shadow_at_joint2(ptr<void>(u32(fld<be<u32>>(o, 0x50))), o); }

}

// @gow2 003b679c
void scr_shadow_first_run2(engine::C4Obj* obj) {
    u8* o = reinterpret_cast<u8*>(obj);
    if (u32(fld<be<u32>>(o, 0x50)) == 0) fld<be<u32>>(o, 0x50) = addr_of(mem::alloc(1));
    fld<bfn<void(u8*)>>(o, 0x48) = scr_shadow_release2;
    if (!c4_runs2(o)) return;
    fld<bfn<void(u8*)>>(o, 0x3c) = scr_shadow_run2;
    if (s16(fld<be<s16>>(o, 0x2a)) < 0) return;
    shadow_at_joint2(ptr<void>(u32(fld<be<u32>>(o, 0x50))), o);
}

// @gow2 0013eb94
void part_reset_pose2(u8* part) {
    fld<be<u32>>(part, 0xd4) = 1u;
    const u64 c0 = fld<be<u64>>(part, 0xc0);
    fld<be<u64>>(part, 0xc8) = u64(fld<be<u64>>(part, 0xc8)) & 0xbffffffffffff7fbull;
    fld<be<u64>>(part, 0xc0) = (c0 | 0x4000000000000000ull) & ~0x804ull;
    engine::c13_part_set_layer_mode2(part, 1);
    fld<be<f32>>(part, 0x50) = 0.0f;
    fld<be<f32>>(part, 0x5c) = 1.0f;
    fld<be<f32>>(part, 0x58) = 0.0f;
    fld<be<f32>>(part, 0x54) = 0.0f;
    engine::node_touch(reinterpret_cast<engine::Node*>(part));
}

// @gow2 0013ec74
void parts_reset_pose2(u8* o) {
    for (u32 cls : {15u, 17u}) {
        u8* in = ptr<u8>(u32(fld<be<u32>>(o, 0x18)));
        for (u32 l = fld<be<u32>>(in, 0xb8 + 4 * u32(engine::child_slot(cls))); l; l = *ptr<be<u32>>(l))
            part_reset_pose2(ptr<u8>(l - 0x14));
    }
    u8* in = ptr<u8>(u32(fld<be<u32>>(o, 0x18)));
    fld<be<f32>>(in, 0x5c) = 1.0f;
    fld<be<f32>>(in, 0x58) = 0.0f;
    fld<be<f32>>(in, 0x50) = 0.0f;
    fld<be<f32>>(in, 0x54) = 0.0f;
    engine::node_touch(reinterpret_cast<engine::Node*>(in));
}

// @gow2 0013ee1c @gow2 0013ee58
void parts_reset_pose_hide2(void*, u8* o) {
    parts_reset_pose2(o);
    fld<be<u16>>(o, 4) = u16(u16(fld<be<u16>>(o, 4)) | 3);
}

// @gow2 003b6ae4 @gow2 003b6aa8 @gow2 003b4634 @gow2 003b4304 @gow2 003a6b60 @gow2 003b45b0 @gow2 003b521c
void scr_state_free2(u8* o) {
    mem::free_checked(ptr<void>(u32(fld<be<u32>>(o, 0x50))));
    fld<be<u32>>(o, 0x50) = 0u;
}
namespace {
// @gow2 003b69f0
void scr_sky_run2(u8*) {}
}

// @gow2 003b6a00
void scr_sky_first_run2(engine::C4Obj* obj) {
    u8* o = reinterpret_cast<u8*>(obj);
    if (u32(fld<be<u32>>(o, 0x50)) == 0) {
        void* st = mem::alloc(1);
        parts_reset_pose_hide2(st, o);
        fld<be<u32>>(o, 0x50) = addr_of(st);
    }
    fld<bfn<void(u8*)>>(o, 0x48) = scr_state_free2;
    if (!c4_runs2(o)) return;
    fld<bfn<void(u8*)>>(o, 0x3c) = scr_sky_run2;
}

}
namespace gowc::render {
u32 effect_find_hash2(u32 hash, engine::ObjClass* level);   // 0x278abc
}
namespace gowc::game {
f32 ease_hermite2(f32 t, f32 a, f32 b);   // 0x25b6d0
namespace {
f32 half_to_f32(u16 h) {
    const u32 bits = (u32(h & 0x8000u) << 16) | (u32(h & 0x7fffu) << 13);
    return std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u);
}
}

// @gow2 0010c0a0
void fullscreen_effect_frame2(void*, u8* o) {
    const u8* data = ptr<u8>(u32(fld<be<u32>>(o, 0x6c)));
    const u32 clip = fld<be<u32>>(o, 0x68);
    const u32 fx = render::effect_find_hash2(u32(*reinterpret_cast<const be<u32>*>(data + 0x14)), nullptr);
    auto d = [data](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(data + off)); };
    auto rate = [clip] {
        const u32 r = *ptr<be<u32>>(u32(*ptr<be<u32>>(clip + 4)) + 0x3c);
        return r ? f32(*ptr<be<f32>>(r + 0x14)) : 0.0f;
    };
    const f32 now = *ptr<be<f32>>(u32(*ptr<be<u32>>(clip + 4)) + 0xc);
    f32 w;
    const f32 in = now - rate() * half_to_f32(*reinterpret_cast<const be<u16>*>(data + 4));
    if (in < d(0x1c))
        w = ease_hermite2(in / d(0x1c), d(0x20), d(0x24));
    else
        w = 1.0f;
    const f32 out = std::fmaf(rate(), half_to_f32(*reinterpret_cast<const be<u16>*>(data + 6)), -now);
    if (out < d(0x28)) w = ease_hermite2(out / d(0x28), d(0x2c), d(0x30));
    if (w < 0.0f) w = 0.0f;
    render::render_effect_key_add(ptr<render::RenderEffect>(u32(*ptr<be<u32>>(fx + 8))), 4, fx, w * d(0x18));
}

// @gow2 003b5258
void scr_fullscreen_effect_run2(u8* o) { fullscreen_effect_frame2(ptr<void>(u32(fld<be<u32>>(o, 0x50))), o); }

// @gow2 003b5264
void scr_fullscreen_effect_first_run2(engine::C4Obj* obj) {
    u8* o = reinterpret_cast<u8*>(obj);
    if (u32(fld<be<u32>>(o, 0x50)) == 0) fld<be<u32>>(o, 0x50) = addr_of(mem::alloc(1));
    fld<bfn<void(u8*)>>(o, 0x48) = scr_state_free2;
    if (!c4_runs2(o)) return;
    fld<bfn<void(u8*)>>(o, 0x3c) = scr_fullscreen_effect_run2;
    if (s16(u16(fld<be<u16>>(o, 0x2a))) < 0) return;
    fullscreen_effect_frame2(ptr<void>(u32(fld<be<u32>>(o, 0x50))), o);
}

struct FarClip;
void far_clip_construct(FarClip* f, engine::C4Obj* o, const u8* data);   // 0x10bef8
void far_clip_apply(FarClip* f);                                        // 0x10bfe4
void rumble_handle_release2(u8* o);                                     // 0x3b50cc
namespace {
// @gow2 003b5114
void scr_far_clip_run2(u8* o) { far_clip_apply(ptr<FarClip>(u32(fld<be<u32>>(o, 0x50)))); }
}

// @gow2 003b5120
void scr_far_clip_first_run2(engine::C4Obj* obj) {
    u8* o = reinterpret_cast<u8*>(obj);
    if (u32(fld<be<u32>>(o, 0x50)) == 0) {
        const u32 data = u32(fld<be<u32>>(o, 0x54)) + u32(fld<be<u32>>(o, 0x5c));
        void* st = mem::alloc(0xc);
        far_clip_construct(static_cast<FarClip*>(st), obj, ptr<u8>(data));
        fld<be<u32>>(o, 0x50) = addr_of(st);
    }
    fld<bfn<void(u8*)>>(o, 0x48) = rumble_handle_release2;
    if (!c4_runs2(o)) return;
    fld<bfn<void(u8*)>>(o, 0x3c) = scr_far_clip_run2;
    if (s16(fld<be<u16>>(o, 0x2a)) < 0) return;
    far_clip_apply(ptr<FarClip>(u32(fld<be<u32>>(o, 0x50))));
}

}
