#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/game/script_entities.h"
#include "gow1/render/gs_layout.h"
#include "gow1/mem/heap.h"
#include "gowc/types.h"

extern "C" {
extern gowc::be<gowc::u16> g_0052b4d4;
extern gowc::bep<void> g_0053a6b4;
}

namespace gowc::render {
void texture_vram_drop(engine::LevelSet* set);                         // 0x184760
void texture_vram_rebuild(engine::LevelSet* set, u32 mask, s32 reclaim);   // 0x1862e0

// @gow1 00389c78
void c12_set_textures_relayout(engine::ObjClass* c) {
    mem::heap_push(ptr<mem::Heap>(u32(render::g_gs_vram.heap)));
    auto* set = reinterpret_cast<engine::LevelSet*>(c);
    texture_vram_drop(set);
    texture_vram_rebuild(set, u32(u16(g_0052b4d4)), 0);
    mem::heap_pop();
}
}

namespace gowc::game {
// @gow1 000187cc
f32 script_get_4154() { return f32(g_script_variables._4154); }

// @gow1 00066384
void slot_table_destroy() {
    if (g_0053a6b4) mem::free_checked(g_0053a6b4.get());
    g_0053a6b4 = nullptr;
}
}

namespace gowc::engine {
// @gow1 0018f5b0 @gow2-twin 002858c8
s32 model_pass_reset() {
    g_model_pass._00 = 0;
    return 0;
}
}
