#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

struct RangeParams {
    be<f32> range[2];         // 0x00
    be<u32> mode;             // 0x08
};
GOWC_SIZE(RangeParams, 0xc);

bool begin_grain_stepping();
bool end_grain_stepping();
s32 grain_stepping();
s32 get_global_reg(s32 n);
void set_global_reg(s32 n, s8 value);
s32 find_on_stop_marker(const Handler* h);
s32 find_sound_index(const SFXBlock* b, const SFX* s);
u32 block_sound_is_looper(const SFXBlock* b, s32 index);
s32 pan_by_distance(s32 pan, s32 distance);
s32 tone_priority(const SoundHandler* h, const Tone* t);
s32 check_instance_limit(const SFX* sfx, s32 vol, s32 match_sfx, SoundHandler** victim);
SoundHandler* alloc_sound_handler(const SFX* sfx, s32 vol, s32 match_sfx);
void sound_voice_callback(s32 voice, Handler* h, s32 reason);
void update_handler_pitch(Handler* h);
void set_handler_pitch_mod(u32 handle, s16 pm);
void set_handler_pitch_bend(u32 handle, s16 pb);
void set_handler_note(u32 handle, s32 note);
void set_handler_regs(u32 handle, const be<s32>* regs);
void set_handler_reg(u32 handle, u32 reg, s8 value);
s8 get_handler_reg(u32 handle, u32 reg);
s32 get_current_grain(u32 handle);
void set_handler_18_1a(u32 handle, s16 a, s16 b, s32 skip_children);
void set_handler_fx(u32 handle, const be<f32>* fx);
void set_handler_vol_pan_x(u32 handle, s32 vol, s32 pan, s32 x, s32 skip_children);
void set_handler_vol_pan(u32 handle, s32 vol, s32 pan, s32 skip_children);
void refresh_sfx_handlers(const SFX* sfx);
void set_handler_range(u32 handle, const RangeParams* r);
void set_handler_vec(u32 handle, const Handler::Vec3Param* v, u32 mask);
void set_handler_params_14(u32 handle, const be<u32>* p);

}
