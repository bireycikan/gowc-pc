#pragma once
#include "gowc/types.h"
#include "gow1/assets/asset_handle.h"
#include "gow1/assets/embedded_asset.h"
#include "gow1/render/shader.h"
#include "gow1/render/shared_count.h"
#include "sdk/ps3std/vector.h"

namespace gowc::core {
struct Reader;
}

namespace gowc::render {

struct FontShader : Shader {
    bep<assets::AssetObject> texture;   // +0x78
    u8 has_7c, _7d[3];                  // +0x7c
    be<f32> color[4];                   // +0x80
    u8 has_90, _91[3];                  // +0x90
    be<u32> _94;                        // +0x94
    u8 _98;                             // +0x98
    u8 _99;                             // +0x99
    u8 _9a[6];                          // +0x9a
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(FontShader, texture, 0x78);
GOWC_OFFSET(FontShader, _94, 0x94);
#pragma clang diagnostic pop
GOWC_SIZE(FontShader, 0xa0);

void font_shader_construct(FontShader* s);   // 0x214898
void font_shader_destruct(Shader* s);        // 0x21484c
void font_shader_bind(Shader* self, u32 entry);   // 0x214a40
void movie_shader_construct(FontShader* s, u8 is_448);   // 0x215438
void textured_shader_hashes_construct(be<u32>* out);     // 0x2145ec
struct ShaderPath;
void static_shader_path_destruct(ShaderPath* path);      // 0x2138e0

struct Font;
struct FontVt {
    void (*dtor)(Font* self);
    void (*destroy)(Font* self);
};
struct Font {
    bep<const FontVt> vt;                 // 0x00
    be<u32> _04;                          // 0x04
    be<u32> _08;                          // 0x08
    be<f32> _0c;                          // 0x0c
    ps3std::vector<be<f32>> _10;          // 0x10
    ps3std::vector<be<u16>> _20;          // 0x20
    ps3std::vector<be<u16>> _30;          // 0x30
    ps3std::vector<be<u16>> _40;          // 0x40
    ps3std::vector<be<u16>> _50;          // 0x50
    ps3std::vector<be<u16>> _60;          // 0x60
    ps3std::vector<be<u32>> _70;          // 0x70
    ps3std::vector<be<u16>> _80;          // 0x80
    ps3std::vector<be<u32>> _90;          // 0x90
    ps3std::vector<be<u16>> _a0;          // 0xa0
    assets::AssetHandle texture;          // 0xb0
    be<u32> texture_width;                // 0xbc
    be<u32> texture_height;               // 0xc0
    SharedPtr<FontShader> shader;         // 0xc4
};
GOWC_OFFSET(Font, texture, 0xb0);
GOWC_OFFSET(Font, shader, 0xc4);
GOWC_SIZE(Font, 0xcc);

void read_string(game::StdString* out, core::Reader* r);   // 0x105044

void font_construct(Font* f, core::Reader* r);   // 0x21e56c
void font_destruct(Font* f);                     // 0x21d9b8
void font_destroy(Font* f);                      // 0x21d6a0
u8 font_next_code(Font* font, const char* text, be<u16>* code, be<u32>* advance);   // 0x21bbcc
s32 font_draw_text(Font* font, f32 x, f32 y, u32 color, const char* text, u32 flags);   // 0x21c460
void font_draw_scaled(const char* text, const f32* pos, u32 unused, Font** fonts, u32 flags, s32 scale_x_pct,
                     s32 scale_y_pct);   // 0x21cd48
struct FontTextStyle {
    be<u32> font;           // 0x00
    be<f32> scale;          // 0x04
    be<f32> width;          // 0x08
    be<f32> x_scale;        // 0x0c
    be<f32> line;           // 0x10
    be<u16> _14;            // 0x14
    u8 _16[2];
};
GOWC_SIZE(FontTextStyle, 0x18);
void font_style_init(FontTextStyle* s, s32 scale_pct, u32 line_pct);   // 0x21bb64
s32 font_measure_text(const char* text, be<f32>* size, bep<Font>* fonts, const FontTextStyle* style);   // 0x21c058
void font_measure_world(const char* text, be<f32>* out, be<f32>* size, bep<Font>* fonts, u32 flags, s32 scale_pct,
                        u32 line_pct);   // 0x21c2f8
void font_factory(const assets::AssetFactoryParams* p, bep<assets::AssetObject>* result);   // 0x21efac

}
