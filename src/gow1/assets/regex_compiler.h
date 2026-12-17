#pragma once
#include "gow1/assets/c_ctype.h"
#include "gow1/assets/regex_engine.h"
#include "gow1/assets/regex_support.h"
#include "sdk/ps3std/string.h"

namespace gowc::assets {

enum RegexErrorCode : s32 {
    kErrorOk = 0,
    kErrorNoMatch = 1,
    kErrorBadPattern = 2,
    kErrorCollate = 3,
    kErrorCtype = 4,
    kErrorEscape = 5,
    kErrorBackref = 6,
    kErrorBrack = 7,
    kErrorParen = 8,
    kErrorBrace = 9,
    kErrorBadBrace = 10,
    kErrorRange = 11,
    kErrorSpace = 12,
    kErrorBadRepeat = 13,
    kErrorEnd = 14,
    kErrorSize = 15,
    kErrorRightParen = 16,
    kErrorEmpty = 17,
};

enum : u8 {
    kSyntaxChar = 0,
    kSyntaxOpenMark = 1,
    kSyntaxCloseMark = 2,
    kSyntaxDollar = 3,
    kSyntaxCaret = 4,
    kSyntaxDot = 5,
    kSyntaxStar = 6,
    kSyntaxPlus = 7,
    kSyntaxQuestion = 8,
    kSyntaxOpenSet = 9,
    kSyntaxCloseSet = 10,
    kSyntaxOr = 11,
    kSyntaxEscape = 12,
    kSyntaxHash = 13,
    kSyntaxDash = 14,
    kSyntaxOpenBrace = 15,
    kSyntaxCloseBrace = 16,
    kSyntaxDigit = 17,
    kSyntaxNewline = 26,
    kSyntaxComma = 27,
    kSyntaxColon = 36,
    kSyntaxEqual = 37,
};
enum : u8 {
    kEscapeIdentity = 0,
    kEscapeDecimal = 17,
    kEscapeWordAssert = 18,
    kEscapeNotWordAssert = 19,
    kEscapeLeftWord = 20,
    kEscapeRightWord = 21,
    kEscapeClass = 22,
    kEscapeNotClass = 23,
    kEscapeStartBuffer = 24,
    kEscapeEndBuffer = 25,
    kEscapeControlA = 28,
    kEscapeControlF = 29,
    kEscapeControlN = 30,
    kEscapeControlR = 31,
    kEscapeControlT = 32,
    kEscapeControlV = 33,
    kEscapeHex = 34,
    kEscapeAsciiControl = 35,
    kEscapeE = 38,
    kEscapeEUpper = 47,
    kEscapeQ = 48,
    kEscapeX = 49,
    kEscapeC = 50,
    kEscapeZ = 51,
    kEscapeG = 52,
    kEscapeProperty = 54,
    kEscapeNotProperty = 55,
    kEscapeNamedChar = 56,
};

enum : u32 {
    kRegexNoBkRefs = 1u << 8,
    kRegexNoModM = 1u << 10,
    kRegexModX = 1u << 11,
    kRegexModS = 1u << 12,
    kRegexNoModS = 1u << 13,
    kRegexNoEscapeInLists = 1u << 16,
    kRegexNewlineAlt = 1u << 17,
    kRegexNoExcept = 1u << 18,
    kRegexNosubs = 1u << 22,
};

struct Digraph {
    char first;
    char second;
};
GOWC_SIZE(Digraph, 2);

struct BasicCharSet {
    ps3std::vector<Digraph> singles;       // 0x00
    ps3std::vector<Digraph> ranges;        // 0x10
    u8 negate;                             // 0x20
    u8 has_digraphs;                       // 0x21
    u8 _22[2];
    be<u32> classes;                       // 0x24
    be<u32> negated_classes;               // 0x28
    u8 empty;                              // 0x2c
    u8 _2d[3];
    ps3std::vector<Digraph> equivalents;   // 0x30
};
GOWC_OFFSET(BasicCharSet, negate, 0x20);
GOWC_OFFSET(BasicCharSet, classes, 0x24);
GOWC_OFFSET(BasicCharSet, empty, 0x2c);
GOWC_OFFSET(BasicCharSet, equivalents, 0x30);
GOWC_SIZE(BasicCharSet, 0x40);

void char_set_construct(BasicCharSet* s);                      // 0x42db20
void char_set_destruct(BasicCharSet* s);
void char_set_add_single(BasicCharSet* s, const Digraph* c);   // 0x414e60

struct RegexParser {
    bep<RegexData> pdata;                  // 0x00
    bep<const void> traits;                // 0x04
    bep<ReSyntaxBase> last_state;          // 0x08
    u8 icase;                              // 0x0c
    u8 _0d[3];
    be<u32> repeater_id;                   // 0x10
    u8 has_backrefs;                       // 0x14
    u8 _15[3];
    be<u32> backrefs;                      // 0x18
    u8 _1c[4];
    be<u64> bad_repeats;                   // 0x20
    be<u32> word_mask;                     // 0x28
    be<u32> mask_space;                    // 0x2c
    be<u32> lower_mask;                    // 0x30
    be<u32> upper_mask;                    // 0x34
    be<u32> alpha_mask;                    // 0x38
    bfn<bool(RegexParser*)> parser_proc;   // 0x3c
    be<s32> parser_proc_adj;               // 0x40
    bep<const char> base;                  // 0x44
    bep<const char> end;                   // 0x48
    bep<const char> position;              // 0x4c
    be<u32> mark_count;                    // 0x50
    be<s32> paren_start;                   // 0x54
    be<s32> alt_insert_point;              // 0x58
    u8 has_case_change;                    // 0x5c
    u8 _5d[3];
    ps3std::vector<be<s32>> alt_jumps;     // 0x60
};
GOWC_OFFSET(RegexParser, bad_repeats, 0x20);
GOWC_OFFSET(RegexParser, alpha_mask, 0x38);
GOWC_OFFSET(RegexParser, position, 0x4c);
GOWC_OFFSET(RegexParser, alt_jumps, 0x60);
GOWC_SIZE(RegexParser, 0x70);

ReSyntaxBase* creator_append_state(RegexParser* p, u32 type, u32 size);              // 0x40b850
ReSyntaxBase* creator_insert_state(RegexParser* p, s32 pos, u32 type, u32 size);
ReLiteral* creator_append_literal(RegexParser* p, char c);
ReSyntaxBase* creator_append_set(RegexParser* p, const BasicCharSet* set);
ReSyntaxBase* creator_append_set_narrow(RegexParser* p, const BasicCharSet* set);      // 0x40cb40
ReSyntaxBase* creator_append_set_long(RegexParser* p, const BasicCharSet* set);        // 0x40dec8
void creator_create_startmap(RegexParser* p, ReSyntaxBase* state, u8* l_map, be<u32>* pnull, u8 mask);   // 0x42e618
void creator_create_startmaps(RegexParser* p, ReSyntaxBase* state);                     // 0x42eec0
void creator_finalize(RegexParser* p, const char* p1, const char* p2);                  // 0x42f700
char* re_is_set_member_buf(char* next, char* last, const ReSetLong* set, const RegexData* e, bool icase);   // 0x42db70

void parser_construct(RegexParser* p, RegexData* data);                               // 0x42afb8
void parser_parse(RegexParser* p, const char* p1, const char* p2, u32 flags);          // 0x42fb68
void parser_fail(RegexParser* p, s32 error, s32 position);                             // 0x40f288
bool parser_parse_extended(RegexParser* p);                                            // 0x41917c
bool parser_parse_basic(RegexParser* p);                                               // 0x418e8c
bool parser_parse_literal(RegexParser* p);                                             // 0x40b960
bool parser_parse_open_paren(RegexParser* p);                                          // 0x411dc8
bool parser_parse_basic_escape(RegexParser* p);                                        // 0x4187fc
bool parser_parse_extended_escape(RegexParser* p);                                     // 0x4163c0
bool parser_parse_match_any(RegexParser* p);
bool parser_parse_repeat(RegexParser* p, u32 low, u32 high);                           // 0x4107a8
bool parser_parse_repeat_range(RegexParser* p, bool isbasic);                          // 0x410b00
bool parser_parse_alt(RegexParser* p);                                                 // 0x4185d8
bool parser_parse_set(RegexParser* p);                                                 // 0x417dcc
bool parser_parse_inner_set(RegexParser* p, BasicCharSet* set);                        // 0x417308
void parser_parse_set_literal(RegexParser* p, BasicCharSet* set);                      // 0x415110
Digraph* parser_get_next_set_literal(Digraph* out, RegexParser* p, BasicCharSet* set);  // 0x410078
char parser_unescape_character(RegexParser* p);                                        // 0x40f910
bool parser_parse_backref(RegexParser* p);                                             // 0x4104a4
bool parser_parse_QE(RegexParser* p);                                                  // 0x40f620
bool parser_parse_perl_extension(RegexParser* p);                                      // 0x411128
bool parser_add_emacs_code(RegexParser* p, bool negate);                               // 0x416c38
u32 parser_parse_options(RegexParser* p);                                              // 0x40f480
bool parser_unwind_alts(RegexParser* p, s32 last_paren_start);                         // 0x410fe4
void alt_jumps_push_back(ps3std::vector<be<s32>>* v, const be<s32>* value);            // 0x418174

BasicRegex* basic_regex_do_assign(BasicRegex* e, const char* p1, const char* p2, u32 flags);   // 0x42fde8

s32 regex_value(char c, s32 radix);                          // 0x2ce058
u8 regex_syntax_type(u8 ch);                                 // 0x2d2424
u8 regex_escape_syntax_type(u8 ch);                          // 0x2d2410
u32 regex_lookup_classname(const char* p1, const char* p2);  // 0x2ce328
ps3std::string* regex_lookup_collatename(ps3std::string* out, const char* p1, const char* p2);   // 0x2cf958

extern const render::SharedCountVt g_regex_traits_count_vt;   // 0x4d96a8
extern const render::SharedCountVt g_regex_impl_count_vt;     // 0x4d96c8

void* raw_storage_insert(RawStorage* self, u32 pos, u32 n);   // 0x2d21c8

inline u8* data_start(const RegexParser* p) { return p->pdata->data.start.get(); }
inline u32 data_size(const RegexParser* p) { return u32(p->pdata->data.end.get() - p->pdata->data.start.get()); }
inline void data_align(RegexParser* p) {
    RawStorage& d = p->pdata->data;
    d.end = d.start.get() + ((data_size(p) + 3) & ~3u);
}
inline void* data_extend(RegexParser* p, u32 n) {
    RawStorage& d = p->pdata->data;
    if (u32(d.last.get() - d.end.get()) < n) raw_storage_resize(&d, n + data_size(p));
    u8* result = d.end.get();
    d.end = result + n;
    return result;
}
inline s32 getoffset(const RegexParser* p, const void* addr) {
    return s32(static_cast<const u8*>(addr) - data_start(p));
}
template <class T = ReSyntaxBase>
inline T* getaddress(const RegexParser* p, s32 off) { return reinterpret_cast<T*>(data_start(p) + off); }
inline be<s32>& next_offset(ReSyntaxBase* s) { return *reinterpret_cast<be<s32>*>(&s->next); }
inline be<s32>& alt_offset(ReJump* s) { return *reinterpret_cast<be<s32>*>(&s->alt); }
inline char regex_translate(char c, bool icase) { return icase ? char(c_tolower(u8(c))) : c; }

}
