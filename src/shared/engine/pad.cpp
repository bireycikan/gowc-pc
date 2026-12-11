#include "gow1/core/log.h"
#include "sdk/ps3_api.h"

extern "C" gowc::u8 g_006d074c[0x100];

namespace gowc::engine {

// @gow1 001c0d8c @gow2 002b5750
void pad_init() {
    const s32 r = ::cellPadInit(2);
    if (r != 0) {
        core::log_printf("ERROR: cellPadInit () error %d\n", r);
        return;
    }
    u8* p = g_006d074c;
    *reinterpret_cast<be<u32>*>(p + 0x8c) = 0;
    *reinterpret_cast<be<u32>*>(p + 0x84) = 1;
    *reinterpret_cast<be<u32>*>(p + 8) = 0;
    *reinterpret_cast<be<u32>*>(p + 0x10) = 0;
}

}
