#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/render/shared_count.h"

namespace gowc::render {

struct Shader;

struct ShaderEffect {
    u8 unk_00[0x08];       // +0x00
    be<u64> key_high;      // +0x08
    be<u64> key_low;       // +0x10
};
GOWC_OFFSET(ShaderEffect, key_high, 0x08);
GOWC_OFFSET(ShaderEffect, key_low, 0x10);

struct ConstWriter;
struct DrawEntry;

struct ShaderVt {
    void (*destruct)(Shader* self);                                  // 0x00
    void (*destroy)(Shader* self);                                   // 0x04
    void (*slot_08)(Shader* self, u32 a, u32 b);                     // 0x08
    void (*set_constants)(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode,
                          ConstWriter* w);                           // 0x0c
    void (*slot_10)(Shader* self);                                   // 0x10
    void (*slot_14)(Shader* self);                                   // 0x14
    void (*slot_18)(Shader* self);                                   // 0x18
#if GOWC_GAME == 2
    u32 (*can_batch)(Shader* self, const DrawEntry* prev, const DrawEntry* cur);
#endif
    void (*slot_1c)(Shader* self, u32 a);                            // 0x1c
    void (*begin_pass)(Shader* self, s32 pass, const DrawEntry* items);   // 0x20
    void (*end_pass)(Shader* self, s32 pass, const DrawEntry* items);     // 0x24
    void (*draw)(Shader* self, const DrawEntry* items, s32 count);   // 0x28
    u64 (*slot_2c)(Shader* self, u32 data, u64 value);               // 0x2c
};

struct Shader {
    bep<const ShaderVt> vt;           // +0x00
    u8 unk_04[0x04];                  // +0x04
    u8 vertex_map[0x0c];              // +0x08
    u8 unk_14[0x04];                  // +0x14
    SharedPtr<ShaderEffect> effect;   // +0x18
    bep<u8> params[2];                // +0x20
    be<u32> params_size[2];           // +0x28
    be<s32> pass_count;               // +0x30
    be<u32> unk_34;                   // +0x34
    be<f32> world_view_projection[16];   // +0x38
};
GOWC_OFFSET(Shader, vertex_map, 0x08);
GOWC_OFFSET(Shader, effect, 0x18);
GOWC_OFFSET(Shader, params, 0x20);
GOWC_OFFSET(Shader, params_size, 0x28);
GOWC_OFFSET(Shader, pass_count, 0x30);
GOWC_OFFSET(Shader, world_view_projection, 0x38);
GOWC_SIZE(Shader, 0x78);

struct MemberDelegate {
    be<u32> object;        // +0x00
    be<u32> function;      // +0x04
    be<s32> this_adjust;   // +0x08
};
GOWC_SIZE(MemberDelegate, 0x0c);

inline void call_delegate(const MemberDelegate& d) {
    void* self = ptr<u8>(u32(d.object) + u32(s32(d.this_adjust)));
    const u32 fn = d.function;
    using Fn = void (*)(void*);
    Fn call;
    if (fn & 1) call = ptr<const Fn>(u32(*static_cast<be<u32>*>(self)))[(fn - 1) / 4];
    else call = *ptr<const Fn>(fn);
    call(self);
}

template <class... A>
inline void call_delegate_with(const MemberDelegate& d, A... args) {
    void* self = ptr<u8>(u32(d.object) + u32(s32(d.this_adjust)));
    const u32 fn = d.function;
    using Fn = void (*)(void*, A...);
    Fn call;
    if (fn & 1) call = ptr<const Fn>(u32(*static_cast<be<u32>*>(self)))[(fn - 1) / 4];
    else call = *ptr<const Fn>(fn);
    call(self, args...);
}
inline bool delegate_set(const MemberDelegate& d) { return u32(d.object) != 0 || u32(d.function) != 0; }

struct CallbackShader : Shader {
    MemberDelegate on_bind;        // +0x78
    MemberDelegate on_write;       // +0x84
    MemberDelegate on_constants;   // +0x90
    u8 enabled;                // +0x9c
    u8 _pad_9d[3];             // +0x9d
    be<u32> user_data;         // +0xa0
    u8 unk_a4[4];              // +0xa4
};
GOWC_SIZE(CallbackShader, 0xa8);

struct BasicShader : Shader {
    be<u32> state;     // +0x78
    u8 unk_7c[4];      // +0x7c
};
GOWC_SIZE(BasicShader, 0x80);

struct GOWShader : Shader {};
GOWC_SIZE(GOWShader, 0x78);

extern const ShaderVt g_shader_vt;            // 0x4d7fd0
extern const ShaderVt g_callback_shader_vt;   // 0x4d8008
extern const ShaderVt g_basic_shader_vt;      // 0x4d8040
extern const ShaderVt g_gow_shader_vt;        // 0x4d8078

void construct(Shader* self);                                          // 0x20f7b0
void construct(Shader* self, const SharedPtr<ShaderEffect>& effect);   // 0x20fe28
void destruct(Shader* self);                                           // 0x2113d4
void destroy(Shader* self);                                            // 0x211100
void gfx_drop_expired_shaders(struct Gfx* g, Shader* shader);          // 0x1f24d8

void shader_draw(Shader* self, const DrawEntry* items, s32 count);   // 0x20fa30
void shader_begin_draw(Shader* self);   // 0x20f894
void shader_end_draw(Shader* self);     // 0x20f83c
void gs_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items);   // 0x3b47e8
void gs_shader_end_pass(Shader* self, s32 pass, const DrawEntry* items);     // 0x3b47ec
void const_ring_begin_draw();                     // 0x20e388
void const_ring_end_draw();                       // 0x20e330
void const_writer_open(ConstWriter* w);           // 0x20e5bc
void const_writer_close(const ConstWriter* w);    // 0x20e218
void shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode,
                          ConstWriter* w);   // 0x21152c
