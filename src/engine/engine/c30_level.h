#pragma once
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct C30Level {
    bep<const ObjClassVt> vt;       // 0x00
    ObjHdr hdr;                     // 0x04
    be<u32> max_active;             // 0x18
    be<u32> _1c;                    // 0x1c
    be<s32> _20;                    // 0x20
    be<u32> _24[14];                // 0x24
    bep<mem::Pool> nodes;           // 0x5c
    be<u32> _60;                    // 0x60
    be<u32> refs;                   // 0x64
    be<u32> active_refs;            // 0x68
    bep<LevelObjDef> def;           // 0x6c
    bep<LevelLinkRing> ring_next;   // 0x70
    bep<LevelLinkRing> ring_prev;   // 0x74
    bep<ObjClass> parent;           // 0x78
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C30Level, nodes, 0x5c);
GOWC_OFFSET(C30Level, ring_next, 0x70);
#pragma clang diagnostic pop
GOWC_SIZE(C30Level, 0x7c);

}
