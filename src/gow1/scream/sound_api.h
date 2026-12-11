#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

s32 set_random_index(u16 index);
void set_pan_table(be<s16>* table);
be<s16>* get_pan_table();
void select_pan_table(s32 which);
s32 get_block_type_word(SFXBlock* b);
void set_81240c(s32 value);
s32 get_81240c();
s32 collect_tones(SFXBlock* b, s32 prog, s32 key, bep<Tone>* out);
s32 sound_name_hash(const char* name);
s32 find_sound_by_name(SFXBlock* b, const char* name, SFXBlock** out);
SFXBlock* find_block_by_name(const char* name);
void stop_block_sounds(SFXBlock* b, s32 immediate);
s32 get_sound_pitch_mod(u32 handle);
s32 get_sound_pan(u32 handle);
s32 get_sound_pitch_bend(u32 handle);
s32 get_sound_note(u32 handle);
void get_sound_18_1a(u32 handle, s16* a, s16* b);
u32 sound_is_still_playing(u32 handle);
void continue_sound(u32 handle);
void pause_sound(u32 handle);
void set_sound_regs(u32 handle, const be<s32>* regs);
void set_sound_reg(u32 handle, s32 reg, s8 value);
s32 get_sound_reg(u32 handle, s32 reg);
void set_sound_pitch_mod(u32 handle, s16 pm);
void set_sound_pitch_bend(u32 handle, s16 pb);
void set_sound_note(u32 handle, s32 note);
void set_sound_fx(u32 handle, const be<f32>* fx);
void set_sound_range(u32 handle, const be<u32>* range);
void set_sound_vec(u32 handle, const Handler::Vec3Param* v, u32 mask);
void set_sound_params_14(u32 handle, const be<u32>* p);
void set_sound_18_1a(u32 handle, s16 a, s16 b);
void set_sound_vol_pan_x(u32 handle, s32 vol, s32 pan, s32 x);
u32 set_sound_params(u32 handle, PlayParams* p);
u32 set_sound_fx_levels(u32 handle, const f32* levels);
void set_sound_vol_pan(u32 handle, s32 vol, s32 pan);
u32 set_sound_vol_pan_pm_pb(u32 handle, u32 mask, s32 vol, s32 pan, s16 pm, s16 pb);
void* get_sound_user_data(SFXBlock* b, const char* bank_name, s32 index, const char* sound_name);
s32 is_sound_a_looper(SFXBlock* b, const char* bank_name, s32 index, const char* sound_name);
s32 is_block_sound_a_looper(SFXBlock* b, s32 index);
void stop_sound(u32 handle);
u32 play_sound_ex(SFXBlock* b, s32 index, s32 vol, s32 pan, s16 pm, s16 pb);
u32 play_sound_params(PlayParams* p);
u32 play_sound_by_name(SFXBlock* b, const char* bank_name, const char* sound_name, s32 vol, s32 pan, s16 pm, s16 pb);

}
