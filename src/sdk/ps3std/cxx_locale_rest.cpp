#include <cstring>

#include "gowc/types.h"
#include "sdk/ps3std/alloc.h"
#include "sdk/ps3std/exception.h"

namespace gowc::assets {
extern const ps3std::ExceptionVt g_bad_alloc_vt;   // 0x4d7e00
}

namespace gowc::ps3std {

exception g_nomem_a;   // @gow1 00811c88 @gow2 0083b1f8
exception g_nomem_b;   // @gow1 00811c8c

// @lib gow1 00338db4 std @lib gow2 00387b6c std
// @lib gow1 0033c03c std @lib gow2 0038adf4 std
void named_locale_builders_replaced() {}

// @gow1 0033d3c0 @gow2 0038c178
void static_nomem_a_destruct() {
    g_nomem_a.vt = &assets::g_bad_alloc_vt;
    exception_destruct(&g_nomem_a);
}

// @gow1 0033d3f4 @gow2 0038c1ac
void static_nomem_b_destruct() {
    g_nomem_b.vt = &assets::g_bad_alloc_vt;
    exception_destruct(&g_nomem_b);
}

// @lib gow1 0033d424 std @lib gow2 0038c1dc std
// @lib gow1 0033d828 std @lib gow2 0038c5e0 std
// @lib gow1 0033da44 std @lib gow2 0038c7fc std
// @lib gow1 0033dc94 std @lib gow2 0038ca4c std
// @lib gow1 0033e0c4 std @lib gow2 0038ce7c std
// @lib gow1 0033e2e0 std @lib gow2 0038d098 std
// @lib gow1 0033ec18 std @lib gow2 0038d9d0 std
// @lib gow1 0033ee54 std @lib gow2 0038dc0c std
// @lib gow1 0033f114 std @lib gow2 0038decc std
// @lib gow1 0033f350 std @lib gow2 0038e108 std
// @lib gow1 0033fa00 std @lib gow2 0038e7b8 std
// @lib gow1 00340088 std @lib gow2 0038ee40 std
// @lib gow1 00340418 std
// @lib gow1 003405bc std @lib gow2 0038f374 std
// @lib gow1 00340ae8 std @lib gow2 0038f8a0 std
// @lib gow1 00340c1c std @lib gow2 0038f9d4 std
void unreachable_facets_replaced() {}

// @lib gow1 00340eb4 facet @lib gow2 0038fc6c facet

// @lib gow1 00341a84 cxa_allocate @lib gow2 0039083c cxa_allocate
// @lib gow1 00341abc cxa_free @lib gow2 00390874 cxa_free
// @lib gow1 00341b14 cxa_get_globals @lib gow2 003908cc cxa_get_globals
// @lib gow1 00341bf0 cxa_get_globals_fast @lib gow2 003909a8 cxa_get_globals_fast
// @lib gow1 00341df4 cxa_throw @lib gow2 00390bac cxa_throw
// @lib gow1 00341ec0 cxa_rethrow @lib gow2 00390c78 cxa_rethrow
// @lib gow1 00341f70 cxa_begin_catch @lib gow2 00390d28 cxa_begin_catch
// @lib gow1 003420b4 cxa_end_catch @lib gow2 00390e6c cxa_end_catch
// @lib gow1 003420e8 cxa_get_exception_ptr @lib gow2 00390ea0 cxa_get_exception_ptr
// @lib gow1 00342670 gxx_call_terminate @lib gow2 00391428 gxx_call_terminate
// @lib gow1 0034269c gxx_call_unexpected @lib gow2 00391454 gxx_call_unexpected
// @lib gow1 003426c8 gxx_get_terminate @lib gow2 00391480 gxx_get_terminate
// @lib gow1 00342704 gxx_set_terminate @lib gow2 003914bc gxx_set_terminate
// @lib gow1 00342804 gxx_set_unexpected @lib gow2 003915bc gxx_set_unexpected
// @lib gow1 00342a70 __cxa_get_globals_fast @lib gow2 00391828 __cxa_get_globals_fast
// @lib gow1 00342ab8 __cxa_get_globals @lib gow2 00391870 __cxa_get_globals
// @lib gow1 003428d0 eh_globals_entry @lib gow2 00391688 eh_globals_entry
// @lib gow1 003428e0 eh_globals_get @lib gow2 00391698 eh_globals_get
// @lib gow1 00342a14 eh_globals_init_entry @lib gow2 003917cc eh_globals_init_entry
// @lib gow1 00342a34 eh @lib gow2 003917ec eh
void eh_support_replaced() {}
}
