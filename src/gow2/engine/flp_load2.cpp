#include <cstring>
#include <initializer_list>
#include <string>

#include "engine/engine/flp_io.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_007f0e38[0x3c];
}

namespace gowc::xml {
struct File;
}
namespace gowc::ps3std {
s32 fseek_f(xml::File* f, s32 offset, s32 whence);         // @lib gow2 0036a870
s32 ftell_f(xml::File* f);                                  // @lib gow2 0036a8e4
u32 fwrite_f(const void* p, u32 size, u32 n, xml::File* f); // @lib gow2 0036a940
}

namespace gowc::engine {

using namespace flp;

struct FlpMovie2 {
    be<u32> magic;    // 0x00
    bep<u8> p0;       // 0x04
    bep<u8> p1;       // 0x08
    bep<u8> p2;       // 0x0c
    bep<u8> p3;       // 0x10
    bep<u8> p4;       // 0x14
    bep<u8> p5;       // 0x18
    bep<u8> p6;       // 0x1c
    bep<u8> p7;       // 0x20
    bep<u8> p8;       // 0x24
    bep<u8> p9;       // 0x28
    bep<u8> p10;      // 0x2c
    be<u16> a, b, c, d;   // 0x30
    be<u32> n0;       // 0x38
    be<u32> n1;       // 0x3c
    be<u32> n2;       // 0x40
    be<u32> n3;       // 0x44
    be<u32> n4;       // 0x48
    be<u32> n5;       // 0x4c
    be<u32> n6;       // 0x50
    be<u16> n8;       // 0x54
    be<u16> n9;       // 0x56
    be<u16> n10;      // 0x58
    u8 _5a[2];
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(FlpMovie2, a, 0x30);
GOWC_OFFSET(FlpMovie2, n0, 0x38);
GOWC_OFFSET(FlpMovie2, n8, 0x54);
#pragma clang diagnostic pop
GOWC_SIZE(FlpMovie2, 0x5c);

namespace {

be<u32>& state_word(u32 off) { return *reinterpret_cast<be<u32>*>(g_007f0e38 + off); }

// @gow2 002729f0
void align4_2(FlpIo* s, void* dest) {
    auto* f = static_cast<xml::File*>(s->file.get());
    const u32 pos = f ? u32(ps3std::ftell_f(f)) : u32(s->cursor.get() - s->base.get());
    const u32 skip = ((-pos) & 3u) + (dest ? 4u : 0u);
    if (f) {
        if (!u32(s->load)) ps3std::fwrite_f(g_007f0e38 + 8, skip, 1, f);
        else ps3std::fseek_f(f, s32(skip), 1);
    } else {
        s->cursor = s->cursor.get() + skip;
    }
    if (u32(s->load) && dest) wp(dest, nullptr);
}

u8* slot_bytes2(FlpIo* s, u32 n, void* slot) {
    if (!u32(s->load)) return rp(slot);
    u8* p = nullptr;
    if (n) p = s->file.get() ? static_cast<u8*>(mem::alloc(n)) : s->cursor.get();
    wp(slot, p);
    return p;
}

template <class F>
void load_n2(FlpIo* s, u32 n, u32 stride, void* slot, F fn) {
    align4_2(s, nullptr);
    u8* p = slot_bytes2(s, n * stride, slot);
    for (s32 i = 0; i < s32(n); ++i) fn(s, 1, p + u32(i) * stride);
    for (s32 i = 0; i < s32(n); ++i) fn(s, 0, p + u32(i) * stride);
}

// @gow2 00272e3c
void flp_load_bytes2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u32(s, o + 4);
        return;
    }
    load_n2(s, ru32(o + 4), 1, o, load_d2bc);
}

// @gow2 00272ff8
void flp_load_action2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u16(s, o + 4);
        io_u16(s, o + 6);
        io_u16(s, o + 8);
        return;
    }
    load_n2(s, ru16(o + 6), 8, o, flp_load_bytes2);
}

// @gow2 00272b54
void flp_load_d5e4_2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u32(s, o + 4);
        io_u32(s, o + 8);
        io_u16(s, o + 0xc);
        return;
    }
    load_n2(s, ru32(o + 4), 1, o, load_d2bc);
}

// @gow2 00273290
void flp_load_frames2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u16(s, o + 4);
        io_u16(s, o + 6);
        return;
    }
    load_n2(s, ru16(o + 6), 10, o, load_c6a0);
}

