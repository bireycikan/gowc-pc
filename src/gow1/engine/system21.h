#pragma once
#include "gowc/types.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/system_class.h"
#include "gowc/game.h"

namespace gowc::engine {

struct Instance;

struct Handler21;
struct Handler21Vt {
    void (*fire)(Handler21* self, void* msg);
};
struct Handler21 {
    bep<const Handler21Vt> vt;   // 0x00
    be<u32> id;                  // 0x04
    bep<u8> owner;               // 0x08
};
GOWC_SIZE(Handler21, 0x0c);

struct Timed21 {
    be<u32> id;
    be<f32> timer;
};
GOWC_SIZE(Timed21, 0x08);

enum : u8 {
    kTouchLocal = 0x1,
    kTouchLeave = 0x2,
    kTouchKeep = 0x4,
    kTouchRunning = 0x8,
};

struct Slot21 {
    be<f32> pos[3];              // 0x00
    be<f32> radius;              // 0x0c
    bep<Instance> instance;      // 0x10
    bep<HeapArray> inside;       // 0x14
    be<u32> mask;                // 0x18
    u8 flags;                    // 0x1c
    u8 _1d[3];
};
GOWC_SIZE(Slot21, 0x20);

struct Queued21 {
    bep<Instance> target;        // 0x00
    u8 msg[0x14];                // 0x04
};
GOWC_SIZE(Queued21, 0x18);

struct System21 : System {
#if GOWC_GAME == 1
    Slot21 slots[16];            // 0x2c
#endif
    Timed21 timed[256];          // 0x22c
#if GOWC_GAME == 1
    Handler21 handlers[256];     // 0xa2c
#endif
    Queued21 queue[512];         // 0x162c
#if GOWC_GAME == 1
    be<u16> slots_running;       // 0x462c
    be<u16> timed_count;         // 0x462e
    be<u16> _4630;
    be<u16> queued;              // 0x4632
#else
    be<u16> timed_count;         // 0x382c
    be<u16> queued;              // 0x382e
#endif
    be<u32> paused;              // 0x4634
};
GOWC_SIZE(System21, GOWC_PICK(0x4638, 0x3834));
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(System21, queue, GOWC_PICK(0x162c, 0x82c));
GOWC_OFFSET(System21, paused, GOWC_PICK(0x4634, 0x3830));
#pragma clang diagnostic pop

void system21_dtor(ObjClass* c);
void system21_destroy_self(ObjClass* c);
void system21_pause_all(ObjClass* c);
void system21_resume_all(ObjClass* c);
void system21_deliver(System21* s);
void level_listeners_call(ObjClass* lvl, void* msg);
void levels_listeners_call(ObjClass* c, void* msg);
struct LevelSet;
void set_listeners_call(LevelSet* set, void* msg);

}
