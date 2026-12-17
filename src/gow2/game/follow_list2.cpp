#include <cmath>
#include <cstring>

#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_005774f0[0x10];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc;
extern gowc::be<gowc::u32> g_0057795c;
}
namespace gowc::game { void handle_release2(gowc::u32 t, gowc::u32 handle); }   // 0x7240c

namespace gowc::game {

u8* level_perm_or_innermost2();                                // 0x40cbc
s32 model_find_joint2(engine::Model* m, u32 hash);            // 0x256c6c
f32 ease_hermite_inverse2(f32 y, f32 a, f32 b);                // 0x25b760
f32 ease_hermite2(f32 t, f32 a, f32 b);                        // 0x25b6d0

namespace {
be<u32>& w32(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
be<f32>& f32_at(u8* p, u32 off) { return *reinterpret_cast<be<f32>*>(p + off); }

f32 half_to_float(u16 h) {
    const u32 bits = ((u32(h) << 13) & 0x0fffe000u) | ((u32(h) << 16) & 0x80000000u);
    f32 v;
    std::memcpy(&v, &bits, 4);
    const u32 scale_bits = 0x07800000u;
    f32 scale;
    std::memcpy(&scale, &scale_bits, 4);
    return v / scale;
}

// @gow2 00060a80 @gow2 00060f78
void follow_entry_release2(u8* e) {
    const u32 obj = w32(e, 0x18);
    if (!obj || s32(u32(w32(e, 0x24))) >= 0) return;
    game::handle_release2(g_00577518, obj);
}

// @gow2 00060ad4
void follow_list_remove2(u8* list, u8* e) {
    follow_entry_release2(e);
    if (const u32 prev = w32(e, 4)) w32(ptr<u8>(prev), 0) = u32(w32(e, 0));
    else w32(list, 0) = u32(w32(e, 0));
    if (const u32 next = w32(e, 0)) w32(ptr<u8>(next), 4) = u32(w32(e, 4));
    else w32(list, 4) = u32(w32(e, 4));
    w32(e, 4) = 0u;
    w32(e, 0) = 0u;
    mem::pool_free(ptr<mem::Pool>(u32(w32(g_005774f0, 0xc))), e);
    w32(list, 8) = u32(w32(list, 8)) - 1;
}

// @gow2 000611cc
[[maybe_unused]] void follow_list_clear2(u8* list) {
    while (const u32 e = u32(w32(list, 0))) follow_list_remove2(list, ptr<u8>(e));
}
}

// @gow2 00060894 @gow2 000610ec
void follow_entry_construct2(u8* e) {
    w32(e, 0) = 0u;
    w32(e, 4) = 0u;
    for (u32 off = 8; off <= 0x14; off += 4) f32_at(e, off) = 0.0f;
    f32_at(e, 0x50) = 1.0f;
    w32(e, 0x1c) = 0xffffffffu;
    w32(e, 0x24) = 3u;
    w32(e, 0x48) = 0u;
    w32(e, 0x18) = 0u;
    f32_at(e, 0x20) = 0.0f;
    for (u32 off = 0x28; off <= 0x3c; off += 4) f32_at(e, off) = 0.0f;
    w32(e, 0x40) = 0u;
    w32(e, 0x44) = 0u;
    f32_at(e, 0x4c) = 0.0f;
    for (u32 off = 0x64; off <= 0x70; off += 4) f32_at(e, off) = 0.0f;
}

// @gow2 00060918
void follow_entry_fade2(f32 a, f32 b, f32 c, u8* e) {
    if (a == 0.0f) {
        f32_at(e, 0x5c) = 1.0f;
        w32(e, 0x48) = 2u;
        return;
    }
    f32_at(e, 0x58) = c;
    f32_at(e, 0x50) = a;
    w32(e, 0x48) = 1u;
    f32_at(e, 0x5c) = 0.0f;
    f32_at(e, 0x54) = b;
    f32_at(e, 0x4c) = 0.0f;
}

// @gow2 00060fcc
void follow_entry_fade_out2(f32 a, f32 b, f32 c, u8* e, u8 keep) {
    if (!keep) {
        if (w32(e, 0x18) && s32(u32(w32(e, 0x24))) < 0) game::handle_release2(g_00577518, w32(e, 0x18));
        w32(e, 0x18) = 0u;
    }
    if (a == 0.0f) {
        f32_at(e, 0x5c) = 0.0f;
        w32(e, 0x48) = 0u;
        return;
    }
    f32_at(e, 0x50) = a;
    f32_at(e, 0x54) = b;
    f32_at(e, 0x58) = c;
    if (u32(w32(e, 0x48)) == 1) f32_at(e, 0x4c) = a * ease_hermite_inverse2(1.0f - f32(f32_at(e, 0x5c)), b, c);
    else f32_at(e, 0x4c) = 0.0f;
    w32(e, 0x48) = 3u;
}

// @gow2 00060c70
u8* follow_list_add2(u8* list, s32 prio) {
    if (!w32(g_005774f0, 0xc)) {
        u8* lvl = level_perm_or_innermost2();
        w32(g_005774f0, 0xc) = addr_of(mem::pool_create(ptr<mem::Heap>(u32(w32(lvl, 0x9c))), 0x74, 0x20, 0, 0x10));
    }
    auto* e = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(w32(g_005774f0, 0xc)))));
    follow_entry_construct2(e);
    if (!e) return e;
    w32(list, 8) = u32(w32(list, 8)) + 1;
    w32(e, 0x40) = u32(prio);
    for (u8* n = ptr<u8>(u32(w32(list, 0))); n; n = ptr<u8>(u32(w32(n, 0)))) {
        if (s32(u32(w32(n, 0x40))) < prio) {
            if (const u32 prev = w32(n, 4)) w32(ptr<u8>(prev), 0) = addr_of(e);
            else w32(list, 0) = addr_of(e);
            w32(e, 0) = addr_of(n);
            w32(e, 4) = u32(w32(n, 4));
            w32(n, 4) = addr_of(e);
            return e;
        }
    }
    if (const u32 last = w32(list, 4)) w32(ptr<u8>(last), 0) = addr_of(e);
    else w32(list, 0) = addr_of(e);
    w32(e, 4) = u32(w32(list, 4));
    w32(list, 4) = addr_of(e);
    return e;
}

