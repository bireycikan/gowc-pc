#pragma once
#include <cstdint>
#include <vector>
#include <dxgiformat.h>

namespace gowc::rsx {

struct TexDesc {
    uint32_t addr = 0;
    uint32_t format = 0;
    bool linear = false;
    bool unnorm = false;
    bool cube = false;
    uint32_t dim = 2;
    uint32_t w = 1, h = 1, d = 1, pitch = 0, mips = 1;
};

struct DecodedTex {
    DXGI_FORMAT fmt = DXGI_FORMAT_UNKNOWN;
    uint32_t map = 0x1688;
    uint32_t w = 1, h = 1, d = 1, mips = 1, layers = 1;
    std::vector<std::vector<uint8_t>> sub;
    std::vector<uint32_t> row_pitch;
    std::vector<uint32_t> rows;
};

bool is_depth_format(uint32_t f);
uint32_t texture_memory_size(const TexDesc& t);
bool decode_texture(const TexDesc& t, DecodedTex& out);

}
