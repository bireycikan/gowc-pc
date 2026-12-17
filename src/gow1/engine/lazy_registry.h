#pragma once
#include "gowc/types.h"
#include "sdk/ps3std/tree.h"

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

void registry_ensure(LazyRegistry* r);                                                     // 0x2702fc
void registry_destruct(LazyRegistry* r);                                                   // 0x270fe8
void registry_set(LazyRegistry* r, u32 key, RegistryFn* fn, u32 extra);                    // 0x270570
u32 registry_call(LazyRegistry* r, u32 key, void* arg);                                    // 0x27022c
bool registry_contains(LazyRegistry* r, u32 key);                                          // 0x2703d0
void registrar_construct(LazyRegistrar* g, LazyRegistry* r, u32 key, RegistryFn* fn, u32 extra);  // 0x270b78
void registrar_destruct(LazyRegistrar* g);                                                 // 0x2710c8

}
