#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct C30ObjA4 {
    ObjDef def;          // 0x00
    be<u32> src_04;      // 0x10
    char name[0x18];     // 0x14
    char name2[0x18];    // 0x2c
    u8 body[0x58];       // 0x44
    be<f32> _9c;         // 0x9c
    be<f32> _a0;         // 0xa0
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C30ObjA4, src_04, 0x10);
GOWC_OFFSET(C30ObjA4, name, 0x14);
GOWC_OFFSET(C30ObjA4, name2, 0x2c);
GOWC_OFFSET(C30ObjA4, body, 0x44);
GOWC_OFFSET(C30ObjA4, _9c, 0x9c);
#pragma clang diagnostic pop
GOWC_SIZE(C30ObjA4, 0xa4);

void c30_obj_a4_construct(C30ObjA4* o, u8* p);

struct C30Obj34 {
    ObjDef def;          // 0x00
    be<u32> src_04;      // 0x10
    char name[0x18];     // 0x14
    be<u32> flags;       // 0x2c
    bep<void> extra;     // 0x30
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C30Obj34, src_04, 0x10);
GOWC_OFFSET(C30Obj34, name, 0x14);
GOWC_OFFSET(C30Obj34, flags, 0x2c);
GOWC_OFFSET(C30Obj34, extra, 0x30);
#pragma clang diagnostic pop
GOWC_SIZE(C30Obj34, 0x34);

void c30_obj_34_construct(C30Obj34* o, u8* p);

struct C30TypeList {
    bep<void> vt;          // 0x00
    bep<ObjLink> head;     // 0x04
    bep<ObjLink> tail;     // 0x08
};
GOWC_SIZE(C30TypeList, 0xc);

struct C30ListVt {
    void (*slot_00)();
};

C30TypeList* c30_list_alloc(const C30ListVt* vt);
void* c30_list_alloc_7650();
void* c30_list_alloc_7ca8();

void c30_obj90_dtor(u8* p);
void c30_obj90_destroy(u8* p);

}
