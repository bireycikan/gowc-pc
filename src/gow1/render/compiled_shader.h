#pragma once
#include "gowc/types.h"
#include "gow1/game/std_string.h"
#include "gow1/render/effect_file.h"
#include "gow1/render/rsx_program.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::render {

struct Texture;

struct PassHeader {
    be<u32> set_state, set_state_size;               // 0x00
    be<u32> reset_state, reset_state_size;           // 0x08
    be<u32> vertex_params, vertex_params_size;       // 0x10
    be<u32> fragment_params, fragment_params_size;   // 0x18
    be<u32> sampler_params, sampler_params_size;     // 0x20
    be<u32> constants, constants_size;               // 0x28
    be<u32> vertex_config;                           // 0x30
    be<u32> vertex_ucode;                            // 0x34
    be<u32> fragment_config;                         // 0x38
    be<u32> fragment_ucode, fragment_ucode_size;     // 0x3c
    be<u32> pass_data;                               // 0x44
    be<u32> command_size;                            // 0x48
};
static_assert(sizeof(PassHeader) == 0x4c);

struct PassFlags {
    u8 red, green, blue, alpha;   // 0x00
    u8 depth_test;                // 0x04
    u8 alpha_to_coverage;         // 0x05
    u8 wait_for_target;           // 0x06
    u8 force_disable_aa;          // 0x07
};
static_assert(sizeof(PassFlags) == 8);

struct SamplerParam {
    be<u32> hash;    // 0x00
    be<u16> unit;    // 0x04
    u8 min_filter;   // 0x06
    u8 mag_filter;   // 0x07
    u8 convolution;  // 0x08
    u8 wrap_u;       // 0x09
    u8 wrap_v;       // 0x0a
    u8 wrap_w;       // 0x0b
};
static_assert(sizeof(SamplerParam) == 0xc);

struct FragmentParam {
    be<u32> hash;                          // 0x00
    be<u16> index;                         // 0x04
    u8 _06[2];
    ps3std::vector<be<u16>> offsets;       // 0x08
    FragmentParam() = default;
    FragmentParam(const FragmentParam& o);
    FragmentParam& operator=(const FragmentParam& o);
    ~FragmentParam();
};
static_assert(sizeof(FragmentParam) == 0x18);

struct ConstWriter {
    bep<u8> start;   // 0x00
    bep<u8> cur;     // 0x04
};
void const_writer_init(ConstWriter* w, u8* buffer);
void const_writer_put16(ConstWriter* w, u32 hash, const void* data);
void const_writer_put48(ConstWriter* w, u32 hash, const void* data);
void const_writer_put64(ConstWriter* w, u32 hash, const void* data);
void const_writer_put_texture(ConstWriter* w, u32 hash, const Texture* t, u32 clamp_s, u32 clamp_t,
                              u32 gamma);

struct CompiledPass;
struct CompiledPassVt {
    void (*dtor)(CompiledPass* self);
    void (*destroy)(CompiledPass* self);
};
struct CompiledPass {
    bep<const CompiledPassVt> vt;   // 0x00
    be<u32> _04;                    // 0x04
    be<s32> target_kind;            // 0x08
    u8 keep_color[4];               // 0x0c
    bep<Texture> target;            // 0x10
    game::StdString name;           // 0x14
    bep<u8> data;                   // 0x30
    be<u32> size;                   // 0x34
};
static_assert(sizeof(CompiledPass) == 0x38);

struct CompiledTechnique {
    ps3std::vector<bep<CompiledPass>> passes;   // 0x00
    be<s32> current;                            // 0x10
};
static_assert(sizeof(CompiledTechnique) == 0x14);

void compiled_pass_construct(CompiledPass* p);
void parse_pass_script(CompiledPass* p, game::StdString* script);
void convert_pass(EffectTechnique* t, EffectPassBody* body, CompiledPass* out);
void compiled_technique_construct(CompiledTechnique* c, EffectTechnique* t);
s32 pass_command_size(const u8* data, u32 size);

EffectTechnique* effect_find_technique(EffectFile* f, u32 id);
EffectStateBlock* technique_find_state_block(EffectTechnique* t, const char* name);
EffectParamBlock* technique_find_param_block(EffectTechnique* t, const char* name);
EffectParamBlock* technique_find_texture(EffectTechnique* t, const char* sampler);

struct ShaderPath;
CompiledTechnique* shader_cache_get(void* cache, ShaderPath* path, u32 hash, const char* error);

}
