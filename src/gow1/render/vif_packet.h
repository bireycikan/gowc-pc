#pragma once
#include "gowc/types.h"
#include "gow1/mem/frame_arena.h"

extern "C" {
extern gowc::bep<gowc::be<gowc::u32>> g_0069e1d0;
extern gowc::bep<gowc::be<gowc::u32>> g_0069e1d4;
extern gowc::bep<gowc::u8> g_0069e1d8;
extern gowc::be<gowc::u32> g_0069e1dc;
extern gowc::bep<gowc::be<gowc::u32>> g_0069e1e0;
extern gowc::be<gowc::u32> g_0069e1e4;
extern gowc::bep<gowc::be<gowc::u32>> g_0069e1e8;
extern gowc::be<gowc::u32> g_0069e1ec;
extern gowc::be<gowc::u32> g_0069e1f0;
extern gowc::u8 g_0069e1f4[0x400];
extern gowc::u8 g_0069e1b4[0x14];
}

namespace gowc::render::vif {

void use_arena(mem::Arena* a);                       // 0x170768
void push_arena(mem::Arena* a);
void pop_arena();
void align16();
void begin_unpack(u32 a, u32 code, u32 b);           // 0x170a2c
u32 end_gif();                                       // 0x170b64
void end_unpack();                                   // 0x170a70
void begin_dma(u32 tag);                             // 0x170628
u32 end_dma();                                       // 0x170ab0
void begin_direct();                                 // 0x170a08
void end_direct();                                   // 0x1709e0
u32 end_packet();                                    // 0x170b94
void frame_arena_swap();                             // 0x1ddb98
void frame_arena_callbacks();                        // 0x1dde0c
void kick_first_ready();                             // 0x1dd9d4
void packet_marker(s32 a, s32 b);                    // 0x170690

inline void put32(u32 v) {
    g_0069e1d0 = g_0069e1d0.get() + 1;
    *g_0069e1d0.get() = v;
}

be<u32>* cursor();
u8* arena_start();
mem::Arena* top_arena();
mem::Arena* frame_arena_third();
void put_word(u32 v);
void open_gif(u32 w0, u32 w1, u32 w2, u32 w3, u32 loop_bytes);

}

namespace gowc::render {
void gs_frame_state_packet();   // 0x1dd068
void gs_frame_end_packet();     // 0x1dd410
void gs_black_screen_kick();    // 0x1dd860
void gs_mpeg_end_copy_kick();   // 0x1de1cc
void gs_black_screen_packets(); // 0x173444
void gs_mpeg_end_copy_packets(); // 0x172fb0
void gs_finish_packet();        // 0x1dd348
void gs_frame_copy_blend(u32 alpha);   // 0x171f58
void gs_frame_copy_filtered();         // 0x172334
void gs_frame_zoom_copy(s32 plain);    // 0x172b58
}
