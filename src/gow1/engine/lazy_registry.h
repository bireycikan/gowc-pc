#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/tree.h"

namespace gowc::engine {

using RegistryFn = void();
struct RegistryEntry {
    bfn<RegistryFn> fn;
    be<u32> extra;
};
using RegistryMap = ps3std::Map<be<u32>, RegistryEntry>;

constexpr u64 kRegistryMagic = 0x1234567812345678ull;
struct LazyRegistry {
    bep<RegistryMap> map;   // 0x00
    u8 _04[4];
    be<u64> magic;          // 0x08
};
GOWC_SIZE(LazyRegistry, 16);

struct LazyRegistrar {
    bep<LazyRegistry> registry;
    be<u32> key;
};
GOWC_SIZE(LazyRegistrar, 8);

void registry_ensure(LazyRegistry* r);
void registry_destruct(LazyRegistry* r);
void registry_set(LazyRegistry* r, u32 key, RegistryFn* fn, u32 extra);
u32 registry_call(LazyRegistry* r, u32 key, void* arg);
bool registry_contains(LazyRegistry* r, u32 key);
void registrar_construct(LazyRegistrar* g, LazyRegistry* r, u32 key, RegistryFn* fn, u32 extra);
void registrar_destruct(LazyRegistrar* g);

}
