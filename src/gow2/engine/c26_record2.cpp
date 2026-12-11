#include <cstring>
#include <utility>

#include "shared/engine/sound_ref.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "sdk/libc/libc.h"

namespace gowc::engine {

namespace {

void swap16(u8* p) { std::swap(p[0], p[1]); }
void swap32(u8* p) {
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}
void swap32s(u8* p, u32 n) {
    for (u32 i = 0; i < n; ++i) swap32(p + i * 4);
}

}

struct C26RecordObj2 {
    ObjDef def;            // 0x00
    be<u32> named[4];      // 0x10
    be<f32> a[4];          // 0x20
    be<f32> b[4];          // 0x30
    be<u32> _40;           // 0x40
    u8 _44, _45;           // 0x44
    be<u16> _46;           // 0x46
    be<u32> _48;           // 0x48
    be<u32> _4c;           // 0x4c
    bep<CameraCurve> curve;   // 0x50
    be<u32> rse_hash;      // 0x54
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C26RecordObj2, named, 0x10);
GOWC_OFFSET(C26RecordObj2, curve, 0x50);
#pragma clang diagnostic pop
GOWC_SIZE(C26RecordObj2, 0x58);

// @gow2 002a656c
void c24_named_init_id2(SoundRef* o, u32 type) {
    o->handle = 0;
    o->id = (type << 16) | 0x15;
}

// @gow2 002a659c @gow2 002a65e4
void c24_hashed_construct2(SoundRef* o, u32 hash) {
    c24_named_init_id2(o, 2);
    o->hash = hash;
    o->target = nullptr;
}

// @gow2 002a73c4 @gow2 002a79f0
void c24_named_construct2(SoundRef* o, const char* name) {
    c24_named_init_id2(o, 2);
    o->target = nullptr;
    o->hash = name_hash(name, 0);
}

// @gow2 002a4e60 @gow2 002a434c
// @lib gow2 00372ad8 strcpy
// @lib gow2 00372eec strncpy
// @lib gow2 00373190 stricmp
void c26_obj_construct2(C26RecordObj2* o, u8* p, u8* rec) {
    objdef_init_from(&o->def, reinterpret_cast<const ObjDefSrc*>(p), 0);
    if (!rec) {
        o->rse_hash = 0;
    } else {
        char buf[0x18];
        std::strcpy(buf, reinterpret_cast<char*>(rec + 8));
        buf[0] = 'R';
        buf[1] = 'S';
        buf[2] = 'E';
        buf[3] = '_';
        o->rse_hash = name_hash(buf, 0);
    }
    for (u32 i = 0; i < 4; ++i) o->a[i] = f32(*reinterpret_cast<be<f32>*>(p + 0xb0 + i * 4));
    for (u32 i = 0; i < 4; ++i) o->b[i] = f32(*reinterpret_cast<be<f32>*>(p + 0xc0 + i * 4));
    o->_40 = *reinterpret_cast<be<u32>*>(p + 0xd0);
    o->_44 = p[0xd4];
    o->_45 = p[0xd5];
    o->_46 = *reinterpret_cast<be<u16>*>(p + 0xd6);
    o->_48 = *reinterpret_cast<be<u32>*>(p + 0xd8);
    o->_4c = *reinterpret_cast<be<u32>*>(p + 0xdc);
    for (u32 i = 0; i < 4; ++i) {
        const char* n = reinterpret_cast<char*>(p + 0x50 + i * 0x18);
        if (n[0] == 0 || sdk::stricmp(n, "None") == 0) {
            o->named[i] = 0;
            continue;
        }
        void* found = find_named(n);
        o->named[i] = addr_of(found);
        if (found) continue;
        char buf[0x18];
        std::strncpy(buf, n, 0x18);
        auto* s = static_cast<SoundRef*>(mem::alloc(sizeof(SoundRef)));
        c24_named_construct2(s, buf);
        o->named[i] = addr_of(s);
        frame_register(current_frame(), n, addr_of(s));
        sound_ref_resolve(s);
    }
    const char* curve = reinterpret_cast<char*>(p + 0xe0);
    o->curve = curve[0] ? camera_curve_find(curve) : nullptr;
}

// @gow2 002a70cc
ObjHdr* c26_record_load2(ObjClass*, void* rec, void* payload) {
    auto* p = static_cast<u8*>(payload);
    swap32(p);
    swap32(p);
    swap32(p + 4);
    swap16(p + 8);
    swap16(p + 0xa);
    swap32(p + 0xc);
    swap32s(p + 0x10, 16);
    swap32s(p + 0xb0, 4);
    swap32s(p + 0xc0, 4);
    swap32(p + 0xd0);
    swap16(p + 0xd6);
    swap32(p + 0xd8);
    swap32(p + 0xdc);
    auto* o = static_cast<C26RecordObj2*>(mem::heap_alloc(mem::heap_current(), sizeof(C26RecordObj2), 0x10));
    c26_obj_construct2(o, p, static_cast<u8*>(rec));
    return reinterpret_cast<ObjHdr*>(o);
}

}
