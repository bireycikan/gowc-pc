#pragma once
#include "gowc/types.h"

namespace gowc::assets {

struct RawStorage {
    bep<u8> last;    // 0x00
    bep<u8> start;   // 0x04
    bep<u8> end;     // 0x08
};
GOWC_SIZE(RawStorage, 0x0c);

void raw_storage_resize(RawStorage* self, u32 n);   // 0x2d1800

}
