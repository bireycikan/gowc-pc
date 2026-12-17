#include <cstring>

#include "gow1/mem/heap.h"
#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

using gowc::xml::StdString;
using gowc::xml::str_construct;
using gowc::xml::str_destruct;
using gowc::xml::TiXmlNode;

enum : s32 {
    kClsNull = 0,
    kClsNone = 1,
    kClsSpace = 2,
    kClsDigit = 3,
    kClsBChar = 4,
    kClsExtend = 5,
    kClsSlash = 6,
    kClsAt = 7,
    kClsDot = 8,
    kClsMinus = 9,
    kClsUnder = 10,
    kClsColon = 11,
};

struct LexToken {
    bep<char> text;
    be<s32> lex;
    bep<LexToken> next;
    bep<LexToken> prev;
};

struct TokenListHead {
    bep<const void> vt;
    bep<LexToken> first;
    u8 _pad08[4];
    bep<LexToken> current;
    be<u32> recurs;
};

static void add_raw_token(TokenListHead* list, s32 lex, const char* bytes, u32 len) {
    auto* tok = static_cast<LexToken*>(mem::alloc(0x10));
    std::memset(tok, 0, 0x10);
    tok->lex = lex;
    if (len) {
        auto* buf = static_cast<char*>(mem::alloc(len + 1));
        std::memcpy(buf, bytes, len);
        buf[len] = 0;
        tok->text = buf;
    }
    LexToken* head = list->first.get();
    if (!head) {
        list->first = tok;
        tok->next = nullptr;
        tok->prev = nullptr;
        return;
    }
    LexToken* tail = head;
    while (tail->next.get()) tail = tail->next.get();
    tail->next = tok;
    tok->prev = tail;
}

static void lexico_decode(XPathProcessor* self) {
    auto* list = static_cast<TokenListHead*>(self->stream.token_tree.get());
    if (!list) return;

    const char* p = self->stream.xpath_cur.get();
    const char* end = self->stream.xpath_end.get();
    enum { s_init, s_ncname, s_number, s_lit1, s_lit2, s_end } state = s_init;
    u32 size = 0;
    bool dot_in_number = false;
    const char* start = p;

    while (state != s_end && p < end) {
        u8 ch = u8(*p);
        s32 cls = (ch == 0) ? kClsNull : lex_class_from_byte(ch);
        switch (state) {
        case s_init:
            switch (cls) {
            case kClsBChar:
            case kClsUnder:
                start = p;
                size = 1;
                ++p;
                state = s_ncname;
                break;
            case kClsNull:
                state = s_end;
                break;
            case kClsDigit:
                start = p;
                size = 1;
                dot_in_number = false;
                ++p;
                state = s_number;
                break;
            case kClsDot:
                if (p + 1 < end && lex_class_from_byte(u8(p[1])) == kClsDigit) {
                    start = p;
                    size = 1;
                    dot_in_number = true;
                    ++p;
                    state = s_number;
                } else {
                    add_raw_token(list, kClsDot, p, 1);
                    ++p;
                }
                break;
            case 0x0c:
            case 0x0d:
                size = 0;
                ++p;
                state = (ch == '\'') ? s_lit1 : s_lit2;
                break;
            case kClsSpace:
                ++p;
                break;
            default:
                add_raw_token(list, cls, p, 1);
                ++p;
                break;
            }
            break;
        case s_ncname:
            if (cls == kClsBChar || cls == kClsDigit || cls == kClsUnder || cls == kClsExtend ||
                cls == kClsMinus || cls == kClsDot) {
                ++size;
                ++p;
            } else {
                s32 next_lex = (cls == kClsNull) ? 0 : cls;
                if (ch == '(') next_lex = 0x10;
                s32 lex = lex_test_id(start, size, next_lex);
                add_raw_token(list, lex, start, size);
                state = s_init;
            }
            break;
        case s_number:
            if (cls == kClsDigit) {
                ++size;
                ++p;
            } else if (cls == kClsDot && !dot_in_number) {
                dot_in_number = true;
                ++size;
                ++p;
            } else {
                add_raw_token(list, 0x1d , start, size);
                state = s_init;
            }
            break;
        case s_lit1:
            if (ch == '\'' || cls == kClsNull) {
                add_raw_token(list, 0x1e , start, size);
                if (ch == '\'') ++p;
                state = (cls == kClsNull) ? s_end : s_init;
            } else {
                if (size == 0) start = p;
                ++size;
                ++p;
            }
            break;
        case s_lit2:
            if (ch == '"' || cls == kClsNull) {
                add_raw_token(list, 0x1e, start, size);
                if (ch == '"') ++p;
                state = (cls == kClsNull) ? s_end : s_init;
            } else {
                if (size == 0) start = p;
                ++size;
                ++p;
            }
            break;
        case s_end:
            break;
        }
        self->stream.xpath_cur = const_cast<char*>(p);
        self->stream.xpath_ok = (p < end) ? 1 : 0;
    }
}

static void teardown_root_wrapper(XPathProcessor* self) { processor_tree_restore(self); }

// @gow1 0030e3a0 @gow2 0035f258
Expression* processor_evaluate(Expression* out, XPathProcessor* self) {
    processor_tree_prepare(self);

    lexico_decode(self);
    if (self->stream.token_tree) stream_syntax_decode(self->stream.token_tree.get());

    self->actions.position = s32(self->actions.position) - 1;
    processor_execute_one(self, kXcExpr, false);

    Expression* top = nullptr;
    if (s32(self->stack.count) >= 1) top = expression_stack_top(&self->stack);

    if (top) {
        self->result.content_type = top->content_type;
        if (s32(top->content_type) == kContentNodeSet) {
            ps3std::expression_copy(&self->result, top);
            expression_stack_pop_n(&self->stack, 1);
        } else {
            ps3std::expression_copy(&self->result, top);
            expression_stack_pop_n(&self->stack, 1);
        }
    } else {
        self->result.content_type = kContentEmpty;
    }

    teardown_root_wrapper(self);
    ps3std::expression_copy(out, &self->result);
    return out;
}

}
