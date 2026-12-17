// PC: "Add to Steam", a row of the launcher's PC Settings screen
#pragma once
#include <cstdint>
#include <vector>

namespace gowc::gamesel::steam {

using ReadFile = bool (*)(const char* ps3_path, std::vector<uint8_t>& out);

bool init(ReadFile read);

const char* value();
void press();

}
