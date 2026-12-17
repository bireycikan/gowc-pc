#include "gow1/render/gs_layout.h"

namespace gowc::render {

namespace {

constexpr u32 kPages = 0x200;
constexpr u32 kRGB = 0, kLo = 0x200, kHi = 0x400;

be<u32>& mw(u32 i) { return vram_word(i); }

be<u32>& cursor(int i) { return g_gs_vram.cursors[i]; }

u32 used(u32 p) { return u32(mw(kRGB + p)) | u32(mw(kLo + p)) | u32(mw(kHi + p)); }

u64 window(u32 p) {
#if GOWC_GAME == 1
    return (u64(used(p + 1)) << 32) | used(p);
#else
    return (u64(u32(mw(kRGB + p + 1)) | u32(mw(kLo + p + 1))) << 32) | (u32(mw(kRGB + p)) | u32(mw(kLo + p)));
#endif
}

#if GOWC_GAME == 2
u64 window_of(u32 map, u32 p) { return (u64(u32(mw(map + p + 1))) << 32) | u32(mw(map + p)); }

template <class Win>
s32 search_pages(const be<u32>* t, s32 n, u32 p, Win win) {
    const u32 last = kPages - u32(n);
    if (p >= last) return -1;
    do {
        for (u32 s = 0; s < 32; ++s) {
            if ((u64(u32(t[0])) << s) & win(p)) continue;
            if (u32(n) < 2) return s32(p * 32 + s);
            for (u32 i = 1;; ++i) {
                if ((u64(u32(t[i])) << s) & win(p + i)) break;
                if (i + 1 == u32(n)) return s32(p * 32 + s);
            }
        }
    } while (++p != last);
    return -1;
}
#endif

bool no_free_run4(u32 p) {
    u64 z = (window(p) << 1) | 1;
    z |= z << 1;
    z |= z << 2;
    return u32(z >> 4) == 0xffffffffu;
}

void mark_map(u32 map, u32 base, const be<u32>* t, s32 n) {
    const u32 p = base >> 5, sh = base & 31;
    for (u32 i = 0; i < u32(n); ++i) {
        const u32 v = t[i];
        mw(map + p + i) = u32(mw(map + p + i)) | (v << sh);
        if (sh) mw(map + p + i + 1) = u32(mw(map + p + i + 1)) | (v >> (32 - sh));
    }
}

#if GOWC_GAME == 1
bool fits(const be<u32>* t, s32 n, s32 b, u32 a, u32 b2) {
    const u32 p = u32(b >> 5), sh = u32(b) & 31;
    for (u32 i = 0; i < u32(n); ++i) {
        const u32 lo = u32(t[i]) << sh;
        const u32 hi = sh ? u32(t[i]) >> (32 - sh) : 0;
        if ((lo & mw(a + p + i)) || (hi & mw(a + p + i + 1))) return false;
        if (b2 != ~0u && ((lo & mw(b2 + p + i)) || (hi & mw(b2 + p + i + 1)))) return false;
    }
    return true;
}

s32 find_blocks(const be<u32>* t, s32 n, s32 page, u32 a, u32 b2) {
    s32 b = s32(u32(page) << 5);
    if (b > 0x3fff) return -1;
    u32 end = u32(b) + (u32(n) << 5);
    if (end > 0x4000) return -1;
    if (n == 0) return b;
    for (;;) {
        if (fits(t, n, b, a, b2)) return b;
        if (b == 0x3fff) return -1;
        ++b;
        if (++end > 0x4000) return -1;
    }
}
#endif

template <class Full>
s32 advance(int c, Full full) {
    s32 p = s32(cursor(c));
    if (p <= 0x1ff && full(u32(p))) {
        do ++p;
        while (p < s32(kPages) && full(u32(p)));
    }
    cursor(c) = u32(p);
    return p;
}

}

// @gow1 001833d0 @gow2 00278e74
void vram_mark(u32 base, const be<u32>* t, s32 n) {
    mark_map(kRGB, base, t, n);
    mark_map(kLo, base, t, n);
#if GOWC_GAME == 1
    mark_map(kHi, base, t, n);
#endif
}

// @gow1 001834e4 @gow2 00278f48
void vram_mark_rgb(u32 base, const be<u32>* t, s32 n) { mark_map(kRGB, base, t, n); }

// @gow1 001835b0 @gow2 00279014
void vram_mark_alpha(u32 base, const be<u32>* t, s32 n) {
    mark_map(kLo, base, t, n);
#if GOWC_GAME == 1
    mark_map(kHi, base, t, n);
#endif
}

#if GOWC_GAME == 1
// @gow1 0018368c
void vram_mark_nibble(u32 base, const be<u32>* t, s32 n, s32 half) { mark_map(u32(half) << 9, base, t, n); }
#endif

// @gow1 00183768 @gow2 002790cc
s32 vram_find(const be<u32>* t, s32 n) {
    u32 p;
    if ((u32(t[0]) & 0xf) == 0xf) {
        p = cursor(1);
        if (p <= 0x1ff) {
            while (no_free_run4(p))
                if (++p == kPages) break;
        }
        cursor(1) = p;
    } else {
        p = cursor(0);
        if (p <= 0x1ff && used(p) == 0xffffffffu) {
            do ++p;
            while (p < kPages && used(p) == 0xffffffffu);
        }
        cursor(0) = p;
        if (p > u32(cursor(1))) cursor(1) = p;
    }
#if GOWC_GAME == 1
    const u32 last = kPages - u32(n);
    if (p >= last) return -1;
    for (; p != last; ++p) {
        for (u32 s = 0; s < 32; ++s) {
            u32 i = 0;
            for (; i < u32(n); ++i)
                if ((u64(u32(t[i])) << s) & window(p + i)) break;
            if (i >= u32(n)) return s32(p * 32 + s);
        }
    }
    return -1;
#else
    return search_pages(t, n, p, window);
#endif
}

// @gow1 00183ab8 @gow2 002794ac
s32 vram_find_rgb(const be<u32>* t, s32 n) {
    const s32 p = advance(2, [](u32 q) { return u32(mw(kRGB + q)) == 0xffffffffu; });
#if GOWC_GAME == 1
    return find_blocks(t, n, p, kRGB, ~0u);
#else
    return search_pages(t, n, u32(p), [](u32 q) { return window_of(kRGB, q); });
#endif
}

// @gow1 00183c50 @gow2 00279698
s32 vram_find_alpha(const be<u32>* t, s32 n) {
#if GOWC_GAME == 1
    const s32 p = advance(3, [](u32 q) {
        return u32(mw(kLo + q)) == 0xffffffffu && u32(mw(kHi + q)) == 0xffffffffu;
    });
    return find_blocks(t, n, p, kLo, kHi);
#else
    const s32 p = advance(3, [](u32 q) { return u32(mw(kLo + q)) == 0xffffffffu; });
    return search_pages(t, n, u32(p), [](u32 q) { return window_of(kLo, q); });
#endif
}

#if GOWC_GAME == 1
// @gow1 00183ea4
s32 vram_find_nibble(const be<u32>* t, s32 n, s32 half) {
    const u32 map = u32(half) << 9;
    const s32 p = advance(half == 1 ? 4 : 5, [map](u32 q) { return u32(mw(map + q)) == 0xffffffffu; });
    return find_blocks(t, n, p, kRGB, map);
}
#endif

namespace {
void clear_map(u32 map, s32 base, const be<u32>* t, s32 n) {
    const s32 bits = n << 5;
    for (s32 i = 0; i < bits; ++i) {
        if (!(u32(t[i >> 5]) & (1u << (i & 31)))) continue;
        const s32 b = i + base;
        be<u32>& w = mw(map + u32(b >> 5));
        w = u32(w) & ~(1u << (b & 31));
    }
}
}

// @gow1 00185558 @gow2 0027acdc
void vram_release(s32 base, s16 w, s16 h, u16 psm) {
    be<s32> n;
    const be<u32>* t = gs_block_table(w, h, psm, &n, 0, 1);
    switch (psm) {
    case 0x00: case 0x02: case 0x0a: case 0x13: case 0x14: case 0x30: case 0x32: case 0x3a:
        clear_map(kRGB, base, t, n);
        clear_map(kLo, base, t, n);
#if GOWC_GAME == 1
        clear_map(kHi, base, t, n);
#endif
        cursor(1) = 0u;
        cursor(0) = 0u;
        break;
    case 0x01: case 0x31:
        clear_map(kRGB, base, t, n);
        cursor(2) = 0u;
        break;
    case 0x1b:
        clear_map(kLo, base, t, n);
#if GOWC_GAME == 1
        clear_map(kHi, base, t, n);
#endif
        cursor(3) = 0u;
        break;
#if GOWC_GAME == 1
    case 0x24:
        clear_map(kLo, base, t, n);
        cursor(4) = 0u;
        break;
    case 0x2c:
        clear_map(kHi, base, t, n);
        cursor(5) = 0u;
        break;
#endif
    default:
        break;
    }
}

}
