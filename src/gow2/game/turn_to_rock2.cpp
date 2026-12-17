#include <cstring>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow2/game/effect_handle2.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_0058dde0[4];
}

namespace gowc::engine {
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
u32 level_find(u8* level, const char* name);                        // 0x2baed8
}

namespace gowc::orb {
void fx_handle_construct_named2(FxHandle2* h, const char* name, u32 flags);   // 0xc7dfc
}

namespace gowc::game {
void actor_tint_tree2(u8* a, engine::Vec4 tint);   // 0x64340

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
template <class R, class... A> R vslot(u8* o, u32 off, A... a) { return engine::vcall<R>(o, off / 4, a...); }
bool clip_time(u8* o, f32* t) {
    u8* ctl = vslot<u8*>(o, 0x34);
    if (!ctl) return false;
    *t = 0.0f;
    if (u8* c = p8(w(ctl, 0xac))) *t = at<be<f32>>(c, 0x20);
    return true;
}
constexpr u32 kHeld = 0x200000u;   // +0x16c
}

// @gow2 0013fe34
void turn_to_rock_end2(engine::C4Obj* co) {
    u8* s = reinterpret_cast<u8*>(co);
    u8* o = handle_obj(w(s, 0x64));
    if (!o) return;
    if (u32(w(o, 0x16c)) & kHeld) w(p8(u32(g_00577968)), 0x18) = 0u;
    u8* ctl = vslot<u8*>(o, 0x34);
    if (!ctl || !w(ctl, 0xac) || !(f32(at<be<f32>>(p8(w(ctl, 0xac)), 0x20)) > 0.99f)) return;
    const u32 in = w(o, 4);
    const bool mine = in == u32(w(p8(w(p8(u32(g_00577968)), 4)), 4));
    u8* stone = vslot<u8*>(o, 0x74);
    actor_tint_tree2(o, engine::Vec4{1.0f, 1.0f, 1.0f, 1.0f});
    if (stone) {
        if (mine) {
            u8* list = p8(w(stone, 0xf4));
            w(g_0058dde0, 0) = (list && p8(w(list, 0)) != list) ? u32(w(p8(w(list, 0)), 8)) : 0u;
        }
    } else if (!mine) {
        struct {
            be<u16> id;
            u8 _2[2];
            be<u32> a, b, c, d;
        } msg{};
        msg.id = 0x405;
        engine::message_post2(engine::obj_class_by_index(19), p8(in), &msg);
    }
    at<be<u16>>(s, 0x2a) = 0xffff;
}

// @gow2 001401d4
void scr_turn_to_rock2(engine::C4Obj* co) {
    u8* s = reinterpret_cast<u8*>(co);
    u8* o = handle_obj(w(s, 0x64));
    if (!o) return;
    if (u32(w(o, 0x16c)) & kHeld) {
        u8* hero = p8(u32(g_00577968));
        w(hero, 0x18) = 0u;
        u8* x = p8(w(p8(w(o, 0x1c0)), 0xb0));
        w(hero, 0x34) = x ? u32(w(x, 0x68)) : 0u;
    }
    f32 t;
    if (!clip_time(o, &t)) return;
    if (!(f32(at<be<f32>>(p8(w(s, 0x6c)), 0x10)) < t)) return;
    u8* in = p8(w(o, 4));
    u8* def = vslot<u8*>(o, 0x84);
    const u32 rv = w(def, 0x5c);
    const char* name = rv ? reinterpret_cast<const char*>(def + 0x5c + rv) : "";
    if (name[0]) {
        orb::FxHandle2* fx;
        engine::ObjClass* c22 = engine::class_by_type(22);
        if (!(u32(w(o, 0x16c)) & kHeld)) {
            fx = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
            if (fx) orb::fx_handle_construct_named2(fx, name, 0);
        } else {
            const u32 h = w(o, 0x17c);
            u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
            u8* hi = u32(w(e, 0)) == h ? p8(w(e, 4)) : nullptr;
            if (!hi) {
                at<be<u16>>(s, 0x2a) = 0xffff;
                return;
            }
            engine::ObjClass* c1 = engine::obj_class_by_index(1);
            u8* lv = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(hi)));
            const u32 def2 = engine::level_find(p8(w(lv, 0x88)), rv ? name : nullptr);
            lv = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(hi)));
            u8* l88 = p8(w(lv, 0x88));
            engine::ObjClass* lc = engine::obj_class_by_index(at<be<u16>>(l88, 6));
            lc->vt->slot_40(lc, reinterpret_cast<engine::ObjHdr*>(l88 + 4));
            fx = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
            if (fx) orb::fx_handle_construct_def2(fx, ptr<const engine::ObjDef>(def2), 0);
            c22->vt->slot_44(c22);
        }
        if (fx && s32(u32(fx->flags)) >= 0) {
            u8* fi = reinterpret_cast<u8*>(fx->instance.get());
            std::memcpy(fi + 0x20, in + 0x20, 0x40);
            const u64 st = u64(engine::g_xform_stamp) + 1;
            engine::g_xform_stamp = st;
            at<be<u64>>(fi, 0x68) = s16(u16(at<be<u16>>(fi, 0x60))) == -1 ? st : 0;
        }
    }
    at<bep<void>>(s, 0x3c) = reinterpret_cast<void*>(turn_to_rock_end2);
}

}
