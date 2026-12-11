#include "gow1/scream/plugin.h"
#include "gow1/sound/sound_init.h"

extern "C" {

extern gowc::be<gowc::u32> g_00576758[4];
}

namespace gowc::snd {

// @gow2 000446e4
void sound_mode_set(u32 mode) {
    ::gowc::sound::g_smpd_shared.callback = mode;
    if (sound::g_smpd_shared.state_ptr) plugin_call5(0x534d5044, 0x1d, mode, 0, 0, 0, 0);
    g_00576758[3] = mode;
}

// @gow2 00044754
void sound_mode_init() { sound_mode_set(0); }

}
