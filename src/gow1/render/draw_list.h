#pragma once
#include "gowc/types.h"
#include "gow1/render/gfx.h"

namespace gowc::render {

struct DrawContext;
struct RenderNode;
struct Shader;

struct DrawEntry {
    be<u64> key;              // 0x00
    be<u32> _08;              // 0x08
    bep<RenderNode> node;     // 0x0c
};
static_assert(sizeof(DrawEntry) == 0x10);

constexpr u32 kDrawListEntries = 0x4000;
struct DrawList {
    DrawEntry entries[kDrawListEntries];   // 0x00000
    be<u32> count;                         // 0x40000
};
static_assert(sizeof(DrawList) == 0x40008);

struct SceneView;
struct SceneViewVt {
    void (*dtor)(SceneView* self);      // 0x00
    void (*destroy)(SceneView* self);   // 0x04
};
struct SceneView {
    bep<const SceneViewVt> vt;   // 0x00
    RenderTargets targets;       // 0x04
    be<f32> camera[12];          // 0x28
    be<f32> projection[16];      // 0x58
    be<f32> aspect;              // 0x98
    be<f32> fov;                 // 0x9c
    be<f32> znear, zfar;         // 0xa0
    u8 use_projection;           // 0xa8
    u8 _a9[3];
};
static_assert(sizeof(SceneView) == 0xac);

void scene_view_construct(SceneView* v);   // 0x1fff5c
inline void view_construct(SceneView* v) { scene_view_construct(v); }
void view_destruct(SceneView* v);    // 0x1ffe40

void draw_view(DrawContext* c, SceneView* v, const DrawEntry* entries, s32 count, DrawList* list);   // 0x1fec84
void draw_list_build(DrawContext* c, const DrawEntry* entries, s32 count, DrawList* list);   // 0x1fe668
void draw_entries(DrawContext* c, DrawEntry* entries, s32 first, s32 end, u32 flags, Shader* shader);   // 0x1fd404

void draw_context_make_quad(DrawContext* c);   // 0x1fedb4
void draw_with_shader(DrawContext* c, Shader* shader);   // 0x1ffa80

}
