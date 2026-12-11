#pragma once
#include "gowc/types.h"

namespace gowc::engine {

struct SoundEntry {
    be<u32> header;  // 0x00
    be<u32> sound;   // 0x04
};
GOWC_SIZE(SoundEntry, 8);

struct BankFileSound {
    char name[0x18];         // 0x00
    be<u32> index;           // 0x18
};
struct BankFile {
    u8 _00[4];
    be<s32> count;           // 0x04
    BankFileSound sounds[1]; // 0x08
};

void entry_set_handle(u32 handle, SoundEntry* e);
void bank_load_done();
void bank_load_begin(void* data, u8 owned);
void bank_file_swap(BankFile* f);
be<u32>& record_loader_stop();

}
