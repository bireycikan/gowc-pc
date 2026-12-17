#pragma once
#include "gowc/game.h"
#include "gowc/types.h"

namespace gowc::engine {
struct ObjHdr;
}
namespace gowc::mem {
struct Pool;
}

namespace gowc::render {

struct MaterialRefLink {
    bep<MaterialRefLink> next;   // 0x00
    bep<MaterialRefLink> prev;   // 0x04
    bep<void> object;            // 0x08
};
GOWC_SIZE(MaterialRefLink, 0x0c);

struct MaterialLayerDef {
    be<u64> flags;          // 0x00
    be<u64> flags2;         // 0x08
    char texture[0x18];     // 0x10
    be<f32> color[4];       // 0x28
    be<f32> alpha;          // 0x38
    be<u32> _3c;            // 0x3c
};
GOWC_SIZE(MaterialLayerDef, 0x40);

struct MaterialDef {
    be<u32> id;                     // 0x00
    bep<MaterialRefLink> refs;      // 0x04
    be<f32> color[4];               // 0x08
    be<f32> _18[4];                 // 0x18
    be<f32> alpha;                  // 0x28
    be<f32> _2c;                    // 0x2c
    be<u32> _30;                    // 0x30
    be<s32> layer_count;            // 0x34
    MaterialLayerDef layers[1];     // 0x38
};
GOWC_OFFSET(MaterialDef, layers, 0x38);

enum : u32 {
    kLayer02 = 0x0002,
    kLayer04 = 0x0004,
    kLayerNamedTexture = 0x0080,
    kLayer2000 = 0x2000,
    kLayer4000 = 0x4000,
};

struct LayerParams {
    be<f32> color[4];       // 0x00
    be<f32> _10[4];         // 0x10
    be<f32> _20;            // 0x20
    u8 _24[8];              // 0x24
    be<f32> alpha;          // 0x2c
    be<u32> flags;          // 0x30
};
GOWC_SIZE(LayerParams, 0x34);

struct MaterialLayer {
    be<u64> flags;          // 0x00
    be<u64> flags2;         // 0x08
    bep<LayerParams> params;   // 0x10
    be<f32> color[4];       // 0x14
    be<f32> alpha;          // 0x24
    be<u32> _28;            // 0x28
    be<f32> _2c;            // 0x2c
    be<f32> _30;            // 0x30
#if GOWC_GAME == 2
    be<u32> _34;            // 0x34
    be<u32> _38;            // 0x38
    be<u32> _54;            // 0x3c
    be<u32> params_flags;   // 0x40
    be<u32> texture;        // 0x44
    u8 _48[8];
#else
    be<u32> params_flags;   // 0x34
    be<u32> texture;        // 0x38
    u8 _3c[4];
    be<u64> flags2_copy;    // 0x40
    be<u32> _48;            // 0x48
    be<u32> _4c;            // 0x4c
    be<u32> _50;            // 0x50
    be<u32> _54;            // 0x54
    be<u32> gs[4];          // 0x58
    u8 _68[0x20];           // 0x68
    be<s32> _88[4];         // 0x88
    be<u32> _98[4];         // 0x98
    be<s32> _a8[2];         // 0xa8
#endif
};
GOWC_SIZE(MaterialLayer, GOWC_PICK(0xb0, 0x50));
GOWC_OFFSET(MaterialLayer, texture, GOWC_PICK(0x38, 0x44));

enum : u16 { kMaterialBlended = 0x8000 };

struct Material {
    be<u32> id;             // 0x00
    be<u16> state;          // 0x04
    u8 _06[2];
    be<u32> _08;            // 0x08
    be<u32> _0c;            // 0x0c
    be<f32> color[4];       // 0x10
    be<f32> _20[4];         // 0x20
    be<f32> alpha;          // 0x30
    be<f32> alpha2;         // 0x34
    be<f32> _38;            // 0x38
    be<u16> flags;          // 0x3c
    be<u16> _3e;            // 0x3e
#if GOWC_GAME == 2
    s8 layer_count;         // 0x40
    u8 _43;                 // 0x41
    u8 color_animated;      // 0x42
    u8 _43b;
    be<u32> special;        // 0x44
    be<u32> _48;            // 0x48
    bep<engine::ObjHdr> linked;    // 0x4c
    bep<engine::ObjHdr> ref3;      // 0x50
    bep<MaterialLayer> layers[1];  // 0x54
#else
    be<s16> layer_count;    // 0x40
    u8 ref4_count;          // 0x42
    u8 _43;                 // 0x43
    bep<engine::ObjHdr> linked;    // 0x44
    bep<engine::ObjHdr> ref3;      // 0x48
    be<u32> _4c;            // 0x4c
    be<u32> _50;            // 0x50
    bep<engine::ObjHdr> ref4[2];   // 0x54
    be<u32> _5c;            // 0x5c
    be<u32> special;        // 0x60
    bep<MaterialLayer> layers[1];  // 0x64
#endif
};
GOWC_OFFSET(Material, layers, GOWC_PICK(0x64, 0x54));
GOWC_OFFSET(Material, linked, GOWC_PICK(0x44, 0x4c));

void swap_words4(void* p);                                          // 0x1e8c1c
void swap_u16x2(void* p);                                           // 0x1e826c
void packed_record_swap(u8* r);                                     // 0x1e6d68
void packed_record_set_swap(u8* set);                               // 0x1e7094
void swap_rec18(void* p);                                           // 0x1e82a0
void swap_rec18_tail(void* p);                                      // 0x1e83f4
void swap_rec4c(void* p);                                           // 0x1d3790
void reloc_blob_swap(void* blob);                                   // 0x1e844c
void reloc_blob_swap_after_hdr(void* p);                            // 0x1e8b98
void record_size_14(be<u32>* out);                                  // 0x1e8260
void swap_rec_u16x2_u32x2(void* p);                                 // 0x1e8ba4
void material_layer_def_swap(MaterialLayerDef* d);                  // 0x1e43f8
void material_def_swap(MaterialDef* d);                             // 0x1e4590
void layer_params_make(const Material* m, LayerParams* p, const MaterialLayer* l, u64 flags, u64 flags2,
                       const f32 tint[4]);                          // 0x1e2068
void material_layer_construct(MaterialLayer* l, const Material* m, const MaterialLayerDef* d);   // 0x1e3138
void material_construct(Material* m, MaterialDef* d, const char* name, be<u16>* layer_base,
                        mem::Pool* layer_pool);                          // 0x1e3780
void material_bind_linked(Material* m);                                  // 0x1e3b84
void* dlist_find(void* head, const void* value);                         // 0x1e17a8
void material_instance_fill(void* buf, void* obj, u32 n);                // 0x1e18fc
void material_instance_release(void* buf, void* obj);                  // 0x1e1800

struct ClonePair {
    be<u32> from;   // 0x00
    be<u32> to;     // 0x04
};
struct CloneMap {
    be<u32> flags;              // 0x000
    be<u32> _04;                // 0x004
    be<u32> texture_count;      // 0x008
    u8 _0c[0x200];              // 0x00c
    ClonePair textures[1];      // 0x20c
};
GOWC_OFFSET(CloneMap, textures, 0x20c);

void material_layer_copy(MaterialLayer* d, const MaterialLayer* s, CloneMap* map);   // 0x1e22b8
u32 texture_clone(void* level, u32 texture, CloneMap* map);   // 0x1e729c
void material_alloc_layer_buffers(engine::ObjHdr* o, u32 k, MaterialLayer* l);   // 0x1e2b84
void material_gs_state(u32 ctx, u32 r, u32 g, u32 b, u32 a, u64 flags);           // 0x1e2730
void material_clone(Material* d, const Material* s, u8* server, CloneMap* map);   // 0x1e2cc0

}
