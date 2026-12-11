#pragma once
#include "gowc/types.h"

namespace gowc::core {
struct Reader;
struct Stream;
}

namespace gowc::component {

be<f32>* mat34_blend(f32 t, be<f32>* out, const be<f32>* a, const be<f32>* b);
void mat34_read(be<f32>* m, core::Reader* r);
void mat34_write(const be<f32>* m, core::Stream* s);
s32 quat_same_hemisphere(const f32* a, const f32* b);
void quat_align(f32* a, const f32* b);
f32 quat_angle_acos(const f32* a, const f32* b);
f32* mat3_to_quat(f32* q, const f32* m);
f32* mat4_rows_to_quat(f32* q, const be<f32>* m);
f32* mat34_to_quat(f32* q, const be<f32>* m);
f32* quat_from_rotvec(f32* q, const f32* v);
f32* quat_exp(f32* q, const f32* v);
f32* quat_log(f32* out, const f32* q);
f32* quat_from_axis_angle(f32 angle, f32* q, const f32* axis);
f32 quat_angle(const f32* a, const f32* b);
f32* quat_slerp(f32 t, f32* out, const f32* a, const f32* b);
f32* quat_squad(f32 t, f32* out, const f32* q0, const f32* a, const f32* b, const f32* q1);
f32* quat_slerp_short(f32 t, f32* out, const f32* a, const f32* b);
f32* quat_squad_tangent(f32* out, const f32* prev, const f32* q, const f32* next);
f32* quat_squad4(f32 t, f32* out, const f32* q0, const f32* q1, const f32* q2, const f32* q3);
f32* quat_turn_tilt(f32* out, const f32* a, const f32* b);
s32 vec3_max_axis(const f32* v);
be<f32>* look_at(be<f32>* out, const be<f32>* eye, const be<f32>* target, const be<f32>* up);
be<f32>* mat34_rotate_from_to(be<f32>* out, const be<f32>* from, const be<f32>* to);
s32 vec3_axis_pick(const f32* v);
s32 vec3_axis_test(const f32* v);
f32 vec3_normalize(f32* v);
f32 vec3_normalize_eps(f32* v);
void vec3_write(const be<f32>* v, core::Stream* s);
f32* vec3_length_to(f32* out, const f32* v);

}
