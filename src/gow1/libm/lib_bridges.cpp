#include "gow1/libm/libm.h"
#include "gowc/types.h"
#include "sdk/ps3std/exception.h"
#include "gow1/assets/std_error.h"
#include "gow1/component/type_reader.h"
#include "gow1/assets/asset_handle.h"

namespace gowc::snd::stream {
s32 shutdown();   // 0x3f2008
}

using namespace gowc;

extern "C" {
[[gnu::weak]] void fn_0033972c(const void*) {
    ps3std::xlen();
}
}
