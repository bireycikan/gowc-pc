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
    s8 count;                                // 0x698748
    u8 _pad[3];
    bep<BehaviorType> types[kMaxTypes];      // 0x69874c
    bep<mem::Pool> factory_pool;             // 0x69894c
};
extern Registry g_registry;

bool register_type(BehaviorType* t);                 // 0x165c18
void construct(BehaviorType* t);                     // 0x165c50
void destruct(BehaviorType* t);                      // 0x165eec
void destroy(BehaviorType* t);                       // 0x165f04
u32 data_size(int index);                            // 0x165c70
const char* name(int index);                         // 0x165cc4
void* create(int index);                             // 0x165d18
void destroy_factory_pool();                         // 0x165d6c
void create_factory_pool();                          // 0x165da8
int find(const char* name);                          // 0x165e00

}
