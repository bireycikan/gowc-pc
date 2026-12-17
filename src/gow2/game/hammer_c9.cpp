#include "gowc/types.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include "gow1/core/trig.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow2/game/effect_handle2.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_0058d7f4[0x24c];
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[3];
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::engine {
Instance* instance_from_name2(const char* name);           // 0x24ee58
void instance_set_time_group2(Instance* in, s16 group);    // 0x24c484
void instance_def_release2(Instance* in);                  // 0x24ea98
}

namespace gowc::orb {
FxHandle2* fx_handle_alloc2(u8* level);                    // 0xc683c
void fx_handle_construct_named_at2(FxHandle2* h, const char* name, u32 flags, engine::Mat4 m, engine::Instance* parent,
                                   s32 joint);             // 0xc7ad4
}

namespace gowc::game {
void hammer_soul_flight_c11(u8* s);   // 0x1114a0
s32 model_find_joint2(engine::Model* m, u32 hash);         // 0x256c6c
s32 targets_gather2(f32 radius, u8* obj, u32 cat, u8* owner, s32 spheres);   // 0x91edc
be<u32>* target_handle2(be<u32>* out, u8* player, s32 i);  // 0x89e14
void hammer_clear_c7(engine::C4Obj*);                      // 0x1107d8
void hammer_souls_spawn_c10(u8* point, s32 slots);
void hammer_frame_c10(engine::C4Obj* co);
u8 hero_item_byte2(u32 item);                    // 0x89a50
engine::WorldLevel* level_sub_weapon_hammer2();  // 0x110964
engine::ObjHdr* c4_handle_create2(u16 f1e, void* cb);

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* rel12(u8* at_) {
    const u32 v = w(at_, 0);
    return v ? at_ + (s32(v) >> 12) : nullptr;
}
s32 fctiwz(f32 v) {
    if (!(v > -2147483648.0f)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    return s32(v);
}
u8* hammer_row() {
    const u32 lv = hero_item_byte2(0xf);
    return rel12(p8(u32(g_00576790)) + 0xe4) + lv * 0x14;
}
const engine::Mat4* xform_of(u8* in) {
    if (s16(*reinterpret_cast<be<u16>*>(in + 0x60)) == -1) return reinterpret_cast<const engine::Mat4*>(in + 0x20);
    if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
        engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
    return reinterpret_cast<const engine::Mat4*>(in + 0x70);
}
void set_row(u8* p, f32 x, f32 y, f32 z, f32 ww) {
    f(p, 0) = x;
    f(p, 4) = y;
    f(p, 8) = z;
    f(p, 0xc) = ww;
}
void node_touched(u8* in) {
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    const bool own = s16(*reinterpret_cast<be<u16>*>(in + 0x60)) == -1;
    *reinterpret_cast<be<u64>*>(in + 0x68) = own ? u64(engine::g_xform_stamp) : u64(0);
}
}

// @gow2 00110f5c
void hammer_souls_release_c9(u32 at_health, s32 index) {
    u8* h = g_0058d7f4;
    if (at_health) {
        u8* pl = p8(u32(g_00577968));
        u8* row = hammer_row();
        if (!(row[0x10] & 1)) return;
        if (!(f32(f(p8(w(pl, 8)), 0xf4)) >= 0.8f)) {
            w(h, 0x24c) = 0u;
            return;
        }
        if (w(h, 0x24c)) return;
        w(h, 0x24c) = 1u;
        if (1.0f / f32(s8(row[5])) > f32(f(h, 0x240))) return;
    }
    auto* hd = ptr<engine::ObjHdr>(addr_of(level_sub_weapon_hammer2()) + 4);
    engine::ObjClass* lc = engine::obj_class_of(hd);
    lc->vt->slot_40(lc, hd);
    u8* row = hammer_row();
    hammer_souls_spawn_c10(rel12(row + 0xc) + index * 0x28, s8(row[4]));
    if (!w(h, 0x244)) {
        engine::ObjHdr* o = c4_handle_create2(0x1000, reinterpret_cast<void*>(hammer_frame_c10));
        w(h, 0x244) = addr_of(o);
        engine::ObjClass* m = engine::obj_class_of(o);
        m->vt->activate(m, o);
    }
    engine::ObjClass* c22 = engine::class_by_type(22);
    c22->vt->slot_44(c22);
}

// @gow2 0011129c
void scr_hammer_souls_c9(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* rec = p8(w(o, 0x6c));
    const u32 bit = rec[0x14] & 1;
    hammer_souls_release_c9(bit, fctiwz(f(rec, 0x10)));
    if (!bit) *reinterpret_cast<be<s16>*>(o + 0x2a) = s16(-1);
}

// @gow2 00111308
void hammer_souls_frame_c9() {
    u8* h = g_0058d7f4;
    f(h, 0x240) = std::fmaf(g_0056bafc[2], g_0056baf0, f(h, 0x240));
    u8* hv = p8(w(p8(w(p8(u32(g_00577968)), 4)), 0x1c0));
    u8* head = hv + 0xa8;
    u32 flags = 8;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) flags &= p8(w(p8(w(n, 8)), 0x6c))[4];
    if (!flags) return;
    hammer_souls_release_c9(1, 0);
}

