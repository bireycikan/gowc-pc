#include <cstdio>
#include <cstring>

#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

using gowc::xml::StdString;
using gowc::xml::str_assign;
using gowc::xml::str_construct;

// @gow1 003156e0 @gow2 00365bb8
StdString* string_from_double(StdString* out, f64 value) {
    char buf[96];
    std::snprintf(buf, sizeof(buf), "%f", value);
    char* dot = std::strchr(buf, '.');
    if (dot) {
        char* end = buf + std::strlen(buf);
        while (end > dot + 1 && end[-1] == '0') --end;
        if (end > dot && end[-1] == '.') --end;
        *end = 0;
    }
    str_construct(out);
    str_assign(out, buf);
    return out;
}

// @gow1 00315b44 @gow2 0036601c
StdString* string_from_int(StdString* out, s32 value) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", value);
    str_construct(out);
    str_assign(out, buf);
    return out;
}

// @gow1 00315f60 @gow2 00366438
u8 node_set_contains(const NodeSet* self, void* node) {
    if (!self || !node) return 0;
    u32 n = self->count;
    for (u32 i = 0; i < n; ++i) {
        if (self->nodes.get()[i].get() == node) return 1;
    }
    return 0;
}

}
