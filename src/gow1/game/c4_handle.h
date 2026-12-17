#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::game {

struct C4HandleDef {
    be<u32> id;            // 0x00
    be<u32> _04;           // 0x04
    be<u16> a;             // 0x08
    be<u16> b;             // 0x0a
    be<u32> xform[4];      // 0x0c
    bep<void> cb;          // 0x1c
    be<u16> d;             // 0x20
    be<u16> c;             // 0x22
    bep<void> buf;         // 0x24
    be<u32> buf_size;      // 0x28
    be<u32> buf_cap;       // 0x2c
};
GOWC_SIZE(C4HandleDef, 0x30);

void c4_handle_def_init(C4HandleDef* d, u16 a, u16 b, u16 c, u16 e, void* cb, const u32* xform, const void* src,
                        u32 src_size, u32 cap);

engine::ObjHdr* c4_handle_spawn(u16 a, void* cb);

}
