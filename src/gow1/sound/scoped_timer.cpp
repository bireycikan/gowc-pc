#include <cstdint>

#include "gow1/core/log.h"
#include "gow1/engine/stopwatch.h"
#include "gow1/sound/scoped_timer.h"
#include "gowc/types.h"
#include "platform/time.h"

extern "C" gowc::u8 g_00810360[0x10];

namespace gowc::assets {
void report_first(const char* fmt, ...);   // 0x10aea0
}

namespace gowc::sound {

struct ScopedTimer {
    bep<const char> name;   // 0x00
    u8 _04[4];
    be<f64> warn;           // 0x08
    be<f64> error;          // 0x10
    be<u64> start;          // 0x18
};
GOWC_OFFSET(ScopedTimer, start, 0x18);
GOWC_SIZE(ScopedTimer, 0x20);

namespace {
u64 timebase_nonzero() {
    u64 tb;
    do {
        tb = platform::timebase();
    } while (u32(tb) == 0);
    return tb;
}
}

// @gow1 00272fd4 @gow2 0019444c
f64 stopwatch_seconds(const engine::Stopwatch* w) {
    const u64 now = timebase_nonzero();
    const s64 freq = s64(u64(*reinterpret_cast<const be<u64>*>(g_00810360 + 8)));
    return f64(s64(now - u64(w->start))) / f64(freq);
}

// @gow1 002730dc @gow2 001946bc @gow2 00194554 @gow1 00273244
void scoped_timer_destruct(ScopedTimer* t) {
    const u64 now = timebase_nonzero();
    const s64 freq = s64(u64(*reinterpret_cast<const be<u64>*>(g_00810360 + 8)));
    const f64 dt = f64(s64(now - u64(t->start))) / f64(freq);
    f64 limit = t->warn;
    void (*print)(const char*, ...) = core::game_log;
    if (f64(t->warn) >= f64(t->error)) {
        limit = t->error;
        print = assets::report_first;
    }
    if (limit > dt) return;
    if (dt < 1e-6) {
        print("%s: %0.4fns\n", t->name.get(), dt * f64(1e9f));
    } else if (dt < 1e-3) {
        print("%s: %0.4fus\n", t->name.get(), dt * f64(1e6f));
    } else if (dt < f64(1.0f)) {
        print("%s: %0.4fms\n", t->name.get(), dt * f64(1000.0f));
    } else {
        print("%s: %0.4fs\n", t->name.get(), dt);
    }
}

}
