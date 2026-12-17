#include <cstring>

#include "gow1/mem/heap.h"
#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

using gowc::xml::StdString;
using gowc::xml::str_assign;
using gowc::xml::str_construct;

// @gow1 00315188 @gow2 00365660
StdString* string_normalize_space(StdString* out, const char* in) {
    str_construct(out);
    if (!in) return out;

    u32 n = u32(std::strlen(in));
    auto* buf = static_cast<char*>(mem::alloc(n + 1));
    const char* start = in;
    while (*start == ' ' || *start == '\t') ++start;
    const char* end = in + n;
    while (end > start && (end[-1] == ' ' || end[-1] == '\t')) --end;

    char* dst = buf;
    for (const char* p = start; p < end;) {
        if (*p == ' ' || *p == '\t') {
            *dst++ = ' ';
            do {
                ++p;
            } while (p < end && (*p == ' ' || *p == '\t'));
        } else {
            *dst++ = *p++;
        }
    }
    *dst = 0;
    str_assign(out, buf);
    mem::free_checked(buf);
    return out;
}

}
