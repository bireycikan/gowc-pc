#pragma once
#include <filesystem>
#include <string>

namespace gowc::game_copy {

struct Location {
    std::filesystem::path root;
    bool iso = false;
    bool flat = false;
};

struct Status {
    bool ok = false;
    bool us_disc = false;
    Location location;
    std::filesystem::path set_path;
    std::wstring problem;
    std::wstring title_id;
    std::wstring title;
};

const Location& location();

Status status();

bool ensure();

bool choose(void* owner);

bool change(void* owner, const Status& current);

}