// @gow2 00110aa0
void hammer_souls_spawn_c10(u8* point, s32 slots) {
    u8* pl = p8(u32(g_00577968));
    const s32 count = s8(point[0]);
    u8* hero = p8(w(pl, 4));
    auto* model = ptr<engine::Model>(u32(w(p8(w(hero, 4)), 0xfc)));
    const s32 j = model_find_joint2(model, w(point, 4));
    u8* h = g_0058d7f4;
    f(h, 0x240) = 0.0f;
    if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
    u8* jm = reinterpret_cast<u8*>(model->world_joints.get()) + s32(j) * 64;
    const f32 jx = f(jm, 0x30), jy = f(jm, 0x34), jz = f(jm, 0x38), jw = f(jm, 0x3c);
    s32 made = 0;
    for (s32 i = 0; i < slots; ++i) {
        u8* s = h + i * 0x48;
        if (w(s, 0x24) || count <= made) continue;
        engine::Instance* in = engine::instance_from_name2("goHammerSoul");
        w(s, 0x24) = addr_of(in);
        if (!in) return;
        engine::instance_set_time_group2(in, 2);
        u8* ib = reinterpret_cast<u8*>(in);
        if (const u32 link = w(ib + s32(u32(g_007eec74[4])) * 4 + 0xb0, 8)) {
            if (const u32 c4 = link - 0x14) w(p8(w(p8(c4), 0x50)), 0x20) = 0u;
        }
        f(s, 0x30) = 100.0f;
        w(s, 0x28) = 0u;
        w(s, 0x20) = addr_of(point);
        f(s, 0x2c) = 0.0f;
        f(s, 0x34) = 0.0f;
        f(s, 0) = jx;
        f(s, 4) = jy;
        f(s, 8) = jz;
        f(s, 0xc) = jw;
        const engine::Mat4 m = *xform_of(p8(w(hero, 4)));
        const f32 share = 6.2831855f / f32(count);
        const f32 ang = share * f32(i);
        ++made;
        u8* nb = p8(w(s, 0x24));
        set_row(nb + 0x20, m.m[0], m.m[1], m.m[2], m.m[3]);
        set_row(nb + 0x30, m.m[4], m.m[5], m.m[6], m.m[7]);
        set_row(nb + 0x40, m.m[8], m.m[9], m.m[10], m.m[11]);
        set_row(nb + 0x50, jx, jy, jz, jw);
        node_touched(nb);
        f(s, 0x38) = ang;
        f(s, 0x3c) = ang;
        f(s, 0x40) = ang;
        const f32 c = math::sin_cos(ang, 1);
        const f32 sn = math::sin_cos(ang, 0);
        const f32 r = f(point, 0x18);
        f(s, 0x10) = sn * r;
        f(s, 0x18) = c * r;
        f(s, 0x1c) = r * 0.0f;
        f(s, 0x14) = r * 0.0f;
        w(s, 0x44) = 1u;
        auto* hd = reinterpret_cast<engine::ObjHdr*>(nb);
        engine::ObjClass* oc = engine::obj_class_of(hd);
        oc->vt->deactivate(oc, hd);
        oc = engine::obj_class_of(hd);
        oc->vt->activate(oc, hd);
    }
}

