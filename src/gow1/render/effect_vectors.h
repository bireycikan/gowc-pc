#pragma once
#include "gow1/render/dinkum_vector.h"
#include "gow1/render/effect_file.h"
#include "sdk/libc/ps3std/string.h"

namespace gowc::render {

void string_copy(game::StdString* s, const game::StdString* right);
ps3std::string* string_assign(ps3std::string* s, const char* p);

[[noreturn]] void state_vec_xlen();
void state_vec_tidy(ps3std::vector<EffectState>* v);
void state_vec_copy(ps3std::vector<EffectState>* d, const ps3std::vector<EffectState>* s);
ps3std::vector<EffectState>* state_vec_assign(ps3std::vector<EffectState>* d,
                                              const ps3std::vector<EffectState>* s);
void state_vec_insert_n(ps3std::vector<EffectState>* v, EffectState* where, u32 n, const EffectState* val);

[[noreturn]] void param_vec_xlen();
void param_vec_tidy(ps3std::vector<EffectParam>* v);
void param_vec_copy(ps3std::vector<EffectParam>* d, const ps3std::vector<EffectParam>* s);
ps3std::vector<EffectParam>* param_vec_assign(ps3std::vector<EffectParam>* d,
                                              const ps3std::vector<EffectParam>* s);
void param_vec_insert_n(ps3std::vector<EffectParam>* v, EffectParam* where, u32 n, const EffectParam* val);

[[noreturn]] void body_vec_xlen();
bool body_vec_buy(ps3std::vector<EffectPassBody>* v, u32 n);
ps3std::vector<EffectPassBody>* body_vec_assign(ps3std::vector<EffectPassBody>* d,
                                                const ps3std::vector<EffectPassBody>* s);
void body_vec_insert_n(ps3std::vector<EffectPassBody>* v, EffectPassBody* where, u32 n,
                       const EffectPassBody* val);

[[noreturn]] void pass_vec_xlen();
void pass_vec_insert_n(ps3std::vector<EffectPass>* v, EffectPass* where, u32 n, const EffectPass* val);
[[noreturn]] void state_block_vec_xlen();
void state_block_vec_insert_n(ps3std::vector<EffectStateBlock>* v, EffectStateBlock* where, u32 n,
                              const EffectStateBlock* val);
[[noreturn]] void param_block_vec_xlen();
void param_block_vec_insert_n(ps3std::vector<EffectParamBlock>* v, EffectParamBlock* where, u32 n,
                              const EffectParamBlock* val);
[[noreturn]] void technique_vec_xlen();
void technique_vec_insert_n(ps3std::vector<EffectTechnique>* v, EffectTechnique* where, u32 n,
                            const EffectTechnique* val);

template <class T> struct EffectVec;
#define GOWC_EFFECT_VEC(T, prefix)                                                     \
    template <> struct EffectVec<T> {                                                  \
        static constexpr dinkum::Xlen xlen = prefix##_vec_xlen;                        \
        static constexpr auto insert_n = prefix##_vec_insert_n;                        \
    };
GOWC_EFFECT_VEC(EffectState, state)
GOWC_EFFECT_VEC(EffectParam, param)
GOWC_EFFECT_VEC(EffectPassBody, body)
GOWC_EFFECT_VEC(EffectPass, pass)
GOWC_EFFECT_VEC(EffectStateBlock, state_block)
GOWC_EFFECT_VEC(EffectParamBlock, param_block)
GOWC_EFFECT_VEC(EffectTechnique, technique)
#undef GOWC_EFFECT_VEC

}
