#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct RecordHeader;

struct FlpMovie {
    be<u32> magic;    // 0x00
    be<u16> a, b, c, d;
    be<u32> n0;       // 0x0c
    bep<u8> p0;       // 0x10
    be<u32> n1;       // 0x14
    bep<u8> p1;       // 0x18
    be<u32> n2;       // 0x1c
    bep<u8> p2;       // 0x20
    be<u32> n3;       // 0x24
    bep<u8> p3;       // 0x28
    be<u32> n4;       // 0x2c
    bep<u8> p4;       // 0x30
    be<u32> n5;       // 0x34
    bep<u8> p5;       // 0x38
    be<u32> n6;       // 0x3c
    bep<u8> p6;       // 0x40
    bep<u8> p7;       // 0x44
    be<u16> n8;       // 0x48
    u8 _4a[2];
    bep<u8> p8;       // 0x4c
    be<u16> n9;       // 0x50
    u8 _52[2];
    bep<u8> p9;       // 0x54
    be<u16> n10;      // 0x58
    u8 _5a[2];
    bep<u8> p10;      // 0x5c
};
GOWC_SIZE(FlpMovie, 0x60);

ObjHdr* flp_record_load(ObjClass* c, RecordHeader* rec, u8* payload);   // 0x182530

}
