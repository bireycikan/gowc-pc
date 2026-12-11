#include "gow1/core/behavior_types.h"

namespace gowc::behavior {

Registry g_registry;   // @gow1 00698748 @gow2 007eed08

// @gow1 00165c18 @gow2 0025ba48
bool register_type(BehaviorType* t) {
    s8 n = g_registry.count;
    if (n < 0) return false;
    g_registry.types[u8(n)] = t;
    g_registry.count = s8(n + 1);
    return true;
}

// @gow1 00165d18 @gow2 0025ba80
void* create(int index) {
    BehaviorType* t = g_registry.types[index];
    return t->vt->create(t);
}

}
