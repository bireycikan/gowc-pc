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

void use_arena(mem::Arena* a);
void push_arena(mem::Arena* a);
void pop_arena();
void align16();
void begin_unpack(u32 a, u32 code, u32 b);
u32 end_gif();
void end_unpack();
void begin_dma(u32 tag);
u32 end_dma();
void begin_direct();
void end_direct();
u32 end_packet();
void frame_arena_swap();
void frame_arena_callbacks();
void kick_first_ready();
void packet_marker(s32 a, s32 b);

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
void gs_frame_state_packet();
void gs_frame_end_packet();
void gs_black_screen_kick();
void gs_mpeg_end_copy_kick();
void gs_black_screen_packets();
void gs_mpeg_end_copy_packets();
void gs_finish_packet();
void gs_frame_copy_blend(u32 alpha);
void gs_frame_copy_filtered();
void gs_frame_zoom_copy(s32 plain);
}
