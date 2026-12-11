#include <new>

#include "gowc/types.h"
#include "gow1/assets/c_ctype.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::core {

using string = ps3std::basic_string<char>;

void replace_platform_placeholder(string* s);

// @gow1 00104150 @gow2 001dee88
void platform_name_make(string* out, const char* name) {
    new (out) string(name);
    replace_platform_placeholder(out);
}

// @gow1 0010b880 @gow2 001f2a68
string* fourcc_string(string* out, u32 code) {
    new (out) string(5, ' ');
    (*out)[0] = char(assets::c_toupper(u8(code >> 24)));
    (*out)[1] = char(assets::c_toupper(u8(code >> 16)));
    (*out)[2] = char(assets::c_toupper(u8(code >> 8)));
    (*out)[3] = char(assets::c_toupper(u8(code)));
    (*out)[4] = 0;
    return out;
}

}
