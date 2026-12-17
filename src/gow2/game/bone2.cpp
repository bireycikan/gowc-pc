#include <bit>
#include <cmath>
#include <cstring>

#include "gow1/core/trig.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow2/engine/coll2.h"
#include "gow2/game/c4_handle2.h"
#include "gow2/game/effect_handle2.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::f32> g_0056bafc[3];
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::u8 g_0058cd20[0x5c];
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::be<gowc::u32> g_0057683c;
}

namespace gowc::orb {
void fx_handle_construct_named_up2(FxHandle2* h, const char* name, u32 flags, engine::Vec4 pos, engine::Vec4 up,
                                   engine::Instance* parent, s32 joint);   // 0xc806c
}

namespace gowc::engine {
void instance_set_time_group2(Instance* in, s16 group);   // 0x24c484
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::game {
engine::WorldLevel* level_sub_weapon_bone2();   // 0xfc000
u8 hero_item_byte2(u32 item);                   // 0x89a50
u8* hv_target2(u8* hv);                          // 0xe35a0
void move_events2(u8* m);                        // 0xea0ec
s32 hv_try_block2(u8* hv, u8* attacker, u32 data, s32 move, u32 mask);   // 0xe34dc
void actor_tint_tree2(u8* a, engine::Vec4 tint);                         // 0x64340
u32 cone_test2(f32 cos, f32 len, engine::Vec4 origin, engine::Vec4 dir, engine::Vec4 p);   // 0x118310
f32 hv_take_hit2(f32 dmg, u8* hv, u32 r4, u32 attacker, s32 move, s32 cls, u32 want, engine::Vec4 push, u32 team,
                 u32 flags);   // 0xeeeac
void combat_push_apply2(u8* hv, engine::Vec4 line, const be<u16>* push);   // 0xe8b14
engine::Instance* concussion_burst2(f32 damage, u32 owner_h, u8* inner, u8* level, const u8* t,
                                    const engine::Mat4* m);   // 0x104af8

namespace {
using engine::Vec4;

u32 w(const void* base, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(base) + off); }
be<u32>& wr(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* rel12(u8* at_) {
    const u32 v = w(at_, 0);
    return v ? at_ + (s32(v) >> 12) : nullptr;
}
void level_enter(u8* lvl) {
    engine::ObjClass* c = engine::obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(lvl + 6)));
    c->vt->slot_40(c, reinterpret_cast<engine::ObjHdr*>(lvl + 4));
}
u8* bone_row() {
    const u32 lv = hero_item_byte2(0xe);
    return rel12(p8(u32(g_00576790)) + 0xe0) + lv * 0x38;
}
u8* slot(u32 i) { return g_0058cd20 + 8 + i * 8; }

u32 node_handle(u8* node) {
    u8* ring = node ? p8(w(node, 0xf4)) : nullptr;
    if (!ring) return 0;
    for (u8* l = p8(w(ring, 0)); l != ring; l = p8(w(l, 0)))
        if (!(w(l, 8) & 0xe0000000u)) return w(l, 8);
    return 0;
}

u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + (h & 0x1ff) * 12 + 8);
    return w(e, 0) == h ? p8(w(e, 8)) : nullptr;
}
u8* rel(u8* at_) {
    const u32 v = w(at_, 0);
    return v ? at_ + v : nullptr;
}
f32 half(u16 h) {
    const u32 bits = (u32(h & 0x8000) << 16) | (u32(h & 0x7fff) << 13);
    return std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u);
}
u8* world_matrix(u8* in) {
    if (s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) == -1) return in + 0x20;
    if (u64(*reinterpret_cast<be<u64>*>(in + 0x68)) != u64(engine::g_xform_stamp))
        engine::node_update_world(reinterpret_cast<engine::WorldNode*>(in), engine::g_xform_stamp);
    return in + 0x70;
}
Vec4 aim_point(u8* o, u32 which) {
    alignas(16) Vec4 v;
    void* const* vt = reinterpret_cast<bep<void* const>*>(o)->get();
    reinterpret_cast<void (*)(Vec4*, void*, u32)>(vt[32])(&v, o, which);
    return v;
}

