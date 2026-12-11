#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct Server {
    bep<const ObjClassVt> vt;   // 0x00
    ObjHdr hdr;                 // 0x04
    be<u32> max_active;         // 0x18
    be<u32> _1c;                // 0x1c
    be<s32> _20;                // 0x20
    ObjLink members;            // 0x24
    bep<ObjLink> _2c;           // 0x2c
    be<u32> _30;                // 0x30
};
GOWC_SIZE(Server, 0x34);

extern const ObjClassVt g_server_vt;
ObjHdr* server_alloc(ObjClass*, const ObjDef* def);
ObjHdr* server_alloc_in(Server* s, const ObjDef* def);

}
