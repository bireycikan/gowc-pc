#pragma once
#include "gowc/types.h"
#include "gow1/assets/asset_handle.h"
#include "gow1/render/gcm_heap.h"
#include "gow1/render/shared_count.h"
#include "sdk/ps3std/vector.h"

namespace gowc::core {
struct Reader;
}

namespace gowc::render {

struct Gfx;
struct DrawContext;

struct VertexAttribute {
    be<u32> name;      // 0x00
    be<u16> type;      // 0x04
    be<u16> flags;     // 0x06
    bep<u8> data;      // 0x08
    be<u32> size;      // 0x0c
};
static_assert(sizeof(VertexAttribute) == 0x10);

struct VertexAttributes {
    be<u32> count;                // 0x00
    VertexAttribute attrs[1];     // 0x04
};

constexpr u32 fourcc(char a, char b, char c, char d) {
    return u32(u8(a)) << 24 | u32(u8(b)) << 16 | u32(u8(c)) << 8 | u32(u8(d));
}

VertexAttributes* vertex_attributes_create(u32 capacity);   // 0x269330
void vertex_attributes_add(VertexAttributes* l, u32 name, u16 type, u16 flags, u8* data, u32 size);   // 0x269268
void vertex_attributes_free_data(VertexAttributes* l);      // 0x269398
void vertex_attributes_destroy(VertexAttributes* l);        // 0x269374
VertexAttribute* vertex_attributes_find(VertexAttributes* l, u32 name);   // 0x2692bc
u32 vertex_attribute_size(const VertexAttribute* a);        // 0x269254

VertexAttributes* vertex_attributes_read(core::Reader* r, u32 kind);   // 0x26a050

extern const be<u32> g_vertex_type_bytes[10];   // 0x47973c
struct VertexTypeGcm {
    be<u32> type;
    be<u32> size;
};
extern const VertexTypeGcm g_vertex_type_gcm[10];   // 0x478f60
extern const be<u32> g_primitive_gcm[8];            // 0x478f40

struct VertexBuffer {
    bep<GcmHeapBlock> block;   // 0x00
};
struct IndexBuffer {
    be<u32> type;              // 0x00
    bep<GcmHeapBlock> block;   // 0x04
};

struct VertexStream {
    be<u32> offset;        // 0x00
    be<u32> location;      // 0x04
    be<u32> attr_offset;   // 0x08
    be<u16> type;          // 0x0c
    be<u16> stride;        // 0x0e
};
static_assert(sizeof(VertexStream) == 0x10);

struct VertexFormat {
    be<u32> base_vertex;           // 0x00
    be<u32> stream_count;          // 0x04
    VertexStream streams[10];      // 0x08
    be<u32> flags;                 // 0xa8
    be<u32> buffer_count;          // 0xac
    bep<VertexBuffer> buffers[16]; // 0xb0
    IndexBuffer indices;           // 0xf0
    be<u32> vertex_count;          // 0xf8
};
static_assert(sizeof(VertexFormat) == 0xfc);

void vertex_format_set_stream(VertexFormat* f, u32 index, u32 attr_offset, u32 stride, u16 type,
                              VertexBuffer* vb);   // 0x216afc
void vertex_format_construct(VertexFormat* f, VertexAttributes* attrs, ps3std::vector<be<u32>>* indices);   // 0x21a67c

struct Bounds {
    be<f32> min[3];   // 0x00
    be<f32> max[3];   // 0x0c
};
static_assert(sizeof(Bounds) == 0x18);
const Bounds* bounds_empty();      // 0x2d2ce4
const Bounds* bounds_infinite();   // 0x2d2cf0
void bounds_add(Bounds* b, const Bounds* other);   // 0x2d3780

struct MeshStream {
    Bounds bounds;                  // 0x00
    be<s16> material;               // 0x18
    u8 _1a[2];
    be<u32> primitive;              // 0x1c
    be<u32> first_vertex;           // 0x20
    be<u32> vertex_count;           // 0x24
    be<u32> first_index;            // 0x28
    be<u32> index_count;            // 0x2c
    ps3std::vector<be<u32>> bones;  // 0x30

