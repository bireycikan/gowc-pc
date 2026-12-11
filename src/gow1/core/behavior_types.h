#pragma once
#include "gowc/types.h"
#include "gow1/mem/heap.h"

namespace gowc::behavior {

struct BehaviorType;

struct BehaviorTypeVt {
    void (*dtor)(BehaviorType* self);              // 0x00
    void (*destroy)(BehaviorType* self);           // 0x04
    void* (*create)(BehaviorType* self);           // 0x08
    const char* (*name)(BehaviorType* self);       // 0x0c
    u32 (*data_size)(BehaviorType* self);          // 0x10
};

struct BehaviorType {
    bep<const BehaviorTypeVt> vt;
};
GOWC_SIZE(BehaviorType, 4);

extern const BehaviorTypeVt g_behavior_type_vt;

constexpr int kMaxTypes = 128;

struct Registry {
    s8 count;
    u8 _pad[3];
    bep<BehaviorType> types[kMaxTypes];      // 0x69874c
    bep<mem::Pool> factory_pool;             // 0x69894c
};
extern Registry g_registry;

bool register_type(BehaviorType* t);
void construct(BehaviorType* t);
void destruct(BehaviorType* t);
void destroy(BehaviorType* t);
u32 data_size(int index);
const char* name(int index);
void* create(int index);
void destroy_factory_pool();
void create_factory_pool();
int find(const char* name);

}
