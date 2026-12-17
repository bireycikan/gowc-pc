#pragma once

#include "gow1/scream/scream.h"

namespace gowc::snd {

struct StreamParams {
    be<s32> vol_base;         // 0x00
    be<s32> pan_base;         // 0x04
    be<s16> pitch_mod;        // 0x08
    u8 _unk_0a[6];            // 0x0a
    be<u32> mask;             // 0x10
    be<u32> _14;              // 0x14
    be<f32> _18[3];           // 0x18
    be<f32> fx_send;          // 0x24
    be<f32> fx_gains[8];      // 0x28
    be<f32> vol_scale;        // 0x48
    u8 _unk_4c[4];            // 0x4c
    be<s32> _50;              // 0x50
    be<s16> _54;              // 0x54
    be<s16> _56;              // 0x56
    Handler::Vec3Param vec[4];   // 0x58
    be<f32> range[2];         // 0x98
    be<u32> range_mode;       // 0xa0
    be<u16> _a4;              // 0xa4
    be<u16> _a6;              // 0xa6
    be<s16> vol;              // 0xa8
    be<s16> pan;              // 0xaa
    be<f32> levels[8];        // 0xac
    bep<char> filename;       // 0xcc
    be<u32> _d0;              // 0xd0
    be<u32> bin_off;          // 0xd4
    be<u32> bin_len;          // 0xd8
    be<s32> vol_group;        // 0xdc
    be<u32> flags;            // 0xe0
    be<u32> _e4;              // 0xe4
    be<u32> sync_handle;      // 0xe8
    be<s32> _ec;              // 0xec
    be<f32> file_time_base;   // 0xf0
    u8 queue_mark;            // 0xf4
    u8 _f5[3];
    be<u32> queue_handle;     // 0xf8
    be<s32> _fc;              // 0xfc
    be<s32> _100;             // 0x100
    be<u32> _104;             // 0x104
};
GOWC_SIZE(StreamParams, 0x108);

struct TrackVolumes {
    u8 _unk_00[2];            // 0x00
    be<u16> mask;             // 0x02
    be<f32> vol[8];           // 0x04
    u8 _unk_24[0x20];         // 0x24
    be<f32> time[8];          // 0x44
};
GOWC_SIZE(TrackVolumes, 0x64);

struct TrackVolEffect {
    be<u32> flags;            // 0x00
    be<s32> _04;              // 0x04
    be<s32> _08;              // 0x08
    bep<Effect> next;         // 0x0c
    fnp<s32(Effect*, Handler*)> callback;   // 0x10
    be<f32> step[8];          // 0x14
    u8 _unk_34[0x22];         // 0x34
    be<u16> mask;             // 0x56
    be<f32> target[8];        // 0x58
    u8 _unk_78[0x20];         // 0x78
    be<f32> time[8];          // 0x98
};
GOWC_SIZE(TrackVolEffect, 0xb8);

s32 grain_stream(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e4e20
s32 grain_branch_to_child(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e5838
s32 grain_silence_voices(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e5b48
s32 grain_plugin(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e5bb8
s32 grain_key_off_voices(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e5c50
s32 stop_sound_script(SoundHandler* h, s32 immediate, s32 mark_stopping);   // 0x3e5ca0
void key_off_sound(u32 handle);   // 0x3e5ed0
s32 grain_lfo(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e5f80
s32 grain_tone(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e60f8
u32 start_sound_at_grain(SFXBlock* block, u32 index, s16 grain, const be<f32>* fx);   // 0x3e6688
void print_handle_started(Handler* h);   // 0x3e68f8
u32 play_sound(SFXBlock* block, s32 index, s8 vol_group, s16 vol, s16 pan, const PlayParams* p);   // 0x3e6af0
s32 grain_start_child_sound(SoundHandler* h, SFX* sfx, Grain* g);   // 0x3e7308
s32 grain_step();   // 0x3e79f0
s32 track_volume_effect(Effect* e, Handler* h);   // 0x3e7a48
void set_track_volumes(u32 handle, const TrackVolumes* p);   // 0x3e7cb8
s32 auto_vol_effect(Effect* e, Handler* h);   // 0x3e80d0
void auto_vol(u32 handle, s32 vol, s32 time, s32 mode);   // 0x3e82c0

}
