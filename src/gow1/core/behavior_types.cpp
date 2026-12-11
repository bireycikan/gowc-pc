#include "gow1/core/behavior_types.h"
#include "gow1/vfs/vfs.h"

#include <cstring>

#include "gowc/arena.h"
#include "sdk/libc/cxxrt.h"

namespace gowc::behavior {

namespace {
[[noreturn]] void pure_virtual(BehaviorType*) { sdk::pure_virtual_called(); }
void* pure_virtual_create(BehaviorType* t) { pure_virtual(t); }
const char* pure_virtual_name(BehaviorType* t) { pure_virtual(t); }
u32 pure_virtual_size(BehaviorType* t) { pure_virtual(t); }
}

const BehaviorTypeVt g_behavior_type_vt = {   // @gow1 004d50d0
    destruct, destroy, pure_virtual_create, pure_virtual_name, pure_virtual_size,
};

// @gow1 00165c50 @gow1 00165c60
void construct(BehaviorType* t) {
    t->vt = &g_behavior_type_vt;
    register_type(t);
}

// @gow1 00165c70
u32 data_size(int index) {
    BehaviorType* t = g_registry.types[index];
    return t->vt->data_size(t);
}

// @gow1 00165cc4
const char* name(int index) {
    BehaviorType* t = g_registry.types[index];
    return t->vt->name(t);
}

// @gow1 00165d6c
void destroy_factory_pool() {
    mem::pool_destroy(g_registry.factory_pool);
    g_registry.factory_pool = nullptr;
}

// @gow1 00165da8
void create_factory_pool() {
    if (g_registry.factory_pool) return;
    g_registry.factory_pool = ::gowc::vfs::pool_for(sizeof(BehaviorType));
}

// @gow1 00165e00
int find(const char* type_name) {
    for (int i = 0; i < u8(g_registry.count); ++i) {
        BehaviorType* t = g_registry.types[i];
        if (std::strncmp(type_name, t->vt->name(t), 15) == 0) return i;
    }
    return -1;
}

// @gow1 00165eec @gow1 00165ef8
void destruct(BehaviorType* t) { t->vt = &g_behavior_type_vt; }

// @gow1 00165f04
void destroy(BehaviorType* t) {
    t->vt = &g_behavior_type_vt;
    mem::pool_free(g_registry.factory_pool, t);
}

}
