#include "platform/time.h"

#include <windows.h>
#include <timeapi.h>

namespace gowc::platform {

static const bool g_timer_1ms = timeBeginPeriod(1) == TIMERR_NOERROR;

static u64 qpc() {
    LARGE_INTEGER v;
    QueryPerformanceCounter(&v);
    return u64(v.QuadPart);
}

static const u64 g_start = qpc();

u64 timebase() { return qpc() - g_start + 1; }

u64 timebase_freq() {
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    return u64(f.QuadPart);
}

u64 system_time_us() {
    static const u64 freq = timebase_freq();
    u64 t = qpc() - g_start;
    return t / freq * 1000000 + t % freq * 1000000 / freq;
}

}
