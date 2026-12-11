#pragma once
#include "gowc/types.h"
#include "gow1/render/shader.h"
#include "sdk/libc/ps3std/tree.h"

namespace gowc::render {

struct Gfx;

struct ModelShaderVt : ShaderVt {
    u32 (*can_merge)(Shader* self, const DrawEntry* a, const DrawEntry* b);   // 0x30
};

struct ModelShader : Shader {};
GOWC_SIZE(ModelShader, 0x78);

extern const ModelShaderVt g_model_shader_vt;

void construct(ModelShader* self, const SharedPtr<ShaderEffect>& effect);

void shader_write_no_parameters(Shader* self, u32 kind, u32 writer);
void shader_slot_10_nothing(Shader* self);

void shader_bake_parameters(Shader* self);

struct ShaderKey {
    be<u64> high;   // 0x00
    be<u64> low;    // 0x08
};
inline bool operator<(const ShaderKey& a, const ShaderKey& b) {
    const u64 ah = a.high, bh = b.high;
    return ah < bh || (ah == bh && u64(a.low) < u64(b.low));
}
using ShaderCache = ps3std::Map<ShaderKey, WeakPtr<Shader>>;
static_assert(sizeof(ShaderCache::Node) == 0x30);

ShaderCache* gfx_shader_cache(Gfx* g);
ShaderCache::Node* shader_cache_erase_at(ShaderCache* c, ShaderCache::Node* where);
void gfx_add_shader(Gfx* g, const SharedPtr<Shader>* shader);

}
