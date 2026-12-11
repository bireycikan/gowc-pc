#pragma once
#include "gow1/fx/eval.h"

namespace gowc::fx {

EvalBase* cfe_const_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_time_provider_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_build_from_float_create(void* reader, u32 cursor, void* factories);
EvalBase* cbe_convert_float_to_bool_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_gravity_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_random_s_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_random_vs_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_gaussian_random_s_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_smooth_step_create(void* reader, u32 cursor, void* factories);
EvalBase* cepve_simple_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_scale_rgba_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_gaussian_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_random_v_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_gaussian_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_time_provider_ex_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_random_binary_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_wind_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_distance_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_math_operator_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_math_operator_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_math_operator_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_const_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_scale_ia_create(void* reader, u32 cursor, void* factories);
EvalBase* cepve_sphere_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_turbulence_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_clamp_min_max_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_build_vector_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_attractor_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_sin_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_circle_tangent_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_build_color_hsva_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_build_color_rgba_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_circle_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_const_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_velocity_damp_create(void* reader, u32 cursor, void* factories);
EvalBase* cmpve_swirl_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_range_scale_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_pulse_create(void* reader, u32 cursor, void* factories);
EvalBase* cepve_disc_create(void* reader, u32 cursor, void* factories);
EvalBase* cepve_angle_sphere_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_random_s_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_initial_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_spline_cr3_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_keep_initial_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_timestep_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_random_vs_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_gaussian_random_s_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_keep_initial_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_spline_cr3_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_random_v_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_gaussian_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_random_binary_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_initial_random_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_spline_cr4_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_spline_cr4_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_initial_random_hsvs_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_spline_float_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_follow_value_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_accumulate_create(void* reader, u32 cursor, void* factories);
EvalBase* cce_interpolate_speed_create(void* reader, u32 cursor, void* factories);
EvalBase* cfe_sample_and_hold_create(void* reader, u32 cursor, void* factories);
EvalBase* cve_sample_and_hold_create(void* reader, u32 cursor, void* factories);

}
