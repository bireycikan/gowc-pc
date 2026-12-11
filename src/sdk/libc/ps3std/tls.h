#pragma once

#include "gowc/types.h"

namespace gowc::ps3std {

inline constexpr u32 kTlsSize = 0x1fc;

inline constexpr u32 kTlsStrtok = 0x04;
inline constexpr u32 kTlsCtype = 0x94;
inline constexpr u32 kTlsMbstate = 0xd4;
inline constexpr u32 kTlsWcstate = 0x154;

u8* tls_block();

}
