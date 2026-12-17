#pragma once
#include "gowc/types.h"
#include "gow1/render/shader.h"
#include "sdk/ps3std/vector.h"

namespace gowc::render {

struct HandleSlot {
    be<u32> index;   // 0x00
    be<u32> _04;     // 0x04
    be<u32> _08;     // 0x08
};

struct HandleNode {
    bep<HandleNode> list;   // 0x00
    bep<HandleNode> next;   // 0x04
    bep<HandleNode> prev;   // 0x08
    bep<HandleSlot> slot;   // 0x0c
};

struct HandlePool {
    ps3std::vector<HandleSlot> slots;            // 0x00
    ps3std::vector<bep<HandleNode>> nodes;       // 0x10
    HandleNode free;                             // 0x20
};
static_assert(sizeof(HandlePool) == 0x30);

void handle_pool_construct(HandlePool* p);   // 0x3b4290

struct DrawContextRef {
    be<u32> id;              // 0x00
    SharedPtr<void> obj;     // 0x04
    DrawContextRef() { obj.px = nullptr; obj.pn = nullptr; }
    DrawContextRef(const DrawContextRef& o);
    DrawContextRef& operator=(const DrawContextRef& o);
    ~DrawContextRef();
};
static_assert(sizeof(DrawContextRef) == 0xc);

struct DrawContext : HandlePool {
    ps3std::vector<DrawContextRef> _30;   // 0x30
    be<u32> clear_color;           // 0x40
    ps3std::vector<MemberDelegate> callbacks;   // 0x44
    ps3std::vector<MemberDelegate> end_callbacks;   // 0x54
    bep<struct SceneView> view;    // 0x64
    be<u32> quad;                  // 0x68
    u8 show_grid, _6d[3];          // 0x6c
    be<u32> grid_extent;           // 0x70
    be<u32> color_dark;            // 0x74
    be<u32> color_mid;             // 0x78
    be<u32> color_white;           // 0x7c
    be<u32> _80;                   // 0x80
    be<f32> node_wait_time;        // 0x84
    be<f32> node_check_time;       // 0x88
    be<f32> sort_time;             // 0x8c
    be<u32> _90;
    be<f32> draw_time;             // 0x94
    be<f32> callback_time;         // 0x98
    be<f32> end_callback_time;     // 0x9c
    be<f32> view_time;             // 0xa0
    be<u32> draws;                 // 0xa4
};
inline void draw_context_clear_counters(DrawContext* c) {
    auto* w = reinterpret_cast<be<u32>*>(&c->_80);
    for (int i = 0; i < 10; ++i) w[i] = 0;
}
static_assert(sizeof(DrawContext) == 0xa8);

extern bep<DrawContext> g_draw_context;   // 0x6d315c
}
namespace gowc::assets { struct AssetHandle; }
namespace gowc::render {
struct Mesh;
u32* draw_context_create_mesh_node(u32* out, DrawContext* c, assets::AssetHandle* lock, Mesh* mesh);   // 0x1fdcc8
u32* draw_context_create_state_node(u32* out, DrawContext* c);   // 0x1fcf94
void* draw_context_find_ref(DrawContext* c, u32 id);   // 0x1fd2b8
void draw_context_set_grid(DrawContext* c, u8 show, u32 extent, const be<u32>* dark, const be<u32>* mid,
                           const be<u32>* white);   // 0x1fcab4
u32* draw_context_create_bounds_tree(u32* out, DrawContext* c, void* lock, void* mesh, u32 flat);   // 0x1fd034
void state_node_construct(void* node);                              // 0x2019cc
void state_node_construct_copy(void* node, const void* state);      // 0x201914
void bounds_node_add_child(void* node, void* child);                // 0x202474
struct RenderNode;
u32 node_stamp_frame(RenderNode* self);   // 0x225fb8

void draw_context_construct(DrawContext* c);   // 0x1ffc44
void draw_context_destruct(DrawContext* c);    // 0x1fdfb0
void draw_context_hold(DrawContext* c, u32 id, void* px);   // 0x1fdd08
void draw_context_drop(DrawContext* c, u32 id);             // 0x1fe3c8
void draw_context_begin_frame(DrawContext* c);   // 0x1fd314
void draw_context_end_frame(DrawContext* c);     // 0x1fcb64
void draw_context_flip(DrawContext* c);          // 0x1fd0a0
void draw_context_flip_and_wait(DrawContext* c); // 0x1fd074
void draw_context_wait_nodes(DrawContext* c, const ps3std::vector<bep<RenderNode>>* nodes);   // 0x1fd0cc
struct SceneView;
struct DrawList;
}
namespace gowc::engine { struct Stopwatch; }
namespace gowc::render {
void draw_context_set_view(DrawContext* c, SceneView* view);                  // 0x1fca8c
void draw_context_end_view(DrawContext* c, const engine::Stopwatch* sw);      // 0x1fcb14
void draw_context_draw_list(DrawContext* c, SceneView* view, DrawList* list, u32 flags, Shader* shader);   // 0x1fd7ec

}
