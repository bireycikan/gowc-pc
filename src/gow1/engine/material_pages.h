#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gowc/game.h"

namespace gowc::render {
struct Material;
struct CloneMap;
struct View;
}

namespace gowc::engine {

struct PageBand {
    be<u32> w[8];
};
GOWC_SIZE(PageBand, 0x20);

struct MaterialPages {
#if GOWC_GAME == 2
    be<u32> gs_copies[0xe];               // 0x0000
#endif
    bep<render::Material> slots[0x400];   // 0x0000
    PageBand bands[5];                    // 0x1000 / 0x1038
    be<u32> scan_begin;                   // 0x10a0 / 0x10d8
    be<u32> scan_end;                     // 0x10a4 / 0x10dc
    be<u32> dirty;                        // 0x10a8 / 0x10e0
#if GOWC_GAME == 2
    u8 _10e4[0x18];
    be<u32> gs_templates[2];              // 0x10fc
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(MaterialPages, bands, GOWC_PICK(0x1000, 0x1038));
GOWC_OFFSET(MaterialPages, dirty, GOWC_PICK(0x10a8, 0x10e0));
#pragma clang diagnostic pop
GOWC_SIZE(MaterialPages, GOWC_PICK(0x10ac, 0x1104));
extern MaterialPages g_material_pages;

ObjClass* base_level(ObjClass* c);
void material_pages_layout(ObjClass* set);
void c8_set_update_all(ObjClass* set);
void c8_level_update_all(ObjClass* c);
render::View* first_live_view();

struct HeapArray;
struct SkipMap;
void mat_table_cache_init(u8* buf, HeapArray* table, u32 n, render::CloneMap* map, ObjClass* server);
void* mat_table_cache_new(SkipMap* map, const ObjDef* def, HeapArray* table, u32 n, u32 kind, u32 extra);

}
