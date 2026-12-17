#pragma once
#include "gowc/types.h"

namespace gowc::ps2clock {

constexpr f32 kPs2CyclesPerSecond = 294912000.0f;

struct Counters {
    be<u32> a;   // 0x00
    be<u32> b;   // 0x04
};

struct Clock {
    be<u32> ready;         // 0x698950
    u8 _pad[4];
    be<u64> total_a;       // 0x698958
    be<u64> total_b;       // 0x698960
    be<u64> tb_freq;       // 0x698968
    Counters counters;     // 0x698970
};
extern Clock g_clock;

void construct(Counters* c);   // 0x165f44
void clear_a(Counters* c);     // 0x165f8c
void clear_b(Counters* c);     // 0x165fa0
u64 cycles();                  // 0x165fb4
u64 timebase();                // 0x1660b4
void init_tb_freq();           // 0x166108
void static_init();            // 0x1660e8
void static_term();            // 0x1660f8

}