// @gow2 000fbd84
Vec4 bone_tint_at(u8* row, f32 t) {
    Vec4 c{1.0f, 1.0f, 1.0f, 1.0f};
    const s32 n = s32(w(row, 0x24) & 0xfff);
    f32 prev = 0.0f;
    for (s32 i = 0; i < n; ++i) {
        u8* k = rel12(row + 0x24) + i * 0x20;
        const f32 kt = f(k, 0x10);
        if (kt <= t) {
            c = Vec4{f(k, 0), f(k, 4), f(k, 8), f(k, 0xc)};
            prev = kt;
        } else if (kt >= t) {
            const f32 a = t - prev, b = kt - t, d = kt - prev;
            return Vec4{std::fmaf(b, c.x, a * f32(f(k, 0))) / d, std::fmaf(b, c.y, a * f32(f(k, 4))) / d,
                        std::fmaf(b, c.z, a * f32(f(k, 8))) / d, std::fmaf(b, c.w, a * f32(f(k, 0xc))) / d};
        }
    }
    return c;
}

// @gow2 000fc13c
void bone_handle_release2(engine::C4Obj*) {
    wr(g_0058cd20, 4) = 0u;
    for (u32 i = 0; i < 8; ++i) {
        if (u8* o = handle_obj(w(slot(i), 0))) actor_tint_tree2(o, Vec4{1.0f, 1.0f, 1.0f, 1.0f});
        wr(slot(i), 0) = 0u;
    }
}

// @gow2 000fc884
void bone_handle_frame2(engine::C4Obj* s) {
    u8* o = reinterpret_cast<u8*>(s);
    reinterpret_cast<bep<void>*>(o + 0x48)->operator=(reinterpret_cast<void*>(bone_handle_release2));
    if (w(g_0058cd20, 0) == 0) {
        if (!(u32(*reinterpret_cast<be<u16>*>(o + 0x2c)) & 0x4000)) *reinterpret_cast<be<u16>*>(o + 0x2c) = 0x4000;
        u8* row = bone_row();
        const f32 total = f(row, 0x28);
        s32 live = 0;
        for (u32 i = 0; i < 8; ++i) {
            u8* sl = slot(i);
            u8* t = handle_obj(w(sl, 0));
            if (!t) continue;
            const f32 left = f32(f(sl, 4)) - f32(g_0056bafc[2]) * f32(g_0056baf0);
            f(sl, 4) = left;
            if (left > 0.0f) {
                ++live;
                actor_tint_tree2(t, bone_tint_at(row, (total - left) / total));
                continue;
            }
            wr(sl, 0) = 0u;
            actor_tint_tree2(t, Vec4{1.0f, 1.0f, 1.0f, 1.0f});
            const u32 pl = g_00577968;
            if (!pl) continue;
            engine::Mat4 m;
            std::memcpy(&m, world_matrix(p8(w(t, 4))), sizeof m);
            const Vec4 at_ = aim_point(t, 1);
            m.m[12] = at_.x;
            m.m[13] = at_.y;
            m.m[14] = at_.z;
            m.m[15] = at_.w;
            const u32 owner = node_handle(p8(w(p8(w(p8(pl), 4)), 4)));
            u8* level = reinterpret_cast<u8*>(level_sub_weapon_bone2());
            u8* tpl = rel(row + 0x2c);
            u8* sub = rel(tpl + 0xc);
            concussion_burst2(half(*reinterpret_cast<be<u16>*>(sub + 0x16)), owner, nullptr, level, tpl, &m);
        }
        if (live != 0) return;
    }
    *reinterpret_cast<be<u16>*>(o + 4) = u16(u16(*reinterpret_cast<be<u16>*>(o + 4)) | 3);
}

