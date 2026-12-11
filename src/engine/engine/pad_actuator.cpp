#include "gow1/engine/rumble.h"

namespace gowc::engine {

// @gow1 001c05c8 @gow2 002b503c
void pad_set_actuator(void* pad, u32 which, u32 value) {
    auto* p = static_cast<u8*>(pad);
    auto& bits = *reinterpret_cast<be<u32>*>(p + 0x28);
    if (which == 0x14) {
        if (value == 0) {
            p[0x24] = 0;
            bits = u32(bits) & ~(1u << which);
            return;
        }
        p[0x24] = 1;
    } else {
        p[0x10 + which] = u8(value);
        if (value == 0) {
            bits = u32(bits) & ~(1u << (which & 31));
            return;
        }
    }
    bits = u32(bits) | (1u << which);
}

}
