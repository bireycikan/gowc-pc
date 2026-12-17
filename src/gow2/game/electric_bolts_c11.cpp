#include <cmath>

#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[3];
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::engine {
Instance* instance_from_name2(const char* name);          // 0x24ee58
void instance_set_time_group2(Instance* in, s16 group);   // 0x24c484
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::game {
using engine::Vec4;
u8 hero_item_byte2(u32 item);                                     // 0x89a50
s32 model_find_joint2(engine::Model* m, u32 hash);                // 0x256c6c
s32 targets_gather_at2(f32 radius, u8* obj, Vec4 center, u32 cat, u8* owner, u32 spheres);   // 0x8e88c
be<u32>* target_handle2(be<u32>* out, u8* player, s32 i);         // 0x89e14
void move_events2(u8* m);                                         // 0xea0ec
s32 hv_try_block2(u8* hv, u8* attacker, u32 data, s32 move, u32 mask);   // 0xe34dc
f32 hv_take_hit2(f32 dmg, u8* hv, u32 r4, u32 attacker, s32 move, s32 cls, u32 want, Vec4 push, u32 team,
                 u32 flags);                                      // 0xeeeac
void combat_push_apply2(u8* hv, Vec4 line, const be<u16>* push);  // 0xe8b14
void player_hits_add2(f32 n, u32 player, u8* victim);             // 0x8a4d4
void electric_slot_release_c10(u8* slot);                         // 0x10a59c
void electric_core_end_c10(u8* c);                                // 0x10a5e4

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel12(u8* at) {
    const u32 v = w(at, 0);
    return v ? at + (s32(v) >> 12) : nullptr;
}
u8* electric_row() { return rel12(p8(u32(g_00576790)) + 0xf4) + hero_item_byte2(2) * 0x5c; }
u8* handle_entry(u32 h) { return p8(u32(g_00577518) + (h & 0x1ff) * 12 + 8); }
u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = handle_entry(h);
    return w(e, 0) == h ? p8(w(e, 8)) : nullptr;
}
u8* handle_inst(u32 h) {
    u8* e = handle_entry(h);
    return w(e, 0) == h ? p8(w(e, 4)) : nullptr;
}
f32 time_step() { return f32(g_0056bafc[2]) * f32(g_0056baf0); }
Vec4 inst_point(u8* in) {
    if (!in) return Vec4{0.0f, 0.0f, 0.0f, 0.0f};
    engine::Mat4 m;
    engine::instance_model_matrix(&m, reinterpret_cast<engine::Instance*>(in));
    return Vec4{m.m[12], m.m[13], m.m[14], m.m[15]};
}
f32 flat_dist(const Vec4& p, const Vec4& q) {
    const f32 dx = f32(q.x) - f32(p.x), dz = f32(q.z) - f32(p.z);
    return std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, 0.0f)));
}
Vec4 aim_point(u8* o, u32 which) {
    alignas(16) Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(o)->get();
    reinterpret_cast<void (*)(Vec4*, void*, u32)>(vt[32])(&v, o, which);
    return v;
}
u8* world_matrix(u8* in) {
    if (s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) == -1) return in + 0x20;
    if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
        engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
    return in + 0x70;
}
bool hv_untouchable(u8* hv) {
    u8* head = hv + 0xa8;
    if (!(u32(w(p8(w(hv, 0x30)), 0x168)) & 0x2000)) {
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            u8* m = p8(w(n, 8));
            const u32 now = ::gowc::render::g_video.frame;
            if (u32(w(m, 0x50)) != now) {
                w(m, 0x50) = now;
                move_events2(m);
            }
        }
    }
    u32 bits = u32(w(p8(w(hv, 0x44)), 0x5c)) & 0x1000000u;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) bits |= u32(w(p8(w(n, 8)), 0x2b0)) & 0x1000000u;
    return bits || u32(g_00576758) != 0;
}
u32 hv_resist_bits(u8* hv) {
    u8* head = hv + 0xa8;
    u32 have = w(p8(w(hv, 0x44)), 0x10);
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) have |= u32(w(p8(w(n, 8)), 0x10));
    return have;
}
void mat_row(u8* m, f32 a, f32 b, f32 c, f32 d) {
    f(m, 0) = a;
    f(m, 4) = b;
    f(m, 8) = c;
    f(m, 0xc) = d;
}
}

// @gow2 0010a844
void electric_bolt_make_c11(u8* slot, const char* name) {
    engine::Instance* in = engine::instance_from_name2(name);
    w(slot, 0) = addr_of(in);
    if (!in) return;
    engine::instance_set_time_group2(in, 2);
    f(slot, 8) = 0.0f;
}