void bone_handle_make() {
    for (u32 i = 0; i < 8; ++i) wr(slot(i), 0) = 0u;
    engine::ObjHdr* h = c4_handle_create2(0x1000, reinterpret_cast<void*>(bone_handle_frame2));
    wr(g_0058cd20, 4) = addr_of(h);
    engine::ObjClass* m = engine::obj_class_of(h);
    m->vt->activate(m, h);
}
struct ShotgunCone2 {
    Vec4 apex;      // 0x00
    Vec4 dir;       // 0x10
    be<f32> cos;    // 0x20
    be<u32> row;    // 0x24
};

bool hv_untouchable(u8* hv) {
    u8* head = hv + 0xa8;
    if (!(w(p8(w(hv, 0x30)), 0x168) & 0x2000)) {
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
            u8* m = p8(w(n, 8));
            const u32 now = ::gowc::render::g_video.frame;
            if (w(m, 0x50) != now) {
                wr(m, 0x50) = now;
                move_events2(m);
            }
        }
    }
    u32 bits = w(p8(w(hv, 0x44)), 0x5c) & 0x1000000u;
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) bits |= w(p8(w(n, 8)), 0x2b0) & 0x1000000u;
    return bits || u32(g_00576758) != 0;
}
u32 hv_resist_bits(u8* hv) {
    u8* head = hv + 0xa8;
    u32 have = w(p8(w(hv, 0x44)), 0x10);
    for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) have |= w(p8(w(n, 8)), 0x10);
    return have;
}

// @gow2 000fc240
s32 bone_shotgun_report2() {
    const CollHit2& hit = coll_hit2();
    const u32 shape = hit.shape;
    u8* in = p8(shape ? u32(*ptr<be<u32>>(shape + 0x18)) : 0u);
    u8* obj = handle_obj(node_handle(in));
    auto* q = ptr<ShotgunCone2>(u32(coll_query2().data));
    u8* row = p8(u32(q->row));
    const u32 n = w(g_0058cd20, 0x48);
    if (s32(n) > 3) return 0xb;
    for (u32 i = 0; i < n; ++i)
        if (w(g_0058cd20, 0x4c + 4 * i) == addr_of(obj)) return 0xb;
    if (!(u32(*ptr<be<u32>>(u32(hit.material) + u32(g_0057683c))) & 1)) return 0xb;
    if (!obj || !w(obj, 0x1c0)) {
        engine::Mat4 mm;
        engine::instance_model_matrix(&mm, reinterpret_cast<engine::Instance*>(in));
        const Vec4 p{mm.m[12], mm.m[13], mm.m[14], mm.m[15]};
        if (!cone_test2(q->cos, 16.0f, q->apex, q->dir, p)) return 0xb;
        engine::InstanceEvent ev{};
        ev.type = 0x40f;
        ev.a = u32(s64(f32(f(row, 0x10))));
        ev.b = 0u;
        ev.c = 0u;
        ev.d = 0u;
        engine::message_post2(engine::obj_class_by_index(19), in, &ev);
        return 0xb;
    }
    auto* model = ptr<engine::Model>(w(in, 0xfc));
    const s32 j = s32(u16(hit._30));
    engine::Mat4 jm;
    if (u64(model->stamp) == u64(engine::g_xform_stamp)) jm = model->world_joints.get()[j];
    else engine::model_joint_world(&jm, model, j);
    const Vec4 p{jm.m[12], jm.m[13], jm.m[14], jm.m[15]};
    if (!cone_test2(q->cos, hit.t, q->apex, q->dir, p)) return 0xb;
    wr(g_0058cd20, 0x4c + 4 * n) = addr_of(obj);
    wr(g_0058cd20, 0x48) = n + 1;
    u8* hero = p8(w(p8(u32(g_00577968)), 4));
    const Vec4 apex = q->apex;
    u8* hv = p8(w(obj, 0x1c0));
    if (hv_untouchable(hv)) return 0xb;
    const s32 move = s8(row[0x14]);
    if (hv_try_block2(hv, p8(w(hero, 4)), 0, move, w(row, 0x18))) return 0xb;
    if (hv_resist_bits(hv) & w(row, 0x18)) return 0xb;
    hv_take_hit2(f(row, 0x10), hv, 0, 0, move, -1, 0, Vec4{0.0f, 0.0f, 0.0f, 0.0f}, 1, 0);
    combat_push_apply2(hv,
                       Vec4{f32(p.x) - f32(apex.x), f32(p.y) - f32(apex.y), f32(p.z) - f32(apex.z),
                            f32(p.w) - f32(apex.w)},
                       reinterpret_cast<const be<u16>*>(row + 0x1c));
    return 0xb;
}
}