// @gow2 00111384
void hammer_soul_die_c10(u8* s) {
    if (const u32 iv = w(s, 0x24)) {
        engine::Mat4 m;
        std::memcpy(&m, p8(iv) + 0x20, sizeof m);
        engine::ObjClass* c22 = engine::class_by_type(22);
        orb::FxHandle2* fx = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
        orb::fx_handle_construct_named_at2(fx, "goHammerSoulDeath", 0, m, nullptr, -1);
        engine::instance_def_release2(ptr<engine::Instance>(u32(w(s, 0x24))));
    }
    w(s, 0x24) = 0u;
    w(s, 0x44) = u32(w(s, 0x44)) & ~1u;
}

// @gow2 00112010
void hammer_soul_frame_c10(u8* s) {
    if (!w(s, 0x24)) return;
    const f32 rate = f32(g_0056bafc[2]) * f32(g_0056baf0);
    const f32 age = rate + f32(f(s, 0x34));
    f(s, 0x34) = age;
    if (f32(f(p8(w(s, 0x20)), 0xc)) < age) w(s, 0x44) = u32(w(s, 0x44)) & ~1u;
    const f32 two_pi = 6.2831855f;
    f32 a = std::fmaf(rate, 1.5707964f, f(s, 0x38));
    if (a > two_pi) a = 0.0f;
    f(s, 0x38) = a;
    f32 b = std::fmaf(rate, 4.1887903f, f(s, 0x3c));
    if (b > two_pi) b = 0.0f;
    f(s, 0x3c) = b;
    f32 c = std::fmaf(rate, 2.9670596f, f(s, 0x40));
    if (c > two_pi) c = 0.0f;
    f(s, 0x40) = c;
    const f32 sa = math::sin_cos(a, 0);
    const f32 sb = math::sin_cos(f(s, 0x3c), 0);
    const f32 sc = math::sin_cos(f(s, 0x40), 0);
    const engine::Mat4& m = *xform_of(p8(w(p8(w(p8(u32(g_00577968)), 4)), 4)));
    f(s, 0xc) = f32(m.m[15]) + 0.0f;
    f(s, 8) = std::fmaf(sc * 3.0f, 16.0f, f32(m.m[14]));
    f(s, 0) = std::fmaf(sa * 3.0f, 16.0f, f32(m.m[12]));
    f(s, 4) = std::fmaf(sb, 16.0f, 16.0f + 16.0f) + f32(m.m[13]);
    hammer_soul_flight_c11(s);
}

// @gow2 0011226c
void hammer_frame_c10(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    *reinterpret_cast<bfn<void(engine::C4Obj*)>*>(o + 0x48) = hammer_clear_c7;
    u8* h = g_0058d7f4;
    if (!w(h, 0x248)) {
        auto& f2c = *reinterpret_cast<be<u16>*>(o + 0x2c);
        if (!(u16(f2c) & 0x4000)) f2c = u16(0x4000);
        u8* pl = p8(u32(g_00577968));
        u8* row = hammer_row();
        const s32 n = targets_gather2(f(row, 8), pl, 2, nullptr, 0);
        if (n > 0) {
            s32 k = 0;
            for (s32 i = 0; i < 8; ++i) {
                u8* s = h + i * 0x48;
                if (!(u32(w(s, 0x44)) & 1)) continue;
                be<u32> t;
                target_handle2(&t, pl, k);
                ++k;
                if (!w(s, 0x28)) w(s, 0x28) = u32(t);
                if (k >= n) k = 0;
            }
        }
        s32 live = 0;
        for (s32 i = 0; i < 8; ++i) {
            u8* s = h + i * 0x48;
            if (u32(w(s, 0x44)) & 1) {
                hammer_soul_frame_c10(s);
                ++live;
            } else {
                hammer_soul_die_c10(s);
            }
        }
        if (live && (u32(g_00577658) & 0x7c00)) return;
    }
    auto& f4 = *reinterpret_cast<be<u16>*>(o + 4);
    f4 = u16(u16(f4) | 3);
}

}
