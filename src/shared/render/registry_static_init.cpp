#include "gowc/types.h"
#include "gow1/engine/lazy_registry.h"

extern "C" {
extern gowc::engine::LazyRegistry g_007fd4d0;
}

namespace gowc::render {

// @gow1 0021f090 @gow2 00170d90
static void registry_init_and_destruction(int initialize, int priority) {
    if (initialize == 1) {
        if (priority == 0xffff) engine::registry_ensure(&g_007fd4d0);
    } else if (initialize == 0 && priority == 0xffff) {
        engine::registry_destruct(&g_007fd4d0);
    }
}
// @gow1 0021f11c @gow2 00170e1c
void registry_static_init() { registry_init_and_destruction(1, 0xffff); }
// @gow1 0021f10c @gow2 00170e0c
void registry_static_term() { registry_init_and_destruction(0, 0xffff); }

}
