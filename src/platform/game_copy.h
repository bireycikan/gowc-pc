#pragma once
#include <filesystem>

namespace gowc::game_copy {

struct Location {
    std::filesystem::path root;
    bool iso = false;
    bool flat = false;
};

const Location& location();

bool ensure();

bool choose(void* owner);

}
