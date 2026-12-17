#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct C4Node;
struct C4NodeRing;

struct C4Obj : Obj {
    bep<C4Node> node;                 // 0x20
    bep<C4NodeRing> children;         // 0x24
    be<u16> delay_reset;              // 0x28
    be<s16> delay;                    // 0x2a
    bfn<void(C4Obj*)> run;            // 0x2c
    bfn<void(C4Obj*)> release;        // 0x30
    bep<void> enter;                  // 0x34
    be<u32> _38;                      // 0x38
    bfn<void(C4Obj*)> reset;          // 0x3c
    bep<void> script;                 // 0x40
    be<u16> flags;                    // 0x44
    be<u16> _46;
    be<u32> enabled;                  // 0x48
    bep<void> type_state;             // 0x4c
    bep<u8> data;                     // 0x50
    be<u32> data_size;                // 0x54
    be<u32> data_offset;              // 0x58
    u8 _5c[0x14];
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C4Obj, run, 0x2c);
GOWC_OFFSET(C4Obj, type_state, 0x4c);
GOWC_OFFSET(C4Obj, data_offset, 0x58);
#pragma clang diagnostic pop
GOWC_SIZE(C4Obj, 0x70);

}
