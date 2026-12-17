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

s32 sound_vol_group(const SFXBlock* block, s16 index);   // 0x3d1e40
void reset_group_duckers();                // 0x3d1e90
s32 get_group_volume(s32 group);           // 0x3d1ed8
s32 get_playback_mode();                   // 0x3d1f08
s16 get_volume_curve();                    // 0x3d1f18
void compute_volume_pan(s32 vol, s32 pan_a, s32 vol2, s32 pan_b, s32 pan_c, be<s32>* out, u32 flags);   // 0x3d1f28
void pan_to_lr(s32 vol, s32 pan, be<s16>* lr);   // 0x3d20a0
s16 group_scaled_volume(s16 vol, s32 group);   // 0x3d2378
s16 midi_pan_to_degrees(s32 pan);          // 0x3d2450
void set_group_ducker(u32 group, const GroupDucker* params);   // 0x3d24a0
float group_gain(s32 group);               // 0x3d2600
void apply_playback_mode();                // 0x3d26c0
void set_playback_mode(s32 mode);          // 0x3d2b00
void init_audio_output();                  // 0x3d2b10
s32 handle_vol_group(u32 handle);          // 0x3d2b90
void compute_output_gains(const be<s32>* vol_pan, float vol, float dry, float wet, float pan_offset, float spread,
                          s32 group, s16 flags, be<f32>* gains);   // 0x3d2bd0
s32 update_voice_volume(s32 voice, s32 reset);   // 0x3d3a30
void refresh_group_volumes(u32 mask);      // 0x3d3e18
void update_duckers();                     // 0x3d3f80
void set_volume_curve(s16 curve);          // 0x3d4218
void set_group_volume(s32 group, s32 vol); // 0x3d4230

}
