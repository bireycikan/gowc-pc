#include <utility>

#include "gowc/types.h"

extern "C" {
extern gowc::u8 g_006b9acc[];
}

namespace gowc::engine {

namespace {

void swap16(u8* p) { std::swap(p[0], p[1]); }
void swap32(u8* p) {
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}
u16 rd16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
u32 rd32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }

u8* offset18(u8* base, u16 hi, u16 lo) { return base + (((u32(hi) << 2) & 0x30000) | lo); }

void swap_descriptor(u8* d) {
    swap16(d + 2);
    const u32 n = d[0];
    for (u32 i = 0; i < n; ++i) swap16(d + 4 + 2 * i);
}

void swap_run(u8* p, u32 n, u32 elem) {
    if (elem == 2) {
        for (u32 i = 0; i < n; ++i) swap16(p + 2 * i);
    } else if (elem == 4) {
        for (u32 i = 0; i < n; ++i) swap32(p + 4 * i);
    }
}

void swap_channels(u8* anim, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        u8* c = anim + 0x60 + i * 0x10;
        swap32(c + 0x08);
        swap16(c + 0x02);
        swap16(c + 0x04);
        swap32(c + 0x0c);
        swap16(c + 0x06);
    }
}

void swap_key_fields(u8* key) {
    swap16(key + 0x0);
    swap16(key + 0x4);
    swap16(key + 0x6);
    swap16(key + 0x8);
    swap16(key + 0xa);
}

void swap_key_to_native(u8* key, u32 elem) {
    swap_key_fields(key);
    u8* base = key + (u32(key[3]) << 16);
    const u16 count = rd16(key + 4);
    if (count != 0) {
        if (count == 0xffff && rd16(key + 6) == 0xffff) return;
        const u8* desc = g_006b9acc;
        if (key[2] & 2) {
            u8* d = offset18(base, rd16(key + 8), rd16(key + 0xa));
            swap_descriptor(d);
            desc = d;
        }
        if (elem <= 1) return;
        if (key[2] & 1) {
            if (elem == 2) return;
            elem >>= 1;
        }
        swap_run(offset18(base, rd16(key + 8), rd16(key + 0xa)) + rd16(desc + 2), u32(count) * desc[1], elem);
        return;
    }

    u8* t = offset18(base, rd16(key + 8), rd16(key + 0xa));
    const u32 total = t[1];
    for (u32 s = 0; s < total; ++s) {
        u8* seg = t + 2 + 8 * s;
        swap16(seg + 0);
        swap16(seg + 2);
        swap16(seg + 4);
        swap16(seg + 6);
    }
    const u8* desc = g_006b9acc;
    if (key[2] & 2) {
        u8* d = t + 2 + t[1] * 8;
        swap_descriptor(d);
        desc = d;
    }
    const u32 halves = t[0];
    const u32 all = t[1];
    const u8* segs = t + 2;
    for (u32 s = 0; s < halves; ++s) {
        if (elem <= 2) continue;
        const u8* seg = segs + 8 * s;
        swap_run(offset18(base, rd16(seg + 4), rd16(seg + 6)) + rd16(desc + 2), u32(rd16(seg)) * desc[1], elem >> 1);
    }
    for (u32 s = halves; s < all; ++s) {
        if (elem <= 1) continue;
        const u8* seg = segs + 8 * s;
        swap_run(offset18(base, rd16(seg + 4), rd16(seg + 6)) + rd16(desc + 2), u32(rd16(seg)) * desc[1], elem);
    }
}

}

// @gow2 00224b74
void anim_entry_swap2(u8* e, s32) {
    swap32(e + 4);
    swap16(e + 0);
}

