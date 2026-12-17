#include <cstring>

#include "gow1/core/stream.h"
#include "gow1/render/dinkum_vector.h"
#include "gow1/render/mesh.h"
#include "gow1/render/model_file.h"
#include "sdk/ps3std/vector.h"

namespace gowc::assets {
void bounds_write(const be<f32>* box, void* stream);   // 0x2d2cfc
}

namespace gowc::core {
u32 word_rotl8(const be<u32>* w);   // 0x26702c
}

namespace gowc::render {

// @gow1 00219a40 @gow2 0016b740
void mesh_stream_write(const MeshStream* s, core::Stream* out) {
    assets::bounds_write(s->bounds.min, out);
    core::stream_write_be<s16>(out, s->material);
    core::stream_put(out, u8(u32(s->primitive)));
    core::stream_write_be<u32>(out, s->first_vertex);
    core::stream_write_be<u32>(out, s->vertex_count);
    core::stream_write_be<u32>(out, s->first_index);
    core::stream_write_be<u32>(out, s->index_count);
    const ps3std::vector<be<u32>>& b = s->bones;
    const u32 n = b.first ? u32(s32(addr_of(b.last.get()) - addr_of(b.first.get())) >> 2) : 0u;
    core::stream_write_be<u32>(out, n);
    for (const be<u32>* p = b.first.get(); p != b.last.get(); ++p) core::stream_write_be<u32>(out, *p);
}

// @gow1 00269e64 @gow2 0018ae7c
void colours_argb_to_rgba(const ps3std::vector<be<u32>>* src, ps3std::vector<be<u32>>* dst) {
    if (dst->last.get() != dst->first.get()) dst->last = dst->first.get();
    dst->reserve(src->size());
    for (u32 i = 0; src->first && i < src->size(); ++i) dst->push_back(core::word_rotl8(&src->first.get()[i]));
}

// @gow1 00267ac0 @gow2 00188ad8
void read_index_list_copy(ps3std::vector<be<u32>>* v, core::Reader* r) { read_index_list(v, r); }

// @gow1 003c58b0 @gow2 003cef20
MeshStream* mesh_stream_assign(MeshStream* d, const MeshStream* s) {
    std::memcpy(&d->bounds, &s->bounds, sizeof(d->bounds));
    d->material = s->material;
    d->primitive = s->primitive;
    d->first_vertex = s->first_vertex;
    d->vertex_count = s->vertex_count;
    d->first_index = s->first_index;
    d->index_count = s->index_count;
    dinkum::assign(&d->bones, &s->bones, [] { ps3std::throw_length_error("vector<T> too long"); });
    return d;
}

}
