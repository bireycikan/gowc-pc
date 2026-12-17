#include "gowc/types.h"
#include "platform/pc_camera.h"

#include <string>
#include <unordered_map>

namespace gowc::engine {
const char* pc_res_label(s32 frame);
}

namespace gowc::game {

namespace {
const char* highlighted(const char* t) {
    if (!t) return nullptr;
    static std::unordered_map<const char*, std::string> kept;
    std::string& s = kept[t];
    if (s.empty()) s = std::string("[*1]") + t;
    return s.c_str();
}
}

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
    case 49001: return "PC Settings";   // PC: the PC Settings row's label, not a game message (flp_load2.cpp)
    case 4150: return "Controls";       // PC: "Controller Display", now the Controls page (presets, bindings)
    case 4203:
        platform::pc_camera::note_controller_screen(2);
        return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelRightStick, true));
    case 4209: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelLeftStick, true));
    case 4201: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelL1, true));
    case 4005: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelSelect, true));
    case 4202: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelStart, true));
    case 4204: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelTriangle, true));
    case 4208: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelCircle, true));
    case 4205: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelCross, true));
    case 4206: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelSquare, true));
    case 4207: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelR1, true));
    case 4200: return highlighted(platform::pc_camera::diagram_label(platform::pc_camera::kLabelL2, true));
    default: return nullptr;
    }
}

}
