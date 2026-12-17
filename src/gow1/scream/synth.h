#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

enum SampleFormat : s32 {
    kSampleAdpcm = 0,
    kSamplePcm16 = 1,
    kSamplePcm32 = 2,
};

struct SynthFilter {
    be<s32> type;             // 0x00
    be<f32> p0;               // 0x04
    be<f32> p1;               // 0x08
    be<f32> p2;               // 0x0c
};
GOWC_SIZE(SynthFilter, 0x10);

struct SynthGainParams {
    be<f32> gain;             // 0x00
    be<f32> _04;              // 0x04
    be<s32> mode;             // 0x08
};
GOWC_SIZE(SynthGainParams, 0xc);

struct SynthConfig {
    be<u32> _00;              // 0x00
    be<u32> flags;            // 0x04
    be<s32> _08;              // 0x08
    be<u32> _0c;              // 0x0c
    be<s32> _10;              // 0x10
    be<u32> _14;              // 0x14
};
GOWC_SIZE(SynthConfig, 0x18);

void synth_set_sample_base(u32 base);                 // 0x3d4348
void synth_voice_setting_nop(s32 voice, s32 value);   // 0x3d4358
const char* synth_name();                             // 0x3d4360
void synth_wait_idle();                               // 0x3d4368
void synth_set_speaker_mode(s32 mode);                // 0x3d43b8
void tick_unlock();                                   // 0x3d4428
s32 tick_trylock();                                   // 0x3d4450
void tick_lock();                                     // 0x3d4480
u32 synth_voice_position(u32 voice);                  // 0x3d44b0
void synth_get_inactive_voices(VoiceFlags* out);      // 0x3d44e8
s32 synth_voice_active(u32 voice);                    // 0x3d45a0
void synth_set_voice_pitch(u32 voice, s32 pitch);     // 0x3d45d0
void synth_update_voice_pitch(s32 voice);             // 0x3d4670
void synth_set_voice_dry_gains(u32 voice, const be<f32>* gains, s32 count);   // 0x3d47a8
void synth_silence_voice(u32 voice);                  // 0x3d47d0
void synth_set_voice_fx_gains(u32 voice, const be<f32>* gains, u32 count);    // 0x3d4860
void synth_voice_stop(u32 voice);                     // 0x3d4890
void synth_voice_key_on(u32 voice);                   // 0x3d48c8
void synth_voice_key_off(u32 voice);                  // 0x3d4900
void synth_set_voice_adsr(u32 voice, u16 adsr1, u16 adsr2);   // 0x3d4938
void synth_set_voice_gain_params(u32 voice, const SynthGainParams* p);   // 0x3d49e0
void synth_set_voice_filter_band(u32 voice, s32 band, const SynthFilter* f);   // 0x3d4a18
void synth_set_voice_filter_unused(u32 voice, const SynthFilter* f);   // 0x3d4a58
void synth_set_voice_filter(u32 voice, const SynthFilter* f);   // 0x3d4a98
void synth_start_voice_sample(u32 voice, u32 start, u32 size, s32 format, u32 loop);   // 0x3d4ad8
void synth_start_voice_sample_looped(u32 voice, u32 start, u32 size, s32 format);    // 0x3d4ce8
void synth_start_voice_bank_sample(u32 voice, u32 offset, u32 size, s32 format, u32 loop);   // 0x3d4cf0
void synth_shutdown();                                // 0x3d4d08
void synth_remove_callbacks();                        // 0x3d4d30
void synth_install_callbacks();                       // 0x3d4d80
s32 synth_start(u32 flags, s32 a, s32 b);             // 0x3d4dd0

}