// @gow2 002734cc
void flp_load_clip2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        align4_2(s, o + 4);
        io_u16(s, o + 8);
        io_u16(s, o + 0xa);
        io_u16(s, o + 0xc);
        io_u16(s, o + 0xe);
        io_u16(s, o + 0x10);
        io_u16(s, o + 0x12);
        io_u16(s, o + 0x14);
        return;
    }
    load_n2(s, ru16(o + 0xa), 8, o, flp_load_frames2);
    load_n2(s, ru16(o + 0xc), 0xc, o + 4, flp_load_action2);
}

// @gow2 00273a2c
void flp_load_e4f8_2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        align4_2(s, o + 4);
        io_u16(s, o + 8);
        return;
    }
    align4_2(s, nullptr);
    if (u32(s->load)) slot_bytes2(s, 0x18, o);
    flp_load_clip2(s, 1, rp(o));
    flp_load_clip2(s, 0, rp(o));
    load_n2(s, ru16(o + 8), 0x10, o + 4, flp_load_d5e4_2);
}

// @gow2 002741bc
void flp_load_list2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u16(s, o + 4);
        io_u16(s, o + 6);
        return;
    }
    load_n2(s, ru16(o + 6), 8, o, load_be3c);
}

// @gow2 00273c84
void flp_load_text2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        io_u32(s, o + 4);
        io_u32(s, o + 8);
        io_u32(s, o + 0xc);
        io_u32(s, o + 0x10);
        io_u16(s, o + 0x14);
        io_u16(s, o + 0x16);
        io_u32(s, o + 0x18);
        return;
    }
    load_n2(s, ru32(o + 0x18), 1, o, load_d2bc);
}

// @gow2 002743e0
void flp_load_font2(FlpIo* s, int phase, u8* o) {
    if (phase) {
        align4_2(s, o);
        align4_2(s, o + 4);
        align4_2(s, o + 8);
        align4_2(s, o + 0xc);
        io_u32(s, o + 0x10);
        io_u32(s, o + 0x14);
        io_u16(s, o + 0x18);
        io_u16(s, o + 0x1a);
        io_u16(s, o + 0x1c);
        io_u16(s, o + 0x1e);
        io_u16(s, o + 0x20);
        return;
    }
    const u16 flags = ru16(o + 0x20);
    if (flags & 2) load_n2(s, ru32(o + 0x10), 8, o, flp_load_list2);
    if (flags & 4) load_n2(s, ru32(o + 0x10), 8, o + 4, flp_load_list2);
    load_n2(s, ru32(o + 0x10), 2, o + 8, load_c5b8);
    if (ru16(o + 0x20) & 1) load_n2(s, 0x100, 2, o + 0xc, load_ca34);
    else load_n2(s, ru32(o + 0x10), 2, o + 0xc, load_ca34);
}

// @gow2 00274c48
void flp_parse2(FlpIo* s, FlpMovie2** out) {
    FlpMovie2* m;
    if (u32(s->load)) {
        if (!s->file.get()) m = reinterpret_cast<FlpMovie2*>(s->cursor.get());
        else {
            m = static_cast<FlpMovie2*>(mem::alloc(0x5c));
            m->magic = 0x1b;
        }
        *out = m;
    } else {
        m = *out;
    }
    u32 word;
    std::memcpy(&word, m, 4);
    xfer(s, &word, 4);
    if (u32(s->load)) std::memcpy(m, &word, 4);
    align4_2(s, &m->p0);
    align4_2(s, &m->p1);
    align4_2(s, &m->p2);
    align4_2(s, &m->p3);
    align4_2(s, &m->p4);
    align4_2(s, &m->p5);
    align4_2(s, &m->p6);
    align4_2(s, &m->p7);
    align4_2(s, &m->p8);
    align4_2(s, &m->p9);
    align4_2(s, &m->p10);
    io_u16(s, &m->a);
    io_u16(s, &m->b);
    io_u16(s, &m->c);
    io_u16(s, &m->d);
    io_u32(s, &m->n0);
    io_u32(s, &m->n1);
    io_u32(s, &m->n2);
    io_u32(s, &m->n3);
    io_u32(s, &m->n4);
    io_u32(s, &m->n5);
    io_u32(s, &m->n6);
    io_u16(s, &m->n8);
    io_u16(s, &m->n9);
    io_u16(s, &m->n10);

    load_n2(s, u32(m->n0), 4, &m->p0, load_c914);
    load_n2(s, u32(m->n1), 8, &m->p1, flp_load_list2);
    load_n2(s, u32(m->n2), 0x24, &m->p2, flp_load_font2);
    load_n2(s, u32(m->n3), 0x1c, &m->p3, flp_load_text2);
    load_n2(s, u32(m->n4), 0x20, &m->p4, load_cb1c);
    load_n2(s, u32(m->n5), 0xc, &m->p5, flp_load_e4f8_2);
    load_n2(s, u32(m->n6), 0x18, &m->p6, flp_load_clip2);
    align4_2(s, nullptr);
    if (u32(s->load)) slot_bytes2(s, 0x18, &m->p7);
    flp_load_clip2(s, 1, m->p7.get());
    flp_load_clip2(s, 0, m->p7.get());
    load_n2(s, u16(m->n8), 0x14, &m->p8, load_c010);
    load_n2(s, u16(m->n9), 8, &m->p9, load_c3b8);
    load_n2(s, u16(m->n10), 1, &m->p10, load_d3cc);
}

