#pragma once
#include "gowc/types.h"
#include "gow1/scream/effects.h"
#include "gow1/scream/lr1_reverb.h"
#include "gow1/scream/next_synth.h"

namespace gowc::spu::lr1 {

constexpr u32 kBlockFrames = 256;

struct Heap {
    u8* base;                 // 0x00
    u8* low;                  // 0x04
    u8* high;                 // 0x08
    u32 used;                 // 0x10
    u32 capacity;             // 0x14
    u32 align;                // 0x1c
};
void heap_init(Heap& h, u8* base, u32 size, u32 align);
u8* alloc_low(Heap& h, u32 size);
u8* alloc_high(Heap& h, u32 size);
void free_low(Heap& h, u32 size);
void free_high(Heap& h, u32 size);

struct Ctx {
    Heap* heap;               // 0x00
    u32 first;                // 0x08
    snd::nsynth::Panner* panner;   // 0x18
};

struct Info {
    u32 frames;               // 0x00
    u32 channels;             // 0x04
    u32 lanes;                // 0x08
    u32 rate;                 // 0x0c
    f32 inv_rate;             // 0x10
    f32 inv_frames;           // 0x14
    f32 block_time;           // 0x18
    u32 bytes;                // 0x1c
    f32* out;                 // 0x30
};

struct TapDesc {
    be<u32> memory;           // 0x00
    be<u32> count;            // 0x04
    be<u32> flags;            // 0x08
    be<f32> lo;               // 0x0c
    be<f32> hi;               // 0x10
    be<f32> time[15];         // 0x14
};
static_assert(sizeof(TapDesc) == 0x50);

struct LineDesc {
    be<u32> memory;           // 0x00
    be<f32> max_delay;        // 0x04
    be<f32> delay;            // 0x08
    be<u32> flags;            // 0x0c
};

struct FirstOrderDesc {
    be<s32> type[4];          // 0x00
    be<f32> value[4];         // 0x10
};

struct OscDesc {
    be<f32> depth[4];         // 0x00
    be<f32> length[4];        // 0x10
    be<f32> rate[4];          // 0x20
    be<f32> phase[4];         // 0x30
};

struct Work {
    snd::Lr1Params params;    // 0x000
    be<u32> delay_memory;     // 0x034
    u8 _038[0x18];
    TapDesc taps;             // 0x050
    u8 _0a0[0x10];
    snd::FilterBlock tap_lp;  // 0x0b0
    FirstOrderDesc tap_dc;    // 0x0f0
    u8 _110[0x20];
    LineDesc lines[16];       // 0x130
    snd::FilterBlock group_lp[4];   // 0x230
    struct {
        FirstOrderDesc f;
        u8 _20[0x20];
    } group_dc[4];            // 0x330
    struct {
        FirstOrderDesc f;
        u8 _20[0x20];
    } group_ap[4];            // 0x430
    OscDesc osc[4];           // 0x530
    snd::FilterBlock out_lp;  // 0x630
    snd::FilterBlock out_hp;  // 0x670
};
static_assert(sizeof(Work) == 0x6b0);
GOWC_OFFSET(Work, lines, 0x130);
GOWC_OFFSET(Work, osc, 0x530);

struct Biquad {
    be<f32> a1[4], a2[4];         // 0x00
    be<f32> b0[4], b1[4], b2[4];  // 0x20
    be<f32> x2[4], x1[4];         // 0x50
    be<f32> y2[4], y1[4];         // 0x70
};
static_assert(sizeof(Biquad) == 0x90);

struct FirstOrder {
    be<f32> c0[4], c1[4], c2[4];   // 0x00
    be<f32> d0[4], d1[4], d2[4];   // 0x30
    be<f32> x1[4], y1[4];          // 0x60
};
static_assert(sizeof(FirstOrder) == 0x80);

struct DelayTaps {
    be<u32> base;             // 0x00
    be<u32> end;              // 0x04
    be<u32> frames;           // 0x08
    be<u32> size;             // 0x0c
    be<u32> write;            // 0x10
    be<u32> count;            // 0x14
    bep<f32> block;           // 0x18
    be<u32> filled;           // 0x1c
    be<u32> misalign[16];     // 0x20
    be<u32> offset[16];       // 0x60
    be<f32> time[16];         // 0xa0
    be<f32> frac[16];         // 0xe0
    be<u32> delay[16];        // 0x120
    be<u32> read[16];         // 0x160
    bep<u8> window[16];       // 0x1a0
    bep<f32> data[16];        // 0x1e0
    be<u32> window_size[16];  // 0x220
};
static_assert(sizeof(DelayTaps) == 0x260);

struct Line {
    be<u32> base;             // 0x00
    be<u32> end;              // 0x04
    be<u32> frames;           // 0x08
    be<u32> size;             // 0x0c
    be<u32> alloc;            // 0x10
    be<f32> delay;            // 0x14
    be<f32> frac;             // 0x18
    be<f32> max_delay;        // 0x1c
    be<u32> whole;            // 0x20
    be<u32> read;             // 0x24
    be<u32> write;            // 0x28
    be<u32> filled;           // 0x2c
    bep<u8> window;           // 0x30
    bep<f32> read_ptr;        // 0x34
    bep<f32> write_ptr;       // 0x38
    be<u32> window_size;      // 0x3c
    be<u32> ea1;              // 0x40
    be<u32> bytes1;           // 0x44
    be<u32> part1;            // 0x48
    be<u32> ea2;              // 0x4c
    be<u32> bytes2;           // 0x50
    be<u32> part2;            // 0x54
    be<u32> read1;            // 0x58
    be<u32> read2;            // 0x5c
    be<u32> index;            // 0x60
    u8 _64[0x1c];
};
static_assert(sizeof(Line) == 0x80);

struct OscState {
    be<f32> depth[4];         // 0x00
    be<f32> length[4];        // 0x10
    be<f32> coef[4];          // 0x20
    be<f32> y1[4];            // 0x30
    be<f32> y2[4];            // 0x40
    u8 _50[0x10];
};
static_assert(sizeof(OscState) == 0x60);

struct GainRamp {
    be<f32> gain[8];
    be<f32> step[8];
};
struct PlaceRamp {
    be<f32> gain[8];
    be<f32> step[8];
    be<s32> channel[8];
};

struct State {
    be<u32> serial;           // 0x0000
    be<u32> reset_serial;     // 0x0004
    be<u32> ready;            // 0x0008
    u8 _000c[4];
    DelayTaps taps;           // 0x0010
    Biquad tap_lp;            // 0x0270
    u8 _0300[0x30];
    FirstOrder tap_dc;        // 0x0330
    u8 _03b0[0x30];
    Line lines[16];           // 0x03e0
    be<f32> line_gain[16];    // 0x0be0
    struct {
        Biquad q;
        u8 _90[0x30];
    } group_lp[4];            // 0x0c20
    struct {
        FirstOrder f;
        u8 _80[0x30];
    } group_dc[4];            // 0x0f20
    struct {
        FirstOrder f;
        u8 _80[0x30];
    } group_ap[4];            // 0x11e0
    OscState osc[4];          // 0x14a0
    Biquad out_lp;            // 0x1620
    u8 _16b0[0x30];
    Biquad out_hp;            // 0x16e0
    u8 _1770[0x30];
    GainRamp send;            // 0x17a0
    PlaceRamp place;          // 0x17e0
    Biquad out_filter;        // 0x1840
    u8 _18d0[0x30];
};
static_assert(sizeof(State) == 0x1900);
GOWC_OFFSET(State, lines, 0x3e0);
GOWC_OFFSET(State, osc, 0x14a0);
GOWC_OFFSET(State, send, 0x17a0);
GOWC_OFFSET(State, out_filter, 0x1840);

void deinterleave4(const f32* src, f32* o0, f32* o1, f32* o2, f32* o3, u32 frames);
void interleave4(const f32* i0, const f32* i1, const f32* i2, const f32* i3, f32* dst, u32 frames);
void mix4(const f32* src, f32* dst, u32 frames, f32 g[4], const f32 dg[4]);
void scale4(const f32* src, f32* dst, u32 frames, f32 g[4], const f32 dg[4]);
void spread4(const f32* src, f32* dst, u32 frames, f32 g[4], const f32 dg[4]);
void hadamard16(const f32* const in[4], f32* const out[4], u32 frames, f32 gain);
void first_order_set(FirstOrderDesc& d, s32 type, f32 value);
void first_order_set4(FirstOrderDesc& d, s32 type, const f32 value[4]);
void first_order_design(const FirstOrderDesc& d, FirstOrder& f, const Info& info);
void first_order_run(FirstOrder& f, const f32* in, f32* out, u32 frames);
void osc_init(const OscDesc& d, OscState& o, u32 blocks_per_second, f32 block_time);
void osc_step(OscState& o, f32 scale, f32 out[4]);
void filter_expand(snd::FilterBlock& f, s32 type, const f32 a[4], const f32 b[4], const f32 c[4]);
void filter_design4(const snd::FilterBlock& f, Biquad& q, f32 inv_rate);
void biquad(const snd::FilterBlock& f, Biquad& q, const f32* in, f32* out, u32 frames);

void taps_set(TapDesc& t, u32 memory, u32 count, f32 lo, f32 hi, const f32* times, u32 flags);
void taps_load(const TapDesc& t, DelayTaps& d, const Info& info, Ctx& ctx);
void taps_read(const DelayTaps& d, u32 tap, f32* dst, u32 frames);
void taps_set_block(DelayTaps& d, f32* block);
void taps_store(const TapDesc& t, DelayTaps& d, u32 frames, Ctx& ctx);
void line_load(const LineDesc& q, Line& l, const Info& info, Ctx& ctx);
void line_read(const Line& l, f32* dst, u32 frames);
void line_write(const Line& l, const f32* src, u32 frames);
void line_store(const LineDesc& q, Line& l, const Info& info, Ctx& ctx);

void reverb_setup(Work& r, State& s, const Info& info, Ctx& ctx);
void reverb(Work& r, State& s, const f32* in, const Info& info, Ctx& ctx);

f32 mix_sum4(const f32* src, f32* dst, u32 frames, f32 g0, f32 dg);
f32 mix_lane4(const f32* src, f32* dst, u32 frames, s32 ch, f32 g0, f32 dg);
void send_setup(const be<f32>* levels, GainRamp& r, const Info& info, const Ctx& ctx);
void place_setup(snd::EffectPlacement& pl, PlaceRamp& r, const Info& info, const Ctx& ctx);
void mix_sends(GainRamp& r, const Info& info, f32* const* buses, u32 count, u32 frames);
void mix_speakers(PlaceRamp& r, const Info& info, f32* const* out, u32 mask, u32 frames);
u32 delay_memory_size(u32 block_frames);

struct Job {
    const snd::Lr1SpuParams* params;
    u8* state;
    u32 bus;
    f32* buses[8];
    f32* port[8];
    u32 mask;
    const snd::nsynth::Panner* panner;
};
void job(const Job& j);

}