void model_shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode,
                               ConstWriter* w);   // 0x213988
void model_shader_bind(Shader* self, u32 entry);                                            // 0x2130e8
void model_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items);               // 0x21406c
u32 model_shader_can_merge(Shader* self, const DrawEntry* a, const DrawEntry* b);           // 0x213060
#if GOWC_GAME == 2
u32 shader_never_batch(Shader* self, const DrawEntry* prev, const DrawEntry* cur);
u32 basic_shader_can_batch(Shader* self, const DrawEntry* prev, const DrawEntry* cur);
void basic_shader_bind2(Shader* self, u32 entry);
u32 model_shader_can_batch(Shader* self, const DrawEntry* prev, const DrawEntry* cur);
u32 gow_view_shader_can_batch(Shader* self, const DrawEntry* prev, const DrawEntry* cur);
#define GOWC_SHADER_CAN_BATCH(f) f,
#else
#define GOWC_SHADER_CAN_BATCH(f)
#endif
void shader_free_parameters(Shader* self);                                                  // 0x20e704
void gcm_set_pass_state(u32 blend_mode, u32 kind, u32 unused, u32 depth_mask, u32 alpha_sel, u32 separate,
                        s32 subpass);   // 0x21ff14

void construct(CallbackShader* self);   // 0x2123b8
void destruct(CallbackShader* self);    // 0x212208
void destroy(CallbackShader* self);     // 0x2121c4

u64 shader_value_passthrough(Shader* self, u32 data, u64 value);   // 0x211ec0
void construct(BasicShader* self);      // 0x21254c
void basic_shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode,
                                ConstWriter* w);                                     // 0x2131ec
void basic_shader_bind(Shader* self, u32 entry);                                     // 0x2131d0
void basic_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items);        // 0x2133b0
void basic_shader_end_pass(Shader* self, s32 pass, const DrawEntry* items);          // 0x213190
void gow_shader_set_constants(Shader* self, s32 pass, const DrawEntry* item, u32 kind, u32 mode,
                              ConstWriter* w);                                       // 0x213758
void gow_shader_bind(Shader* self, u32 entry);                                       // 0x212514
void gow_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items);          // 0x213e90
void gow_shader_use_combination(u32 b0, u32 b1, u32 b2, u32 b3, u32 b4, u32 b5, u32 b6, u32 b7, u32 b8,
                                u32 b9, u32 b10, u32 b11, u32 b12);                  // 0x212774
void shader_set_vertex_map(Shader* s, u64 streams, u16 attributes);                  // 0x20e6ec
struct ShaderPath;
void output_state_use_hash(void* state, ShaderPath* path, u32 hash, const char* error);   // 0x20e180
void output_state_use(u8* state, ShaderPath* path, const char* defines);                  // 0x20e1b0
void shader_use_technique(Shader* s, ShaderPath* path, const char* defines);              // 0x20f780
struct GameModelInstance;
void game_model_instance_basic_shaders(GameModelInstance* inst);   // 0x21fc48
void construct(GOWShader* self);        // 0x2125cc
extern const ShaderVt g_gow_view_shader_vt;   // 0x4d80b0
void construct_gow_view_shader(Shader* self);   // 0x21263c
void basic_shader_hashes_construct(be<u32>* out);   // 0x213574
inline void destruct(GOWShader* self) {
    self->vt = &g_gow_shader_vt;
    destruct(static_cast<Shader*>(self));
}

}