// @gow2 0010ad90
void electric_bolt_place_c11(u8* slot, Vec4 from, Vec4 to) {
    u8* in = p8(w(slot, 0));
    if (!in) return;
    auto* model = ptr<engine::Model>(u32(w(in, 0xfc)));
    const s32 js = model_find_joint2(model, engine::name_hash("sourceJoint", 0));
    const s32 jt = model_find_joint2(model, engine::name_hash("targetJoint", 0));
    const f32 dx = f32(to.x) - f32(from.x), dy = f32(to.y) - f32(from.y), dz = f32(to.z) - f32(from.z);
    const f32 dw = f32(to.w) - f32(from.w);
    mat_row(in + 0x20, 1.0f, 0.0f, 0.0f, 0.0f);
    mat_row(in + 0x30, 0.0f, 1.0f, 0.0f, 0.0f);
    mat_row(in + 0x40, 0.0f, 0.0f, 1.0f, 0.0f);
    mat_row(in + 0x50, f32(from.x), f32(from.y), f32(from.z), f32(from.w));
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    const bool own = s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) == -1;
    *reinterpret_cast<be<u64>*>(in + 0x68) = own ? u64(engine::g_xform_stamp) : u64(0);
    f32 nx = dx, ny = dy, nz = dz;
    const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
    if (len != 0.0f) {
        const f32 r = 1.0f / len;
        nz = dz * r;
        nx = dx * r;
        ny = dy * r;
    }
    const f32 k = 0.0f;
    f32 sx = ny - nz * k, sy = nz * k - nx, sz = std::fmaf(nx, k, -(ny * k));
    const f32 sl = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
    if (sl != 0.0f) {
        const f32 r = 1.0f / sl;
        sz = sz * r;
        sx = sx * r;
        sy = sy * r;
    }
    const f32 ux = std::fmaf(sz, ny, -(sy * nz)), uy = std::fmaf(sx, nz, -(sz * nx)), uz = std::fmaf(sy, nx, -(sx * ny));
    u8* joints = p8(u32(w(model, 0x50)));
    u8* a = joints + js * 64;
    mat_row(a, sx, sy, sz, 0.0f);
    mat_row(a + 0x10, nx, ny, nz, dw);
    mat_row(a + 0x20, ux, uy, uz, 0.0f);
    mat_row(a + 0x30, 0.0f, 0.0f, 0.0f, 1.0f);
    u8* b = p8(u32(w(model, 0x50))) + jt * 64;
    mat_row(b, sx, sy, sz, 0.0f);
    mat_row(b + 0x10, nx, ny, nz, dw);
    mat_row(b + 0x20, ux, uy, uz, 0.0f);
    mat_row(b + 0x30, dx, dy, dz, 1.0f);
    const u32 link = w(in, 0xb8 + u32(g_007eec74[15]) * 4);
    if (link) {
        u8* part = p8(link - 0x14);
        u8* s = part + 0x128;
        u8* data = p8(w(p8(w(part, 0xe8)), 0));
        if (u32(*reinterpret_cast<be<u16>*>(data + 0xc)) & 0x10)
            s = data + (u32(*reinterpret_cast<be<u16>*>(data + 8)) + 5) * 4 + 4;
        f(s, 4) = 1600.0f;
    }
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    *reinterpret_cast<be<u64>*>(p8(u32(w(in, 0xfc))) + 0x40) = u64(0);
}

