#pragma once
#include "gow1/render/shared_count.h"
#include "gowc/types.h"

namespace gowc::fx {

struct AssetLogGlobals {
    u8 flag;          // +0x00
    u8 _01[3];
    be<s32> level;    // +0x04
    u8 ios_init;      // +0x08
    u8 winit;         // +0x09
    u8 _0a[2];
};
GOWC_SIZE(AssetLogGlobals, 0x0c);
extern AssetLogGlobals g_asset_log;

void zero_word(be<u32>* p);
void fx_tail_nop();
void pair_with_shared(void* out, void* a, void* b, const render::SharedPtr<void>* src);
void asset_log_set_flag(u8 v);
u8 asset_log_flag();
void asset_log_set_level(s32 v);
s32 asset_log_level();

}
