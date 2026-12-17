#include "gowc/types.h"
#include <cstdint>
#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"
#include "gow1/engine/model.h"
#include "gow1/engine/util_rng.h"
#include "gow1/engine/world_level.h"
#include "engine/game/obj_handles.h"
#include "engine/mem/heap.h"
#include "gow2/engine/coll2.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::u32> g_007efb84;
extern gowc::be<gowc::u32> g_006b9ce8;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::u8 g_0058da44[0x3c];
extern gowc::u8 g_0058db78[0x28];
}
namespace gowc::game { void arrow_event_fire2(gowc::u8* p, gowc::u8* level, gowc::u8* c, gowc::u32 handle); }   // 0xc0148

namespace gowc::engine {
f32 anim_player_time2(void* anim);                                                           // 0x20f250
f32 anim_player_length2(void* anim);                                                         // 0x20ea10
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);    // 0x20f384
Instance* instance_from_name2(const char* name);                                             // 0x24ee58
void model_alloc_world_joints2(Model* m);                                                    // 0x257a44
}

namespace gowc::assets {
u8 report_ignored();   // 0x118534
}

namespace gowc::game {
void medusa_head_flash_c11();                     // 0x11b714
void medusa_head_beam_c11();                      // 0x11be54
void parts_reset_pose2(u8* o);                    // 0x13ec74
u8 hero_item_byte2(u32 item);                     // 0x89a50
void magic_spend2(u8* p, f32 v);                  // 0x8cc6c
engine::WorldLevel* level_medusa2();              // 0x1186a4
void medusa_beam_cones2(u8* c);                   // 0x11906c
void hermes_holder_hang_b2(u8* h);                // 0x112748
void hermes_holder_hang_a2(u8* h);                // 0x11323c
void hermes_holder_drop_a2(u8* h);                // 0x113184
engine::Mat4* hermes_holder_joint2(u8* h);        // 0x1132f4
void attachment_drop_c9(u8* a);                   // 0x112680
void stamp_value_b173(u8* o, u32 v);              // 0x89e50
void medusa_hold_release_c9(u8* o);               // 0x118b9c
engine::WorldLevel* level_sub_weapon_olympus2();  // 0x11e61c

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* command_obj(u8* o) {
    const u32 h = w(o, 0x64);
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
u8* medusa_row() {
    const u32 lv = hero_item_byte2(0x10);
    u8* t = p8(u32(g_00576790)) + 0xe8;
    const u32 v = w(t, 0);
    const u32 base = v ? addr_of(t) + u32(s32(v) >> 12) : 0u;
    return p8(base + lv * 0x4c);
}
s32 fctiwz(f32 v) {
    if (!(v > -2147483648.0f)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    return s32(v);
}
}

// @gow2 0013ed9c @gow2 0013eddc
void anim_random_clip_reset_c10(u32 state, engine::C4Obj* o) {
    u8* st = p8(state);
    parts_reset_pose2(reinterpret_cast<u8*>(o));
    f(st, 0) = -1.0f;
    w(st, 4) = 0xffffffffu;
}

// @gow2 0013ea74
void anim_random_clip_c10(u32 state, engine::C4Obj* co) {
    u8* st = p8(state);
    u8* o = reinterpret_cast<u8*>(co);
    u8* in = p8(w(o, 0x18));
    const u32 link = w(in + s32(u32(g_007eec74[3])) * 4 + 0xb0, 8);
    if (!link || !(link - 0x14)) return;
    u8* anim = p8(link - 0x14);
    const f32 t = engine::anim_player_time2(anim);
    const f32 len = engine::anim_player_length2(anim);
    if (t >= len || f32(f(st, 0)) > t) {
        const u32 n = w(p8(w(anim, 0x1c)), 0x14);
        if (n > 1) {
            s32 c;
            do {
                c = engine::rng_below(&engine::g_rng, n);
            } while (s32(u32(w(st, 4))) == c);
            w(st, 4) = u32(c);
            engine::anim_play_clip2(-1.0f, reinterpret_cast<engine::Obj*>(anim), u32(c), nullptr, 0, 1, 0);
        }
    }
    f(st, 0) = t;
}

// @gow2 00119e3c
void scr_medusa_head_bomb_c10(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* c = command_obj(o);
    u8* row = medusa_row();
    magic_spend2(p8(u32(g_00577968)), f(row, 0x34));
    u8* at = row + 0x30;
    const u32 v = w(at, 0);
    const u32 ev = v + addr_of(at);
    if (v && ev && c) {
        u8* lvl = reinterpret_cast<u8*>(level_medusa2());
        arrow_event_fire2(p8(ev), lvl, c, w(p8(w(c, 0x1c0)), 0x48));
    }
    *reinterpret_cast<be<s16>*>(o + 0x2a) = s16(-1);
}

// @gow2 0011bd48
void scr_medusa_head_flash_c10(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* c = command_obj(o);
    if (assets::report_ignored()) {
        auto* hd = ptr<engine::ObjHdr>(addr_of(level_medusa2()) + 4);
        engine::ObjClass* lc = engine::obj_class_of(hd);
        lc->vt->slot_40(lc, hd);
        medusa_beam_cones2(c);
        medusa_head_flash_c11();
        engine::ObjClass* c22 = engine::class_by_type(22);
        c22->vt->slot_44(c22);
    }
    *reinterpret_cast<be<s16>*>(o + 0x2a) = s16(-1);
}

// @gow2 00112800 @gow2 001135b0
void hermes_beam_state_c10(u32 state, engine::C4Obj* co, u32 rec) {
    u8* st = p8(state);
    u8* o = reinterpret_cast<u8*>(co);
    u8* r = p8(rec);
    w(st, 0) = u32(w(o, 0x18));
    w(st, 4) = addr_of(engine::instance_from_name2(reinterpret_cast<const char*>(r + 0x18)));
    w(st, 8) = addr_of(engine::instance_from_name2(reinterpret_cast<const char*>(r + 0x30)));
    w(st, 0xc) = rec;
    w(st, 0x10) = u32(u16(*reinterpret_cast<be<u16>*>(o + 0x2e)));
    w(st, 0x14) = 0u;
    hermes_holder_hang_b2(st);
    if (w(p8(w(st, 0xc)), 0x48)) w(st, 0x14) = u32(w(st, 0x14)) | 1u;
    u8* n = static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(g_007efb84))));
    u8* list = g_0058da44;
    w(n, 4) = 0u;
    w(n, 8) = state;
    const u32 tail = w(list, 0xc);
    w(n, 0) = addr_of(list + 8);
    w(list, 0xc) = addr_of(n);
    w(n, 4) = tail;
    w(p8(tail), 0) = addr_of(n);
    engine::model_alloc_world_joints2(ptr<engine::Model>(u32(w(p8(w(st, 0)), 0xfc))));
    be<u32> h;
    engine::obj_handle_create(&h, ptr<engine::HandleTable>(u32(g_00577518)), ptr<engine::Instance>(u32(w(st, 0))), st, 4);
}

