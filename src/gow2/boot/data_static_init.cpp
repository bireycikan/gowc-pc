#include "gowc/types.h"
#include "gow1/platform/media.h"
#include "gow1/platform/pad_state.h"
#include "engine/mem/heap.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/rb_tree.h"
#include "gow2/engine/dyna_desc.h"

extern "C" {
extern gowc::u8 g_00822910[0x44];
extern gowc::u8 g_008226f0[0x8c];
extern gowc::u8 g_00822544[];
extern gowc::u8 g_0082253c[0x108];
extern gowc::u8 g_00822428[0x6c];
extern gowc::u8 g_00821ea4[0x108];
extern gowc::u8 g_00821e80[0x24];
extern gowc::u8 g_00821cd4[0xb8];
extern gowc::u8 g_007f3fe8[4];
extern gowc::u8 g_007eec70[0x94];
extern gowc::u8 g_007f2e3c[8];
extern gowc::u8 g_007f0e38[0x3c];
extern gowc::u8 g_007f0794[0x14];
}

namespace gowc::engine {
struct HeapArrayVt;
extern const HeapArrayVt g_class8_array_vt, g_class8_array_base_vt, g_class8_array_root_vt;
}

namespace gowc::boot {

namespace {
be<u32>& word(u8* base, u32 off) { return *reinterpret_cast<be<u32>*>(base + off); }
be<u16>& half(u8* base, u32 off) { return *reinterpret_cast<be<u16>*>(base + off); }
be<f32>& real(u8* base, u32 off) { return *reinterpret_cast<be<f32>*>(base + off); }
void empty_list(u8* head) {
    u32 self = u32(uintptr_t(head));
    word(head, 4) = self;
    word(head, 0) = self;
}
u32 addr(const void* p) { return u32(uintptr_t(p)); }
}

// @gow2 002baae8
static void init_002baae8(int i, int p) {
    if (i != 1 || p != 0xffff) return;
    g_00822910[0x40] = 0xff;
}
// @gow2 002bab10
void data_static_init_002bab10() { init_002baae8(1, 0xffff); }

// @gow2 002b97d4
static void init_002b97d4(int i, int p) {
    u8* b = g_008226f0;
    if (i == 1) {
        if (p != 0xffff) return;
        media::file_construct(reinterpret_cast<media::File*>(b + 0x64));
        half(b, 0x7e) = 0xffff;
        word(b, 0x80) = 0;
        b[0x84 + 0x17] = 0;
        for (u32 k = 0; k < 0x17; ++k) b[0x84 + k] = 0;
        half(b, 0x7c) = 0xffff;
    } else if (i == 0 && p == 0xffff) {
        media::file_destruct(reinterpret_cast<media::File*>(b + 0x64));
    }
}
// @gow2 002b98f4
void data_static_init_002b98f4() { init_002b97d4(1, 0xffff); }
// @gow2 002b98e4
void data_static_term_002b98e4() { init_002b97d4(0, 0xffff); }

// @gow2 002b5240
static void pads_init_002b5240(int i, int p) {
    if (i != 1 || p != 0xffff) return;
    auto* pads = reinterpret_cast<media::PadState*>(g_0082253c + 8);
    for (u32 k = 0; k < 2; ++k) media::pad_reset(&pads[k]);
}
// @gow2 002b52b8
void pads_static_init_002b52b8() { pads_init_002b5240(1, 0xffff); }

// @gow2 002b2b3c
static void init_002b2b3c(int i, int p) {
    if (i != 1 || p != 0xffff) return;
    static const u32 a[12] = {3, 0x200, 0x1c0, 0x200, 0x1c0, 1, 0, 0x31, 2, 0, 0x141414ff, 0x80808080};
    static const u32 b[12] = {1, 0x280, 0x1c0, 0x200, 0x1c0, 1, 0, 0x31, 0x50, 1, 0x141414ff, 0x80808080};
    for (u32 k = 0; k < 12; ++k) {
        word(g_00822428, 0x04 + 4 * k) = a[k];
        word(g_00822428, 0x38 + 4 * k) = b[k];
    }
    real(g_00822428, 0x34) = 1.33333337f;
    real(g_00822428, 0x68) = 1.33333337f;
}
// @gow2 002b2c54
void data_static_init_002b2c54() { init_002b2b3c(1, 0xffff); }
// @gow2 002b2c44
void data_static_term_002b2c44() { init_002b2b3c(0, 0xffff); }

// @gow2 002ab130
static void init_002ab130(int i, int p) {
    auto* root = reinterpret_cast<bep<engine::RbNode>*>(g_00821ea4 + 0x104);
    if (i == 1) {
        if (p == 0xffff) word(g_00821ea4, 0x104) = 0;
    } else if (i == 0 && p == 0xffff) {
        if (u32 n = word(g_00821ea4, 0x104)) engine::rb_free_subtree(root, ptr<engine::RbNode>(n));
    }
}
// @gow2 002ab1cc
void data_static_init_002ab1cc() { init_002ab130(1, 0xffff); }
// @gow2 002ab1bc
void data_static_term_002ab1bc() { init_002ab130(0, 0xffff); }

// @gow2 002aabf0
static void init_002aabf0(int i, int p) {
    u8* o = g_00821e80;
    if (i == 1) {
        if (p != 0xffff) return;
        void* data = mem::alloc(0x40);
        word(o, 4) = addr(data);
        word(o, 8) = 0x10;
        word(o, 0xc) = 0x10;
        engine::dyna_desc_init(o + 0x10, engine::name_hash("stdDynaStringNode", 0), 8, 4);
    } else if (i == 0 && p == 0xffff) {
        if (u32 n = word(o, 0x20)) engine::rb_free_subtree(reinterpret_cast<bep<engine::RbNode>*>(o + 0x20), ptr<engine::RbNode>(n));
        if (u32 n = word(o, 0x1c)) engine::rb_free_subtree(reinterpret_cast<bep<engine::RbNode>*>(o + 0x1c), ptr<engine::RbNode>(n));
        if (u32 data = word(o, 4)) mem::free_checked(ptr<void>(data));
    }
}
// @gow2 002aace8
void data_static_init_002aace8() { init_002aabf0(1, 0xffff); }
// @gow2 002aacd8
void data_static_term_002aacd8() { init_002aabf0(0, 0xffff); }

// @gow2 002a6584
static void header_init_002a6584(u8* h, u32 kind) {
    word(h, 4) = 0;
    word(h, 0) = (kind << 16) | 0x15;
}
// @gow2 002a6858
static void init_002a6858(int i, int p) {
    if (i != 1 || p != 0xffff) return;
    empty_list(g_00821cd4 + 0xa8);
    header_init_002a6584(g_00821cd4 + 0xb0, 1);
}
// @gow2 002a688c
void data_static_init_002a688c() { init_002a6858(1, 0xffff); }

// @gow2 0028e070
static void init_0028e070(int i, int p) {
    if (i == 1 && p == 0xffff) word(g_007f3fe8, 0) = 0;
}
// @gow2 0028e098
void data_static_init_0028e098() { init_0028e070(1, 0xffff); }

// @gow2 0027f574
static void init_0027f574(int i, int p) {
    u8* head = g_007f2e3c;
    if (i == 1) {
        if (p == 0xffff) empty_list(head);
    } else if (i == 0 && p == 0xffff) {
        const u32 self = addr(head);
        for (u32 n = word(head, 0); n != self;) {
            const u32 next = *ptr<be<u32>>(n);
            mem::pool_free(mem::g_heaps.pool_12, ptr<void>(n));
            n = next;
        }
        empty_list(head);
    }
}
// @gow2 0027f648
void data_static_init_0027f648() { init_0027f574(1, 0xffff); }
// @gow2 0027f638
void data_static_term_0027f638() { init_0027f574(0, 0xffff); }

// @gow2 002775a0
static void init_002775a0(int i, int p) {
    u8* o = g_007f0e38 + 0x24;
    if (i == 1) {
        if (p != 0xffff) return;
        mem::Heap* heap = mem::heap_current();
        word(g_007f0e38, 0x30) = addr(heap);
        word(g_007f0e38, 0x38) = 0;
        word(o, 0) = addr(&engine::g_class8_array_vt);
        word(o, 8) = 0;
        word(o, 4) = 0;
        word(o, 0x10) = 0;
    } else if (i == 0 && p == 0xffff) {
        word(o, 0) = addr(&engine::g_class8_array_vt);
        word(o, 0) = addr(&engine::g_class8_array_base_vt);
        if (u32 data = word(o, 8)) mem::free_checked(ptr<void>(data));
        word(o, 0) = addr(&engine::g_class8_array_root_vt);
    }
}
// @gow2 00277674
void data_static_init_00277674() { init_002775a0(1, 0xffff); }
// @gow2 00277664
void data_static_term_00277664() { init_002775a0(0, 0xffff); }

// @gow2 00265d04
static void init_00265d04(int i, int p) {
    if (i == 1 && p == 0xffff) g_007f0794[0x10] = 0xff;
}
// @gow2 00265d2c
void data_static_init_00265d2c() { init_00265d04(1, 0xffff); }

// @gow2 00252258
static void init_00252258(int i, int p) {
    if (i == 1 && p == 0xffff) gow2::empty_list(g_007eec70 + 0x8c);
}
// @gow2 00252284
void data_static_init_00252284() { init_00252258(1, 0xffff); }

}

namespace gowc::engine {

namespace {
be<u32>& boot_word(u8* base, u32 off) { return *reinterpret_cast<be<u32>*>(base + off); }
}

// @gow2 002ab1dc @gow2 002ab0d8
void dyna_desc_init(u8* d, u32 hash, u32 size, u32 align) {
    boot_word(d, 0) = hash;
    boot_word(d, 0x10) = 0;
    boot_word(d, 0xc) = 0;
    boot_word(d, 8) = align;
    boot_word(d, 4) = size + (align - size % align) % align;
    const u8 n = g_00821ea4[0];
    g_00821ea4[0] = u8(n + 1);
    boot_word(g_00821ea4, 4 + 4 * n) = u32(uintptr_t(d));
}

}
