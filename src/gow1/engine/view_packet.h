#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::render {
struct View;
}

namespace gowc::engine {

struct ViewPacket {
    engine::Vec4 proj;              // 0x000
    engine::Vec4 screen_scale;      // 0x010
    engine::Vec4 screen_offset;     // 0x020
    engine::Vec4 cull;              // 0x030
    engine::Vec4 gs_cull;           // 0x040
    be<u64> scissor;                // 0x050
    be<u64> xyoffset;               // 0x058
#if GOWC_GAME == 2
    u8 gif_area[0x40];              // 0x060
    u8 gif[0x40];                   // 0x0a0
    bep<u8> gif_head;               // 0x0e0
    bep<u8> gif_data;               // 0x0e4
    bep<render::View> view;         // 0x0e8
    be<u32> _ec;                    // 0x0ec
#else
    u8 unpack_area[0x30];           // 0x060
    u8 unpack[0x30];                // 0x090
    u8 gif_area[0x40];              // 0x0c0
    u8 gif[0x40];                   // 0x100
    bep<u8> unpack_head;            // 0x140
    bep<u8> unpack_data;            // 0x144
    bep<u8> gif_head;               // 0x148
    bep<u8> gif_data;               // 0x14c
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(ViewPacket, scissor, 0x50);
GOWC_OFFSET(ViewPacket, gif_head, GOWC_PICK(0x148, 0xe0));
#pragma clang diagnostic pop
GOWC_SIZE(ViewPacket, GOWC_PICK(0x150, 0xf0));

void view_packet_set_offset(ViewPacket* p, Vec4 offset);                   // 0x1a1ecc
void view_packet_set_scale(ViewPacket* p, Vec4 scale);                     // 0x1a1efc
void view_packet_set_proj(ViewPacket* p, Mat4 proj);                       // 0x1a1f2c
void view_packet_set_cull(ViewPacket* p, const be<f32>* tans, Vec4 scale); // 0x1a1f6c

void view_packet_build(ViewPacket* p, render::View* v);   // 0x1a4f5c
u32 view_packet_new(render::View* v);                     // 0x1a5afc

}
