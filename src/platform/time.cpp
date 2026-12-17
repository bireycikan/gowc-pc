#include "platform/time.h"

#ifdef _WIN32
#include <windows.h>
#include <timeapi.h>
#else
#include <time.h>
#endif

namespace gowc::platform {

#ifdef _WIN32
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
#else
static u64 mono_ns() {
    struct timespec ts {};
    ::clock_gettime(CLOCK_MONOTONIC, &ts);
    return u64(ts.tv_sec) * 1000000000ull + u64(ts.tv_nsec);
}

static const u64 g_start = mono_ns();

u64 timebase() { return mono_ns() - g_start + 1; }
u64 timebase_freq() { return 1000000000ull; }
u64 system_time_us() { return (mono_ns() - g_start) / 1000ull; }
#endif

}
