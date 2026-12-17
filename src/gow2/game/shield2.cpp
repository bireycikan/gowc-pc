#include <initializer_list>

#include "gow1/engine/object.h"
#include "gowc/types.h"

extern "C" {
extern gowc::u8 g_0058dd34[];
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::engine {
struct Instance;
void instance_def_release2(Instance* in);   // 0x24ea98
}

namespace gowc::game {

namespace {
be<u32>& w(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* handle_actor(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* r = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 0xc);
    if (u32(w(r, 0)) != h) return nullptr;
    return p8(w(r, 8));
}
}

// @gow2 00135c3c
void shield_piece_unhook2(u8* x) {
    u8* a = handle_actor(w(x, 0x50));
    if (a && u32(w(a, 0x1c8)) == addr_of(x)) w(a, 0x1c8) = 0u;
}

// @gow2 00135e0c
void shield_piece_release2(u8* x) {
    if (u32(w(x, 4)) & 0x8000) return;
    if (!w(x, 0x70)) return;
    shield_piece_unhook2(x);
    if (u8* a = handle_actor(w(x, 0x50))) {
        if (const u32 o = w(a, 0x1c8)) {
            if (engine::vcall<u32>(p8(o), 0) == 0) w(a, 0x1c8) = 0u;
        }
    }
    engine::instance_def_release2(ptr<engine::Instance>(u32(w(x, 0x70))));
    w(x, 4) = (u32(w(x, 4)) & ~0x2000u) | 0x8000u;
}

// @gow2 0013601c
void shield_empty2(u8* s) {
    if (u8* a = handle_actor(w(s, 0x1220))) {
        w(a, 0x1c8) = 0u;
        if (*ptr<be<u16>>(u32(w(s, 0x1278))) & 0x4000) {
            if (u8* b = handle_actor(w(a, 0x1b8))) w(b, 0x1c8) = 0u;
        }
    }
    for (const u32 off : {0x1270u, 0x1274u}) {
        while (const u32 x = w(s, off)) {
            shield_piece_release2(p8(x));
            if (u32(w(s, off)) == x) {
                w(s, off) = u32(w(p8(x), 0x68));
                continue;
            }
            for (u32 k = w(s, off); k; k = w(p8(k), 0x68)) {
                if (u32(w(p8(k), 0x68)) == x) {
                    w(p8(k), 0x68) = u32(w(p8(x), 0x68));
                    break;
                }
            }
        }
    }
    w(s, 0x1220) = 0u;
    w(s, 0x1224) = 0xffffffffu;
}

// @gow2 001361fc
void shields_level_gone2(engine::ObjClass* level) {
    u8* head = g_0058dd34;
    for (u32 n = w(head, 0); n != addr_of(head);) {
        u8* s = p8(w(p8(n), 8));
        n = w(p8(n), 0);
        if (u32(w(s, 0x1298)) != addr_of(level)) continue;
        shield_empty2(s);
        engine::vcall<void>(s, 6);
    }
}

}
