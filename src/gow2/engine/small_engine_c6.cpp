#include "gowc/types.h"
#include "engine/mem/heap.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::u8 g_00821cd4[0xb8];
extern gowc::u8 g_007f0794[0x14];
extern gowc::u8 g_00821ea4[0x108];
extern gowc::u8 g_006ba030[];
}
namespace gowc::render { void gs_reg_cache_flush_c13(u32 cache, u32 eop); }   // 0x265d3c

namespace gowc::engine {
f32 obj_time_rate2(ObjHdr* o, s32 group);              // 0x24be88
mem::Pool* dyna_pool_find(u8* desc, mem::Heap* heap);  // 0x2abbb8
void dyna_descs_reset_c12(u32 node);                   // 0x2ab654
namespace {
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
void set_word(void* p, u32 off, u32 v) { *reinterpret_cast<be<u32>*>(static_cast<u8*>(p) + off) = v; }
be<u16>& half(void* p, u32 off) { return *reinterpret_cast<be<u16>*>(static_cast<u8*>(p) + off); }
}

// @gow2 002a64e0
u32 entry8_at_30_c6(const u8* o, u32 i) { return word(o, 0x30) + i * 8; }
// @gow2 0025732c
void array58_set_c6(const u8* o, u32 i, u32 v) { *ptr<be<u32>>(word(o, 0x58) + i * 4) = v; }
// @gow2 00282dc0
u32 record_d0_at_c6(const u8* o, u32 i) { return word(ptr<u8>(word(o, 0xdc)), 4) + i * 0xd0; }

// @gow2 002a36dc
void half_9c_set_c6(u8* o, u32 v, u32 k) {
    const u32 sh = k * 16;
    set_word(o, 0x9c, (word(o, 0x9c) & (0xffff0000u >> sh)) | (v << sh));
}

// @gow2 002a361c
void sound_obj_set_mode_c6(u8* o, u32 mode) {
    if (word(o, 0x94) == mode && mode != 0) half(o, 0xcc) = 0;
    set_word(o, 0x94, mode);
}

// @gow2 002ba9c8
u32 slots50_count_c6(const u8* o) {
    u32 n = 0;
    for (u32 i = 0; i < 16; ++i) {
        if (word(o, 0x50 + 4 * i) == 0) break;
        ++n;
    }
    return n;
}

// @gow2 002caf7c
void reset_da_c6(u8* o) {
    half(o, 0xda) = 0xffff;
    half(o, 0xdc) = 0xffff;
    const u32 at = addr_of(o) + 0x44;
    const u32 off = word(o, 0x44);
    const u32 blk = off ? at + off : 0;
    half(o, 0xde) = u16(*ptr<be<u16>>(blk + 8));
}

// @gow2 002781ec
void flags_c_pair_c6(u8* o, u32 v, u32 on) {
    if (on)
        set_word(o, 0xc, v | ((v & 0x40000055u) << 1));
    else
        set_word(o, 0xc, v & 0x7fffff55u);
}

// @gow2 002a4bc0
void ring70_mark_c6(u8* o) {
    half(o, 0xba) = u16(half(o, 0xba) | 0x4000);
    const u32 head = addr_of(o) + 0x70;
    for (u32 n = word(o, 0x70); n != head;) {
        u8* node = ptr<u8>(n);
        n = word(node, 0);
        half(node, 8) = u16(half(node, 8) | 0x4000);
    }
}

// @gow2 002ba980
u32 slots50_has_c6(const u8* o, u32 v) {
    for (u32 i = 0; i < 16; ++i) {
        const u32 w = word(o, 0x50 + 4 * i);
        if (w == 0) return 0;
        if (w == v) return 1;
    }
    return 0;
}

// @gow2 0024bf1c
const char* obj_def_name_c6(const u8* o) {
    if (*reinterpret_cast<const be<u16>*>(o + 2) == 1) return ptr<const char>(word(o, 0x1c) + 8);
    const u32 parent = word(o, 0x18);
    if (!parent) return "NULL";
    return ptr<const char>(word(ptr<u8>(parent), 0x1c) + 8);
}

// @gow2 002ab840
void dyna_tree_free_c6() {
    if (const u32 root = word(g_00821ea4, 0x104)) dyna_descs_reset_c12(root);
    set_word(g_00821ea4, 0x104, 0);
}

// @gow2 00238088
void* bone_data_alloc_c6(const u8* level) {
    mem::Pool* p = dyna_pool_find(g_006ba030, ptr<mem::Heap>(word(level, 0x9c)));
    return p ? mem::pool_alloc(p) : nullptr;
}

// @gow2 00227620
f32 channel_rate_scaled_c6(const u8* ch) {
    u8* o = ptr<u8>(word(ptr<u8>(word(ch, 0x24)), 0x14));
    const f32 rate = f32(*reinterpret_cast<const be<f32>*>(o + 0x2c));
    const s32 group = s16(u16(*reinterpret_cast<const be<u16>*>(o + 0x2a)));
    return rate * obj_time_rate2(reinterpret_cast<ObjHdr*>(o), group);
}

// @gow2 00428c38
void sound_settings_set_a0_c6(u32 v) {
    set_word(g_00821cd4, 0x9c, 0);
    set_word(g_00821cd4, 0xa0, v);
}
// @gow2 002a66a8
s32 sound_settings_44_c6() { return s32(f32(*reinterpret_cast<const be<f32>*>(g_00821cd4 + 0x44))); }
// @gow2 002a67f4
void sound_settings_float_set_c6(s32 i, s32 v) {
    *reinterpret_cast<be<f32>*>(g_00821cd4 + 8 + 4 * i) = f32(f64(s64(v)));
}

// @gow2 0026630c
void context_run_c6(u32 arg) {
    const s32 idx = s8(g_007f0794[0x10]);
    const u32 ctx = word(g_007f0794, u32(idx * 4));
    const u8* c = ptr<u8>(ctx);
    const u64 a = *reinterpret_cast<const be<u64>*>(c + 0x630);
    const u64 b = *reinterpret_cast<const be<u64>*>(c + 0x638);
    if (a + b == 0) return;
    render::gs_reg_cache_flush_c13(ctx, arg);
}

}
