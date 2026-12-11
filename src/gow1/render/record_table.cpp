#include "gow1/render/record_table.h"

#include "gow1/engine/frame_registry.h"

namespace gowc::render {

struct RecordTable {
    be<u32> count;          // 0x00
    be<u32> count2;         // 0x04
    bep<u8> records;        // 0x08
    bep<be<u16>> records2;  // 0x0c
};
GOWC_SIZE(RecordTable, 0x10);

// @gow1 001efe28 @gow2 002ebcf8
void record_table_swap(RecordTable* t) {
    t->count = bswap(u32(t->count));
    t->count2 = bswap(u32(t->count2));
    auto* words = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(t) + 0x10);
    for (u32 i = 0; i < u32(t->count) * 6; ++i) words[i] = bswap(u32(words[i]));
    auto* halves = reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(t) + 0x10 + u32(t->count) * 24);
    for (u32 i = 0; i < u32(t->count2) * 4; ++i) halves[i] = bswap(u16(halves[i]));
}

// @gow1 001eff1c @gow2 002ebdec
RecordTable* record_table_find(const char* name) {
    auto* t = static_cast<RecordTable*>(engine::find_named(name));
    if (!t) return nullptr;
    if (u32(t->count) > 0x10000) record_table_swap(t);
    t->records = reinterpret_cast<u8*>(t) + 0x10;
    t->records2 = reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(t) + 0x10 + u32(t->count) * 24);
    return t;
}

// @gow1 001eff18 @gow2 002ebde8
void record_table_nop() {}

struct ModeObject {
    u8 _00[0x10];
    be<s32> mode;    // 0x10
    be<s32> _14;  // 0x14
    be<s32> _18;  // 0x18
};

// @gow1 001effa8 @gow2 001495e8
void mode_object_set(ModeObject* m, s32 mode) {
    m->mode = mode;
    if (mode == 2) {
        m->_18 = 0;
        m->_14 = 0;
    } else if (mode == 0 || mode == 1) {
        m->_18 = 1;
        m->_14 = 1;
    } else if (mode == 3) {
        m->_18 = 2;
        m->_14 = 0;
    }
}

}
