#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace gowc::rsx {

extern const char* const HLSL_V2P;

struct VpProgram {
    std::string hlsl;
    uint64_t hash = 0;
    uint32_t inputs_read = 0;
    bool uses_vtex = false;
};
VpProgram translate_vp(const uint32_t* ucode, uint32_t start);
uint64_t hash_vp(const uint32_t* ucode, uint32_t start);

struct FpKey {
    uint8_t tex_dim[16];
    uint16_t shadow_mask;
    uint16_t conv_mask;
    uint32_t ctrl;
};
struct FpProgram {
    std::string hlsl;
    uint64_t hash = 0;
    std::vector<uint32_t> const_offsets;
    uint32_t size = 0;
    uint32_t tex_used = 0;
};
FpProgram translate_fp(const uint8_t* p, const FpKey& key);
extern bool g_fp_debug_enable;
uint64_t hash_fp(const uint8_t* p, const FpKey& key, uint32_t* size_out, std::vector<uint32_t>* consts);

}
