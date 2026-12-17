#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/platform/sysutil_manager.h"

namespace gowc::render { extern u8 g_renderer_state[0x134980]; }   // 0x563a78
namespace gowc::assets {
struct AssetManager;
void asset_manager_tick(AssetManager* m, f64 budget);   // 0x2c1f18
}

extern "C" {
extern gowc::u8 g_006d0430[0x6c];
}
namespace gowc::render {
void render_shutdown();   // 0x14f43c
}

namespace gowc::game {
u32 game_update();   // 0xa6b84
}

namespace gowc::engine {

void classes_update();
void frame_timing_update();

namespace {

be<u32>& main_loop_done() { return *reinterpret_cast<be<u32>*>(g_006d0430); }

bfn<void()>& frame_callback() { return *reinterpret_cast<bfn<void()>*>(render::g_renderer_state + 0x34624); }
assets::AssetManager* asset_manager() {
    return reinterpret_cast<bep<assets::AssetManager>*>(render::g_renderer_state + 0x34628)->get();
}

}

// @gow1 001bded4 @gow2-open 002b29e4
void game_frame() {
    classes_update();
    game::game_update();
    frame_timing_update();
}

// @gow1 0014fda8
void app_run() {
    for (;;) {
        platform::sysutil_poll(platform::g_sysutil.get());
        platform::SysutilBase* s = platform::g_sysutil.get();
        if (s->exit_requested && s->_05) break;
        frame_callback()();
        mem::heap_push(mem::g_heaps.bp);
        assets::asset_manager_tick(asset_manager(), 0.005f);
        mem::heap_pop();
    }
    main_loop_done() = 1;
}

// @gow1 001bdf08 @gow2-open 002b2a18
void main_loop() {
    app_run();
    while (!u32(main_loop_done())) game_frame();
}

}
