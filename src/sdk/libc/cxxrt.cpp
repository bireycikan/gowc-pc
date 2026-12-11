#include "sdk/libc/cxxrt.h"

#include "gowc/arena.h"

namespace gowc::sdk {

// @lib gow1 00342a24 _GLOBAL__I @lib gow2 003917dc _GLOBAL__I
// @lib gow1 00342950 __static_initialization_and_destruction @lib gow2 00391708 __static_initialization_and_destruction
// @lib gow1 00340ea4 _GLOBAL__I @lib gow2 0038fc5c _GLOBAL__I
// @lib gow1 00340d50 __static_initialization_and_destruction @lib gow2 0038fb08 __static_initialization_and_destruction
// @lib gow1 0033d3b0 _GLOBAL__I @lib gow2 0038c168 _GLOBAL__I
// @lib gow1 0033d2fc __static_initialization_and_destruction @lib gow2 0038c0b4 __static_initialization_and_destruction
// @lib gow1 0033c02c _GLOBAL__I @lib gow2 0038ade4 _GLOBAL__I
// @lib gow1 0033bea0 __static_initialization_and_destruction @lib gow2 0038ac58 __static_initialization_and_destruction
// @lib gow1 0033be90 _GLOBAL__I @lib gow2 0038ac48 _GLOBAL__I
// @lib gow1 0033b760 __static_initialization_and_destruction @lib gow2 0038a518 __static_initialization_and_destruction
// @lib gow1 0033971c _GLOBAL__I
// @lib gow1 00339718 __static_initialization_and_destruction @lib gow2 003884d0 __static_initialization_and_destruction
// @lib gow1 003372b0 _GLOBAL__I @lib gow2 00386068 _GLOBAL__I
// @lib gow1 003371ac __static_initialization_and_destruction @lib gow2 00385f64 __static_initialization_and_destruction
// @lib gow1 0033704c _GLOBAL__I @lib gow2 00385e04 _GLOBAL__I
// @lib gow1 00336910 __static_initialization_and_destruction @lib gow2 003856c8 __static_initialization_and_destruction
// @lib gow1 0033563c __static_initialization_and_destruction @lib gow2 003843f4 __static_initialization_and_destruction
void cxx_runtime_static_init() {}

namespace {
[[maybe_unused]] int g_ios_init_count = 0;
[[maybe_unused]] int g_winit_count = 0;
}

// @lib gow1 003361e8 std @lib gow2 00384fa0 std
void ios_base_init_construct(u8* obj) {
    (void)obj;
    ++g_ios_init_count;
}

// @lib gow1 00335d98 std @lib gow2 00384b50 std
void ios_base_init_destruct(u8* obj) {
    (void)obj;
    --g_ios_init_count;
}

// @lib gow1 0033a5a4 std @lib gow2 0038935c std
void winit_construct(u8* obj) {
    (void)obj;
    ++g_winit_count;
}

// @lib gow1 0033abd0 std @lib gow2 00389988 std
void winit_destruct(u8* obj) {
    (void)obj;
    --g_winit_count;
}

// @lib gow1 00341a70 __cxa_pure_virtual @lib gow2 00390828 __cxa_pure_virtual
void pure_virtual_called() { fatal("pure virtual function called"); }

}
