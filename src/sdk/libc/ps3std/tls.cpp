#include "sdk/libc/ps3std/tls.h"

#include <cstring>

#include "sdk/libc/libc.h"

namespace gowc::ps3std {

namespace {

const char kStrtokEmpty[] = "";

struct TlsOwner {
    u8* block = nullptr;
    ~TlsOwner() {
        if (block) sdk::free(block);
    }
};
thread_local TlsOwner t_tls;

}

u8* tls_block() {
    TlsOwner& o = t_tls;
    if (!o.block) {
        auto* b = static_cast<u8*>(sdk::malloc(kTlsSize));
        std::memset(b, 0, kTlsSize);
        *reinterpret_cast<be<u32>*>(b + 0) = 1u;
        *reinterpret_cast<be<u32>*>(b + kTlsStrtok) = addr_of(kStrtokEmpty);
        o.block = b;
    }
    return o.block;
}

}
