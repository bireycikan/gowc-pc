#include "gow1/assets/std_error.h"

namespace gowc::assets {

// @gow1 002d0e80 @gow2 001eff40
void regex_verify_options(u32 , u32 match_flags) {
    if ((match_flags & 0x80000) && (match_flags & 0x20000))
        throw_logic_error("Usage Error: Can't mix regular expression captures with POSIX matching rules");
}

}
