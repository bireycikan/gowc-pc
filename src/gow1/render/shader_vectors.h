#pragma once
#include "gow1/render/compiled_shader.h"
#include "gow1/render/dinkum_sort.h"
#include "gow1/render/dinkum_vector.h"
#include "gow1/render/rsx_program.h"

namespace gowc::render {

be<u16>* u16_ucopy(const be<u16>* f, const be<u16>* l, be<u16>* d);
bool u16_vec_buy(ps3std::vector<be<u16>>* v, u32 n);

void vertex_param_vec_insert_n(ps3std::vector<VertexParam>* v, VertexParam* where, u32 n,
                               const VertexParam* val);
void pass_ptr_vec_insert_n(ps3std::vector<bep<CompiledPass>>* v, bep<CompiledPass>* where, u32 n,
                           const bep<CompiledPass>* val);
void fragment_param_vec_insert_n(ps3std::vector<FragmentParam>* v, FragmentParam* where, u32 n,
                                 const FragmentParam* val);

dinkum::SortRange<VertexParam> vertex_param_partition(VertexParam* first, VertexParam* last);
void vertex_param_sort(VertexParam* first, VertexParam* last, s32 ideal);
dinkum::SortRange<SamplerParam> sampler_param_partition(SamplerParam* first, SamplerParam* last);
void sampler_param_sort(SamplerParam* first, SamplerParam* last, s32 ideal);
void fragment_param_swap(FragmentParam* a, FragmentParam* b);
void fragment_param_rotate(FragmentParam* first, FragmentParam* mid, FragmentParam* last);
void fragment_param_adjust_heap(FragmentParam* first, s32 hole, s32 bottom, FragmentParam val);
dinkum::SortRange<FragmentParam> fragment_param_partition(FragmentParam* first, FragmentParam* last);
void fragment_param_sort(FragmentParam* first, FragmentParam* last, s32 ideal);

}