// @gow2 000fcd40
void scr_bone_shotgun2(engine::C4Obj* s) {
    u8* o = reinterpret_cast<u8*>(s);
    level_enter(reinterpret_cast<u8*>(level_sub_weapon_bone2()));
    if (!(u32(*reinterpret_cast<be<u16>*>(o + 0x2c)) & 0x4000)) *reinterpret_cast<be<u16>*>(o + 0x2c) = 0x4000;
    u8* hero = p8(w(p8(u32(g_00577968)), 4));
    u8* node = p8(w(hero, 4));
    u8* m = world_matrix(node);
    const f32 k = 1.5f, sc = 16.0f;
    const f32 ox = std::fmaf(-f32(f(m, 0x20)) * k, sc, std::fmaf(f32(f(m, 0x10)) * k, sc, f32(f(m, 0x30))));
    const f32 oy = std::fmaf(-f32(f(m, 0x24)) * k, sc, std::fmaf(f32(f(m, 0x14)) * k, sc, f32(f(m, 0x34))));
    const f32 oz = std::fmaf(-f32(f(m, 0x28)) * k, sc, std::fmaf(f32(f(m, 0x18)) * k, sc, f32(f(m, 0x38))));
    const f32 ow = std::fmaf(-f32(f(m, 0x2c)) * k, sc, std::fmaf(f32(f(m, 0x1c)) * k, sc, f32(f(m, 0x3c))));
    const Vec4 start{ox, oy, oz, ow};
    Vec4 dir;
    u8* hv = p8(w(hero, 0x1c0));
    u8* tgt = hv ? handle_obj(w(hv, 0x48)) : nullptr;
    if (tgt) {
        const Vec4 aim = aim_point(tgt, 1);
        f32 dx = f32(aim.x) - ox, dy = f32(aim.y) - oy, dz = f32(aim.z) - oz;
        const f32 len = std::sqrt(std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            dz *= inv;
            dx *= inv;
            dy *= inv;
        }
        dir = Vec4{dx, dy, dz, f32(aim.w) - ow};
    } else {
        u8* mz = world_matrix(node);
        dir = Vec4{-f32(f(mz, 0x20)), -f32(f(mz, 0x24)), -f32(f(mz, 0x28)), -f32(f(mz, 0x2c))};
    }
    engine::ObjClass* c22 = engine::class_by_type(22);
    orb::FxHandle2* fx = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
    orb::fx_handle_construct_named_up2(fx, "goBoneShotgun", 0, start, dir, reinterpret_cast<engine::Instance*>(node),
                                       -1);
    u8* row = bone_row();
    const f32 r4 = f(row, 4);
    const f32 slope = (f32(f(row, 8)) - r4) / f32(f(row, 0xc));
    const f32 back = (r4 / slope) * sc;
    ShotgunCone2 cone;
    cone.dir = dir;
    cone.apex = Vec4{ox - f32(dir.x) * back, oy - f32(dir.y) * back, oz - f32(dir.z) * back, ow - f32(dir.w) * back};
    cone.cos = math::sin_cos(math::atan_poly(slope), 1);
    cone.row = addr_of(row);
    const f32 radius = f32(f(row, 0xc)) * 8.0f;
    CollQuery2& q = coll_query2();
    q._00 = 0x100002u;
    q.flags = 2u;
    q.report = bone_shotgun_report2;
    q._10[1] = addr_of(node);
    q.data = addr_of(&cone);
    q._20 = 0u;
    q.mask = 0u;
    q._10[0] = 0u;
    q._10[2] = 0u;
    wr(g_0058cd20, 0x48) = 0u;
    level_touch_spheres2(radius, u32(g_006b9ce8), start);
    c22->vt->slot_44(c22);
    s->delay = -1;
}

