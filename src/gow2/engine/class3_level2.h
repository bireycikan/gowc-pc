#pragma once
#include "gow1/engine/pooled_server.h"

namespace gowc::engine {

struct Class3Level2 : PooledServer {
    u8 _4c[0xc8];                    // 0x4c
    bep<mem::Pool> objects;          // 0x114
    be<u32> stride;                  // 0x118
    be<u32> n_sized;                 // 0x11c
    be<u32> _120;                    // 0x120
    be<u32> grow;                    // 0x124
    be<u32> align;                   // 0x128
    bep<bep<mem::Pool>> sized;       // 0x12c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Class3Level2, objects, 0x114);
GOWC_OFFSET(Class3Level2, sized, 0x12c);
#pragma clang diagnostic pop
GOWC_SIZE(Class3Level2, 0x130);

void class3_ensure_pools2(Class3Level2* l);                          // 0x227f2c
ObjHdr* class3_obj_alloc2(ObjClass* c, const ObjDef* def);           // 0x410f4c
u32* class3_sized_info2(void* obj);                                  // 0x20e258
u8* class3_alloc_type2(void* obj, s32 type);                         // 0x20e2d0

struct PoseClipSet2 {
    u16 hash;
    u16 mul;           // 0xce6d
    u16 add;           // 0x58bf
    u16 _06;
    u32 sum;
    u32 ids[100];
    u32 count;
};

}
