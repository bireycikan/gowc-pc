#include "gow1/engine/c4_object.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/engine/model.h"
#include "gow2/game/effect_handle2.h"

#include <bit>
#include <cmath>
#include <cstring>
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::u8 g_0058da44[0x3c];
}
namespace gowc::engine {
struct Model;
void instance_attach2(Instance* in, Instance* child, s32 joint);   // 0x24caa0
Instance* instance_from_name2(const char* name);                    // 0x24ee58
void instance_def_release2(Instance* in);                           // 0x24ea98
void instance_detach2(Instance* in, Instance* child, u32 keep);     // 0x24d574
}
namespace gowc::orb {
void fx_handle_construct_named_at2(FxHandle2* h, const char* name, u32 flags, engine::Mat4 m, engine::Instance* parent,
                                   s32 joint);   // 0xc7ad4
}

namespace gowc::game {
s32 model_find_joint2(engine::Model* m, u32 hash);   // 0x256c6c
u8* move_event_pick2(u8* m, s32 kind, u32 tgt, s32 tmove, s32 tcls, s32 thp, u32 want);   // 0xe6a78
void move_queue2(f32 t, u8* m, u8* e);                                                    // 0xe3aa8
void fates_mode_set2(s32 on, s32 drain, s32 follow, s32 restart);   // 0x112968

// @gow2 00112d78
void scr_hermes_line_of_sight2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    const u32 last = u32(*ptr<be<u32>>(u32(g_00577968) + 0x4c));
    const u32 now = u32(::gowc::render::g_video.frame);
    if (last != now && last + 1 != now) return;
    u8* tab_at = ptr<u8>(u32(g_00576790)) + 8;
    const u32 off = *reinterpret_cast<be<u32>*>(tab_at);
    u8* tab = off ? tab_at + (s32(off) >> 12) : nullptr;
    const f32 need = f32(s16(u16(*reinterpret_cast<be<u16>*>(tab + u32(g_005775b8[0x88]) * 2))));
    if (!(need <= f32(*reinterpret_cast<be<f32>*>(g_005775b8 + 0x64)))) return;
    u8* m = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(o + 0x68)));
    u8* e = move_event_pick2(m, 0x1c, 0, -1, -1, -1, 0);
    if (!e) return;
    m[0x2be] = 0;
    m[0x2bd] = 0xff;
    if (u32(*reinterpret_cast<be<u32>*>(e + 8)) & 0x400) {
        move_queue2(0.0f, m, e);
        return;
    }
    const u32 h = u16(*reinterpret_cast<be<u16>*>(e + 0x12));
    move_queue2(std::bit_cast<f32>(((h & 0x8000u) << 16) | ((h & 0x7fffu) << 13)) / std::bit_cast<f32>(0x07800000u), m, e);
}

namespace {
be<s32>& amulet_count() { return *reinterpret_cast<be<s32>*>(g_0058da44 + 0x10); }
be<u32>& amulet() { return *reinterpret_cast<be<u32>*>(g_0058da44 + 0x14); }
}

// @gow2 00112928
void scr_hermes_amulet_release2(u8*) {
    amulet_count() = s32(amulet_count()) - 1;
    if (s32(amulet_count()) == 0) engine::instance_def_release2(ptr<engine::Instance>(u32(amulet())));
}

