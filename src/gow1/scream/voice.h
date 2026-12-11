#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

struct VoiceFx {
    be<s32> type;             // 0x00
    be<s32> size;             // 0x04
    union {
        be<u32> range_mode;   // 0x08
        struct {
            u8 _08[2];
            be<u16> index;    // 0x0a
        };
    };
    be<f32> a;                // 0x0c
    be<f32> b;                // 0x10
    be<f32> c;                // 0x14
    be<u32> mode;             // 0x18
};
GOWC_SIZE(VoiceFx, 0x1c);

void set_voice_range(s32 range, s32 first, s32 last);
void vag_loop_info(s32 looped, s32 pcm, u32* data, u32* size, u32* loop);
void get_keyed_on_voices(VoiceFlags* out);
void get_released_voices(VoiceFlags* out);
s32 get_voice_state(s32 v);
u8 get_voice_priority(s32 v);
Voice* get_voice(s32 v);
void tone_pitch(const Tone* t, s32 bend, s32 detune, s32 note, s32 fine, s32* out_note, s32* out_fine);
u16 note_to_pitch(u16 center_note, u16 center_fine, u16 note, s16 fine);
u16 tone_note_to_pitch(s8 center_note, s8 center_fine, u16 note, s16 fine);
void kill_all_voices();
void queue_key_on(s32 v);
void key_off_voices(const VoiceFlags* voices, s32 call_back);
void release_voice(s32 v);
void unlock_voices();
void free_voice(s32 v);
void kill_voices_of(const void* object, s32 call_back);
void kill_voices(const VoiceFlags* voices, s32 call_back);
void voice_ended(s32 v);
void unreserve_voice(s32 v);
void init_voices();
void flush_kills();
u32 voice_age(s32 v);
s32 alloc_voice(s32 range, s32 priority, s32 locked);
s32 reserve_voice(s32 range, s32 priority);
void link_started_voice(s32 v);
void start_voices(const VoiceFlags* voices);
void resume_voices(const VoiceFlags* voices);
void resume_handler_voices(const Handler* owner);
void pause_voices(const VoiceFlags* voices);
void pause_handler_voices(const Handler* owner);
void flush_key_offs();
void flush_key_ons();
void apply_voice_fx(s32 v, const VoiceFx* fx, u32 set_by_handler);
void start_voice(s32 v, s32 noise, const VoiceFx* fx);

}
