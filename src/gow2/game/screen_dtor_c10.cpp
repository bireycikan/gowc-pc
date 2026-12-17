#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "engine/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00821fc8[2];
extern gowc::u8 g_0058dc30[0xec];
extern gowc::u8 g_0058ba24[0x40];
extern gowc::u8 g_0058b9e4[0x40];
}

namespace gowc::engine {
u32 anim_player_uses_heap2(u8* anim, const u8* level);   // 0x20ef88
}

namespace gowc::game {
void pegasus_wind_off2(u8* s);            // 0x11fcdc
void camera_shake_reset2();               // 0x28da0c
void actor_tree_activate_20_2(u8* a);     // 0x666a8
void anim_ctl_reset2(u8* ac);             // 0xcf5a4
void hero_effect_off2(u8* p);             // 0x8a48c
void hero_effect_on2(u8* p);              // 0x8a444
void ai_actor_base_destruct2(u8* o);      // 0x81f68

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
void identity(u8* m) {
    auto* f = reinterpret_cast<be<f32>*>(m);
    for (u32 k = 0; k < 16; ++k) f[k] = (k % 5 == 0) ? 1.0f : 0.0f;
}
}

// @gow2 00125b9c
// @gow2 0012c6c4
void pegasus_screen_dtor_c10(u8* s) {
    pegasus_wind_off2(s);
    w(g_0058dc30, 4) = 0u;
    camera_shake_reset2();
    identity(g_0058ba24);
    identity(g_0058b9e4);
    w(s, 8) = 0u;
    u8* pl = p8(u32(g_00577968));
    if (u8* c = pl ? p8(w(pl, 4)) : nullptr) {
        bool riding = (u32(w(c, 0x168)) & 0x4000u) != 0;
        if (!riding) {
            u8* ctl = engine::vcall<u8*>(c, 13);
            u8* levels = p8(u32(g_00821fc8[1]));
            u8* lv = engine::vcall<u8*>(levels, 20, u32(w(s, 0x3c)));
            riding = engine::anim_player_uses_heap2(p8(w(ctl, 0x90)), p8(w(lv, 0x88))) != 0;
        }
        if (riding) {
            w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 8u;
            for (u32 k = 0; k < 4; ++k) {
                w(c, 0xe0 + 4 * k) = 0u;
                w(c, 0xf0 + 4 * k) = 0u;
            }
            w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x06000000u;
            actor_tree_activate_20_2(c);
            anim_ctl_reset2(engine::vcall<u8*>(c, 13));
            hero_effect_off2(pl);
            hero_effect_on2(pl);
        }
    }
    if (w(s, 0x5fc)) {
        auto* o = ptr<engine::ObjHdr>(u32(w(s, 0x5fc)));
        if (u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 4)) & 4) {
            engine::ObjClass* m = engine::obj_class_of(o);
            m->vt->deactivate(m, o);
            o = ptr<engine::ObjHdr>(u32(w(s, 0x5fc)));
        }
        engine::ObjClass* m = engine::obj_class_of(o);
        m->vt->destroy(m, o);
        w(s, 0x5fc) = 0u;
    }
    ai_actor_base_destruct2(s);
}

// @gow2 0012c3ac
void pegasus_screen_delete_c13(u8* s) {
    pegasus_screen_dtor_c10(s);
    mem::free(s);
}

// @gow2 003b61e8
void pegasus_screen38_dtor_c13(u8* s) { pegasus_screen_dtor_c10(s - 0x38); }
// @gow2 003b61e0
void pegasus_screen38_delete_c13(u8* s) { pegasus_screen_delete_c13(s - 0x38); }

}
