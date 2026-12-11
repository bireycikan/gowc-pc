#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct ObjHdr;

struct C30FactVt {
    ObjHdr* (*load)(void* self, u8* payload);  // 0x00
    void (*alloc)();                           // 0x04
    void (*slot_08)();                         // 0x08
};

extern const C30FactVt g_c30_fact_vt_7388;
extern const C30FactVt g_c30_fact_vt_73b8;
extern const C30FactVt g_c30_fact_vt_73f0;
extern const C30FactVt g_c30_fact_vt_7428;
extern const C30FactVt g_c30_fact_vt_7460;
extern const C30FactVt g_c30_fact_vt_7498;
extern const C30FactVt g_c30_fact_vt_74f0;
extern const C30FactVt g_c30_fact_vt_7528;
extern const C30FactVt g_c30_fact_vt_7560;
extern const C30FactVt g_c30_fact_vt_7598;
extern const C30FactVt g_c30_fact_vt_75d0;
extern const C30FactVt g_c30_fact_vt_75e8;
extern const C30FactVt g_c30_fact_vt_7600;
extern const C30FactVt g_c30_fact_vt_7618;

struct C30ObjVt {
    void (*dtor)(u8* o);          // 0x00
    void (*destroy)(u8* o);       // 0x04
    void (*on_activate)(u8* o);   // 0x08
    void (*slot_0c)(u8* o);       // 0x0c
    void (*reset)(u8* o);         // 0x10
};
extern const C30ObjVt g_c30_obj_base_vt;
void c30_obj_nop(u8* o);
void c30_obj_base_dtor(u8* o);

void trail_def_build(u8* o, const u8* src, s32 n);
void trail_def_init(u8* o, const u8* src, s32 n);

}
