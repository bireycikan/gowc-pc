#include "shared/engine/sound_bank_load.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_006cfe0c[0x194];
extern gowc::u8 g_006cffa0[0x10];
}

namespace gowc::engine {

// @gow1 001b26ac @gow2 002a6458
void entry_set_handle(u32 handle, SoundEntry* e) { e->sound = handle; }

// @gow1 001b3714 @gow2 002a76e8
void bank_load_done() {
    auto& buf = *reinterpret_cast<bep<void>*>(g_006cfe0c);
    if (g_006cfe0c[4]) mem::free(buf);
    buf = nullptr;
    record_loader_stop() = u32(record_loader_stop()) - 1;
}

// @gow1 001b268c @gow2 002a6438
void bank_load_begin(void* data, u8 owned) {
    g_006cfe0c[4] = owned;
    *reinterpret_cast<bep<void>*>(g_006cfe0c) = data;
    record_loader_stop() = u32(record_loader_stop()) + 1;
}

// @gow1 001b26b4 @gow2 002a6460
void bank_file_swap(BankFile* f) {
    auto swap = [](be<u32>& w) {
        const u32 v = w;
        w = (v >> 24) | ((v >> 8) & 0xff00) | ((v & 0xff00) << 8) | (v << 24);
    };
    swap(*reinterpret_cast<be<u32>*>(&f->count));
    for (s32 i = 0; i < s32(f->count); ++i) swap(f->sounds[i].index);
}

// @gow1 001b6b08 @gow2 002aabc8
void sound_context_push(u32 v) {
    auto& index = *reinterpret_cast<be<s32>*>(g_006cffa0 + 8);
    index = s32(index) - 1;
    ptr<be<u32>>(*reinterpret_cast<be<u32>*>(g_006cffa0 + 4))[s32(index)] = v;
}
// @gow1 001b6b30 @gow2 002aa798
void sound_context_pop() {
    auto& index = *reinterpret_cast<be<s32>*>(g_006cffa0 + 8);
    index = s32(index) + 1;
}

}
