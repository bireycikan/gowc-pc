#include "gow1/render/vif_packet.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_0056b914;
extern gowc::be<gowc::u32> g_008226c4;
}

namespace gowc::boot {
void lock_print(const char* name);   // 0x2b70d0
}
namespace gowc::game {
void gs_context2_state_ext(u64 alpha, u64 test, u64 frame, u64 scissor, u64 zbuf, u64 tex0, u64 rgba);   // 0x239ac4
}

namespace gowc::render {

namespace {
void restart_top_arena2() {
    mem::Arena* a = vif::top_arena();
    g_0056b914 = 1u;
    a->lo_start = a->lo.get();
    for (u32 i = 0; i < 99; ++i) a->marks[i] = -1;
    vif::use_arena(vif::top_arena());
}
}

// @gow2 00268058
void gs_mpeg_end_copy_packets2() {
    restart_top_arena2();
    vif::begin_dma(0x10000000u);
    vif::put_word(0u);
    vif::begin_direct();
    const u32 ow = g_video.display_w, oh = g_video.display_h;
    game::gs_context2_state_ext(0x8000000064ull,
                             0x31001,
                             u64(u32(g_video.offsets[2])) | u64(ow >> 6) << 16 | u64(u32(g_video.fmt_14)) << 24 |
                                 0xff00000000000000ull,
                             (u64(ow - 1) << 16 & 0xffffffff0000ull) | u64(oh - 1) << 48,
                             u64(u32(g_video.color_fmt)) << 24 | u64(u32(g_video.offsets[1])) | 1ull << 32,
                             u64(u32(g_video.fmt_18)) << 20 | u64(u32(g_video.offsets[1])) << 5 | 0x6a8028000ull,
                             0x80808080u);
    vif::put_word(0x8002u);
    vif::put_word(0x41ab4000u);
    vif::put_word(0x5353u);
    vif::put_word(0u);
    const u32 x = ow << 4;
    const u32 h = oh << 4;
    const u32 half = u32(s32(h) >> 1);
    const u32 words[8][2] = {{8, 0xe08}, {0, half}, {0x2808, 0x1c08}, {x, h},
                             {8, 8},     {0, 0},    {0x2808, 0xe08},  {x, half}};
    for (const auto& w : words) {
        vif::put_word(w[0]);
        vif::put_word(w[1]);
        vif::put_word(0u);
        vif::put_word(0u);
    }
    vif::end_direct();
    vif::end_dma();
    gs_finish_packet();
    vif::end_packet();
}

// @gow2 002d6f4c
void gs_mpeg_end_copy_kick2() {
    vif::push_arena(vif::frame_arena_third());
    gs_mpeg_end_copy_packets2();
    g_008226c4 = 1u;
    vif::packet_marker(1, 0);
    boot::lock_print("MPEG End Copy Kick");
    vif::align16();
    vif::pop_arena();
}

}
