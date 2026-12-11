#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::game {

// @gow2 0012d900
void scr_switch_nav_banks2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    const u32 h = u32(*reinterpret_cast<be<u32>*>(o + 0x64));
    if (!(h & 0xe0000000u)) {
        u8* e = ptr<u8>(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
        if (u32(*reinterpret_cast<be<u32>*>(e)) == h) {
            const f32 bank = *ptr<be<f32>>(u32(*reinterpret_cast<be<u32>*>(o + 0x6c)) + 0x10);
            if (u8* c = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(e + 8)))) {
                if (u8* nav = engine::vcall<u8*>(c, 13)) {
                    nav[0xe6] = 0xff;
                    nav[0xe6] = u8(nav[0xe6] + 1);
                    nav[0xe2 + s8(nav[0xe6])] = u8(s32(bank));
                }
            }
        }
    }
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}
}