// @gow2 000fd2c4
void scr_bone_poison_inject2(engine::C4Obj* s) {
    level_enter(reinterpret_cast<u8*>(level_sub_weapon_bone2()));
    if (!w(g_0058cd20, 4)) bone_handle_make();
    u8* hero = p8(w(p8(u32(g_00577968)), 4));
    u8* tgt = hv_target2(p8(w(hero, 0x1c0)));
    [&] {
        if (!tgt || !(w(p8(w(tgt, 4)), 0xec) & 2)) return;
        const u32 lv = hero_item_byte2(0xe);
        u8* rows = rel12(p8(u32(g_00576790)) + 0xe0);
        u8* hv = p8(w(tgt, 0x1c0));
        if (!hv) return;
        u8* head = hv + 0xa8;
        if (!(w(p8(w(hv, 0x30)), 0x168) & 0x2000)) {
            for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) {
                u8* m = p8(w(n, 8));
                const u32 now = ::gowc::render::g_video.frame;
                if (w(m, 0x50) != now) {
                    wr(m, 0x50) = now;
                    move_events2(m);
                }
            }
        }
        u32 bits = w(p8(w(hv, 0x44)), 0x5c) & 0x1000000u;
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) bits |= w(p8(w(n, 8)), 0x2b0) & 0x1000000u;
        if (bits || u32(g_00576758) != 0) return;
        u8* row = rows + lv * 0x38;
        if (hv_try_block2(hv, p8(w(hero, 4)), 0, s16(u16(*reinterpret_cast<be<u16>*>(row + 0x30))), w(row, 0x34)))
            return;
        const u32 mask = w(row, 0x34);
        u32 have = w(p8(w(hv, 0x44)), 0x10);
        for (u8* n = p8(w(head, 0)); n != head; n = p8(w(n, 0))) have |= w(p8(w(n, 8)), 0x10);
        if (have & mask) return;
        u8* node = p8(w(tgt, 4));
        const u32 handle = node_handle(node);
        for (u32 i = 0; i < 8; ++i)
            if (w(slot(i), 0) == handle) return;
        u8* free_slot = nullptr;
        for (u32 i = 0; i < 8 && !free_slot; ++i)
            if (!w(slot(i), 0)) free_slot = slot(i);
        if (!free_slot) return;
        wr(free_slot, 0) = node_handle(node);
        f(free_slot, 4) = f32(f(row, 0x28));
        const Vec4 pos = aim_point(tgt, 1);
        u8* mtx = world_matrix(p8(w(tgt, 4)));
        const Vec4 up{-f32(f(mtx, 0x20)), -f32(f(mtx, 0x24)), -f32(f(mtx, 0x28)), -f32(f(mtx, 0x2c))};
        engine::ObjClass* c22 = engine::class_by_type(22);
        orb::FxHandle2* fx = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
        orb::fx_handle_construct_named_up2(fx, "goBonePoisonInject", 0, pos, up, nullptr, -1);
        if (fx && s32(u32(fx->flags)) >= 0) engine::instance_set_time_group2(fx->instance.get(), 2);
    }();
    s->delay = -1;
    engine::ObjClass* c22 = engine::class_by_type(22);
    c22->vt->slot_44(c22);
}

}
