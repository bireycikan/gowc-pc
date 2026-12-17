#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct VuBatchInfo {
    u8 _00[8];
    be<u32> flags;          // 0x08
    be<u32> head_code2;     // 0x0c
    be<u32> head_field;     // 0x10
    u8 _14[0x2c - 0x14];
    be<u32> _2c;            // 0x2c
    be<u32> block_qwords;   // 0x30
    be<s32> records;        // 0x34
};
GOWC_OFFSET(VuBatchInfo, block_qwords, 0x30);

struct VuChain {
    be<u32> kind;           // 0x00
    be<u32> builds;         // 0x04
    be<u16> _08;            // 0x08
    be<u16> _0a;            // 0x0a
    be<u32> _0c;            // 0x0c
    be<s32> _10;            // 0x10
    be<s32> _14;            // 0x14
    u8 _18;                 // 0x18
    u8 _19;                 // 0x19
    be<u16> phase;          // 0x1a
    be<u16> _1c;            // 0x1c
    be<u16> _1e;            // 0x1e
    be<u32> tags[1][4];     // 0x20
};
GOWC_OFFSET(VuChain, tags, 0x20);

struct VuRecord {
    bep<be<u32>> start[2];   // 0x00
    be<s32> head_words;      // 0x08
    be<s32> block_word[4];   // 0x0c
};
GOWC_SIZE(VuRecord, 0x1c);

struct VuBatch {
    u8 _00[0x1c];
    bep<VuBatchInfo> info;    // 0x1c
    u8 _20[0xd0 - 0x20];
    be<u32> source;           // 0xd0
    u8 _d4[0xdc - 0xd4];
    be<f32> _dc[4];           // 0xdc
    bep<VuChain> chain[2];    // 0xec
    be<u32> head;             // 0xf4
    be<u32> tail;             // 0xf8
    be<u32> head_codes[4];    // 0xfc
    be<u32> unpack[4];        // 0x10c
    be<u32> cycle;            // 0x11c
    be<u32> unpack_addr[4];   // 0x120
    be<u32> vu_base;          // 0x130
    be<u32> chain_bytes;      // 0x134
    bep<be<u32>> cursor;      // 0x138
    bep<VuRecord> record;     // 0x13c
    u8 built;                 // 0x140
    u8 _141;
    u8 slot;                  // 0x142
    u8 single;                // 0x143
    be<u32> handle;           // 0x144
    be<u32> _148;             // 0x148
};
GOWC_OFFSET(VuBatch, chain, 0xec);
GOWC_OFFSET(VuBatch, vu_base, 0x130);
GOWC_OFFSET(VuBatch, slot, 0x142);

void vu_batch_construct(VuBatch* b, const VuBatchInfo* def);                       // 0x1716d4
void vu_batch_init_codes(VuBatch* b);                                              // 0x170ca0
VuChain* vu_batch_alloc_chain(VuBatch* b);                                         // 0x1714ec
void vu_batch_new_chain(VuBatch* b);                                               // 0x171664
be<u32>* vu_batch_block(VuBatch* b, be<u32>* p, s32 kind, s32 record, s32 slot);   // 0x170d6c
void vu_batch_build(VuBatch* b, s32 record, s32 slot);                             // 0x170e18
void vu_batch_reset(VuBatch* b, s32 slot);                                         // 0x1711d0
void vu_batch_build_all(VuBatch* b, s32 slot);                                     // 0x17122c
be<u32>* vu_batch_data(VuBatch* b, s32 kind, s32 qword, s32 record, s32 slot);     // 0x1712a4

void vu_batch_commit(VuBatch* b);                                                  // 0x1713fc
void vu_batch_destruct(VuBatch* b);                                                // 0x171450

}

namespace gowc::render::vif {
void ref_unpack(u32 addr, u32 qwc, u32 vu_addr);                                   // 0x170c18
}