// @gow2 0010b1cc
s32 electric_bolt_step_c11(u8* slot, const char* name, Vec4 org, u32 h, f32 dmg, f32 rate, s32 move, u32 mask,
                           const be<u16>* push_a, const be<u16>* push_b) {
    if (!w(slot, 0)) electric_bolt_make_c11(slot, name);
    f(slot, 8) = f32(f(slot, 8)) - time_step();
    s32 hit = 0;
    Vec4 end;
    if (u8* obj = handle_obj(h)) {
        const Vec4 aim = aim_point(obj, 0);
        end = aim;
        u8* hv = p8(w(obj, 0x1c0));
        if (f32(f(slot, 8)) <= 0.0f && hv && !hv_untouchable(hv)) {
            u8* pl = p8(u32(g_00577968));
            if (!hv_try_block2(hv, p8(w(p8(w(pl, 4)), 4)), 0, move, mask) && !(hv_resist_bits(hv) & mask)) {
                player_hits_add2(1.0f, addr_of(pl), p8(w(obj, 4)));
                hv_take_hit2(dmg, hv, 0, 0, move, -1, 0, Vec4{0.0f, 0.0f, 0.0f, 0.0f}, 1, 0);
                u8* m = world_matrix(p8(w(obj, 4)));
                const f32 lx = f32(f(m, 0x30)) - f32(org.x), ly = f32(f(m, 0x34)) - f32(org.y);
                const f32 lz = f32(f(m, 0x38)) - f32(org.z), lw = f32(f(m, 0x3c)) - f32(org.w);
                f32 ux = lx, uy = ly, uz = lz;
                const f32 len = std::sqrt(std::fmaf(lz, lz, std::fmaf(lx, lx, ly * ly)));
                if (len != 0.0f) {
                    const f32 r = 1.0f / len;
                    uz = lz * r;
                    ux = lx * r;
                    uy = ly * r;
                }
                const be<u16>* push = (u32(w(obj, 0x168)) & 3) ? push_a : push_b;
                combat_push_apply2(hv, Vec4{ux, uy, uz, lw}, push);
                f(slot, 8) = f32(f(slot, 8)) + 1.0f / rate;
                hit = 1;
            }
        }
    } else {
        u8* in = handle_inst(h);
        if (f32(f(slot, 8)) <= 0.0f) {
            engine::InstanceEvent ev{};
            ev.type = 0x40f;
            ev.a = u32(s64(dmg));
            ev.b = 0u;
            ev.c = 0u;
            ev.d = 0u;
            hit = 1;
            engine::message_post2(engine::obj_class_by_index(19), in, &ev);
            f(slot, 8) = f32(f(slot, 8)) + 1.0f / rate;
        }
        end = inst_point(in);
    }
    electric_bolt_place_c11(slot, org, end);
    return hit;
}

// @gow2 0010b7b0
void electric_core_frame_c11(u8* c) {
    u8* pl = p8(u32(g_00577968));
    if (!w(c, 0) || !pl) return;
    u8* ci = p8(w(c, 0));
    const Vec4 pos{f32(f(ci, 0x50)), f32(f(ci, 0x54)), f32(f(ci, 0x58)), f32(f(ci, 0x5c))};
    const s32 n = targets_gather_at2(f(c, 8), pl, pos, 0x100002, nullptr, 1);
    const s32 most = s32(u32(w(c, 0x10)));
    u8* row = electric_row();
    const f32 dmg = f(row, 0x20), rate = f(row, 0x24);
    const s32 move = s8(row[0x28]);
    const u32 mask = w(row, 0x2c);
    s32 used = 0;
    if (n > 0 && most > 0) {
        const s32 cap = most > 5 ? 5 : most;
        s32 i = 0;
        do {
            be<u32> hb;
            target_handle2(&hb, pl, i);
            ++i;
            const u32 h = hb;
            bool go = handle_obj(h) != nullptr;
            if (!go) go = !(f32(f(c, 8)) * 16.0f < flat_dist(pos, inst_point(handle_inst(h))));
            if (go) {
                if (electric_bolt_step_c11(c + 0x14 + used * 0xc, "goElectricBolt", pos, h, dmg, rate, move, mask,
                                           reinterpret_cast<const be<u16>*>(row + 0x30),
                                           reinterpret_cast<const be<u16>*>(row + 0x36)))
                    f(c, 0xc) = f32(f(c, 0xc)) - dmg;
                ++used;
            }
        } while (n != i && cap > used);
    }
    for (; used <= 4; ++used) electric_slot_release_c10(c + 0x14 + used * 0xc);
    bool chained = false;
    if ((row[0x58] & 2) && n > 0) {
        s32 k = 0;
        for (;;) {
            const s32 turn = s32(u32(w(c, 0x5c)));
            be<u32> hb;
            target_handle2(&hb, pl, turn % n);
            ++k;
            const u32 h = hb;
            bool go = handle_obj(h) != nullptr;
            if (!go) go = !(f32(f(c, 8)) * 16.0f < flat_dist(pos, inst_point(handle_inst(h))));
            if (go) {
                if (electric_bolt_step_c11(c + 0x50, "goElectricBolt", pos, h, f(row, 0x3c), f(row, 0x40),
                                           s8(row[0x44]), w(row, 0x48),
                                           reinterpret_cast<const be<u16>*>(row + 0x4c),
                                           reinterpret_cast<const be<u16>*>(row + 0x52))) {
                    f(c, 0xc) = f32(f(c, 0xc)) - dmg;
                    w(c, 0x5c) = u32(w(c, 0x5c)) + 1;
                }
                chained = true;
                break;
            }
            w(c, 0x5c) = u32(w(c, 0x5c)) + 1;
            if (n == k) break;
        }
    }
    if (!chained) electric_slot_release_c10(c + 0x50);
    f(c, 4) = f32(f(c, 4)) - time_step();
    if (f32(f(c, 4)) <= 0.0f || f32(f(c, 0xc)) <= 0.0f) electric_core_end_c10(c);
}

}
