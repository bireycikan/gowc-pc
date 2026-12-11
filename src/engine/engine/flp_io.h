#pragma once
#include "gowc/types.h"

namespace gowc::engine::flp {

struct FlpIo {
    bep<void> file;   // 0x00
    bep<u8> cursor;   // 0x04
    bep<u8> base;     // 0x08
    be<u32> load;     // 0x0c
};
GOWC_SIZE(FlpIo, 0x10);

inline u16 ru16(const void* p) { return u16(*static_cast<const be<u16>*>(p)); }
inline u32 ru32(const void* p) { return u32(*static_cast<const be<u32>*>(p)); }
inline void wu16(void* p, u16 v) { *static_cast<be<u16>*>(p) = v; }
inline u8* rp(void* p) { return static_cast<bep<u8>*>(p)->get(); }
inline void wp(void* p, u8* v) { *static_cast<bep<u8>*>(p) = v; }

void xfer(FlpIo* s, void* dest, u32 n);
void io_u32(FlpIo* s, void* p);
void io_u16(FlpIo* s, void* p);
void io_u8(FlpIo* s, void* p);

void load_c914(FlpIo* s, int phase, u8* o);
void load_c3b8(FlpIo* s, int phase, u8* o);
void load_c010(FlpIo* s, int phase, u8* o);
void load_c6a0(FlpIo* s, int phase, u8* o);
void load_c5b8(FlpIo* s, int phase, u8* o);
void load_ca34(FlpIo* s, int phase, u8* o);
void load_be3c(FlpIo* s, int phase, u8* o);
void load_d3cc(FlpIo* s, int phase, u8* o);
void load_d2bc(FlpIo* s, int phase, u8* o);
void load_cb1c(FlpIo* s, int phase, u8* o);

}
