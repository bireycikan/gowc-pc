#pragma once
#include "gowc/types.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"

namespace gowc::game {

struct WeaponAttachmentStatics {
    bep<vfs::TweakTemplate> combat_file;   // 0x560a08
    bep<mem::Pool> pool_a;                 // +0x04
    bep<mem::Pool> pool_b;                 // +0x08
};
GOWC_SIZE(WeaponAttachmentStatics, 0x0c);
extern WeaponAttachmentStatics g_weapon_attachments;   // 0x560a08

}
