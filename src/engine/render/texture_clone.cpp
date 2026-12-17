#include "gow1/engine/object.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/mem/heap.h"
#include "gow1/render/material.h"

namespace gowc::render {

// @gow1 001e729c @gow2 002e029c
u32 texture_clone(void* level, u32 texture, CloneMap* map) {
    auto* server = static_cast<engine::ObjClass*>(level);
    void* t = mem::pool_alloc(*reinterpret_cast<bep<mem::Pool>*>(static_cast<u8*>(level) + 0x48));
    engine::c12_texture_clone(static_cast<u8*>(t), texture, reinterpret_cast<u8*>(map));
    server->vt->activate(server, static_cast<engine::ObjHdr*>(t));
    return addr_of(t);
}

}
