#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/engine/heap_array.h"

namespace gowc::render {
struct VuBatch;
struct VuBatchInfo;
}

namespace gowc::engine {

struct ModelObj;

struct StencilVolume : WorldNode {
    be<f32> color[4];                   // 0xb0
    be<u64> bits_c0;                    // 0xc0
    be<u64> bits_c8;                    // 0xc8
    bep<void> class8;                   // 0xd0
    be<u32> sounds;                     // 0xd4
    be<u32> mask;                       // 0xd8
    be<f32> base[4];                    // 0xdc
    be<f32> sphere[4];                  // 0xec
    be<f32> far[4];                     // 0xfc
    bep<render::VuBatch> batch;         // 0x10c
    bep<render::VuBatchInfo> info;      // 0x110
    be<s32> per_batch;                  // 0x114
    be<s32> batches;                    // 0x118
    be<u32> rec_qword;                  // 0x11c
    be<s32> rec;                        // 0x120
    be<u32> _124;                       // 0x124
    be<f32> fade;                       // 0x128
    be<u32> lit;                        // 0x12c
    be<f32> _130;                       // 0x130
    bep<ModelObj> model;                // 0x134
    be<u32> _138;                       // 0x138
    be<u32> mode;                       // 0x13c
    be<f32> _140;                       // 0x140
    be<f32> _144;                       // 0x144
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(StencilVolume, base, 0xdc);
GOWC_OFFSET(StencilVolume, batch, 0x10c);
GOWC_OFFSET(StencilVolume, _144, 0x144);
#pragma clang diagnostic pop
GOWC_SIZE(StencilVolume, 0x148);

struct StencilBatchDef {
    ObjDef def;              // 0x00
    be<u32> head_field;      // 0x10
    HeapArray class8;        // 0x14
    be<u32> _2c;             // 0x2c
    be<s32> block_qwords;    // 0x30
    be<s32> records;         // 0x34
};
GOWC_SIZE(StencilBatchDef, 0x38);

void stencil_volume_counts(const u8* def, be<s32>* first, be<s32>* second);
render::VuBatch* stencil_volume_batch(StencilVolume* v, s32 per_batch, s32 batches);
void stencil_volume_construct(StencilVolume* v, const ObjDef* def);
void stencil_volume_destruct(StencilVolume* v);
f32 stencil_volume_far(const StencilVolume* v);
void stencil_volume_base(be<f32>* out, const StencilVolume* v);
void stencil_volume_frame(StencilVolume* v);
void c27_frame_begin(ObjClass* c);
void c27_update_all(ObjClass* c);

ObjHdr* c27_record_load(ObjClass* c, void* record, void* payload);
ObjHdr* c27_alloc(ObjClass* c, const ObjDef* def);
void c27_free(ObjClass* c, ObjHdr* o);
void c27_destroy(ObjClass* c, ObjHdr* o);
bool c27_can_deactivate(ObjClass* c, ObjHdr* o);
bool c27_can_activate(ObjClass* c, ObjHdr* o);

ObjHdr* c1c_alloc(ObjClass* c, const ObjDef* def);
void c1c_free(ObjClass* c, ObjHdr* o);

}
