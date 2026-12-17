#pragma once
#include "gowc/types.h"

namespace gowc::snd::nsynth {

struct Config {
    be<u32> version;      // 0x00
    be<u32> flags;        // 0x04
    be<s32> priority;     // 0x08
    be<u32> stack_size;   // 0x0c
    be<s32> dsp_arg;      // 0x10
    be<u32> channels;     // 0x14
};

struct Panner {
    be<u32> _00;
    be<u32> outputs;          // 0x04
    be<u32> speakers;         // 0x08
    be<u32> mask;             // 0x0c
    be<u32> new_mask;         // 0x10
    be<u32> magic;            // 0x14
    u8 _18[8];
    be<f32> angle[8];         // 0x20
    be<f32> arc_after[8];     // 0x40
    be<f32> arc_before[8];    // 0x60
    be<f32> inv_after[8];     // 0x80
    be<f32> inv_before[8];    // 0xa0
};
static_assert(sizeof(Panner) == 0xc0);

using Hook = s32 (*)();
using AllocFn = void* (*)(u32 size);
using FreeFn = void (*)(void* p);
using SlotFn = s32 (*)();

struct State {
    be<u32> flags;            // 0x00
    be<s32> priority;         // 0x04
    be<u32> stack_size;       // 0x08
    be<s32> dsp_arg;          // 0x0c
    be<u32> initialized;      // 0x10
    be<u32> running;          // 0x14
    be<s32> lock;             // 0x18
    be<s32> lock_depth;       // 0x1c
    be<u64> lock_owner;       // 0x20
    Hook init_hook;           // 0x28
    Hook start_hook;          // 0x2c
    Hook stop_hook;           // 0x30
    Hook shutdown_hook;       // 0x34
    SlotFn generate[8];       // 0x38
    Hook post[8];             // 0x58
    be<s32> generated[8];     // 0x78
    be<s32> block_frames;     // 0x98
    be<f32> sample_rate;      // 0x9c
    be<s32> _a0;              // 0xa0
    be<u32> channels;         // 0xa4
    be<s32> _a8;              // 0xa8
    be<u32> speakers;         // 0xac
    AllocFn alloc;            // 0xb0
    FreeFn free;              // 0xb4
};

struct SpeakerLayout {
    be<s32> angles;           // 0x00
    be<f32> angle_step;       // 0x04
    be<s32> spreads;          // 0x08
    be<f32> spread_step;      // 0x0c
    be<s32> speakers;         // 0x10
    be<s32> outputs;          // 0x14
    be<s32> _18;              // 0x18
    u8 _1c[4];
    be<u32> _20;              // 0x20
    bep<be<f32>> gains;       // 0x24
    u8 _28[4];
    be<u32> _2c;              // 0x2c
    be<u32> _30;              // 0x30
    char name[12];            // 0x34
};
static_assert(sizeof(SpeakerLayout) == 0x40);
struct LayoutNode {
    bep<SpeakerLayout> layout;
    bep<LayoutNode> next;
};

extern State g_state;
extern Panner g_panner;

s32 set_alloc(AllocFn f);          // 0x3e8738
s32 set_free(FreeFn f);            // 0x3e874c
s32 set_init_hook(Hook f);         // 0x3e8760
s32 set_start_hook(Hook f);        // 0x3e8774
s32 set_stop_hook(Hook f);         // 0x3e8788
s32 set_shutdown_hook(Hook f);     // 0x3e879c
s32 start();                       // 0x3e8624
s32 stop();                        // 0x3e8680
s32 shutdown();                    // 0x3e86dc
s32 boot(u32 flags);               // 0x3e8834
s32 set_speaker_mode(s32 mode);    // 0x3e8898
s32 speaker_mode();                // 0x3e87dc
s32 set_output(f32 rate, s32 a0, u32 channels, s32 a8);   // 0x3e8a18
s32 init(Config* c);
s32 set_generate(s32 slot, SlotFn f);   // 0x3e8b6c
s32 set_post(s32 slot, Hook f);         // 0x3e8b00
s32 get_output(be<f32>* rate, be<s32>* a0, be<u32>* channels, be<s32>* a8);   // 0x3e87b0
void panner_layout(Panner* p, const be<f32>* angles, u32 mask);   // 0x3ed14c

void init_layouts();                              // 0x3edef0
LayoutNode* add_layout(LayoutNode* n);            // 0x3eefb0
s32 remove_layout(LayoutNode* n);                 // 0x3ef038
s32 layout_count();                               // 0x3ef110
void get_layouts(bep<LayoutNode>* out);           // 0x3ef120
void select_layout(LayoutNode* n);                // 0x3ef160
LayoutNode* current_layout();                     // 0x3ef170
void layout_init(SpeakerLayout* l, s32 angles, s32 spreads, s32 speakers, s32 outputs, s32 _18, be<f32>* gains,
                 u32 _20, u32 _30, u32 _2c, const char* name);   // 0x3ef890

void mat4_prepare(f32* out, const f32* in);       // 0x3edbe8
void basis_mat4(f32* out, const f32* a, const f32* b, const f32* pos);  // 0x3ee348
void vec_to_angles_negz(f32* out, const f32* v);  // 0x3ee4e0
void vec_to_angles_posz(f32* out, const f32* v);  // 0x3ee838
void basis_point_to_angles(f32* out, const f32* row, const f32* a, const f32* b, const f32* point);  // 0x3eeb90
void mat4_invert(f32* out, const f32* m);         // 0x3efa28
void mat4_adjugate(f32* out, const f32* m);       // 0x3efc10
f32* mat4_det_splat(f32* out, const f32* m);      // 0x3ef968
void mat_vec_to_angles_posz(f32* out, const f32* m, const f32* v);  // 0x3eee30
void panner_gains(be<f32>* gains, f32 angle, f32 spread, f32 level);   // 0x3edd10
void panner_corners(f32 angle, f32 spread, s32 corners[4], s32* corners2, f32 weights[4]);  // 0x3ef180
void panner_sample(f32 level, const s32* corners, const s32* corners2, const f32* weights, be<f32>* out,
                   be<f32>* out2);                // 0x3ef4c8

s32 mutex_create(const char* name);   // 0x3ea894
void mutex_destroy(s32 i);            // 0x3ea814
void mutex_lock(s32 i);               // 0x3ea778
s32 mutex_trylock(s32 i);             // 0x3ea7b4
void mutex_unlock(s32 i);             // 0x3ea740
u64 thread_id();                      // 0x3ea998
s32 voice_lock(s32 voice, s32 wait);  // 0x3ea154
s32 voice_unlock(s32 voice);          // 0x3ea0d0

void mixer_init(s32 dsp_arg, u32 priority);          // 0x3ec4b8
void start_jobs(u32 priority);                       // 0x3ebbd4
u8 mixer_busy();                                     // 0x3eadf4
u8 mixer_sync();                                     // 0x3eae24
u8 mixer_has_room();                                 // 0x3ead38
void mixer_mix_block(f32* port, u32 arg, u64 time);  // 0x3eb884
void mixer_kick();                                   // 0x3eaff8
void mixer_kick_jobs();                              // 0x3eafc0
void mixer_shutdown();                               // 0x3eb00c
s32 tick(s32 arg);                                   // 0x3ea200
void* build_stamp();                                 // 0x3e8618
void boot_nop();                                     // 0x3e8830
u32 voice_source_word(u32 voice);                    // 0x3e8bd8
u32 voice_source_at(u32 voice, s32 i);               // 0x3e8c24
s32 voice_set_filter_unused(u32 voice, s32 type, f32 a, f32 b, f32 c);   // 0x3e8c80
s32 voice_position(u32 voice, s32* offset, u32* position);               // 0x3e8c88
s32 voice_set_fx_gains(u32 voice, const be<f32>* gains, s32 count);      // 0x3e8e98
s32 voice_set_dry_gains(u32 voice, const be<f32>* gains, s32 count);     // 0x3e8f54
s32 voice_set_pitch(u32 voice, f32 pitch);           // 0x3e9004
s32 voice_set_sources(u32 voice, bep<u8>* sources);  // 0x3e908c
s32 voice_set_source_word(u32 voice, s32 i, u32 value);                  // 0x3e911c
s32 voice_set_source(u32 voice, s32 i, u8* source);  // 0x3e91b4
s32 voice_clear_sources(u32 voice);                  // 0x3e9248
s32 voice_start_sample(u32 voice, u32 format, u32 length, s32 loop_sample, u32 length2, u32 start,
                       u32 size, u32 loop);          // 0x3e9344
void voice_key_off(s32 voice);                       // 0x3e9430
void voice_key_off_soft(u32 voice);                  // 0x3e949c
void voice_key_on(u32 voice);                        // 0x3e9508
s32 voice_set_gain(u32 voice, f32 a, f32 b, s32 mode);                   // 0x3e9584
s32 voice_set_master_gains(u32 voice, f32 a, f32 b); // 0x3e9624
s32 voice_set_master_filter(u32 voice, s32 type, f32 a, f32 b, f32 c);   // 0x3e96bc
s32 voice_set_band_filter(u32 voice, s32 band, s32 type, f32 a, f32 b, f32 c);   // 0x3e976c
s32 voice_set_placement(u32 voice, f32 level_a, f32 level_b, f32 angle, f32 spread, s32 mode,
                        s32 extra);                  // 0x3e9830
s32 voice_set_envelope_stage(u32 voice, s32 index, f32 level, f32 rate, f32 curve, u32 mode);  // 0x3e9900
s32 voice_set_adsr(u32 voice, s32 attack, s32 decay, s32 sustain_level, s32 sustain_rate, s32 release,
                   u32 flags);                       // 0x3e99c0
s32 voice_alloc_sources(u32 voice, bep<u8>* sources, u32 count, u8* scratch);   // 0x3e9a90
u8 voice_sounding(u32 voice);                        // 0x3e8c70
u8 voice_mixer_busy();                               // 0x3e9f08
s32 sync_nop();                                      // 0x3e9bd8
void sync_signal();                                  // 0x3e9cb0
void sync_wait();                                    // 0x3ea570
s32 join_thread(u64 id);                             // 0x3ea650
void fill_port_format(s32 mode, be<u32>* out);       // 0x3ea670
u32 pack_voice_jobs(void* key_list_node, u32 block, u32 first);   // 0x3eab68
u32 mixer_queued_blocks();                           // 0x3ead2c
void set_env_stages(u8* envelope, const void* stages, s32 count); // 0x3ec74c
s32 voice_param_stub();                              // 0x3ecc6c

}
