#pragma once
#include "gow1/vfs/tweak_template.h"

namespace gowc::game {

struct TemplateKindExt {
    const vfs::TemplateInstanceVt* vt;
    const vfs::InstanceDirVt* dir_vt;
    void (*init)(vfs::TemplateInstance* inst, const char* path);
};

TemplateKindExt eye_attack_kind_ext();
TemplateKindExt play_fx_kind_ext();
TemplateKindExt repeat_press_kind_ext();
TemplateKindExt timed_press_kind_ext();
TemplateKindExt concussion_kind_ext();
TemplateKindExt sub_track_kind_ext();
TemplateKindExt grow_char_kind_ext();
TemplateKindExt cloth_kind_ext();

}
