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

void entry_set_handle(u32 handle, SoundEntry* e);   // 0x1b26ac
void bank_load_done();                              // 0x1b3714
void bank_load_begin(void* data, u8 owned);         // 0x1b268c
void bank_file_swap(BankFile* f);                   // 0x1b26b4
be<u32>& record_loader_stop();

}
