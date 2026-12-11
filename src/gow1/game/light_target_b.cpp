#include "gow1/vfs/variables.h"

extern "C" gowc::u8 g_00563a18[];

namespace gowc::game {

// @gow1 001428c8
void fog_settings_add_vars(u8* fog, const char* dir) {
    vfs::end_group(dir);
    vfs::add_f32(dir, "Fog_R", fog);
    vfs::add_f32(dir, "Fog_G", fog + 4);
    vfs::add_f32(dir, "Fog_B", fog + 8);
    vfs::add_f32(dir, "Fog_A", fog + 0xc);
    vfs::end_group(dir);
    vfs::add_u32(dir, "CentreZ", fog + 0x30);
    vfs::end_group(dir);
    vfs::add_choice(dir, "Blend Mode", fog + 0x34, g_00563a18, 0);
    vfs::end_group(dir);
    vfs::add_s32(dir, "BackPlane_A", fog + 0x38);
}

}

