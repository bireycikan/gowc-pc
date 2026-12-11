#include "gow1/assets/regex_compiler.h"

#include <cstring>

#include "gow1/assets/std_error.h"
#include "gow1/mem/heap.h"
#include "gow1/render/dinkum_vector.h"

namespace gowc::assets {

namespace {

constexpr u8 kMaskInit = 4;

ps3std::string transform(const char* p1, const char* p2) {
    ps3std::string s;
    s.~basic_string();
    regex_transform(&s, p1, p2);
    return s;
}
ps3std::string transform_primary(const char* p1, const char* p2) {
    ps3std::string s;
    s.~basic_string();
    regex_transform_primary(&s, p1, p2);
    return s;
}

u32 regex_flags(const RegexParser* p) { return p->pdata->flags; }

u32 adjust_class_mask(const RegexParser* p, u32 m) {
    if (regex_flags(p) & kRegexIcase) {
        const u32 lower = p->lower_mask, upper = p->upper_mask;
        if ((m & lower) == lower || (m & upper) == upper) m |= u32(p->alpha_mask);
    }
    return m;
}

}

// @gow1 0040b850 @gow2 003e7e20
ReSyntaxBase* creator_append_state(RegexParser* p, u32 type, u32 size) {
    if (type == kElemBackref) p->has_backrefs = 1;
    data_align(p);
    if (ReSyntaxBase* last = p->last_state.get())
        next_offset(last) = s32(data_size(p)) - getoffset(p, last);
    auto* s = static_cast<ReSyntaxBase*>(data_extend(p, size));
    p->last_state = s;
    next_offset(s) = 0;
    s->type = type;
    return s;
}

ReSyntaxBase* creator_insert_state(RegexParser* p, s32 pos, u32 type, u32 size) {
    data_align(p);
    ReSyntaxBase* last = p->last_state.get();
    if (last) next_offset(last) = s32(data_size(p)) - getoffset(p, last);
    const s32 off = getoffset(p, last) + s32(size);
    auto* s = static_cast<ReSyntaxBase*>(raw_storage_insert(&p->pdata->data, u32(pos), size));
    next_offset(s) = s32(size);
    s->type = type;
    p->last_state = getaddress(p, off);
    return s;
}

ReLiteral* creator_append_literal(RegexParser* p, char c) {
    ReSyntaxBase* last = p->last_state.get();
    if (!last || u32(last->type) != kElemLiteral) {
        auto* result = static_cast<ReLiteral*>(creator_append_state(p, kElemLiteral, sizeof(ReLiteral) + 1));
        result->length = 1;
        reinterpret_cast<char*>(result)[sizeof(ReLiteral)] = regex_translate(c, p->icase);
        return result;
    }
    const s32 off = getoffset(p, last);
    data_extend(p, 1);
    auto* result = getaddress<ReLiteral>(p, off);
    reinterpret_cast<char*>(result)[sizeof(ReLiteral) + u32(result->length)] = regex_translate(c, p->icase);
    result->length = u32(result->length) + 1;
    return result;
}

ReSyntaxBase* creator_append_set(RegexParser* p, const BasicCharSet* set) {
    return set->has_digraphs ? creator_append_set_long(p, set) : creator_append_set_narrow(p, set);
}

// @gow1 0040cb40 @gow2 003e91c8
ReSyntaxBase* creator_append_set_narrow(RegexParser* p, const BasicCharSet* set) {
    auto* result = static_cast<ReSet*>(creator_append_state(p, kElemSet, sizeof(ReSet)));
    const bool icase = p->icase;
    std::memset(result->map, 0, sizeof(result->map));
    for (const Digraph* d = set->singles.begin_ptr(); d != set->singles.end_ptr(); ++d) {
        for (u32 i = 0; i < 256; ++i)
            if (regex_translate(char(i), icase) == regex_translate(d->first, icase)) result->map[i] = 1;
    }
    for (const Digraph* d = set->ranges.begin_ptr(); d != set->ranges.end_ptr(); d += 2) {
        const char c1 = regex_translate(d[0].first, icase);
        const char c2 = regex_translate(d[1].first, icase);
        if (regex_flags(p) & kRegexCollate) {
            char c3[2] = {c1, 0};
            ps3std::string s1 = transform(c3, c3 + 1);
            c3[0] = c2;
            ps3std::string s2 = transform(c3, c3 + 1);
            if (s1 > s2) return nullptr;
            for (u32 i = 0; i < 256; ++i) {
                c3[0] = char(i);
                ps3std::string s3 = transform(c3, c3 + 1);
                if (s1 <= s3 && s3 <= s2) result->map[i] = 1;
            }
        } else {
            if (u8(c2) < u8(c1)) return nullptr;
            std::memset(result->map + u8(c1), 1, 1 + u8(c2) - u8(c1));
        }
    }
    u32 m = adjust_class_mask(p, set->classes);
    if (m) {
        for (u32 i = 0; i < 256; ++i)
            if (regex_ctype_test(u8(i), m)) result->map[i] = 1;
    }
    m = adjust_class_mask(p, set->negated_classes);
    if (m) {
        for (u32 i = 0; i < 256; ++i)
            if (!regex_ctype_test(u8(i), m)) result->map[i] = 1;
    }
    for (const Digraph* d = set->equivalents.begin_ptr(); d != set->equivalents.end_ptr(); ++d) {
        ps3std::string s = transform_primary(&d->first, &d->first + 1);
        if (s.empty()) return nullptr;
        for (u32 i = 0; i < 256; ++i) {
            char c[2] = {char(i), 0};
            ps3std::string s2 = transform_primary(c, c + 1);
            if (s == s2) result->map[i] = 1;
        }
    }
    if (set->negate) {
        for (u32 i = 0; i < 256; ++i) result->map[i] = !result->map[i];
    }
    return result;
}

// @gow1 0040dec8 @gow2 003ea550
ReSyntaxBase* creator_append_set_long(RegexParser* p, const BasicCharSet* set) {
    auto* result = static_cast<ReSetLong*>(creator_append_state(p, kElemLongSet, sizeof(ReSetLong)));
    const bool icase = p->icase;
    result->csingles = set->singles.size();
    result->cranges = set->ranges.size() / 2;
    result->cequivalents = set->equivalents.size();
    result->cclasses = adjust_class_mask(p, set->classes);
    result->cnclasses = adjust_class_mask(p, set->negated_classes);
    result->isnot = set->negate;
    result->singleton = !set->has_digraphs;
    const s32 offset = getoffset(p, result);
    for (const Digraph* d = set->singles.begin_ptr(); d != set->singles.end_ptr(); ++d) {
        auto* q = static_cast<char*>(data_extend(p, d->second ? 3 : 2));
        q[0] = regex_translate(d->first, icase);
        if (d->second) {
            q[1] = regex_translate(d->second, icase);
            q[2] = 0;
        } else {
            q[1] = 0;
        }
    }
    for (const Digraph* d = set->ranges.begin_ptr(); d != set->ranges.end_ptr(); d += 2) {
        const Digraph c1 = {regex_translate(d[0].first, icase), regex_translate(d[0].second, icase)};
        const Digraph c2 = {regex_translate(d[1].first, icase), regex_translate(d[1].second, icase)};
        ps3std::string s1, s2;
        if (regex_flags(p) & kRegexCollate) {
            char a1[3] = {c1.first, c1.second, 0};
            char a2[3] = {c2.first, c2.second, 0};
            s1 = transform(a1, a1[1] ? a1 + 2 : a1 + 1);
            s2 = transform(a2, a2[1] ? a2 + 2 : a2 + 1);
            if (s1.size() == 0) s1 = ps3std::string(1, char(0));
            if (s2.size() == 0) s2 = ps3std::string(1, char(0));
        } else {
            if (c1.second) {
                s1.push_back(c1.first);
                s1.push_back(c1.second);
            } else {
                s1 = ps3std::string(1, c1.first);
            }
            if (c2.second) {
                s2.push_back(c2.first);
                s2.push_back(c2.second);
            } else {
                s2.push_back(c2.first);
            }
        }
        if (s1 > s2) return nullptr;
        auto* q = static_cast<char*>(data_extend(p, s1.size() + s2.size() + 2));
        std::memcpy(q, s1.begin(), s1.size());
        q[s1.size()] = 0;
        q += s1.size() + 1;
        std::memcpy(q, s2.begin(), s2.size());
        q[s2.size()] = 0;
    }
    for (const Digraph* d = set->equivalents.begin_ptr(); d != set->equivalents.end_ptr(); ++d) {
        ps3std::string s;
        if (d->second) {
            char cs[3] = {d->first, d->second, 0};
            s = transform_primary(cs, cs + 2);
        } else {
            s = transform_primary(&d->first, &d->first + 1);
        }
        if (s.empty()) return nullptr;
        auto* q = static_cast<char*>(data_extend(p, s.size() + 1));
        std::memcpy(q, s.begin(), s.size());
        q[s.size()] = 0;
    }
    result = getaddress<ReSetLong>(p, offset);
    p->last_state = result;
    return result;
}

namespace {

void set_all_masks(u8* bits, u8 mask) {
    if (!bits) return;
    if (bits[0] == 0) {
        std::memset(bits, mask, 256);
    } else {
        for (u32 i = 0; i < 256; ++i) bits[i] |= mask;
    }
    bits[0] |= kMaskInit;
}

bool is_repeat(u32 type) {
    return type == kElemRep || type == kElemDotRep || type == kElemCharRep || type == kElemShortSetRep ||
           type == kElemLongSetRep;
}
u64 repeat_bit(u32 id) { return id < 64 ? u64(1) << id : 0; }

bool is_bad_repeat(const RegexParser* p, const ReSyntaxBase* s) {
    if (!is_repeat(s->type)) return false;
    const u32 id = u32(static_cast<const ReRepeat*>(s)->id);
    if (id > 64) return true;
    return (u64(p->bad_repeats) & repeat_bit(id)) != 0;
}
void set_bad_repeat(RegexParser* p, const ReSyntaxBase* s) {
    if (!is_repeat(s->type)) return;
    const u32 id = u32(static_cast<const ReRepeat*>(s)->id);
    if (id <= 64) p->bad_repeats = u64(p->bad_repeats) | repeat_bit(id);
}

u32 get_repeat_type(const ReSyntaxBase* state) {
    if (u32(state->type) == kElemRep) {
        const ReSyntaxBase* next = state->next.get();
        if (next->next->next.get() == static_cast<const ReJump*>(state)->alt.get()) {
            switch (u32(next->type)) {
            case kElemWild: return kElemDotRep;
            case kElemLiteral: return kElemCharRep;
            case kElemSet: return kElemShortSetRep;
            case kElemLongSet:
                if (static_cast<const ReSetLong*>(next)->singleton) return kElemLongSetRep;
                break;
            default: break;
            }
        }
    }
    return state->type;
}

s32 calculate_backstep(ReSyntaxBase* state) {
    s32 result = 0;
    while (state) {
        switch (u32(state->type)) {
        case kElemStartmark: {
            const s32 index = static_cast<ReBrace*>(state)->index;
            if (index == -1 || index == -2) {
                state = static_cast<ReJump*>(state->next.get())->alt->next.get();
                continue;
            }
            if (index == -3) {
                state = state->next->next.get();
                continue;
            }
            break;
        }
        case kElemEndmark: {
            const s32 index = static_cast<ReBrace*>(state)->index;
            if (index == -1 || index == -2) return result;
            break;
        }
        case kElemLiteral: result += s32(u32(static_cast<ReLiteral*>(state)->length)); break;
        case kElemWild:
        case kElemSet: result += 1; break;
        case kElemDotRep:
        case kElemCharRep:
        case kElemShortSetRep:
        case kElemBackref:
        case kElemRep:
        case kElemCombining:
        case kElemLongSetRep:
        case kElemBackstep: {
            auto* rep = static_cast<ReRepeat*>(state);
            state->type = get_repeat_type(state);
            const u32 t = state->type;
            if (t == kElemDotRep || t == kElemCharRep || t == kElemShortSetRep ||
                (t == kElemLongSetRep && static_cast<ReSetLong*>(rep->next.get())->singleton)) {
                if (u32(rep->max) != u32(rep->min)) return -1;
                result += s32(u32(rep->min));
                state = rep->alt.get();
                continue;
            }
            return -1;
        }
        case kElemLongSet:
            if (!static_cast<ReSetLong*>(state)->singleton) return -1;
            result += 1;
            break;
        case kElemJump:
            state = static_cast<ReJump*>(state)->alt.get();
            continue;
        default: break;
        }
        state = state->next.get();
    }
    return -1;
}

}

// @gow1 0042db70 @gow2 003fcb80
char* re_is_set_member_buf(char* next, char* last, const ReSetLong* set, const RegexData* e, bool icase) {
    const u8* r = re_is_set_member(reinterpret_cast<const u8*>(next), reinterpret_cast<const u8*>(last), set, e, icase);
    return next + (r - reinterpret_cast<const u8*>(next));
}

// @gow1 0042e618 @gow2 003fd628
void creator_create_startmap(RegexParser* p, ReSyntaxBase* state, u8* l_map, be<u32>* pnull, u8 mask) {
    s32 not_last_jump = 1;
    bool l_icase = p->icase;
    while (state) {
        switch (u32(state->type)) {
        case kElemToggleCase:
            l_icase = static_cast<ReToggleCase*>(state)->icase;
            state = state->next.get();
            continue;
        case kElemLiteral:
            if (l_map) {
                l_map[0] |= kMaskInit;
                const char first = reinterpret_cast<const char*>(state)[sizeof(ReLiteral)];
                for (u32 i = 0; i < 256; ++i)
                    if (regex_translate(char(i), l_icase) == first) l_map[i] |= mask;
            }
            return;
        case kElemEndLine:
            if (l_map) {
                l_map[0] |= kMaskInit;
                l_map['\n'] |= mask;
                l_map['\r'] |= mask;
                l_map['\f'] |= mask;
                l_map[0x85] |= mask;
            }
            if (pnull) creator_create_startmap(p, state->next.get(), nullptr, pnull, mask);
            return;
        case kElemBackref:
            if (pnull) *pnull = u32(*pnull) | mask;
            [[fallthrough]];
        case kElemWild:
            set_all_masks(l_map, mask);
            return;
        case kElemMatch:
            set_all_masks(l_map, mask);
            if (pnull) *pnull = u32(*pnull) | mask;
            return;
        case kElemWordStart:
            creator_create_startmap(p, state->next.get(), l_map, pnull, mask);
            if (l_map) {
                l_map[0] |= kMaskInit;
                for (u32 i = 0; i < 256; ++i)
                    if (!regex_ctype_test(u8(i), p->word_mask)) l_map[i] &= u8(~mask);
            }
            return;
        case kElemWordEnd:
            creator_create_startmap(p, state->next.get(), l_map, pnull, mask);
            if (l_map) {
                l_map[0] |= kMaskInit;
                for (u32 i = 0; i < 256; ++i)
                    if (regex_ctype_test(u8(i), p->word_mask)) l_map[i] &= u8(~mask);
            }
            return;
        case kElemBufferEnd:
            if (pnull) *pnull = u32(*pnull) | mask;
            return;
        case kElemLongSet:
            if (l_map) {
                auto* set = static_cast<ReSetLong*>(state);
                if (set->singleton) {
                    l_map[0] |= kMaskInit;
                    for (u32 i = 0; i < 256; ++i) {
                        char c = char(i);
                        if (&c != re_is_set_member_buf(&c, &c + 1, set, p->pdata.get(), p->icase)) l_map[i] |= mask;
                    }
                } else {
                    set_all_masks(l_map, mask);
                }
            }
            return;
        case kElemSet:
            if (l_map) {
                l_map[0] |= kMaskInit;
                const u8* map = static_cast<ReSet*>(state)->map;
                for (u32 i = 0; i < 256; ++i)
                    if (map[u8(regex_translate(char(i), l_icase))]) l_map[i] |= mask;
            }
            return;
        case kElemJump:
            state = static_cast<ReJump*>(state)->alt.get();
            not_last_jump = -1;
            break;
        case kElemAlt:
        case kElemRep:
        case kElemDotRep:
        case kElemCharRep:
        case kElemShortSetRep:
        case kElemLongSetRep: {
            auto* rep = static_cast<ReAlt*>(state);
            if (rep->map[0] & kMaskInit) {
                if (l_map) {
                    l_map[0] |= kMaskInit;
                    for (u32 i = 0; i < 256; ++i)
                        if (rep->map[i] & kMaskAny) l_map[i] |= mask;
                }
                if (pnull && (u32(rep->can_be_null) & kMaskAny)) *pnull = u32(*pnull) | mask;
            } else {
                if (is_bad_repeat(p, state)) {
                    set_all_masks(l_map, mask);
                    if (pnull) *pnull = u32(*pnull) | mask;
                    return;
                }
                set_bad_repeat(p, state);
                creator_create_startmap(p, state->next.get(), l_map, pnull, mask);
                if (u32(state->type) == kElemAlt || u32(static_cast<ReRepeat*>(state)->min) == 0 || not_last_jump == 0)
                    creator_create_startmap(p, rep->alt.get(), l_map, pnull, mask);
            }
            return;
        }
        case kElemSoftBufferEnd:
            if (l_map) {
                l_map[0] |= kMaskInit;
                l_map['\n'] |= mask;
                l_map['\r'] |= mask;
            }
            if (pnull) *pnull = u32(*pnull) | mask;
            return;
        case kElemEndmark:
            if (s32(static_cast<ReBrace*>(state)->index) < 0) {
                set_all_masks(l_map, mask);
                if (pnull) *pnull = u32(*pnull) | mask;
                return;
            }
            state = state->next.get();
            break;
        case kElemStartmark:
            if (s32(static_cast<ReBrace*>(state)->index) == -3) {
                state = state->next->next.get();
                break;
            }
            state = state->next.get();
            break;
        default:
            state = state->next.get();
            break;
        }
        ++not_last_jump;
    }
}

// @gow1 0042eec0 @gow2 003fded0
void creator_create_startmaps(RegexParser* p, ReSyntaxBase* state) {
    struct Pending {
        u8 icase;
        u8 _1[3];
        bep<ReSyntaxBase> state;
    };
    const bool l_icase = p->icase;
    ps3std::vector<Pending> v;
    v.construct();
    while (state) {
        switch (u32(state->type)) {
        case kElemToggleCase:
            p->icase = static_cast<ReToggleCase*>(state)->icase;
            state = state->next.get();
            continue;
        case kElemAlt:
        case kElemRep:
        case kElemDotRep:
        case kElemCharRep:
        case kElemShortSetRep:
        case kElemLongSetRep: {
            Pending e{};
            e.icase = p->icase;
            e.state = state;
            v.push_back(e);
            state = state->next.get();
            break;
        }
        case kElemBackstep: {
            auto* brace = static_cast<ReBrace*>(state);
            brace->index = calculate_backstep(state->next.get());
            if (s32(brace->index) < 0) {
                RegexData* d = p->pdata.get();
                if (s32(d->status) == 0) d->status = kErrorBadPattern;
                d->expression = nullptr;
                d->expression_len = 0;
                if ((regex_flags(p) & kRegexNoExcept) == 0) {
                    ps3std::string message(get_default_error_string(kErrorBadPattern));
                    alignas(RegexError) u8 storage[sizeof(RegexError)];
                    auto* e = reinterpret_cast<RegexError*>(storage);
                    regex_error_construct(e, &message, kErrorBadPattern, 0);
                    raise_runtime_error(e);
                    regex_error_destruct(e);
                }
            }
            state = state->next.get();
            break;
        }
        default:
            state = state->next.get();
            break;
        }
    }
    while (v.size()) {
        const Pending e = v.end_ptr()[-1];
        v.last = v.last.get() - 1;
        p->icase = e.icase;
        auto* alt = static_cast<ReAlt*>(e.state.get());
        p->bad_repeats = 0;
        creator_create_startmap(p, alt->next.get(), alt->map, &alt->can_be_null, kMaskTake);
        p->bad_repeats = 0;
        creator_create_startmap(p, alt->alt.get(), alt->map, &alt->can_be_null, kMaskSkip);
        alt->type = get_repeat_type(alt);
    }
    p->icase = l_icase;
    ps3std::deallocate(v.first.get());
}

// @gow1 0042f700 @gow2 003fe710
void creator_finalize(RegexParser* p, const char* p1, const char* p2) {
    creator_append_state(p, kElemMatch, sizeof(ReSyntaxBase));
    RegexData* d = p->pdata.get();
    const s32 len = s32(p2 - p1);
    d->expression_len = len;
    auto* ps = static_cast<char*>(data_extend(p, u32(len) + 1));
    d->expression = ps;
    std::memmove(ps, p1, u32(len));
    ps[len] = 0;
    d->status = 0;
    d->first_state = reinterpret_cast<ReSyntaxBase*>(data_start(p));

    for (ReSyntaxBase* state = d->first_state.get(); state; state = state->next.get()) {
        switch (u32(state->type)) {
        case kElemRep:
        case kElemDotRep:
        case kElemCharRep:
        case kElemShortSetRep:
        case kElemLongSetRep:
            static_cast<ReRepeat*>(state)->id = s32(u32(p->repeater_id));
            p->repeater_id = u32(p->repeater_id) + 1;
            [[fallthrough]];
        case kElemAlt:
            std::memset(static_cast<ReAlt*>(state)->map, 0, 256);
            static_cast<ReAlt*>(state)->can_be_null = 0;
            [[fallthrough]];
        case kElemJump: {
            auto* jump = static_cast<ReJump*>(state);
            jump->alt = reinterpret_cast<ReSyntaxBase*>(reinterpret_cast<u8*>(state) + s32(alt_offset(jump)));
            [[fallthrough]];
        }
        default: {
            const s32 off = next_offset(state);
            state->next = off ? reinterpret_cast<ReSyntaxBase*>(reinterpret_cast<u8*>(state) + off) : nullptr;
            break;
        }
        }
    }

    creator_create_startmaps(p, d->first_state.get());
    std::memset(d->startmap, 0, sizeof(d->startmap));
    d->can_be_null = 0;
    p->bad_repeats = 0;
    creator_create_startmap(p, d->first_state.get(), d->startmap, &d->can_be_null, kMaskAny);

    u32 restart = 0;
    for (ReSyntaxBase* state = d->first_state.get(); state;) {
        const u32 t = state->type;
        if (t == kElemStartmark || t == kElemEndmark) {
            state = state->next.get();
            continue;
        }
        if (t == kElemStartLine) restart = 2;
        else if (t == kElemWordStart) restart = 1;
        else if (t == kElemBufferStart) restart = 3;
        else if (t == kElemRestartContinue) restart = 4;
        break;
    }
    d->restart_type = restart;

    ReSyntaxBase* state = d->first_state.get();
    do {
        const u32 t = state->type;
        if (t == kElemStartmark) {
            if (s32(static_cast<ReBrace*>(state)->index) < 0) return;
            state = state->next.get();
            continue;
        }
        if (t == kElemEndmark || t == kElemStartLine || t == kElemEndLine || t == kElemWordBoundary ||
            t == kElemWithinWord || t == kElemWordStart || t == kElemWordEnd || t == kElemBufferStart ||
            t == kElemBufferEnd || t == kElemRestartContinue) {
            state = state->next.get();
            continue;
        }
        if (t == kElemDotRep || t == kElemCharRep || t == kElemShortSetRep || t == kElemLongSetRep) {
            if (!p->has_backrefs) static_cast<ReRepeat*>(state)->leading = 1;
        }
        return;
    } while (state);
}

// @gow1 0042cf68 @gow2 003fbf78
Digraph* digraph_vector_insert(ps3std::vector<Digraph>* v, Digraph* where, const Digraph* value) {
    const u32 off = v->size() == 0 ? 0 : u32(where - v->first.get());
    render::dinkum::insert_n(v, where, 1, *value, vector_xlen);
    return v->first.get() + off;
}

// @gow1 0042db20 @gow2 003fcb30
void char_set_construct(BasicCharSet* s) {
    std::memset(s, 0, sizeof(*s));
    s->empty = 1;
}
void char_set_destruct(BasicCharSet* s) {
    ps3std::deallocate(s->equivalents.first.get());
    ps3std::deallocate(s->ranges.first.get());
    ps3std::deallocate(s->singles.first.get());
}

// @gow1 00414e60 @gow2 003f14e8
void char_set_add_single(BasicCharSet* s, const Digraph* c) {
    s->singles.push_back(*c);
    if (c->second) s->has_digraphs = 1;
    s->empty = 0;
}

// @gow1 0042afb8 @gow2 003f9fc8
void parser_construct(RegexParser* p, RegexData* data) {
    p->pdata = data;
    p->traits = data->traits.get();
    p->last_state = nullptr;
    p->repeater_id = 0;
    p->has_backrefs = 0;
    p->backrefs = 0;
    data->data.end = data->data.start;
    data->status = 0;
    static const char k_w[] = "w";
    static const char k_s[] = "s";
    static const char k_lower[] = "lower";
    static const char k_upper[] = "upper";
    static const char k_alpha[] = "alpha";
    p->word_mask = regex_lookup_classname(k_w, k_w + 1);
    p->mask_space = regex_lookup_classname(k_s, k_s + 1);
    p->lower_mask = regex_lookup_classname(k_lower, k_lower + 5);
    p->upper_mask = regex_lookup_classname(k_upper, k_upper + 5);
    p->alpha_mask = regex_lookup_classname(k_alpha, k_alpha + 5);
    data->word_mask = p->word_mask;
}

// @gow1 0042fde8 @gow2 003fedf8
BasicRegex* basic_regex_do_assign(BasicRegex* e, const char* p1, const char* p2, u32 flags) {
    auto* impl = static_cast<RegexData*>(mem::alloc(sizeof(RegexData)));
    if (RegexData* old = e->impl.get()) {
        impl->traits = old->traits;
        impl->traits_count = old->traits_count;
        if (render::SharedCount* pn = impl->traits_count.get()) render::shared_add_ref(pn);
    } else {
        impl->traits = mem::alloc(1);
        auto* tc = static_cast<render::SharedCountPtr*>(mem::alloc(sizeof(render::SharedCountPtr)));
        tc->vt = &render::g_shared_count_base_vt;
        tc->use_count = 1;
        tc->weak_count = 1;
        tc->vt = &g_regex_traits_count_vt;
        tc->px = impl->traits.get();
        impl->traits_count = tc;
    }
    impl->expression = nullptr;
    impl->expression_len = 0;
    impl->data.last = nullptr;
    impl->data.end = nullptr;
    impl->data.start = nullptr;

    auto* count = static_cast<render::SharedCountPtr*>(mem::alloc(sizeof(render::SharedCountPtr)));
    count->vt = &render::g_shared_count_base_vt;
    count->weak_count = 1;
    count->vt = &g_regex_impl_count_vt;
    count->use_count = 1;
    count->px = impl;
    render::shared_add_ref(count);
    render::shared_release(count);

    RegexParser parser;
    parser_construct(&parser, impl);
    parser.mark_count = 0;
    parser.paren_start = 0;
    parser.alt_insert_point = 0;
    parser.has_case_change = 0;
    parser.alt_jumps.construct();
    parser_parse(&parser, p1, p2, flags);
    ps3std::deallocate(parser.alt_jumps.first.get());

    render::SharedCount* old = e->pn.get();
    e->impl = impl;
    e->pn = count;
    if (old) render::shared_release(old);
    return e;
}

// @gow1 0042b0b4 @gow2 003fa0c4
void* basic_regex_imbue(void* result, BasicRegex* e) {
    auto* impl = static_cast<RegexData*>(mem::alloc(sizeof(RegexData)));
    void* traits = mem::alloc(1);
    impl->traits = traits;
    impl->traits_count = nullptr;
    auto* tc = static_cast<render::SharedCountPtr*>(mem::alloc(sizeof(render::SharedCountPtr)));
    tc->vt = &render::g_shared_count_base_vt;
    tc->weak_count = 1;
    tc->vt = &g_regex_traits_count_vt;
    tc->use_count = 1;
    tc->px = traits;
    impl->traits_count = tc;
    impl->data.start = nullptr;
    impl->data.last = nullptr;
    impl->data.end = nullptr;
    impl->expression_len = 0;
    impl->expression = nullptr;

    auto* count = static_cast<render::SharedCountPtr*>(mem::alloc(sizeof(render::SharedCountPtr)));
    count->vt = &render::g_shared_count_base_vt;
    count->vt = &g_regex_impl_count_vt;
    count->px = impl;
    count->weak_count = 1;
    render::SharedCount* old = e->pn.get();
    e->pn = count;
    e->impl = impl;
    count->use_count = 1;
    if (old) render::shared_release(old);
    return result;
}

}
