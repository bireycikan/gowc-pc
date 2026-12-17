#pragma once
#include "gow1/game/actor.h"

namespace gowc::engine {

struct CsmTemplate {
    u8 _00[0x14];
    char pl_anim1[0x18];          // 0x14
    char pl_anim2[0x18];          // 0x2c
    char io_anim1[0x18];          // 0x44
    char io_anim2[0x18];          // 0x5c
    char io_idle_anim[0x18];      // 0x74
    be<s32> orb_templates[3];     // 0x8c
    be<s16> pickup;               // 0x98
    be<s16> chest_type;           // 0x9a
    be<f32> pickup_delay;         // 0x9c
    be<f32> raiden_cycle_time;    // 0xa0
    be<f32> handle_y_range;       // 0xa4
    be<f32> handle_xz_range;      // 0xa8
    be<f32> handle_angle;         // 0xac
    be<f32> handle_behind_range;  // 0xb0
    be<u32> bits;                 // 0xb4
};
GOWC_SIZE(CsmTemplate, 0xb8);

enum : u32 {
    kChestHasIdle = 0x01,
    kChestOpen = 0x02,
    kChestGiving = 0x04,
    kChestForceOpen = 0x08,
    kChestFirstFrame = 0x10,
    kChestFull = 0x20,
    kChestUpgraded = 0x40,
};

struct Chest : Actor {
    bep<CsmTemplate> tmpl;      // 0x1ac
    be<s32> percent;            // 0x1b0
    be<s32> speed_percent;      // 0x1b4
    be<u32> event_arg;          // 0x1b8
    be<s32> current_anim;       // 0x1bc
    be<u32> event_instance;     // 0x1c0
    bep<Obj> anim;              // 0x1c4
    bep<GrabHandles> handles;   // 0x1c8
    be<f32> speed;              // 0x1cc
    be<s32> kind;               // 0x1d0
    be<s32> shown_kind;         // 0x1d4
    be<f32> timer;              // 0x1d8
    be<u32> flags;              // 0x1dc
    u8 always_on;               // 0x1e0
    u8 _1e1[3];
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Chest, tmpl, 0x1ac);
GOWC_OFFSET(Chest, anim, 0x1c4);
GOWC_OFFSET(Chest, flags, 0x1dc);
GOWC_OFFSET(Chest, always_on, 0x1e0);
#pragma clang diagnostic pop
GOWC_SIZE(Chest, 0x1e4);

struct ChestStatics {
    u8 state_guard;                   // 0x00
    u8 _01[7];
    u8 state;                         // 0x08
    u8 _09[3];
    bep<mem::Pool> tmpl_pool;         // 0x0c
    bep<mem::Pool> pool;              // 0x10
    bep<vfs::TweakTemplate> tmpl;     // 0x14
};
GOWC_SIZE(ChestStatics, 0x18);
extern ChestStatics g_chest_statics;

struct TandfStatics {
    u8 state_guard;                   // 0x00
    u8 _01[7];
    be<u32> state;                    // 0x08
    bep<mem::Pool> tmpl_pool;         // 0x0c
    bep<mem::Pool> pool;              // 0x10
    bep<vfs::TweakTemplate> tmpl;     // 0x14
};
GOWC_SIZE(TandfStatics, 0x18);
extern TandfStatics g_tandf_statics;

const u8* chest_state(Chest* c);                                             // 0x6bd00
void* chest_alloc(u32 size);                                                 // 0x6c624
void chest_construct(Chest* c, Obj* owner, CsmTemplate* t, u32 arg);         // 0x6d818
void chest_init(Chest* c, CsmTemplate* t, u32 arg);                          // 0x6d4cc
void chest_close(Chest* c);                                                  // 0x6d378

}

namespace gowc::game {
void chest_static_init();   // 0x6bd84
void tandf_static_init();   // 0x6dcac
}
