#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct SheetFace {
    Vec4 plane;         // 0x00
    Vec4 v[4];          // 0x10
    be<u32> flags;      // 0x50
    be<u32> material;   // 0x54
};
GOWC_SIZE(SheetFace, 0x58);

struct SheetCacheBlock {
    bep<void> owner;        // 0x00
    be<u32> node;           // 0x04
    Vec4 min, max;          // 0x08
    SheetFace faces[16];    // 0x28
};
GOWC_SIZE(SheetCacheBlock, 0x5a8);

constexpr u32 kFaceKindMask = 0xe0000000u;
constexpr u32 kFaceQuad = 0x20000000u;
constexpr u32 kFaceNone = 0x60000000u;
constexpr u32 kFaceZone = 0x08000000u;

extern SheetCacheBlock g_sheet_cache[128];

inline SheetFace& sheet_cached_face(u32 slot, u32 i) { return g_sheet_cache[(slot + (i >> 4)) & 0x7f].faces[i & 15]; }

void sheet_cache_clear();                                 // 0x1a66a4
void sheet_cache_forget(const void* self, const void* owner);   // 0x1a66c8
bool sheet_face_hit(const void* sheet, Vec4 from, Vec4 to, const SheetFace* f, be<f32>* t_out, Vec4* normal,
                    Vec4* point);                         // 0x1a6ea4

}
