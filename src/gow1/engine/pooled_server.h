#pragma once
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct PooledServer : ObjClass {
    be<u32> _30;               // 0x30
    be<u32> _34;               // 0x34
    u8 _38[4];
    bep<void> nodes_next;      // 0x3c
    bep<void> nodes_prev;      // 0x40
    u8 _44[4];
    bep<mem::Pool> pool;       // 0x48
};
GOWC_SIZE(PooledServer, 0x4c);

void pooled_server_init(PooledServer* s, const ObjDef* def, const ObjClassVt* vt, u32 elem, u32 align = 8,
                        u16 grow = 0x20);
void pooled_server_release(PooledServer* s);
void pooled_server_release_nodes(PooledServer* s);

void c12_texture_clone(u8* d, u32 source, u8* map);   // 0x1a0cb0

}
