#include "gow1/fx/fx_tail.h"

namespace gowc::fx {

AssetLogGlobals g_asset_log{};   // @gow1 0081060c @gow2 006b89f8

// @gow1 002c0d88 @gow2 001e3f60 @gow1 00173d5c @gow2 000567b0 @gow1 0041e1e4 @gow2 0046d11c @gow1 0041e1f0 @gow2 0046d128 @gow1 0041e4b8 @gow2 0046d3f0 @gow1 0041e4c4 @gow2 0046d3fc @gow1 00426bf8 @gow2 00475b30 @gow1 00426c04 @gow2 00475b3c @gow1 00426f24 @gow2 00475e5c @gow1 00426f30 @gow2 00475e68
void zero_word(be<u32>* p) { *p = 0; }

// @gow1 002c0da0 @gow2 001e3f78
void fx_tail_nop() {}

// @gow1 002c0da8 @gow2 001e3f80
void pair_with_shared(void* out, void* a, void* b, const render::SharedPtr<void>* src) {
    struct Out {
        bep<void> a;                    // +0x00
        bep<void> b;                    // +0x04
        render::SharedPtr<void> ptr;    // +0x08
    };
    auto* o = static_cast<Out*>(out);
    o->a = a;
    o->ptr.px = src->px;
    o->b = b;
    o->ptr.pn = src->pn;
    if (render::SharedCount* pn = o->ptr.pn.get()) render::shared_add_ref(pn);
}

// @gow1 002c0de8 @gow2 001e3fc0
void asset_log_set_flag(u8 v) { g_asset_log.flag = v; }
// @gow1 002c0df4 @gow2 001e3fcc
u8 asset_log_flag() { return g_asset_log.flag; }
// @gow1 002c0e00 @gow2 001e3fd8
void asset_log_set_level(s32 v) { g_asset_log.level = v; }
// @gow1 002c0e0c @gow2 001e3fe4
s32 asset_log_level() { return g_asset_log.level; }

}
