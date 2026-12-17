#pragma once
#include "gowc/types.h"
#include "gow1/assets/asset_handle.h"
#include "gow1/game/std_string.h"
#include "gow1/render/shared_count.h"

namespace gowc::core {
struct Reader;
}

namespace gowc::render {

struct ShaderComponent;
struct ShaderComponentVt {
    void (*dtor)(ShaderComponent* self);          // 0x00
    void (*destroy)(ShaderComponent* self);       // 0x04
    void (*read)(ShaderComponent* self);          // 0x08
    void (*finish)(ShaderComponent* self);        // 0x0c
    u32 (*type)(ShaderComponent* self);           // 0x10
    u32 (*base_type)(ShaderComponent* self);      // 0x14
    void (*clone)(ShaderComponent* self);         // 0x18
    const char* (*base_name)(ShaderComponent* self);   // 0x1c
    const char* (*name)(ShaderComponent* self);   // 0x20
};
struct ShaderComponent {
    bep<const ShaderComponentVt> vt;   // 0x00
};

void component_base_construct(ShaderComponent* c);    // 0x22c7a8
void shader_component_construct(ShaderComponent* c);  // 0x21f520
extern const ShaderComponentVt g_shader_component_vt;   // 0x4d8240
void shader_component_destruct(ShaderComponent* c);   // 0x21f4e4
u32 shader_component_base_type(ShaderComponent* c);   // 0x21f268
const char* shader_component_base_name(ShaderComponent* c);   // 0x21f260

struct TextureSlot {
    game::StdString name;          // 0x00
    u8 has_texture, _1d[3];        // 0x1c
    assets::AssetHandle texture;   // 0x20
};
GOWC_SIZE(TextureSlot, 0x2c);

struct ColorTextureSlot {
    TextureSlot slot;    // 0x00
    be<f32> color[4];    // 0x2c
};
GOWC_SIZE(ColorTextureSlot, 0x3c);

struct EvalFactory;
struct EvalFactoryVt {
    void* _00[4];
    void* (*create_vector)(EvalFactory* self, u32 type, u16 size, core::Reader* r, void* owner);   // 0x10
    void* (*create_color)(EvalFactory* self, u32 type, u16 size, core::Reader* r, void* owner);    // 0x14
};
struct EvalFactory {
    bep<const EvalFactoryVt> vt;
};
struct ComponentReadArgs {
    bep<core::Reader> reader;    // 0x00
    bep<EvalFactory> factory;    // 0x04
    be<u32> flags;               // 0x08
};
GOWC_SIZE(ComponentReadArgs, 0x0c);

struct ShaderPart;
struct ShaderPartVt {
    void* _00[3];
    void (*finish)(ShaderPart* self);             // 0x0c
    void* _10[3];
    void (*visit)(ShaderPart* self, void* arg);   // 0x1c
};
struct ShaderPart {
    bep<const ShaderPartVt> vt;
};

struct TextureSet {
    TextureSlot slots[4];   // 0x00
};
GOWC_SIZE(TextureSet, 0xb0);

void texture_set_construct(TextureSet* s);   // 0x23008c
void texture_set_destruct(TextureSet* s);    // 0x232248
void texture_set_read(TextureSet* s, ComponentReadArgs* args);   // 0x2300e4
void texture_set_finish(TextureSet* s);      // 0x231454

struct DefaultShader;
struct DefaultShaderVt {
    void (*dtor)(DefaultShader* self);                                       // 0x00
    void (*destroy)(DefaultShader* self);                                    // 0x04
    void (*read)(DefaultShader* self, ComponentReadArgs* args, void* owner);   // 0x08
    void (*finish)(DefaultShader* self);                                     // 0x0c
    u32 (*type)(DefaultShader* self);                                        // 0x10
    u32 (*base_type)(DefaultShader* self);                                   // 0x14
    DefaultShader* (*clone)(const DefaultShader* self);                      // 0x18
    const char* (*base_name)(DefaultShader* self);                           // 0x1c
    const char* (*name)(DefaultShader* self);                                // 0x20
};
extern const DefaultShaderVt g_default_shader_vt;   // 0x4d8330

struct DefaultShader {
    bep<const DefaultShaderVt> vt;   // 0x000
    u8 _004[4];                      // 0x004
    u8 id[0x10];                     // 0x008
    u8 _018[0x20];                   // 0x018
    u8 base_38[4];                   // 0x038
    ColorTextureSlot slot0;          // 0x03c
    ColorTextureSlot slot1;          // 0x078
    ColorTextureSlot slot2;          // 0x0b4
    SharedPtr<ShaderPart> shared_f0;   // 0x0f0
    ColorTextureSlot slot3;          // 0x0f8
    TextureSlot slot4;               // 0x134
    ColorTextureSlot slot5;          // 0x160
    TextureSlot slot6;               // 0x19c
    u8 flag_1c8, _1c9[3];            // 0x1c8
    SharedPtr<ShaderPart> shared_1cc;  // 0x1cc
    be<u32> _1d4;                    // 0x1d4
    TextureSet set;                  // 0x1d8
};
GOWC_OFFSET(DefaultShader, id, 0x08);
GOWC_OFFSET(DefaultShader, slot0, 0x3c);
GOWC_OFFSET(DefaultShader, flag_1c8, 0x1c8);
GOWC_OFFSET(DefaultShader, shared_f0, 0xf0);
GOWC_OFFSET(DefaultShader, slot6, 0x19c);
GOWC_OFFSET(DefaultShader, set, 0x1d8);
GOWC_SIZE(DefaultShader, 0x288);

void default_shader_construct(DefaultShader* s);   // 0x22d874
void default_shader_destruct(DefaultShader* s);    // 0x22d36c
void default_shader_destroy(DefaultShader* s);     // 0x22ce54
DefaultShader* default_shader_clone(const DefaultShader* s);   // 0x22ce00
void default_shader_copy(DefaultShader* s, const DefaultShader* from);   // 0x3d09f8
void default_shader_read(DefaultShader* s, ComponentReadArgs* args, void* owner);   // 0x22f120
void default_shader_finish(DefaultShader* s);   // 0x22da74

}
