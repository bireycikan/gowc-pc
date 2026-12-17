#pragma once
#ifndef _WIN32

#include <cstdint>
#include <string>
#include <vector>

namespace gowc::platform::linux_font {

bool rasterize_glyph(int codepoint, int em, int& w, int& h, int& ox, int& base, float& adv,
                     std::vector<uint8_t>& cov);

bool rasterize_text(const std::string& s, float cap, int& w, int& h, int& x0, int& y0, int& x1, int& y1,
                    std::vector<uint8_t>& cov);

}

#endif
