#include "gowc/types.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::u8 g_00822428[0x6c];
}

namespace gowc::boot {
void set_object_capacity();
}
namespace gowc::engine {
void class_registry_init();
void frame_stack_init();      // 0x2aa898
void rb_node_pool_init();     // 0x2abf3c
void dyna_desc_register_pending();   // 0x2aaf0c
void pad_init();              // 0x2b5750
void script_types_register(); // 0x2d22ac
void sine_table_init();       // 0x2283bc
void frame_timing_update2();  // 0x2b6c44
void game_frame2();           // 0x2b29e4
}
namespace gowc::sound {
void boot_init();             // 0x2b4fc4
}
namespace gowc::game {
void engine_init(void (*frame)());
void game_init2();                   // 0xb775c
void view_packets_build2();          // 0x23b264
}

namespace gowc::boot {

// @gow2 002b2b00
void app_setup2() {
    set_object_capacity();
    engine::class_registry_init();
    render::video_init(reinterpret_cast<const render::DisplayMode*>(g_00822428 + 4));
}

// @gow2 002b2a88
void subsystems_init2() {
    game::engine_init(engine::game_frame2);
    engine::frame_stack_init();
    engine::rb_node_pool_init();
    engine::dyna_desc_register_pending();
    engine::pad_init();
    sound::boot_init();
    engine::script_types_register();
    engine::sine_table_init();
    game::game_init2();
    game::view_packets_build2();   // 0x23b264
    engine::frame_timing_update2();   // 0x2b6c44
}

}
