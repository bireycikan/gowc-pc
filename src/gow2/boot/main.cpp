#include <cstring>

#include "gowc/types.h"

extern "C" {
extern gowc::be<gowc::s32> g_00822494;
extern gowc::be<gowc::u32> g_00822498;
}

namespace gowc::boot {
void spurs_setup();
void platform_boot_hook();
void app_setup2();
void subsystems_init2();
}
namespace gowc::media {
extern be<s32> g_media_type;
void media_fios_init();
}
namespace gowc::mem {
void setup_pools();
}
namespace gowc::engine {
void main_shutdown();
void main_loop2();           // 0x2b2a18
}

namespace gowc::boot {

// @gow2 002b33e8
s32 media_init2(s32 argc, char** argv) {
    if (argc != 0) media::g_media_type = std::strncmp(argv[0], "cdrom", 5) == 0 ? 0 : 1;
    return media::g_media_type;
}

// @gow2 0025c444
int game_main2(int argc, char** argv) {
    g_00822494 = argc;
    g_00822498 = u32(uintptr_t(argv));
    media_init2(argc, argv);
    spurs_setup();
    media::media_fios_init();
    mem::setup_pools();
    platform_boot_hook();
    app_setup2();
    subsystems_init2();
    engine::main_loop2();   // 0x2b2a18
    engine::main_shutdown();
    return 0;
}

}