u8* action_code(u8* action) { return rp(rp(action)); }

// @gow2 00270a94
void flp_patch_jump2(u8* action, s32 b, s32 c) {
    const s32 off = c - b - 3;
    action_code(action)[b] = 0x99;
    action_code(action)[b + 1] = u8(off);
    action_code(action)[b + 2] = u8(u32(off) >> 8);
}

// @gow2 00270a38
void flp_patch_u16x2(u8* action, s32 o1, u32 v1, s32 o2, u32 v2) {
    action_code(action)[o1] = u8(v1);
    action_code(action)[o1 + 1] = u8(v1 >> 8);
    action_code(action)[o2] = u8(v2);
    action_code(action)[o2 + 1] = u8(v2 >> 8);
}

u8* vert_y(FlpMovie2* flp, u32 index) { return flp->p8.get() + index * 0x14 + 0x12; }

// PC: the Options list keeps the PS2's ten rows; the hidden ones become PC settings

u8* root_action_code(FlpMovie2* flp, u32 k) { return action_code(rp(flp->p7.get() + 4) + k * 0xc); }

u32 op_len(const u8* p) {
    switch (p[0]) {
    case 0x81: case 0x8b: case 0x8c: case 0x99: case 0x9d: return 3;
    case 0x83: return 5;
    case 0x9f: return 2;
    case 0x96: return p[1] == 0 ? 4 : 6;
    default: return 1;
    }
}

void repoint_texts(u8* code, const u8* pool, const char* from, u16 to) {
    for (u8* p = code; *p; p += op_len(p)) {
        u8* operand = p[0] == 0x96 && p[1] == 0 ? p + 2 : (p[0] == 0x8b || p[0] == 0x8c) ? p + 1 : nullptr;
        if (!operand) continue;
        const u16 off = u16(operand[0] | operand[1] << 8);
        if (off == 0xffff || std::strcmp(reinterpret_cast<const char*>(pool + off), from) != 0) continue;
        operand[0] = u8(to);
        operand[1] = u8(to >> 8);
    }
}

// PC: the string pool with the PC names added
const char* const kPcTexts[] = {"PS2_PC_AntiAliasing", "/:PS2_PC_AntiAliasing", "PS2_PC_Resolution", "PS2_PC_UnlockedFps",
                                "/:PS2_PC_UnlockedFps", "1", "PS2_PC_VSync", "/:PS2_PC_VSync"};
constexpr u32 kPcTextCount = sizeof kPcTexts / sizeof kPcTexts[0];
bool add_pc_texts(FlpMovie2* flp, u16* at) {
    const u32 old_n = u16(flp->n10);
    u32 add = 0;
    for (const char* t : kPcTexts) add += u32(std::strlen(t)) + 1;
    if (old_n + add > 0xffff) return false;
    u8* pool = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), old_n + add, 0x10));
    std::memcpy(pool, flp->p10.get(), old_n);
    u32 n = old_n;
    for (u32 i = 0; i < kPcTextCount; ++i) {
        at[i] = u16(n);
        std::strcpy(reinterpret_cast<char*>(pool + n), kPcTexts[i]);
        n += u32(std::strlen(kPcTexts[i])) + 1;
    }
    flp->p10 = pool;
    flp->n10 = u16(n);
    return true;
}

// PC: the four rows' variables changed to the PC ones
void repoint_pc_rows(u8* code, const u8* pool, const u16* at) {
    repoint_texts(code, pool, "PS2_WideScreen", at[6]);
    repoint_texts(code, pool, "/:PS2_WideScreen", at[7]);
    repoint_texts(code, pool, "PS2_ProgressiveScan", at[0]);
    repoint_texts(code, pool, "/:PS2_ProgressiveScan", at[1]);
    repoint_texts(code, pool, "/:ProgressiveScan", at[1]);
    repoint_texts(code, pool, "PS2_SoundMode", at[2]);
    repoint_texts(code, pool, "PS2_Vibration", at[3]);
    repoint_texts(code, pool, "/:PS2_Vibration", at[4]);
}