// @gow2 00113bc8
void scr_hermes_amulet2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (!(u16(*reinterpret_cast<be<u16>*>(o + 0x2c)) & 0x4000)) {
        *reinterpret_cast<be<u16>*>(o + 0x2c) = 0x4000;
        *reinterpret_cast<bfn<void(u8*)>*>(o + 0x48) = scr_hermes_amulet_release2;
        amulet_count() = s32(amulet_count()) + 1;
        if (s32(amulet_count()) == 1) {
            u8* pl = ptr<u8>(u32(g_00577968));
            u8* node = ptr<u8>(u32(*ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(pl + 4)) + 4)));
            auto* model = ptr<engine::Model>(u32(*reinterpret_cast<be<u32>*>(node + 0xfc)));
            const s32 joint = model_find_joint2(model, engine::name_hash("LWeapIH", 0));
            engine::Instance* in = engine::instance_from_name2("goHermesAmulet");
            amulet() = addr_of(in);
            engine::instance_attach2(ptr<engine::Instance>(u32(*ptr<be<u32>>(u32(*reinterpret_cast<be<u32>*>(pl + 4)) + 4))),
                                     in, joint);
        }
    }
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}
namespace {
u32 hw(const u8* p, u32 off) { return u32(*reinterpret_cast<const be<u32>*>(p + off)); }
void class_call(engine::Instance* in, u32 activate) {
    u8* p = reinterpret_cast<u8*>(in);
    engine::ObjClass* c = engine::obj_class_by_index(u16(*reinterpret_cast<const be<u16>*>(p + 2)));
    if (activate) c->vt->activate(c, reinterpret_cast<engine::ObjHdr*>(p));
    else c->vt->deactivate(c, reinterpret_cast<engine::ObjHdr*>(p));
}
bool active(engine::Instance* in) { return u16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<u8*>(in) + 4)) & 4; }
be<u32>& hbits(u8* h) { return *reinterpret_cast<be<u32>*>(h + 0x14); }
}

// @gow2 001132f4
engine::Mat4* hermes_holder_joint2(u8* h) {
    auto* model = ptr<engine::Model>(hw(ptr<u8>(hw(h, 0)), 0xfc));
    if (u64(model->stamp) != u64(engine::g_xform_stamp)) engine::model_update(model, engine::g_xform_stamp);
    return &model->world_joints.get()[s32(hw(h, 0x10))];
}

// @gow2 0011323c
void hermes_holder_hang_a2(u8* h) {
    if (u32(hbits(h)) & 2) return;
    auto* a = ptr<engine::Instance>(hw(h, 4));
    if (!a) return;
    engine::instance_attach2(ptr<engine::Instance>(hw(h, 0)), a, s32(hw(h, 0x10)));
    if (!active(a)) class_call(a, 1);
    hbits(h) = u32(hbits(h)) | 2u;
}

// @gow2 00113184
void hermes_holder_drop_a2(u8* h) {
    if (!(u32(hbits(h)) & 2)) return;
    auto* a = ptr<engine::Instance>(hw(h, 4));
    if (!a) return;
    engine::instance_detach2(ptr<engine::Instance>(hw(h, 0)), a, 0);
    if (active(a)) class_call(a, 0);
    hbits(h) = u32(hbits(h)) & ~2u;
}

// @gow2 00112748
void hermes_holder_hang_b2(u8* h) {
    if (u32(hbits(h)) & 4) return;
    auto* b = ptr<engine::Instance>(hw(h, 8));
    if (!b) return;
    engine::instance_attach2(ptr<engine::Instance>(hw(h, 0)), b, s32(hw(h, 0x10)));
    if (!active(b)) class_call(b, 1);
    hbits(h) = u32(hbits(h)) | 4u;
}

