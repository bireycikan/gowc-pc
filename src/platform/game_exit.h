#pragma once

namespace gowc::platform::game_exit {

void install();

struct SaveWrite {
    SaveWrite();
    ~SaveWrite();
    SaveWrite(const SaveWrite&) = delete;
    SaveWrite& operator=(const SaveWrite&) = delete;
};

}
