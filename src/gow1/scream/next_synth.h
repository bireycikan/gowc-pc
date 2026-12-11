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

s32 set_alloc(AllocFn f);
s32 set_free(FreeFn f);
s32 set_init_hook(Hook f);
s32 set_start_hook(Hook f);
s32 set_stop_hook(Hook f);
s32 set_shutdown_hook(Hook f);
s32 start();
s32 stop();
s32 shutdown();
s32 boot(u32 flags);
s32 set_speaker_mode(s32 mode);
s32 speaker_mode();
s32 set_output(f32 rate, s32 a0, u32 channels, s32 a8);
s32 init(Config* c);
s32 set_generate(s32 slot, SlotFn f);
s32 set_post(s32 slot, Hook f);
s32 get_output(be<f32>* rate, be<s32>* a0, be<u32>* channels, be<s32>* a8);
void panner_layout(Panner* p, const be<f32>* angles, u32 mask);

void init_layouts();
LayoutNode* add_layout(LayoutNode* n);
s32 remove_layout(LayoutNode* n);
s32 layout_count();
void get_layouts(bep<LayoutNode>* out);
void select_layout(LayoutNode* n);
LayoutNode* current_layout();
void layout_init(SpeakerLayout* l, s32 angles, s32 spreads, s32 speakers, s32 outputs, s32 _18, be<f32>* gains,
                 u32 _20, u32 _30, u32 _2c, const char* name);

void mat4_prepare(f32* out, const f32* in);
void basis_mat4(f32* out, const f32* a, const f32* b, const f32* pos);
void vec_to_angles_negz(f32* out, const f32* v);
void vec_to_angles_posz(f32* out, const f32* v);
void basis_point_to_angles(f32* out, const f32* row, const f32* a, const f32* b, const f32* point);
void mat4_invert(f32* out, const f32* m);
void mat4_adjugate(f32* out, const f32* m);
f32* mat4_det_splat(f32* out, const f32* m);
void mat_vec_to_angles_posz(f32* out, const f32* m, const f32* v);
void panner_gains(be<f32>* gains, f32 angle, f32 spread, f32 level);
void panner_corners(f32 angle, f32 spread, s32 corners[4], s32* corners2, f32 weights[4]);
void panner_sample(f32 level, const s32* corners, const s32* corners2, const f32* weights, be<f32>* out,
                   be<f32>* out2);

s32 mutex_create(const char* name);
void mutex_destroy(s32 i);
void mutex_lock(s32 i);
s32 mutex_trylock(s32 i);
void mutex_unlock(s32 i);
u64 thread_id();
s32 voice_lock(s32 voice, s32 wait);
s32 voice_unlock(s32 voice);


void mixer_init(s32 dsp_arg, u32 priority);
void start_jobs(u32 priority);
u8 mixer_busy();
u8 mixer_sync();
u8 mixer_has_room();
void mixer_mix_block(f32* port, u32 arg, u64 time);
void mixer_kick();
void mixer_kick_jobs();
void mixer_shutdown();
s32 tick(s32 arg);
void* build_stamp();
void boot_nop();
u32 voice_source_word(u32 voice);
u32 voice_source_at(u32 voice, s32 i);
s32 voice_set_filter_unused(u32 voice, s32 type, f32 a, f32 b, f32 c);
s32 voice_position(u32 voice, s32* offset, u32* position);
s32 voice_set_fx_gains(u32 voice, const be<f32>* gains, s32 count);
s32 voice_set_dry_gains(u32 voice, const be<f32>* gains, s32 count);
s32 voice_set_pitch(u32 voice, f32 pitch);
s32 voice_set_sources(u32 voice, bep<u8>* sources);
s32 voice_set_source_word(u32 voice, s32 i, u32 value);
s32 voice_set_source(u32 voice, s32 i, u8* source);
s32 voice_clear_sources(u32 voice);
s32 voice_start_sample(u32 voice, u32 format, u32 length, s32 loop_sample, u32 length2, u32 start,
                       u32 size, u32 loop);
void voice_key_off(s32 voice);
void voice_key_off_soft(u32 voice);
void voice_key_on(u32 voice);
s32 voice_set_gain(u32 voice, f32 a, f32 b, s32 mode);
s32 voice_set_master_gains(u32 voice, f32 a, f32 b);
s32 voice_set_master_filter(u32 voice, s32 type, f32 a, f32 b, f32 c);
s32 voice_set_band_filter(u32 voice, s32 band, s32 type, f32 a, f32 b, f32 c);
s32 voice_set_placement(u32 voice, f32 level_a, f32 level_b, f32 angle, f32 spread, s32 mode,
                        s32 extra);
s32 voice_set_envelope_stage(u32 voice, s32 index, f32 level, f32 rate, f32 curve, u32 mode);
s32 voice_set_adsr(u32 voice, s32 attack, s32 decay, s32 sustain_level, s32 sustain_rate, s32 release,
                   u32 flags);
s32 voice_alloc_sources(u32 voice, bep<u8>* sources, u32 count, u8* scratch);
u8 voice_sounding(u32 voice);
u8 voice_mixer_busy();
s32 sync_nop();
void sync_signal();
void sync_wait();
s32 join_thread(u64 id);
void fill_port_format(s32 mode, be<u32>* out);
u32 pack_voice_jobs(void* key_list_node, u32 block, u32 first);
u32 mixer_queued_blocks();
void set_env_stages(u8* envelope, const void* stages, s32 count);
s32 voice_param_stub();

}
