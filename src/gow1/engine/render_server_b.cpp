#include "gow1/engine/pooled_server.h"
#include "gow1/mem/heap.h"
#include "gow1/render/gs_texture.h"

namespace gowc::render { void gs_texture_make_psmt8h(GsTexture* t); }   // 0x1df86c

namespace gowc::engine {

// @gow1 0038a398 @gow2 00422958
void render_server_dtor(ObjClass* c) { pooled_server_release_nodes(static_cast<PooledServer*>(c)); }

// @gow1 0038a438 @gow2 004229f8
void render_server_destroy_self(ObjClass* c) {
    pooled_server_release_nodes(static_cast<PooledServer*>(c));
    mem::free_checked(c);
}

// @gow1 0038a1a0
void texture_chain_make_psmt8h(u8* layer) {
    do {
        render::gs_texture_make_psmt8h(ptr<render::GsTexture>(u32(*reinterpret_cast<be<u32>*>(layer + 0x10))));
        if (const u32 t = *reinterpret_cast<be<u32>*>(layer + 0x14)) render::gs_texture_make_psmt8h(ptr<render::GsTexture>(t));
        layer = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(layer + 0x18)));
    } while (layer);
}

// @gow1 001874cc
void model_textures_make_psmt8h(u8* obj) {
    const s32 n = s32(u32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(obj + 0xd0))) + 4)));
    for (s32 i = 0; i < n; ++i) {
        u8* list = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(obj + 0xd0)));
        u8* model = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(list + 8))) + 4 * i)));
        const s32 parts = s16(u16(*reinterpret_cast<be<u16>*>(model + 0x40)));
        for (s32 j = 0; j < parts; ++j) {
            u8* part = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(model + 0x64 + 4 * j)));
            u8* mat = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(part + 0x38)));
            if (!mat) continue;
            render::gs_texture_make_psmt8h(ptr<render::GsTexture>(u32(*reinterpret_cast<be<u32>*>(mat + 0x10))));
            if (const u32 t = *reinterpret_cast<be<u32>*>(mat + 0x14)) render::gs_texture_make_psmt8h(ptr<render::GsTexture>(t));
            if (u8* next = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(mat + 0x18)))) texture_chain_make_psmt8h(next);
        }
    }
}

}
