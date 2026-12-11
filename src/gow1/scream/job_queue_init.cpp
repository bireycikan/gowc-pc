#include "gowc/types.h"
#include "gow1/wws/job_queue.h"

extern "C" gowc::wws::JobQueue g_00814c00;
extern "C" gowc::wws::SharedBlock g_00815e80;

namespace gowc::snd {

// @gow1 003ead58 @gow2 00455028
static void job_queue_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff)
        return;
    wws::JobQueue& q = g_00814c00;
    auto* w = reinterpret_cast<be<u32>*>(&q);
    q.buffer.base = 0;
    w[0] = 0;
    w[1] = 0;
    w[3] = 0xffffffffu;
    w[2] = 0xffffffffu;
    wws::queue_init_with_buffer(&q, &g_00815e80, 0xc00, nullptr);
}
// @gow1 003eade4 @gow2 004550b4
void job_queue_static_init() { job_queue_init_and_destruction(1, 0xffff); }

// @gow1 003eadd4 @gow2 004550a4
void job_queue_reset() { job_queue_init_and_destruction(0, 0xffff); }

}
