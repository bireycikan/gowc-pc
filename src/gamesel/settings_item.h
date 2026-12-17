// PC: the launcher's fourth item, CREDITS on the disc's menu pictures, becomes SETTINGS
#pragma once
#include <cstdint>

namespace gowc::gamesel {

bool credits_to_settings(uint8_t* pics[4], uint32_t pitch);

}