bool flp_patch_pc_shell2(FlpMovie2* flp) {
    static const u32 kInit[2] = {33, 39}, kChange[2] = {46, 47};
    for (u32 k : kChange) {
        const u8* c = root_action_code(flp, k);
        if (c[0xb3] != 0x96 || c[0xb7] != 0x9f || c[0xb9] != 0x8c || c[0xbc] != 0x96 || c[0xc4] != 0x1d || c[0xc5] != 0x99)
            return false;
    }
    u16 at[kPcTextCount];
    if (!add_pc_texts(flp, at)) return false;
    for (u32 k : {kInit[0], kInit[1], kChange[0], kChange[1]}) repoint_pc_rows(root_action_code(flp, k), flp->p10.get(), at);
    for (u32 k : kChange) {
        u8* c = root_action_code(flp, k);
        const u8 on[12] = {0x96, 0, u8(at[0]), u8(at[0] >> 8), 0x96, 0, u8(at[5]), u8(at[5] >> 8), 0x1d, 0x99, 0, 0};
        std::memcpy(c + 0xb9, on, sizeof on);
    }
    return true;
}

bool flp_patch_pc_hud2(FlpMovie2* flp) {
    u8* prog = root_action_code(flp, 19);
    if (prog[0x35] != 0x8b || prog[0x38] != 0x8c || prog[0x3b] != 0x8b || prog[0x3e] != 0) return false;
    u16 at[kPcTextCount];
    if (!add_pc_texts(flp, at)) return false;
    u8* pool = flp->p10.get();
    for (u32 k : {11u, 12u, 15u, 18u, 19u}) repoint_pc_rows(root_action_code(flp, k), pool, at);
    repoint_pc_rows(action_code(rp(flp->p6.get() + 0x1920 + 4) + 7 * 0xc), pool, at);
    const u8 on[9] = {0x96, 0, u8(at[0]), u8(at[0] >> 8), 0x96, 0, u8(at[5]), u8(at[5] >> 8), 0x1d};
    std::memcpy(prog + 0x35, on, sizeof on);
    return true;
}

