#include "gowc/types.h"

namespace gowc::engine {
const char* pc_res_label(s32 frame);
}

namespace gowc::game {

const char* pc_option_text2(s32 id, s32 idx) {
    if (idx != 0) return nullptr;
    switch (id) {
    case 4159: return "VSync:";
    case 4158: return "Anti-Aliasing:";
    case 4151: return "Resolution:";
    case 4154: return engine::pc_res_label(0);
    case 4152: return engine::pc_res_label(1);
    case 4153: return engine::pc_res_label(2);
    case 4160: return "Unlock FPS:";
    default: return nullptr;
    }
}

}
