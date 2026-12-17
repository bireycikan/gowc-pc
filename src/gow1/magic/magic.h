#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::bep<void> g_0053a6b4;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::magic {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

struct HandleEntry {
    be<u32> handle;                  // 0x00
    bep<engine::Instance> instance;  // 0x04
    bep<void> obj;                   // 0x08
};
GOWC_SIZE(HandleEntry, 0x0c);

inline HandleEntry* handle_entry(u32 h) {
    return ptr<HandleEntry>(addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12);
}
inline void* handle_obj(u32 h) {
    if (h & 0xe0000000) return nullptr;
    HandleEntry* e = handle_entry(h);
    if (u32(e->handle) != h) return nullptr;
    return e->obj.get();
}

inline u8* player() { return ptr<u8>(u32(g_player_obj)); }
inline u8* player_creature() { return ptr<u8>(u32(fld<be<u32>>(player(), 4))); }
inline engine::Instance* instance_of(void* actor) { return fld<bep<engine::Instance>>(actor, 4).get(); }

inline const be<f32>* position(engine::Instance* in) { return &in->local.m[12]; }

inline void set_identity_at(engine::Instance* in, f32 x, f32 y, f32 z, f32 w) {
    be<f32>* m = in->local.m;
    m[0] = 1.0f, m[1] = 0.0f, m[2] = 0.0f, m[3] = 0.0f;
    m[4] = 0.0f, m[5] = 1.0f, m[6] = 0.0f, m[7] = 0.0f;
    m[8] = 0.0f, m[9] = 0.0f, m[10] = 1.0f, m[11] = 0.0f;
    m[12] = x, m[13] = y, m[14] = z, m[15] = w;
}

s32 magic_affordable(void* player, f32 points);   // 0x71e08
s32 magic_ready(void* player, be<u32>* ready);    // 0x71e98

}
