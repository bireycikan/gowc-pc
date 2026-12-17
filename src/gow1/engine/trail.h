#pragma once
#include "gowc/types.h"
#include "gowc/game.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/object.h"
#include "gow1/particle/emitter_motion.h"

namespace gowc::render {
struct VuBatch;
}

namespace gowc::engine {

struct C30ObjVt;

struct TrailDef {
    ObjDef def;            // 0x00
    be<u32> src_04;        // 0x10
    be<f32> life;          // 0x14
    be<s32> points;        // 0x18
    be<u32> flags;         // 0x1c
    bep<be<f32>> shape;    // 0x20
    Mat4 local;            // 0x24
};
GOWC_SIZE(TrailDef, 0x64);

struct TrailRing {
    bep<be<f32>> sets[3];  // 0x00
    bep<be<f32>> quad;     // 0x0c
    bep<be<f32>> lin;      // 0x10
    be<s32> count;         // 0x14
    be<u32> empty;         // 0x18
};
GOWC_SIZE(TrailRing, 0x1c);

struct TrailBatchDef {
    ObjDef def;            // 0x00
    be<u32> head_field;    // 0x10
    HeapArray class8;      // 0x14
    be<u32> _2c;           // 0x2c
    be<s32> block_qwords;  // 0x30
    be<s32> records;       // 0x34
};
GOWC_SIZE(TrailBatchDef, 0x38);

struct Trail {
    bep<const C30ObjVt> vt;         // 0x000
    u8 _04[4];
    Node node;                      // 0x008
#if GOWC_GAME == 1
    be<u32> list;                   // 0x078
    be<u32> src_04;                 // 0x07c
#endif
    particle::EmitterMotion motion; // 0x080
    TrailRing ring;                 // 0x114
    be<s32> row_qwords;             // 0x130
    be<s32> records;                // 0x134
    be<s32> rows;                   // 0x138
    be<s32> per_record;             // 0x13c
    be<s32> slot;                   // 0x140
    be<f32> clock;                  // 0x144
    be<u32> flags;                  // 0x148
#if GOWC_GAME == 1
    u8 emitting;                    // 0x14c
    u8 joined;                      // 0x14d
    u8 _14e[2];
#else
    be<u32> emitting;
    be<u32> joined;
#endif
    be<f32> color[4];               // 0x150
#if GOWC_GAME == 2
    be<u32> _15c;
#endif
    be<s32> head[2];                // 0x160
    be<s32> tail[2];                // 0x168
#if GOWC_GAME == 2
    be<s32> _170;
#endif
    bep<be<f32>> ages;              // 0x170
    bep<render::VuBatch> batch;     // 0x174
#if GOWC_GAME == 2
    u8 _17c[4];
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Trail, node, 0x8);
GOWC_OFFSET(Trail, motion, GOWC_PICK(0x80, 0x78));
GOWC_OFFSET(Trail, ring, GOWC_PICK(0x114, 0x10c));
GOWC_OFFSET(Trail, row_qwords, GOWC_PICK(0x130, 0x128));
GOWC_OFFSET(Trail, records, GOWC_PICK(0x134, 0x12c));
GOWC_OFFSET(Trail, rows, GOWC_PICK(0x138, 0x130));
GOWC_OFFSET(Trail, per_record, GOWC_PICK(0x13c, 0x134));
GOWC_OFFSET(Trail, slot, GOWC_PICK(0x140, 0x138));
GOWC_OFFSET(Trail, clock, GOWC_PICK(0x144, 0x13c));
GOWC_OFFSET(Trail, flags, GOWC_PICK(0x148, 0x140));
GOWC_OFFSET(Trail, emitting, GOWC_PICK(0x14c, 0x144));
GOWC_OFFSET(Trail, joined, GOWC_PICK(0x14d, 0x148));
GOWC_OFFSET(Trail, color, GOWC_PICK(0x150, 0x14c));
GOWC_OFFSET(Trail, head, 0x160);
GOWC_OFFSET(Trail, tail, 0x168);
GOWC_OFFSET(Trail, ages, GOWC_PICK(0x170, 0x174));
GOWC_OFFSET(Trail, batch, GOWC_PICK(0x174, 0x178));
#pragma clang diagnostic pop
GOWC_SIZE(Trail, GOWC_PICK(0x178, 0x180));

void trail_ring_clear(TrailRing* r);               // 0x14ba44
void trail_ring_free(TrailRing* r);                // 0x14bab0
void trail_ring_init(TrailRing* r, s32 count);     // 0x14bbe8
void trail_ring_latest(const TrailRing* r, be<f32>* out);       // 0x14bd40
void trail_ring_push(TrailRing* r, const be<f32>* pts);         // 0x14bd98
void trail_ring_eval(f32 u, const TrailRing* r, be<f32>* out);  // 0x14be8c
void trail_ring_fit(TrailRing* r);                              // 0x14cd38
void trail_construct(Trail* t, const TrailDef* def);   // 0x14a160
void trail_reset(Trail* t);                        // 0x149808
void trail_on_activate(u8* o);                     // 0x149d44
void trail_on_deactivate(u8* o);                   // 0x14a0e8
void trail_dtor(u8* o);                            // 0x14af78
void trail_destroy(u8* o);                         // 0x14a860
void trail_set_color(Trail* t, f32 r, f32 g, f32 b, f32 a);   // 0x149768
void trail_clear_row(Trail* t, s32 row);           // 0x14b350
bool trail_sync_slot(Trail* t, s32 kind);          // 0x14b0d8
void trail_emit(Trail* t, const Mat4* m, f32 time);   // 0x14b408
void trail_frame(Trail* t);                        // 0x381f5c
void* trail_alloc(void* factory, const ObjDef* def);   // 0x3a20f4

}
