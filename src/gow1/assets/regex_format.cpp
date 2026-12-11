#include <cstring>
#include <new>

#include "gow1/assets/c_ctype.h"
#include "sdk/libc/ps3std/string.h"


namespace gowc::assets {

ps3std::string* lookup_default_collate_name(ps3std::string* out, const ps3std::string* name);

struct TransformPrimaryStatics {
    u8 guard;            // 0x00
    u8 _01[7];
    char delim;          // 0x08
    u8 _09[3];
    be<s32> collate_type;   // 0x0c
};
GOWC_OFFSET(TransformPrimaryStatics, delim, 0x08);
GOWC_OFFSET(TransformPrimaryStatics, collate_type, 0x0c);
TransformPrimaryStatics g_transform_primary_statics;   // @gow1 00810620 @gow2 006b8a40

// @gow1 002ce6a4 @gow2 001ed764
ps3std::string* regex_transform(ps3std::string* out, const char* p1, const char* p2) {
    ps3std::string* result = new (out) ps3std::string(10, ' ');
    u32 s = result->size();
    u32 r;
    ps3std::string src(p1, p2);
    while (s < (r = u32(std::strxfrm(result->begin(), src.c_str(), s)))) {   // @lib gow1 0031f188 strxfrm
        result->append(r - s + 3, ' ');
        s = result->size();
    }
    result->erase(r);
    return result;
}

namespace {

s32 count_chars(const ps3std::string& s, char c) {
    s32 n = 0;
    for (u32 i = 0; i < s.size(); ++i)
        if (s[i] == c) ++n;
    return n;
}

}

// @gow1 0042a8e8 @gow2 003f98f8
u32 regex_find_sort_syntax(const void*, char* delim) {
    const char a[2] = {'a', 0};
    ps3std::string sa;
    regex_transform(&sa, a, a + 1);
    if (sa.size() == 1 && sa[0] == 'a') {
        *delim = 0;
        return 0;
    }
    const char A[2] = {'A', 0};
    ps3std::string sA;
    regex_transform(&sA, A, A + 1);
    const char c[2] = {';', 0};
    ps3std::string sc;
    regex_transform(&sc, c, c + 1);

    s32 pos = 0;
    while (pos <= s32(sa.size()) && pos <= s32(sA.size()) && sa[u32(pos)] == sA[u32(pos)]) ++pos;
    --pos;
    if (pos < 0) {
        *delim = 0;
        return 3;
    }
    const char maybe_delim = sa[u32(pos)];
    if (pos != 0 && count_chars(sa, maybe_delim) == count_chars(sA, maybe_delim) &&
        count_chars(sa, maybe_delim) == count_chars(sc, maybe_delim)) {
        *delim = maybe_delim;
        return 2;
    }
    if (sa.size() == sA.size() && sa.size() == sc.size()) {
        *delim = char(++pos);
        return 1;
    }
    *delim = 0;
    return 3;
}

// @gow1 002ced10 @gow2 001eddd0
ps3std::string* regex_transform_primary(ps3std::string* out, const char* p1, const char* p2) {
    TransformPrimaryStatics& st = g_transform_primary_statics;
    if (!st.guard) {
        st.collate_type = s32(regex_find_sort_syntax(nullptr, &st.delim));
        st.guard = 1;
    }
    ps3std::string* result = new (out) ps3std::string();
    switch (s32(st.collate_type)) {
    case 0:
    case 3: {
        result->assign(p1, p2);
        for (u32 i = 0; i < result->size(); ++i) (*result)[i] = char(c_tolower(u8((*result)[i])));
        ps3std::string key;
        regex_transform(&key, result->begin(), result->begin() + result->size());
        *result = key;
        break;
    }
    case 1: {
        ps3std::string key;
        regex_transform(&key, p1, p2);
        *result = key;
        result->erase(u8(st.delim));
        break;
    }
    case 2: {
        ps3std::string key;
        regex_transform(&key, p1, p2);
        *result = key;
        if (result->size() && (*result)[0] == st.delim) break;
        u32 i;
        for (i = 0; i < result->size(); ++i) {
            if ((*result)[i] == st.delim) break;
        }
        result->erase(i);
        break;
    }
    default:
        break;
    }
    if (result->empty()) *result = ps3std::string(1, char(0));
    return result;
}

// @gow1 002cf958 @gow2 001eea18
ps3std::string* regex_lookup_collatename(ps3std::string* out, const char* p1, const char* p2) {
    ps3std::string* s = new (out) ps3std::string(p1, p2);
    ps3std::string name;
    lookup_default_collate_name(&name, s);
    *s = name;
    if (s->empty() && (p2 - p1 == 1)) s->append(1, *p1);
    return s;
}

}
