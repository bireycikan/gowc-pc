#include "gowc/types.h"
#include "gow1/mem/heap.h"
#include "gow1/platform/sysutil_manager.h"

namespace gowc::render { extern u8 g_renderer_state[]; }   // 0x6ba098
namespace gowc::assets {
struct AssetManager;
void asset_manager_tick(AssetManager* m, f64 budget);   // 0x1e50f0
}

extern "C" {
extern gowc::be<gowc::u32> g_00822428;
}

namespace gowc::game {
u32 game_update2();   // 0xb9ab8
}

namespace gowc::engine {

void classes_update();          // 0x2b2274
void frame_timing_update2();    // 0x2b6c44

namespace {

bfn<void()>& frame_callback() { return *reinterpret_cast<bfn<void()>*>(render::g_renderer_state + 0x3460c); }
assets::AssetManager* asset_manager() {
    return reinterpret_cast<bep<assets::AssetManager>*>(render::g_renderer_state + 0x34610)->get();
}

}

// @gow2 002b29e4
void game_frame2() {
    classes_update();
    game::game_update2();
    frame_timing_update2();
}

// @gow2 002428a4
void app_run2() {
    for (;;) {
        platform::sysutil_poll(platform::g_sysutil.get());
        platform::SysutilBase* s = platform::g_sysutil.get();
        if (s->exit_requested && s->_05) break;
        frame_callback()();
        mem::heap_push(mem::g_heaps.bp);
        assets::asset_manager_tick(asset_manager(), 0.005f);
        mem::heap_pop();
    }
    g_00822428 = 1;
}

// @gow2 002b2a18
void main_loop2() {
    app_run2();
    while (!u32(g_00822428)) game_frame2();
}

}
