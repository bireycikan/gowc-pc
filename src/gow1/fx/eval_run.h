#pragma once
#include "gowc/types.h"

namespace gowc::fx {

struct EvalRunCtx {
    bep<be<u32>> rng;   // 0x00
    be<u32> base;       // 0x04
    u8 _08[0x28];
    be<f32> time;       // 0x30
};

void cve_gaussian_random_construct(void* self);
void cve_math_operator_construct(void* self);
void cve_build_from_float_construct(void* self);
void cve_spline_vector_construct(void* self);
void cve_circle_tangent_construct(void* self);
void cve_circle_construct(void* self);
void cve_initial_random_construct(void* self, be<u32>* cursor);
void cve_random_construct(void* self);
void cve_build_vector_construct(void* self);
void cfe_timestep_construct(void* self, be<u32>* cursor);
void cfe_accumulate_construct(void* self, be<u32>* cursor);
void cfe_follow_value_construct(void* self, be<u32>* cursor);
void cfe_initial_random_binary_construct(void* self, be<u32>* cursor);
void cfe_keep_initial_construct(void* self, be<u32>* cursor);
void cfe_initial_gaussian_random_construct(void* self, be<u32>* cursor);
void cfe_initial_gaussian_random_s_construct(void* self, be<u32>* cursor);
void cfe_initial_random_vs_construct(void* self, be<u32>* cursor);
void cfe_initial_random_v_construct(void* self, be<u32>* cursor);
void cfe_initial_random_s_construct(void* self, be<u32>* cursor);
void cfe_sample_and_hold_construct(void* self, be<u32>* cursor);
void cmpve_velocity_damp_construct(void* self);
void cmpve_attractor_construct(void* self);
void cmpve_turbulence_construct(void* self);
void cmpve_swirl_construct(void* self);
void cmpve_gravity_construct(void* self);
void cve_const_construct(void* self);
void cepve_disc_construct(void* self);
void cepve_simple_construct(void* self);
void cepve_angle_sphere_construct(void* self);
void cce_interpolate_speed_construct(void* self, be<u32>* cursor);
void cce_keep_initial_construct(void* self, be<u32>* cursor);
void cve_sample_and_hold_construct(void* self, be<u32>* cursor);

f32 cfe_follow_value_eval(void* self, EvalRunCtx* c);
f32 cfe_range_scale_eval(void* self, EvalRunCtx* c);
f32 cfe_random_eval(void* self, EvalRunCtx* c);
f32 cfe_random_s_eval(void* self, EvalRunCtx* c);
void cfe_initial_random_s_stamp(void* self, EvalRunCtx* c);
f32 cfe_random_vs_eval(void* self, EvalRunCtx* c);
void cfe_initial_random_vs_stamp(void* self, EvalRunCtx* c);
f32 cfe_random_v_eval(void* self, EvalRunCtx* c);
f32 cfe_random_binary_eval(void* self, EvalRunCtx* c);
f32 cfe_sine_eval(void* self, EvalRunCtx* c);
f32 cfe_math_operator_eval(void* self, EvalRunCtx* c);

f32* cce_build_color_hsva_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_scale_rgba_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_build_color_rgba_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_spline_color_eval(f32* out, void* self, EvalRunCtx* c);
void cce_initial_random_hsvs_stamp(void* self, EvalRunCtx* c);
f32* cce_scale_ia_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_math_operator_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_interpolate_speed_eval(f32* out, void* self, EvalRunCtx* c);

f32* cve_spline_vector_eval(f32* out, void* self, EvalRunCtx* c);

s32 cmpve_velocity_damp_apply(f32 dt, void* self, EvalRunCtx* c, void*, void*, void*, f32* vel);

void cude_branch2_children(void* self, void* unused, be<u32>* out);
void cude_branch2_stamp(void* self, EvalRunCtx* c);
void cude_branch2_slot0c(void* self);
const char* cude_branch2_eval(void* self);
void cude_string_value(void* self, void* unused, be<u32>* out);
const char* cude_string_eval(void* self);

f32* cce_spline_cr4_eval(f32* out, void* self, EvalRunCtx* c);
f32* cce_spline_cr3_eval(f32* out, void* self, EvalRunCtx* c);
void cve_spline_vector_range(void* self, void* out);
void cfe_spline_float_range(void* self, void* out);
void cepve_disc_eval(void* self, EvalRunCtx* c, f32* pos, f32* vel);
f32* cve_circle_tangent_eval(f32* out, void* self, EvalRunCtx* c);
f32* cve_circle_eval(f32* out, void* self, EvalRunCtx* c);
s32 cmpve_swirl_apply(f32 dt, void* self, EvalRunCtx* c, void*, void*, const f32* pos, f32* vel);

}