// @gow2 00113360
void hermes_beam_frame_c10(u32 state, engine::C4Obj*) {
    u8* st = p8(state);
    if (!(u32(w(st, 0x14)) & 1)) {
        hermes_holder_drop_a2(st);
        attachment_drop_c9(st);
        return;
    }
    hermes_holder_hang_a2(st);
    u8* pl = p8(u32(g_00577968));
    if (!pl || !(u32(w(g_005775b8, 0x54)) & 0x400)) {
        attachment_drop_c9(st);
        return;
    }
    const engine::Mat4* jm = hermes_holder_joint2(st);
    const engine::Vec4 from{jm->m[12], jm->m[13], jm->m[14], jm->m[15]};
    u8* hero = p8(w(pl, 4));
    alignas(16) engine::Vec4 aim;
    void* const* vt = reinterpret_cast<bep<void* const>*>(hero)->get();
    reinterpret_cast<void (*)(engine::Vec4*, void*, u32)>(vt[32])(&aim, hero, 1u);
    CollQuery2& q = coll_query2();
    q._00 = 0xfe14e008u;
    q._20 = 0u;
    q.mask = 0x4d330040u;
    q.flags = 2u;
    q.report = nullptr;
    q._10[0] = 0u;
    q._10[1] = 0u;
    q._10[2] = 0u;
    q.data = 0u;
    if (level_hit_segment2(u32(g_006b9ce8), from, aim)) {
        attachment_drop_c9(st);
        return;
    }
    hermes_holder_hang_b2(st);
    u32 h = 0;
    if (const u32 ring = w(p8(w(st, 0)), 0xf4)) {
        for (u32 n = w(p8(ring), 0); n != ring; n = w(p8(n), 0)) {
            if ((u32(w(p8(n), 8)) & 0xe0000000u) == 0x80000000u) {
                h = w(p8(n), 8);
                break;
            }
        }
    }
    stamp_value_b173(pl, h);
}

// @gow2 0011c8c0
void scr_medusa_head_beam_c10(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    if (!assets::report_ignored()) return;
    auto* hd = ptr<engine::ObjHdr>(addr_of(level_medusa2()) + 4);
    engine::ObjClass* lc = engine::obj_class_of(hd);
    lc->vt->slot_40(lc, hd);
    auto& f2c = *reinterpret_cast<be<u16>*>(o + 0x2c);
    if (!(u16(f2c) & 0x4000)) {
        f2c = u16(0x4000);
        *reinterpret_cast<bfn<void(u8*)>*>(o + 0x48) = medusa_hold_release_c9;
        const u32 n = u32(w(g_0058db78, 0x24)) + 1;
        w(g_0058db78, 0x24) = n;
        if (n == 1) medusa_beam_cones2(command_obj(o));
    }
    medusa_head_beam_c11();
    engine::ObjClass* c22 = engine::class_by_type(22);
    c22->vt->slot_44(c22);
}

// @gow2 0011e720
void scr_olympus_bolt_c10(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* c = command_obj(o);
    const f32 which = f(p8(w(o, 0x6c)), 0x10);
    const u32 lv = hero_item_byte2(0x11);
    u8* t = p8(u32(g_00576790)) + 0xec;
    const u32 tv = w(t, 0);
    const u32 row = (tv ? addr_of(t) + u32(s32(tv) >> 12) : 0u) + lv * 0x28;
    u8* tab = p8(row + 4);
    const u32 v4 = w(tab, 0);
    const u32 list = v4 ? addr_of(tab) + u32(s32(v4) >> 12) : 0u;
    u8* at = p8(list + u32(fctiwz(which)) * 4);
    const u32 v = w(at, 0);
    const u32 ev = v + addr_of(at);
    if (v && ev && c) {
        u8* lvl = reinterpret_cast<u8*>(level_sub_weapon_olympus2());
        arrow_event_fire2(p8(ev), lvl, c, w(p8(w(c, 0x1c0)), 0x48));
    }
    *reinterpret_cast<be<s16>*>(o + 0x2a) = s16(-1);
}

}
