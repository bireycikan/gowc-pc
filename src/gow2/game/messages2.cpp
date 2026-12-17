#include <cstdlib>
#include <cstring>

#include "gow1/engine/frame_registry.h"
#include "gow1/mem/heap.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::u8 g_00575450[0x28];
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::u8 g_00576758[0xd8];   // +0x40
}

namespace gowc::game {

s32 game_msg_lookup2(s32 id, be<u32>* first, be<u32>* kind);   // 0x30274

namespace {

struct MsgBank2 {
    bep<char> text;                 // 0x00
    bep<be<u16>> index;             // 0x04
    bep<bep<char>> lines;           // 0x08
    be<s32> count;                  // 0x0c
    be<s32> line_count;             // 0x10
};
GOWC_SIZE(MsgBank2, 0x14);

MsgBank2* banks() { return reinterpret_cast<MsgBank2*>(g_00575450); }

void index_put(MsgBank2* b, s32 id) {
    be<u16>* e = b->index.get() + s32(b->count) * 2;
    e[0] = u16(id);
    e[1] = u16(s32(b->line_count));
}

}

// @gow2 000346e4
void msg_bank_parse2(s32 which, char* text, s32 count, s32 lines) {
    MsgBank2* b = &banks()[which];
    b->text = text;
    b->index = static_cast<be<u16>*>(mem::heap_alloc(mem::heap_current(), u32(count * 4 + 4) & ~3u, 8));
    b->lines = static_cast<bep<char>*>(mem::heap_alloc(mem::heap_current(), u32(lines) << 2, 8));
    char* p = b->text.get();
    b->line_count = 0;
    b->count = 0;
    if (std::memcmp(p, "\xef\xbb\xbf", 3) == 0) p += 3;
    const char* const delim = "\r\n";
    char* tok = std::strtok(p, delim);
    s32 id = 0;
    while (tok) {
        const u32 len = u32(std::strlen(tok));
        bool line = true;
        if (tok[0] == '/') {
            if (tok[1] == '/') {
                tok = std::strtok(nullptr, delim);
                continue;
            }
        } else if (tok[0] == '*') {
            const char* end = tok + len;
            const s8 c = s8(end[-1]);
            if (c == '*' || (end[-2] == '*' && (c == 'H' || c == 'T'))) {
                char* after;
                id = s32(std::strtoul(tok + 1, &after, 10));
                line = false;
            }
        }
        if (line) {
            if (id != 0) {
                index_put(b, id);
                b->count = s32(b->count) + 1;
            }
            id = 0;
            const s32 n = b->line_count;
            b->lines.get()[n] = tok;
            b->line_count = n + 1;
        }
        tok = std::strtok(nullptr, delim);
    }
    index_put(b, 0);
}

// @gow2 00034968
void game_messages_init2(u8* game) {
    MsgBank2* b = banks();
    b[0].count = 0;
    b[1].text = nullptr;
    b[0].text = nullptr;
    b[1].count = 0;
    u32 found;
    const s32 count = engine::find_named_s("MSGS_COUNT", &found);
    s32 id = 0x5dc;
    const s32 lines = engine::find_named_s("MSGS_LINES", &found);
    auto* txt = static_cast<char*>(engine::find_named("MSGS_TXT"));
    msg_bank_parse2(1, txt + 4, count, lines);
    while (true) {
        const bool last = id == 0x63f;
        if (game_msg_lookup2(id, nullptr, nullptr) <= 1) break;
        ++id;
        if (last) break;
    }
    *reinterpret_cast<be<s32>*>(game + 0x2b4) = id - 0x5dc;
}

// @gow2 00031a70
s32 game_msg_line2(u32 , s32 id, s32 i, bep<const char>* out) {
    be<u32> first;
    const s32 n = game_msg_lookup2(id, &first, nullptr);
    if (i < n) *out = ptr<const char>(u32(*ptr<be<u32>>(u32(i) * 4 + u32(first))));
    return n;
}

// @gow2 00044574
void game_strings_init2() {
    u8* g = g_00576758;
    bep<const char> out;
    out = "?";
    auto* slots = reinterpret_cast<bep<const char>*>(g + 0xc0);
    if (game_msg_line2(u32(g_005761f4), 2, 0, &out) != 0) slots[0] = out.get();
    for (s32 id = 3; id <= 6; ++id) {
        out = "?";
        if (game_msg_line2(u32(g_005761f4), id, 0, &out) != 0) slots[id - 2] = out.get();
    }
    if (game_msg_line2(u32(g_005761f4), 7, 0, &out) == 0) return;
    char* list = reinterpret_cast<char*>(g + 0x40);
    std::strncpy(list, out.get(), 0x7f);
    g[0xbf] = 0;
    for (char* p = list; (p = std::strchr(p, ',')) != nullptr; ++p) *p = 0;
}

// @gow2 000444ec
const char* month_name2(s32 m) {
    const char* p = reinterpret_cast<const char*>(g_00576758 + 0x40);
    for (s32 k = m - 1; k > 0; --k) p += std::strlen(p) + 1;
    return p;
}

}
