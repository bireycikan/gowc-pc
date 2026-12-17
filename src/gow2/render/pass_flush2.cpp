#include "gowc/types.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/render/microcode.h"
#include "gow1/render/video.h"
#include "gow1/render/vif_packet.h"

extern "C" {
extern gowc::be<gowc::u32> g_007f4394;
extern gowc::be<gowc::u32> g_007f4388;
extern gowc::be<gowc::u32> g_007f438c[2];
extern gowc::be<gowc::u32> g_0056bb20[13];
}

namespace gowc::render::vif {
void begin_dma2(u32 tag, u32 word1);                              // 0x266808
void dma_ref_unpack(u32 addr, u32 qwc, u32 vu_addr, u32 offset);  // 0x266540
}

namespace gowc::render {

namespace {

struct PassTable2 {
    be<u32> capacity;
    be<u32> words;
};
struct PassListView2 {
    be<u32> vt;               // 0x00
    be<u32> used[2][8];       // 0x04
    PassTable2 tables[2][2];  // 0x44
};
GOWC_OFFSET(PassListView2, tables, 0x44);

struct DrawNode2 {
    bep<DrawNode2> next;   // 0x00
    be<u32> chunk;         // 0x04
    be<u32> source;        // 0x08
    be<u32> part;          // 0x0c
    be<f32> fade;          // 0x10
    u8 lod;                // 0x14
    u8 strip;              // 0x15
    u8 second;             // 0x16
    u8 _17;
};
GOWC_SIZE(DrawNode2, 0x18);

u32 word(u32 addr, u32 off) { return *ptr<be<u32>>(addr + off); }
MicrocodeTable* mc_table2() { return ptr<MicrocodeTable>(u32(g_007f4394)); }

u32 chunk_rows(u32 chunk, const DrawNode2* n) {
    const u32 rows = word(chunk, 0xc) * word(chunk, 4) * *ptr<u8>(chunk + 0x18);
    return chunk + (rows << 4) + 0x20 + n->lod * (u32(*ptr<be<u16>>(chunk + 0xa)) * 4);
}

u32 chunk_call(u32 chunk, const DrawNode2* n) {
    const u32 strip = (u32(n->lod) * *ptr<u8>(chunk + 0x18) + n->strip) * word(chunk, 4);
    return chunk + 0x20 + (strip << 4);
}

void triple_step(u32 chunk) {
    const u32 step = *ptr<be<u16>>(chunk + 0x1a);
    if (step != 0) g_0056bb20[0] = u32(g_0056bb20[step * 4 + u32(g_0056bb20[0])]);
}

DrawNode2* chain(PassListView2* p, u32 group, u32 slot) {
    return ptr<DrawNode2>(u32(ptr<be<u32>>(u32(p->tables[group][0].words))[slot]));
}

}

// @gow2 00297030
void pass_list_b_flush2(void* list, u32 group, u32, u32 slot, u32 variant) {
    auto* p = static_cast<PassListView2*>(list);
    DrawNode2* n = chain(p, group, slot);
    const u32 prog = microcode_load(mc_table2(), variant + u32(mc_table2()->first_extra), 0);
    const u32 prog_second = microcode_load(mc_table2(), variant + u32(mc_table2()->first_extra), 1);
    if (!n) return;
    u32 shown[2] = {0, 0};
    u32 prev = 0;
    do {
        const u32 t = 1 - u32(g_007f4388);
        g_007f4388 = t;
        const u32 vu = g_007f438c[t];
        const u32 chunk = n->chunk;
        DrawNode2* next = n->next.get();
        const u32 block = word(word(u32(n->source), 0), 0);
        if (shown[t] != block) {
            vif::dma_ref_unpack(block, 5, vu, 0x40);
            shown[u32(g_007f4388)] = block;
        }
        if (block != prev) {
            const u32 gs = word(block, 0xe0 + t * 4);
            vif::align16();
            vif::put_word(0x30000004u);
            vif::put_word(gs);
            vif::put_word(0);
            vif::put_word(0);
        }
        vif::dma_ref_unpack(word(u32(n->source), 8) + (word(chunk_rows(chunk, n), 0) << 6), 4, vu, 0x10);
        mem::Arena* a = g_video.arena.get();
        a->hi = a->hi.get() - 0x10;
        auto* q = reinterpret_cast<be<u32>*>(a->hi.get());
        if (n->second) {
            q[1] = prog_second;
            q[0] = 0x2400;
        } else {
            q[1] = prog;
            q[0] = 0x400;
        }
        vif::dma_ref_unpack(addr_of(q), 1, vu, 0x45);
        vif::begin_dma2(0x50000000, chunk_call(chunk, n));
        vif::put_word(u32(g_0056bb20[u32(g_0056bb20[0])]) | 0x03000000u);
        vif::put_word(0x02000000u);
        vif::end_dma();
        triple_step(chunk);
        prev = block;
        n = next;
    } while (n);
}

// @gow2 002bec18
void pass_list_a_flush2(void* list, u32 group, u32, u32 slot, u32 variant) {
    auto* p = static_cast<PassListView2*>(list);
    u32 shown[2] = {0, 0};
    DrawNode2* n = chain(p, group, slot);
    const u32 prog = microcode_load(mc_table2(), variant + u32(mc_table2()->first_extra), 0);
    const u32 prog_second = microcode_load(mc_table2(), variant + u32(mc_table2()->first_extra), 1);
    const u32 prog2 = microcode_load(mc_table2(), variant + 2 + u32(mc_table2()->first_extra), 0);
    const u32 prog2_second = microcode_load(mc_table2(), variant + 2 + u32(mc_table2()->first_extra), 1);
    vif::align16();
    if (!n) return;
    u32 prev = 0;
    do {
        const u32 t = 1 - u32(g_007f4388);
        DrawNode2* next = n->next.get();
        const u32 chunk = n->chunk;
        const u32 source = n->source;
        g_007f4388 = t;
        const u32 vu = g_007f438c[t];
        const u32 block = word(word(source, 0), 0);
        if (shown[t] != block) {
            vif::put_word(0x30000005u);
            vif::put_word(block);
            vif::put_word(0);
            vif::put_word((vu + 0x40) | 0x6c050000u);
        }
        if (block != prev) {
            vif::put_word(0x30000004u);
            vif::put_word(word(block, 0xe0 + t * 4));
            vif::put_word(0);
            vif::put_word(0);
        }
        const u32 strips = *ptr<be<u16>>(chunk + 0xa);
        const u32 rows = chunk_rows(chunk, n);
        u32 mats, prog_word, flags;
        if ((word(chunk, 0x10) & 0x40) != 0) {
            prog_word = n->second ? prog2_second : prog2;
            flags = n->second ? 0x6400 : 0x4400;
            mats = word(source, 0xc);
        } else {
            prog_word = n->second ? prog_second : prog;
            flags = n->second ? 0x2400 : 0x400;
            mats = word(source, 8);
        }
        u32 i = 0;
        do {
            const u32 row = word(rows, i * 4);
            u32 j = i + 1;
            while (j < strips && word(rows, j * 4) == row + (j - i)) ++j;
            const u32 qwc = (j - i) * 4;
            vif::put_word(qwc | 0x30000000u);
            vif::put_word(mats + (row << 6));
            vif::put_word(0);
            vif::put_word((i * 4 + vu + 0x10) | ((qwc << 16) & 0x00fc0000u) | 0x6c000000u);
            i = j;
        } while (strips > i);
        vif::put_word(0x50000001u);
        vif::put_word(chunk_call(chunk, n));
        vif::put_word(u32(g_0056bb20[u32(g_0056bb20[0])]) | 0x03000000u);
        vif::put_word(0x02000000u);
        vif::put_word(vu | 0x04000000u);
        vif::put_word((vu + 0x45) | 0x65010000u);
        vif::put_word((prog_word << 16) | flags);
        vif::put_word(0);
        triple_step(chunk);
        prev = block;
        n = next;
    } while (n);
}

}
