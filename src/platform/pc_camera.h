#pragma once
#include <cstdint>

#include "platform/input_bindings.h"
#include "platform/pc_ui.h"

namespace gowc::platform::pc_camera {

void filter_pad(bindings::Ps3Pad& p, bool focused);

void note_play_frame();
void note_flow(bool in_game);

enum Preset { kClassic, kClassicPlus, kModern, kSouthpaw, kCustom };
constexpr int kPresets = 5;
int preset();
bool back_is_circle();
enum Label { kLabelRightStick, kLabelLeftStick, kLabelL1, kLabelSelect, kLabelStart,
             kLabelTriangle, kLabelCircle, kLabelCross, kLabelSquare, kLabelR1, kLabelL2 };
const char* diagram_label(Label which, bool compact);
constexpr uint8_t kHighlight[3] = {0xd8, 0x5a, 0x30};
bool photo_active();
bool hud_hidden();
void note_controller_screen(int game);
bool gameplay(float m[16], float* fov, const float* focus, float weight = 1.0f);
bool photo_frame(float m[16], float* fov);
void photo_abort();

bool overlay_wanted();
void draw(ui::Canvas& c);

}