namespace {
u8* slot_record2(u32 h) {
    u8* r = ptr<u8>(u32(g_00577518) + (h & 0x1ff) * 0xc + 8);
    return u32(w32(r, 0)) == h ? r : nullptr;
}
}

// @gow2 000609d8
u8* follow_entry_object2(u8* e) {
    const u32 h = w32(e, 0x18);
    if (!h) return nullptr;
    u8* r = slot_record2(h);
    return r ? ptr<u8>(u32(w32(r, 4))) : nullptr;
}

u32 object_level2(u32 obj);

// @gow2 00060e00
void follow_list_level_gone2(u8* list, u32 level) {
    for (u32 n = w32(list, 0); n;) {
        u8* e = ptr<u8>(n);
        n = w32(e, 0);
        u8* o = follow_entry_object2(e);
        if (o && object_level2(addr_of(o)) == level) follow_list_remove2(list, e);
    }
}

// @gow2 00061444
void follow_entry_position2(engine::Vec4* out, u8* e) {
    const s32 joint = s32(u32(w32(e, 0x1c)));
    f32 x = f32_at(e, 0x64), y = f32_at(e, 0x68), z = f32_at(e, 0x6c);
    auto done = [&]() { *out = engine::Vec4{x, y, z, 1.0f}; };
    if (joint == -1) {
        x = f32_at(e, 8);
        y = f32_at(e, 0xc);
        z = f32_at(e, 0x10);
        return done();
    }
    const u32 h = w32(e, 0x18);
    if (!h) return done();
    u8* rec = slot_record2(h);
    if (!rec || !w32(rec, 4)) return done();
    u8* obj = ptr<u8>(u32(w32(rec, 4)));
    u32 first = 0;
    if (const u32 l = w32(obj, 0xf4)) {
        for (u32 n = w32(ptr<u8>(l), 0); n != l; n = w32(ptr<u8>(n), 0)) {
            const u32 v = w32(ptr<u8>(n), 8);
            if (!(v & 0xe0000000u)) {
                first = v;
                break;
            }
        }
    }
    u8* actor = nullptr;
    if (u8* r2 = slot_record2(first)) actor = ptr<u8>(u32(w32(r2, 8)));
    const bool turn = !(u32(w32(e, 0x24)) & 8);
    const u8* m = nullptr;
    auto mat_at = [](const u8* mm, u32 row, u32 col) { return f32(*reinterpret_cast<const be<f32>*>(mm + row * 0x10 + col * 4)); };
    if (joint >= 0) {
        auto* model = ptr<engine::Model>(u32(w32(obj, 0xfc)));
        if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
        const u8* jm = reinterpret_cast<const u8*>(model->world_joints.get() + joint);
        x = mat_at(jm, 3, 0);
        y = mat_at(jm, 3, 1);
        z = mat_at(jm, 3, 2);
        if (turn) {
            m = jm;
            if (f32(f32_at(e, 0x14)) != 0.0f) x = y = z = 0.0f;
        }
    } else if (joint == -4) {
        if (!actor) {
            if (turn) return done();
        } else {
            const u8* size = actor + 0x120;
            if (u32(w32(e, 0x24)) & 4) f32_at(e, 0x28) = f32(*reinterpret_cast<const be<f32>*>(size)) * 0.5f;
            y = std::fmaf(f32(*reinterpret_cast<const be<f32>*>(size + 4)), f32(f32_at(e, 0x3c)), f32(f32_at(actor, 0xd4)));
            z = f32_at(actor, 0xd8);
            x = f32_at(actor, 0xd0);
            if (turn) m = actor + 0x50;
        }
    } else if (joint == -3) {
        auto* node = reinterpret_cast<engine::WorldNode*>(obj);
        const u8* nm = obj + 0x20;
        if (s16(node->joint) != -1) {
            if (u64(node->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            nm = obj + 0x70;
        }
        x = mat_at(nm, 3, 0);
        y = mat_at(nm, 3, 1);
        z = mat_at(nm, 3, 2);
        if (turn) m = nm;
    } else {
        *out = engine::Vec4{0.0f, 0.0f, 0.0f, 0.0f};
        return;
    }
    if (!turn) {
        x = x + f32(f32_at(e, 8));
        y = y + f32(f32_at(e, 0xc));
        z = z + f32(f32_at(e, 0x10));
    } else if (m) {
        const f32 ox = f32_at(e, 8), oy = f32_at(e, 0xc), oz = f32_at(e, 0x10), ow = f32_at(e, 0x14);
        f32 tz = oy * mat_at(m, 1, 2), tx = oy * mat_at(m, 1, 0), ty = oy * mat_at(m, 1, 1);
        tz = std::fmaf(ox, mat_at(m, 0, 2), tz);
        tx = std::fmaf(ox, mat_at(m, 0, 0), tx);
        ty = std::fmaf(ox, mat_at(m, 0, 1), ty);
        tz = std::fmaf(oz, mat_at(m, 2, 2), tz);
        tx = std::fmaf(oz, mat_at(m, 2, 0), tx);
        ty = std::fmaf(oz, mat_at(m, 2, 1), ty);
        tz = std::fmaf(ow, mat_at(m, 3, 2), tz);
        tx = std::fmaf(ow, mat_at(m, 3, 0), tx);
        ty = std::fmaf(ow, mat_at(m, 3, 1), ty);
        z = z + tz;
        x = x + tx;
        y = y + ty;
    }
    if (!actor) return done();
    const f32 kxz = f32_at(e, 0x30), ky = f32_at(e, 0x34);
    if (kxz == 0.0f && ky == 0.0f) return done();
    const f32 maxlen = f32_at(e, 0x38);
    const f32 vy = f32(f32_at(actor, 0xe4)) * ky;
    f32 vx = kxz * f32(f32_at(actor, 0xe0));
    f32 vz = kxz * f32(f32_at(actor, 0xe8));
    f32 vyy = vy;
    const f32 len = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy)));
    if (!(len <= maxlen)) {
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            vz = vz * inv;
            vx = vx * inv;
            vyy = vy * inv;
        }
        vx = maxlen * vx;
        vyy = maxlen * vyy;
        vz = maxlen * vz;
    }
    x = x + vx;
    y = y + vyy;
    z = z + vz;
    done();
}

