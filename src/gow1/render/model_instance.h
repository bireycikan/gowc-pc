#pragma once
#include "gowc/types.h"
#include "gow1/render/model_file.h"
#include "sdk/ps3std/vector.h"

namespace gowc::render {

struct ModelDrawLayer {
    be<u32> _00;          // 0x00
    be<u32> _04;          // 0x04
    be<u32> _08[12];      // 0x08
    be<u32> _38;          // 0x38
    be<f32> axis_x[3];    // 0x3c
    be<f32> axis_y[3];    // 0x48
    be<s32> _54;          // 0x54
    be<u32> _58;          // 0x58
    u8 _5c, _5d;          // 0x5c
    u8 _pad[2];
};
GOWC_SIZE(ModelDrawLayer, 0x60);

struct ModelDrawSlot {
    be<u32> kind;                 // 0x00
    be<u32> _04, _08;             // 0x04
    ModelDrawLayer layers[3];     // 0x0c
    u8 _12c, _12d;                // 0x12c
    u8 _pad[2];
};
GOWC_SIZE(ModelDrawSlot, 0x130);

struct ModelDrawState {
    ps3std::vector<ModelDrawSlot> slots;   // 0x00
    be<u32> cells;                         // 0x10
    be<u32> handles[1];                    // 0x14
};

void model_draw_slot_set(ModelDrawSlot* s, const ModelDrawLayer* layers, s32 n, u32 _04, u8 _12c);   // 0x21f778
void model_draw_slot_set_one(ModelDrawSlot* s, const ModelDrawLayer* layer, u32 _04);   // 0x21f704

ModelDrawState* model_draw_state_new(GameModelInstance* inst, s32 first, s32 end, u32 slots);   // 0x220a68
void model_draw_state_free(ModelDrawState* st);   // 0x21f9e4

}
