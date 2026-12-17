#pragma once
#include "gowc/types.h"
#include "gow1/scream/scream.h"

namespace gowc::snd::stream {

enum : u32 {
    kSeqTick = 0x01,
    kSeqBeat = 0x02,
    kSeqBar = 0x04,
    kSeqTempo = 0x08,
    kSeqTimeSig = 0x10,
    kSeqLoop = 0x20,
    kSeqEnded = 0x40,
    kSeqSubBeat = 0x80,
    kSeqQuantize = 0x100,
};

struct Sequence {
    bep<u8> data;             // 0x00
    u8 in_use;                // 0x04
    u8 _05[3];
    be<u32> cursor;           // 0x08
    be<u32> track_len;        // 0x0c
    be<u32> tempo;            // 0x10
    be<u32> beats_per_bar;    // 0x14
    be<u32> beat_unit;        // 0x18
    be<u32> ticks_per_beat;   // 0x1c
    be<u32> step;             // 0x20
    be<u32> tick_unit;        // 0x24
    be<s32> period_us;        // 0x28
    be<u32> frac;             // 0x2c
    be<u32> pending_ticks;    // 0x30
    be<u32> tick_in_bar;      // 0x34
    be<u32> sub_in_bar;       // 0x38
    be<u32> beat_in_bar;      // 0x3c
    be<u32> bar;              // 0x40
    be<u32> flags;            // 0x44
    be<u64> now;              // 0x48
    be<u64> delta;            // 0x50
    be<u32> quantize;         // 0x58
    be<s32> quantize_count;   // 0x5c
    be<u32> handle;           // 0x60
    u8 _64[4];
};
static_assert(sizeof(Sequence) == 0x68);
GOWC_OFFSET(Sequence, cursor, 0x08);
GOWC_OFFSET(Sequence, tempo, 0x10);
GOWC_OFFSET(Sequence, ticks_per_beat, 0x1c);
GOWC_OFFSET(Sequence, period_us, 0x28);
GOWC_OFFSET(Sequence, bar, 0x40);
GOWC_OFFSET(Sequence, flags, 0x44);
GOWC_OFFSET(Sequence, now, 0x48);
GOWC_OFFSET(Sequence, delta, 0x50);
GOWC_OFFSET(Sequence, quantize, 0x58);
GOWC_OFFSET(Sequence, handle, 0x60);

struct MarkerFn {
    be<u32> used;             // 0x00
    char name[0x20];          // 0x04
    fnp<void(u32 handle, s32 a, s32 b, s32 c, s32 d)> fn;   // 0x24
};
static_assert(sizeof(MarkerFn) == 0x28);
extern MarkerFn g_marker_fns[8];

void seq_retime(Sequence* q);                         // 0x3f92c8
void seq_count_ticks(Sequence* q);                    // 0x3f9360
s32 parse_int(const char* s, s32 n);                  // 0x3f9438
void seq_read_delta(Sequence* q);                     // 0x3f94e8
void seq_marker(Sequence* q, const char* text, s32 len);   // 0x3f9558
void seq_event(Sequence* q);                          // 0x3f9d68
void seq_run(Sequence* q);                            // 0x3fa078
void seq_update(Sequence* q, s32 period_us);          // 0x3fa178
s32 seq_start(u32 handle, Sequence* q, s32 period_us, s32 loop);   // 0x3fa240
s32 unregister_marker_fn(const char* name);           // 0x3fa3d0
s32 register_marker_fn(const char* name, u32 fn);     // 0x3fa4b0

}