// @gow2 00061930
void follow_entry_setup2(u8* e, u8* in, u8* fx) {
    const f32 k16 = 16.0f;
    f32_at(e, 0x28) = f32(f32_at(fx, 0x20)) * k16;
    f32_at(e, 0x2c) = f32(f32_at(fx, 0x24)) * k16;
    w32(e, 0x24) = fx[0x2a];
    f32_at(e, 0x30) = f32(f32_at(fx, 0xc));
    f32_at(e, 0x34) = f32(f32_at(fx, 0x10));
    f32_at(e, 0x38) = f32(f32_at(fx, 0x14)) * k16;
    f32_at(e, 0x3c) = f32(f32_at(fx, 0x18));
    w32(e, 0x44) = addr_of(fx);
    w32(e, 0x40) = u32(s32(s16(u16(*reinterpret_cast<be<u16>*>(fx + 0x28)))));
    s32 joint = -4;
    if (const u32 o = w32(fx, 0)) {
        const char* name = reinterpret_cast<const char*>(fx + o);
        if (name && name[0]) {
            const s32 j = model_find_joint2(ptr<engine::Model>(u32(w32(in, 0xfc))), engine::name_hash(name, 0));
            if (j >= 0) joint = j;
        }
    }
    u32 handle = 0;
    if (const u32 l = w32(in, 0xf4)) {
        const u32 first = w32(ptr<u8>(l), 0);
        if (first != l) handle = w32(ptr<u8>(first), 8);
    }
    w32(e, 0x18) = handle;
    const auto half = [&](u32 off) { return u16(*reinterpret_cast<be<u16>*>(fx + off)); };
    f32_at(e, 8) = half_to_float(half(4)) * k16;
    f32_at(e, 0xc) = half_to_float(half(6)) * k16;
    f32_at(e, 0x10) = half_to_float(half(8)) * k16;
    w32(e, 0x14) = 0u;
    w32(e, 0x1c) = u32(joint);
    f32_at(e, 0x20) = f32(f32_at(fx, 0x1c));
    engine::Vec4 at;
    follow_entry_position2(&at, e);
    f32_at(e, 0x64) = f32(at.x);
    f32_at(e, 0x68) = f32(at.y);
    f32_at(e, 0x6c) = f32(at.z);
    f32_at(e, 0x70) = f32(at.w);
}

