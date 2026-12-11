#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::assets {

using string = ps3std::basic_string<char>;

string* asset_name_normalize(string* out, const string* name);
string* asset_platform_path(string* out, const string* name);
string* asset_data_path(string* out, const string* name);

}

namespace gowc::assets {
string* string_printf(string* out, const char* fmt, ...);
void debug_log(const char* fmt, ...);
string* vec3_to_string(string* out, const be<f32>* v);
void vec3_from_string(be<f32>* v, const string* s);
string* string_replace_all(string* out, const string* s, const string* from, const string* to);
string* string_after_last(string* out, const string* s, char sep);
string* string_before_last(string* out, const string* s, char sep);
string* string_trim(string* out, const string* s);
string* string_empty(string* out);
string* path_extension(string* out, const string* path);
string* path_strip_extension(string* out, const string* path);
string* path_join(string* out, const string* dir, const string* name);
string* path_directory(string* out, const string* path);
}

namespace gowc::assets {
s64 load_file_as_string(const char* path, string* body);
}