// @gow2 00275dc0
void flp_patch2(ObjClass*, RecordHeader* rec, FlpMovie2* flp) {
    if (std::strcmp("FLP_ShellA", rec->name) == 0 && flp_patch_pc_shell2(flp)) {   // PC: all ten rows
        return;
    }
    if (std::strcmp("FLP_ShellA", rec->name) == 0) {
        u8* v = flp->p8.get();
        const u16 a16 = u16(ru16(v + 0x4b9e) + 0x2ee);
        const s32 last = s16(u16(ru16(v + 0x4b3a) - 0x2ee));
        wu16(v + 0x4b9e, a16);
        const s32 q = (last - s32(s16(a16))) / 6;
        wu16(v + 0x4bc6, 0xea84);
        wu16(v + 0x4bee, u16(a16 + q));
        wu16(v + 0x4c16, u16(a16 + q));
        wu16(v + 0x4b76, u16(a16 + 2 * q));
        wu16(v + 0x4b62, u16(a16 + 3 * q));
        wu16(v + 0x4bda, 0xea84);
        wu16(v + 0x4b4e, u16(a16 + 4 * q));
        wu16(v + 0x4b8a, u16(a16 + 5 * q));
        wu16(v + 0x4bb2, 0xea84);
        wu16(v + 0x4b3a, u16(a16 + 6 * q));
        u8* act = rp(flp->p7.get() + 4) + 0x210;
        flp_patch_jump2(act, 0xa7, 0x81);
        flp_patch_u16x2(act, 0x141, 0x215c, 0x15f, 0xd45);
        flp_patch_u16x2(act, 0x1db, 0x21b4, 0x1f9, 0xdaa);
        act = rp(flp->p7.get() + 4) + 0x21c;
        flp_patch_jump2(act, 0x47, 0x6d);
        action_code(act)[0x175] = 0x93;
        action_code(act)[0x176] = 0x21;
        flp_patch_jump2(act, 0x179, 0x19f);
        flp_patch_jump2(act, 0xdf, 0x105);
        return;
    }
    if (std::strcmp("FLP_HUDA", rec->name) != 0) return;
    state_word(0x18) = u32(state_word(0x18)) + 1;
    if (flp_patch_pc_hud2(flp)) {   // PC: all the pause menu's Options rows
        return;
    }
    u8* clip = flp->p6.get() + 0x1920;
    auto idx = [&](u32 list, u32 off) { return u32(ru16(rp(rp(clip) + list) + off)); };
    u8* first = vert_y(flp, idx(0xb8, 4));
    const u16 a16 = u16(ru16(first) + 0x2ee);
    const u16 last16 = ru16(vert_y(flp, idx(0x80, 0x18)));
    wu16(first, a16);
    const s32 q = (s32(s16(u16(last16 - 0x2ee))) - s32(s16(a16))) / 6;
    wu16(vert_y(flp, idx(0xc8, 4)), 0xea84);
    wu16(vert_y(flp, idx(0xd8, 4)), u16(a16 + q));
    wu16(vert_y(flp, idx(0xa0, 4)), u16(a16 + 2 * q));
    wu16(vert_y(flp, idx(0x90, 0x2c)), u16(a16 + 3 * q));
    wu16(vert_y(flp, idx(0xd0, 4)), 0xea84);
    wu16(vert_y(flp, idx(0x88, 0x22)), u16(a16 + 4 * q));
    wu16(vert_y(flp, idx(0xb0, 4)), u16(a16 + 5 * q));
    wu16(vert_y(flp, idx(0xc0, 4)), 0xea84);
    wu16(vert_y(flp, idx(0x80, 0x18)), u16(a16 + 6 * q));
    u8* act = rp(flp->p7.get() + 4) + 0x6c;
    flp_patch_jump2(act, 0x7cb, 0x795);
    flp_patch_u16x2(act, 0x87a, 0x7883, 0x8a7, 0x6f);
    flp_patch_u16x2(act, 0x936, 0x78c3, 0x959, 0x21d);
    act = rp(flp->p7.get() + 4) + 0x78;
    flp_patch_jump2(act, 0x742, 0x781);
    flp_patch_jump2(act, 0x813, 0x83e);
    flp_patch_jump2(act, 0x8c5, 0x8f3);
}

// @gow2 00270ae4
void flp_bind_list2(ObjClass*, FlpMovie2*, u8* list) {
    u16 n = ru16(list + 6);
    for (u16 i = 0; i < n; ++i) {
        u8* e = rp(list) + u32(i) * 8;
        const u32 want = ru32(e + 4);
        if (want == 0xffffffffu) {
            wp(e + 4, nullptr);
            n = ru16(list + 6);
            continue;
        }
        u8* head = ptr<u8>(u32(state_word(0)));
        u32 k = 0;
        for (u8* node = rp(head); node != head; node = rp(node)) {
            u8* obj = rp(node + 8);
            if (ru16(obj + 2) != 7) continue;
            if (want == k++) {
                wp(e + 4, obj);
                n = ru16(list + 6);
                break;
            }
        }
    }
}

}

// @gow2 0027788c
ObjHdr* flp_record_load2(ObjClass* cls, RecordHeader* rec, u8* payload) {
    u8* data = payload;
    if (!(u16(rec->flags) & kRecordOwnBuffer)) {
        data = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), rec->size, 0x10));
        std::memcpy(data, payload, rec->size);   // @lib gow2 0036ade0 memcpy
    } else {
        rec->flags = u16(u16(rec->flags) | 0x5000);
    }
    FlpIo io;
    io.file = nullptr;
    io.cursor = data;
    io.base = data;
    io.load = 1;
    FlpMovie2* flp = nullptr;
    flp_parse2(&io, &flp);
    flp_patch2(cls, rec, flp);
    char name[0x20] = {'g', 'o'};
    std::strcpy(name + 2, rec->name + 4);   // @lib gow2 00372ad8 strcpy
    auto* go = static_cast<u8*>(find_named(name));
    state_word(0) = ru32(go + 4);
    for (u32 i = 0; i < u32(flp->n1); ++i) flp_bind_list2(cls, flp, flp->p1.get() + i * 8);
    for (u32 i = 0; i < u32(flp->n2); ++i) {
        u8* font = flp->p2.get() + i * 0x24;
        for (u32 j = 0; j < ru32(font + 0x10); ++j) {
            if (rp(font + 4)) flp_bind_list2(cls, flp, rp(font + 4) + j * 8);
        }
    }
    return reinterpret_cast<ObjHdr*>(flp);
}

}