// @gow2 00061c50
u32 follow_entry_frame2(u8* e) {
    const s32 state = s32(u32(w32(e, 0x48)));
    auto advance = [&]() {
        const f32 t = std::fmaf(f32(g_0056bafc), f32(g_0056baf0), f32(f32_at(e, 0x4c)));
        f32_at(e, 0x4c) = t;
        return t;
    };
    if (state == 1) {
        const f32 len = f32_at(e, 0x50);
        const f32 t = advance();
        if (t >= len) {
            f32_at(e, 0x5c) = 1.0f;
            w32(e, 0x48) = 2u;
        } else {
            f32_at(e, 0x5c) = ease_hermite2(t / len, f32_at(e, 0x54), f32_at(e, 0x58));
        }
    } else if (state == 3 || state == 4) {
        const f32 len = f32_at(e, 0x50);
        const f32 t = advance();
        if (t >= len) {
            if (state == 3) {
                w32(e, 0x48) = 0u;
                w32(e, 0x5c) = 0u;
                return 0;
            }
            f32_at(e, 0x5c) = 1e-5f;   // 0x3727c5ac
            w32(e, 0x48) = 5u;
        } else {
            f32_at(e, 0x5c) = 1.0f - ease_hermite2(t / len, f32_at(e, 0x54), f32_at(e, 0x58));
        }
    } else if (state == 0) {
        return 0;
    }
    engine::Vec4 at;
    follow_entry_position2(&at, e);
    f32 dy = f32(at.y) - f32(f32_at(e, 0x68));
    f32 dx = f32(at.x) - f32(f32_at(e, 0x64));
    f32 dz = f32(at.z) - f32(f32_at(e, 0x6c));
    const f32 slack = f32_at(e, 0x2c);
    const f32 dist = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (!(dist <= slack)) {
        if (dist != 0.0f) {
            const f32 k = 1.0f / dist;
            dz = dz * k;
            dx = dx * k;
            dy = dy * k;
        }
        const f32 over = dist - slack;
        const f32 dw = f32(at.w) - f32(f32_at(e, 0x70));
        f32_at(e, 0x64) = std::fmaf(dx, over, f32(f32_at(e, 0x64)));
        f32_at(e, 0x70) = std::fmaf(dw, over, f32(f32_at(e, 0x70)));
        f32_at(e, 0x68) = std::fmaf(over, dy, f32(f32_at(e, 0x68)));
        f32_at(e, 0x6c) = std::fmaf(over, dz, f32(f32_at(e, 0x6c)));
    }
    const u32 lim = w32(e, 0x44);
    const u32 followed = g_0057795c;
    if (lim && addr_of(e) != followed && followed) {
        u8* f = ptr<u8>(followed);
        u8* l = ptr<u8>(lim);
        const f32 ey = f32(f32_at(e, 0x68)) - f32(f32_at(f, 0x68));
        const f32 ex = f32(f32_at(e, 0x64)) - f32(f32_at(f, 0x64));
        const f32 ez = f32(f32_at(e, 0x6c)) - f32(f32_at(f, 0x6c));
        const f32 d = std::sqrt(std::fmaf(ez, ez, std::fmaf(ex, ex, ey * ey))) * 0.0625f;
        const f32 near = f32_at(l, 0x44);
        if (!(d < near)) {
            const f32 far = f32_at(l, 0x48);
            if (d > far) w32(e, 0x60) = 0u;
            else f32_at(e, 0x60) = (far - d) / (far - near);
            return 1;
        }
    }
    f32_at(e, 0x60) = 1.0f;
    return 1;
}

// @gow2 00061f78
void follow_handle_run2(u8* ) {
    u8* list = g_005774f0;
    for (u8* e = ptr<u8>(u32(w32(list, 0))); e;) {
        u8* next = ptr<u8>(u32(w32(e, 0)));
        if (!(follow_entry_frame2(e) & 0xff)) follow_list_remove2(list, e);
        e = next;
    }
}

}
