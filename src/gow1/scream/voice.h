#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

struct VoiceFx {
    be<s32> type;             // 0x00
    be<s32> size;             // 0x04
    be<u32> range_mode;       // 0x08
    u16 fx_index() const { return u16(u32(range_mode) & 0xffffu); }
    be<f32> a;                // 0x0c
    be<f32> b;                // 0x10
    be<f32> c;                // 0x14
    be<u32> mode;             // 0x18
};
GOWC_SIZE(VoiceFx, 0x1c);

void set_voice_range(s32 range, s32 first, s32 last);   // 0x3ddac8
void vag_loop_info(s32 looped, s32 pcm, u32* data, u32* size, u32* loop);   // 0x3ddb00
void get_keyed_on_voices(VoiceFlags* out);  // 0x3ddc20
void get_released_voices(VoiceFlags* out);  // 0x3ddc58
s32 get_voice_state(s32 v);                 // 0x3ddc90
u8 get_voice_priority(s32 v);               // 0x3ddcb0
Voice* get_voice(s32 v);                    // 0x3ddcd0
void tone_pitch(const Tone* t, s32 bend, s32 detune, s32 note, s32 fine, s32* out_note, s32* out_fine);   // 0x3ddcf0
u16 note_to_pitch(u16 center_note, u16 center_fine, u16 note, s16 fine);   // 0x3dddf0
u16 tone_note_to_pitch(s8 center_note, s8 center_fine, u16 note, s16 fine);   // 0x3ddf80
void kill_all_voices();                     // 0x3de020
void queue_key_on(s32 v);                   // 0x3de070
void key_off_voices(const VoiceFlags* voices, s32 call_back);   // 0x3de0e8
void release_voice(s32 v);                  // 0x3de260
void unlock_voices();                       // 0x3de350
void free_voice(s32 v);                     // 0x3de378
void kill_voices_of(const void* object, s32 call_back);   // 0x3de440
void kill_voices(const VoiceFlags* voices, s32 call_back);   // 0x3de600
void voice_ended(s32 v);                    // 0x3de7e0
void unreserve_voice(s32 v);                // 0x3de8c0
void init_voices();                         // 0x3de920
void flush_kills();                         // 0x3dea70
u32 voice_age(s32 v);                       // 0x3deb48
s32 alloc_voice(s32 range, s32 priority, s32 locked);   // 0x3debb8
s32 reserve_voice(s32 range, s32 priority); // 0x3defa8
void link_started_voice(s32 v);             // 0x3df038
void start_voices(const VoiceFlags* voices);   // 0x3df158
void resume_voices(const VoiceFlags* voices);  // 0x3df280
void resume_handler_voices(const Handler* owner);   // 0x3df328
void pause_voices(const VoiceFlags* voices);   // 0x3df410
void pause_handler_voices(const Handler* owner);    // 0x3df4b8
void flush_key_offs();                      // 0x3df5a0
void flush_key_ons();                       // 0x3df690
void apply_voice_fx(s32 v, const VoiceFx* fx, u32 set_by_handler);   // 0x3df7a0
void start_voice(s32 v, s32 noise, const VoiceFx* fx);   // 0x3df8e8

}
