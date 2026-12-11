#include "gowc/types.h"

namespace gowc::game {

const char* pc_option_text2(s32 id, s32 idx) {
    if (idx != 0) return nullptr;
    switch (id) {
    case 4159: return "VSync:";
    case 4158: return "Anti-Aliasing:";
    case 4151: return "Resolution:";
    case 4154: return "720p";
    case 4152: return "1440p";
    case 4153: return "4K";
    case 4160: return "Unlock FPS:";
    case 49001: return "Controls";
    default: return nullptr;
    }
}

}
