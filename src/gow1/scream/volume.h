#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

enum PlaybackMode : s32 {
    kModeMono = 0x1,
    kModeStereo = 0x2,
    kModeStereoHP = 0x4,
    kModeDpl2 = 0x8,
    kMode51 = 0x20,
    kMode71 = 0x40,
    kModeCenterLR = 0x100,
    kModeLcr = 0x300,
    kModeCurve = 0x400,
    kModeTablePan = 0x8000,
};

s32 sound_vol_group(const SFXBlock* block, s16 index);
void reset_group_duckers();
s32 get_group_volume(s32 group);
s32 get_playback_mode();
s16 get_volume_curve();
void compute_volume_pan(s32 vol, s32 pan_a, s32 vol2, s32 pan_b, s32 pan_c, be<s32>* out, u32 flags);
void pan_to_lr(s32 vol, s32 pan, be<s16>* lr);
s16 group_scaled_volume(s16 vol, s32 group);
s16 midi_pan_to_degrees(s32 pan);
void set_group_ducker(u32 group, const GroupDucker* params);
float group_gain(s32 group);
void apply_playback_mode();
void set_playback_mode(s32 mode);
void init_audio_output();
s32 handle_vol_group(u32 handle);
void compute_output_gains(const be<s32>* vol_pan, float vol, float dry, float wet, float pan_offset, float spread,
                          s32 group, s16 flags, be<f32>* gains);
s32 update_voice_volume(s32 voice, s32 reset);
void refresh_group_volumes(u32 mask);
void update_duckers();
void set_volume_curve(s16 curve);
void set_group_volume(s32 group, s32 vol);

}