// @gow2 00224fc8
void anim_swap2(u8* anim, s32 to_native) {
    for (u32 off : {0x00u, 0x04u, 0x0cu, 0x10u, 0x14u}) swap32(anim + off);
    for (u32 off : {0x18u, 0x1au, 0x1cu, 0x1eu}) swap16(anim + off);
    for (u32 off : {0x20u, 0x3cu, 0x40u}) swap32(anim + off);
    for (u32 i = 0; i < 7; ++i) swap32(anim + 0x44 + 4 * i);

    if (to_native) {
        swap32(anim + 0x08);
        const u32 count = rd32(anim + 0x08);
        swap_channels(anim, count);
        for (u32 i = 0; i < rd32(anim + 0x08); ++i) {
            u8* c = anim + 0x60 + i * 0x10;
            const u32 keys = rd16(c + 0x02);
            for (u32 j = 0; j < keys; ++j) {
                u8* key = anim + rd32(c + 0x08) + 12 * j;
                if (c[0] == 0x10) swap_key_fields(key);
                else swap_key_to_native(key, rd16(c + 0x06));
            }
        }
        return;
    }
    const u32 count = rd32(anim + 0x08);
    for (u32 i = 0; i < count; ++i) {
        u8* c = anim + 0x60 + i * 0x10;
        const u32 keys = rd16(c + 0x02);
        for (u32 j = 0; j < keys; ++j) {
            u8* key = anim + rd32(c + 0x08) + 12 * j;
            if (c[0] == 0x10) swap_key_fields(key);
            else swap16(key);
        }
    }
    swap_channels(anim, rd32(anim + 0x08));
    swap32(anim + 0x08);
}

// @gow2 00225bb8
void anim_group_swap2(u8* group, s32 to_native) {
    for (u32 off : {0x00u, 0x04u, 0x10u, 0x2cu, 0x30u}) swap32(group + off);
    if (to_native) {
        swap32(group + 0x0c);
        const u32 count = rd32(group + 0x0c);
        for (u32 i = 0; i < count; ++i) swap32(group + 0x34 + 4 * i);
        swap32(group + 0x08);
        if (rd32(group + 0x08) & 0x20000) return;
        for (u32 i = 0; i < rd32(group + 0x0c); ++i) anim_swap2(group + rd32(group + 0x34 + 4 * i), to_native);
        return;
    }
    if (!(rd32(group + 0x08) & 0x20000)) {
        const u32 count = rd32(group + 0x0c);
        for (u32 i = 0; i < count; ++i) anim_swap2(group + rd32(group + 0x34 + 4 * i), 0);
    }
    swap32(group + 0x08);
    const u32 count = rd32(group + 0x0c);
    for (u32 i = 0; i < count; ++i) swap32(group + 0x34 + 4 * i);
    swap32(group + 0x0c);
}

// @gow2 00225ec4
void anim_record_group_swap2(u8* record, s32 to_native) {
    swap32(record + 8);
    anim_group_swap2(record + 0xc, to_native);
}

// @gow2 00225ef8
void anim_record_swap2(u8* record, s32 to_native) {
    swap32(record + 0x08);
    swap32(record + 0x0c);
    swap32(record + 0x14);
    u8* table = record + 0x18;
    if (to_native) {
        swap16(record + 0x12);
        u32 groups = rd16(record + 0x12);
        for (u32 i = 0; i < groups; ++i) swap32(table + 4 * i);
        u8* entries = table + 4 * rd16(record + 0x12);
        swap16(record + 0x10);
        const u32 n = rd16(record + 0x10);
        for (u32 i = 0; i < n; ++i) anim_entry_swap2(entries + 8 * i, to_native);
        groups = rd16(record + 0x12);
        for (u32 i = 0; i < groups; ++i) anim_group_swap2(ptr<u8>(addr_of(record) + rd32(table + 4 * i)), to_native);
        return;
    }
    const u32 n = rd16(record + 0x10);
    u8* entries = table + 4 * rd16(record + 0x12);
    for (u32 i = 0; i < n; ++i) anim_entry_swap2(entries + 8 * i, 0);
    swap16(record + 0x10);
    const u32 groups = rd16(record + 0x12);
    for (u32 i = 0; i < groups; ++i) anim_group_swap2(ptr<u8>(addr_of(record) + rd32(table + 4 * i)), 0);
    for (u32 i = 0; i < groups; ++i) swap32(table + 4 * i);
    swap16(record + 0x12);
}

}
