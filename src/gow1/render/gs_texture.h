#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct GsTextureDef {
    be<u32> id;        // 0x00
    be<u32> w;         // 0x04
    be<u32> h;         // 0x08
    be<u32> flags;     // 0x0c
    be<u32> bpp;       // 0x10
    be<u32> frames;    // 0x14
};

enum : u8 {
    kGsTexAlpha = 0x01,
    kGsTexInVram = 0x02,
    kGsTexOwnsData = 0x04,
    kGsTexHeapTop = 0x08,
};

struct GsTexture {
    be<u32> id;                // 0x00
    be<u16> state;             // 0x04
    be<u16> slot;              // 0x06
    be<u32> next, prev;        // 0x08
    be<u16> upload_w;          // 0x10
    be<u16> upload_h;          // 0x12
    be<u16> w;                 // 0x14
    be<u16> h;                 // 0x16
    be<u16> upload_frame_h;    // 0x18
    be<u16> frame_h;           // 0x1a
    be<u16> frames;            // 0x1c
    be<u16> upload_psm;        // 0x1e
    be<u16> psm;               // 0x20
    be<u16> frame;             // 0x22
    be<u16> sent_frame;        // 0x24
    be<u16> block_table;       // 0x26
    u8 log2_w;                 // 0x28
    u8 log2_h;                 // 0x29
    u8 bpp;                    // 0x2a
    u8 upload_tbw;             // 0x2b
    u8 tbw;                    // 0x2c
    u8 _2d;
    be<u16> row_bytes;         // 0x2e
    u8 flags;                  // 0x30
    u8 _31;                    // 0x31
    u8 _32[2];
    be<u32> _34;               // 0x34
    bep<u8> data;              // 0x38
    be<u32> _3c;               // 0x3c
    be<u16> _40, _42;          // 0x40
    bep<u8> vram;              // 0x44
    be<u32> _48, _4c;
    be<u32> uploads;           // 0x50
    be<u32> _54;
};
GOWC_SIZE(GsTexture, 0x58);

void gif_tag(be<u32>* p, u32 regs_hi, u32 regs_lo, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop,
             u32 nloop);                                       // 0x1df830
void gs_texture_construct(GsTexture* t, const GsTextureDef* def);   // 0x1e0938
void gs_texture_release(GsTexture* t, s32 force, s32 all);     // 0x1df9a4
void gs_texture_dtor(GsTexture* t);                            // 0x1dfcc4
void gs_begin_image_transfer(u32 dbp, u32 dbw, u32 dpsm, u32 w, u32 h);   // 0x1dfa60
void gs_texture_send_frame(GsTexture* t);                      // 0x1dfdbc
s32 gs_texture_upload(GsTexture* t);                           // 0x1dffd4
void gs_texture_upload_immediate(GsTexture* t);                // 0x1e05b4
void gs_finish_packet();                                       // 0x1dd348

void vram_pool_construct(u8* pool, u32 count, s16 w, s16 h, u16 psm, u32 capacity);   // 0x1e0fdc
void vram_pool_reset(u8* pool);                                // 0x1e1398
u8* vram_pool_take(u8* pool, GsTexture* t);                    // 0x1e1508
void vram_pool_destruct(u8* pool);                             // 0x1e1248
void gs_texture_unmake_psmt8h(GsTexture* t);                   // 0x1e0838

u8* vram_slot_place(GsTexture* t, be<s32>* end);               // 0x185d64
void vram_pool_release(u8* pool, u8* slot);                    // 0x1e0f64

void vram_ring_remove(GsTexture* t, void* slot);               // 0x184100
u32 vram_ring_insert(GsTexture* t);                            // 0x184178
u8* vram_slot_take(GsTexture* t);                              // 0x184900
void vram_slot_touch(GsTexture* t);                            // 0x185e9c
void vram_slot_free(u8* slot);                                 // 0x185ed0

}
