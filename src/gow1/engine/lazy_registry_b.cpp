#include "gow1/engine/lazy_registry.h"

namespace gowc::engine {

// @gow1 0027049c @gow2 0018e694
u32 registry_call_extra(LazyRegistry* r, u32 key, void* arg) {
    RegistryMap* m = r->map;
    auto* n = m->find(key);
    if (n == m->head.get())
        return 0;
    auto* fn = reinterpret_cast<u32 (*)(void*)>(ptr<void>(u32(n->value.second.extra)));
    return fn(arg);
}

// @gow1 00270bc8 @gow2 0018edc0
void registry_destruct_copy(LazyRegistry* r) { registry_destruct(r); }

// @gow1 00270f08 @gow2 0018f100
void registry_remove(LazyRegistry* r, u32 key) {
    if (u64(r->magic) != kRegistryMagic)
        return;
    RegistryMap* m = r->map;
    auto* n = m->find(key);
    if (n != m->head.get())
        m->erase(n);   // 0x403938
}

}
