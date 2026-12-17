#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::game {

struct C4HandleParams {
    be<u32> id;            // 0x00
    char name[0x18];       // 0x04
    be<u16> _1c, _1e, _20, _22;
};
GOWC_SIZE(C4HandleParams, 0x24);

struct C4HandleDef2 {
    be<u32> id;            // 0x00
    be<u32> _04;
    char name[0x18];       // 0x08
    be<u16> _20, _22;      // 0x20
    be<u32> _24, _28, _2c;
    bep<void> cb;          // 0x30
    be<u32> _34, _38, _3c;
    be<u16> _40, _42;      // 0x40
    bep<void> buf;         // 0x44
    be<u32> _48, _4c;
};
GOWC_SIZE(C4HandleDef2, 0x50);

void c4_handle_def_init2(C4HandleDef2* d, const C4HandleParams* p, void* cb);   // 0x250e3c
engine::ObjHdr* c4_handle_create2(u16 f1e, void* cb);
engine::ObjHdr* c4_handle_spawn2(u16 f1e, void* cb);

}
