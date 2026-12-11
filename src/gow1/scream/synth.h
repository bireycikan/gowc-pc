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

void synth_set_sample_base(u32 base);
void synth_voice_setting_nop(s32 voice, s32 value);
const char* synth_name();
void synth_wait_idle();
void synth_set_speaker_mode(s32 mode);
void tick_unlock();
s32 tick_trylock();
void tick_lock();
u32 synth_voice_position(u32 voice);
void synth_get_inactive_voices(VoiceFlags* out);
s32 synth_voice_active(u32 voice);
void synth_set_voice_pitch(u32 voice, s32 pitch);
void synth_update_voice_pitch(s32 voice);
void synth_set_voice_dry_gains(u32 voice, const be<f32>* gains, s32 count);
void synth_silence_voice(u32 voice);
void synth_set_voice_fx_gains(u32 voice, const be<f32>* gains, u32 count);
void synth_voice_stop(u32 voice);
void synth_voice_key_on(u32 voice);
void synth_voice_key_off(u32 voice);
void synth_set_voice_adsr(u32 voice, u16 adsr1, u16 adsr2);
void synth_set_voice_gain_params(u32 voice, const SynthGainParams* p);
void synth_set_voice_filter_band(u32 voice, s32 band, const SynthFilter* f);
void synth_set_voice_filter_unused(u32 voice, const SynthFilter* f);
void synth_set_voice_filter(u32 voice, const SynthFilter* f);
void synth_start_voice_sample(u32 voice, u32 start, u32 size, s32 format, u32 loop);
void synth_start_voice_sample_looped(u32 voice, u32 start, u32 size, s32 format);
void synth_start_voice_bank_sample(u32 voice, u32 offset, u32 size, s32 format, u32 loop);
void synth_shutdown();
void synth_remove_callbacks();
void synth_install_callbacks();
s32 synth_start(u32 flags, s32 a, s32 b);

}