    MeshStream() = default;
    MeshStream(const MeshStream& o);
    ~MeshStream();
    MeshStream& operator=(const MeshStream&) = delete;
};
static_assert(sizeof(MeshStream) == 0x40);

void mesh_stream_construct(MeshStream* s, const Bounds* bounds, s16 material, u32 primitive, u32 first_vertex,
                           u32 vertex_count, u32 first_index, u32 index_count,
                           const ps3std::vector<be<u32>>* bones);   // 0x219c14

struct Mesh;
struct MeshVt {
    void (*dtor)(Mesh* self);      // 0x00
    void (*destroy)(Mesh* self);   // 0x04
};
struct Mesh {
    bep<const MeshVt> vt;                               // 0x00
    bep<VertexFormat> format;                           // 0x04
    ps3std::vector<SharedPtr<void>> materials;          // 0x08
    ps3std::vector<MeshStream> streams;                 // 0x18
    Bounds bounds;                                      // 0x28
    u8 _40, _41[3];                                     // 0x40
};
static_assert(sizeof(Mesh) == 0x44);

void mesh_construct(Mesh* m, VertexAttributes* attrs, ps3std::vector<be<u32>>* indices,
                    const ps3std::vector<MeshStream>* streams, const ps3std::vector<SharedPtr<void>>* materials,
                    u8 unused, u8 flag);   // 0x217b1c

extern const assets::AssetHandleVt g_handle_mesh_vt;   // 0x4d7db0

struct RenderNode;
struct RenderNodeVt {
    void (*dtor)(RenderNode* self);                               // 0x00
    void (*destroy)(RenderNode* self);                            // 0x04
    void (*draw)(RenderNode* self, const u8* vertex_map);         // 0x08
    be<f32>* (*transform)(RenderNode* self);                      // 0x0c
    void (*set_transform)(RenderNode* self, const be<f32>* m);    // 0x10
    void (*slot_14)(RenderNode* self);                            // 0x14
};
extern const RenderNodeVt g_node_base_vt;                          // 0x4d82c0
struct RenderNode {
    bep<const RenderNodeVt> vt;   // 0x00
    be<u32> kind;                 // 0x04
    bep<RenderNode> next;         // 0x08
    bep<void> material;           // 0x0c
    be<u32> _10;                  // 0x10
};

struct MeshNode;
struct StreamNode : RenderNode {
    bep<const MeshStream> stream;   // 0x14
    be<u32> _18, _1c;               // 0x18
    be<s32> _20, _24;               // 0x20
};
static_assert(sizeof(StreamNode) == 0x28);

struct MeshNode : RenderNode {
    be<s32> _14;                    // 0x14
    be<f32> transform[12];          // 0x18
    bep<GcmHeapBlock> skin;         // 0x48
    be<f32> matrix[16];             // 0x4c
    be<u32> _8c[18];                // 0x8c
    be<f32> _d4;                    // 0xd4
    be<u32> _d8;                    // 0xd8
    bep<Mesh> mesh;                 // 0xdc
    assets::AssetHandle handle;     // 0xe0
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(MeshNode, transform, 0x18);
GOWC_OFFSET(MeshNode, skin, 0x48);
GOWC_OFFSET(MeshNode, mesh, 0xdc);
GOWC_OFFSET(StreamNode, stream, 0x14);
#pragma clang diagnostic pop
static_assert(sizeof(MeshNode) == 0xec);

struct NodeBlock {
    u8* next;
    be<u32>* table;
    u32 slots_left;
    u32 bytes_left;
};
u32 handles_alloc(DrawContext* c, u32 count, u32 bytes, NodeBlock* block);   // 0x1fce18
void handles_free(DrawContext* c, u32 handle);   // 0x1fcce4
u32 mesh_node_create(DrawContext* c, assets::AssetHandle* handle, Mesh* mesh);   // 0x3b0d28
u32 gs_packet_handle_create();   // 0x21fba4
void gs_packet_node_construct(void* node);   // 0x2015a4
GcmHeapBlock* gs_packet_scratch(Gfx* g, s32 count, be<u32>* size);   // 0x1f6d34

RenderNode* draw_context_node(DrawContext* c, u32 handle);   // 0x1fd27c

void gfx_bind_vertex_streams(Gfx* g, const u8* vertex_map, VertexFormat* f, u64 key_a, u64 key_b);   // 0x1f4d70
void gfx_bind_indices(Gfx* g, IndexBuffer* ib);   // 0x1f4b54
void gfx_draw_indexed(Gfx* g, u32 primitive, u32 first_vertex, u32 vertex_count, u32 first_index,
                      u32 index_count);   // 0x1f5b84

}