// @gow2 00113cd0
void scr_hermes_enable2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    fates_mode_set2(1, 1, 0, 1);
    u8* hero = ptr<u8>(u32(g_00577968));
    const u32 hnd = hw(hero, 0x50);
    u8* e = ptr<u8>(u32(g_00577518) + 8 + (hnd & 0x1ff) * 12);
    u8* h = hw(e, 0) == hnd ? ptr<u8>(hw(e, 8)) : nullptr;
    if (h) {
        const char* name = ptr<const char>(hw(h, 0xc));
        const engine::Mat4* jm = hermes_holder_joint2(h);
        engine::ObjClass* c1 = engine::obj_class_by_index(1);
        u8* lv = ptr<u8>(hw(static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(hw(h, 0)))), 0x88));
        engine::ObjClass* lc = engine::obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(lv + 6)));
        lc->vt->slot_40(lc, reinterpret_cast<engine::ObjHdr*>(lv + 4));
        engine::Mat4 m;
        std::memcpy(&m, jm, sizeof m);
        engine::ObjClass* c22 = engine::obj_class_by_index(22);
        orb::FxHandle2* fx = orb::fx_handle_alloc2(ptr<u8>(c22->vt->slot_48(c22)));
        if (fx) orb::fx_handle_construct_named_at2(fx, name, 0, m, nullptr, -1);
        if (fx && s32(*reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(fx) + 4)) >= 0) {
            u8* in = reinterpret_cast<u8*>(fx->instance.get());
            auto* im = ptr<engine::Model>(hw(in, 0xfc));
            const s32 src = model_find_joint2(im, engine::name_hash("sourceJoint", 0));
            im = ptr<engine::Model>(hw(in, 0xfc));
            const s32 dst = model_find_joint2(im, engine::name_hash("targetJoint", 0));
            const f32 mx = jm->m[12], my = jm->m[13], mz = jm->m[14], mw = jm->m[15];
            auto* local = reinterpret_cast<be<f32>*>(in + 0x20);
            const f32 id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, mx, my, mz, mw};
            for (int i = 0; i < 16; ++i) local[i] = id[i];
            engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
            *reinterpret_cast<be<u64>*>(in + 0x68) =
                s16(u16(*reinterpret_cast<be<u16>*>(in + 0x60))) == -1 ? u64(engine::g_xform_stamp) : 0u;
            u8* hn = ptr<u8>(hw(ptr<u8>(hw(hero, 4)), 4));
            auto* hm = ptr<engine::Model>(hw(hn, 0xfc));
            const s32 hj = model_find_joint2(hm, hw(ptr<u8>(u32(g_00576790)), 0x39c));
            if (u64(hm->stamp) != u64(engine::g_xform_stamp)) engine::model_update(hm, engine::g_xform_stamp);
            const engine::Mat4& t = hm->world_joints.get()[hj];
            const f32 tx = t.m[12], ty = t.m[13], tz = t.m[14], tw = t.m[15];
            f32 nx = tx - mx, ny = ty - my, nz = tz - mz;
            const f32 dw = tw - mw;
            const f32 len = std::sqrt(std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny)));
            if (len != 0.0f) {
                const f32 k = 1.0f / len;
                nz *= k;
                nx *= k;
                ny *= k;
            }
            f32 ax = ny - nz * 0.0f, ay = nz * 0.0f - nx, az = std::fmaf(nx, 0.0f, -(ny * 0.0f));
            const f32 al = std::sqrt(std::fmaf(az, az, std::fmaf(ax, ax, ay * ay)));
            if (al != 0.0f) {
                const f32 k = 1.0f / al;
                az *= k;
                ax *= k;
                ay *= k;
            }
            const f32 bx = std::fmaf(az, ny, -(ay * nz)), by = std::fmaf(ax, nz, -(az * nx)),
                      bz = std::fmaf(ay, nx, -(ax * ny));
            const f32 rows[16] = {ax, ay, az, 0, nx, ny, nz, dw, bx, by, bz, 0, 0, 0, 0, 1};
            engine::Mat4* lj = ptr<engine::Model>(hw(in, 0xfc))->local_joints.get();
            for (int i = 0; i < 16; ++i) lj[src].m[i] = rows[i];
            for (int i = 0; i < 16; ++i) lj[dst].m[i] = rows[i];
            lj[dst].m[12] = tx - mx;
            lj[dst].m[13] = ty - my;
            lj[dst].m[14] = tz - mz;
            const u32 link = hw(in, 0xb8 + u32(g_007eec74[15]) * 4);
            u8* child = link ? ptr<u8>(link - 0x14) : nullptr;
            if (child) {
                u8* mat = ptr<u8>(hw(ptr<u8>(hw(child, 0xe8)), 0));
                u8* slot = child + 0x128;
                if (u16(*reinterpret_cast<be<u16>*>(mat + 0xc)) & 0x10)
                    slot = mat + (u32(u16(*reinterpret_cast<be<u16>*>(mat + 8))) + 5) * 4 + 4;
                *reinterpret_cast<be<f32>*>(slot + 4) = 16000.0f;
            }
            engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
            ptr<engine::Model>(hw(in, 0xfc))->stamp = 0u;
        }
        c22->vt->slot_44(c22);
    }
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}
}
