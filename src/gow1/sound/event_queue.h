#pragma once
#include "gowc/types.h"
#include "gow1/assets/signal.h"
#include "gow1/render/shared_count.h"
#include "sdk/ps3_api.h"
#include "sdk/ps3std/vector.h"

namespace gowc::sound {

struct EventCallback {
    bep<void> object;    // 0x00
    be<u32> fn;          // 0x04
    be<u32> extra;       // 0x08
    be<u32> arg0;        // 0x0c
    be<u32> arg1;        // 0x10
    be<u32> serial;      // 0x14
};
GOWC_SIZE(EventCallback, 0x18);

struct EventStub {
    bep<void> vt;        // 0x00
    be<u32> word;        // 0x04
};
GOWC_SIZE(EventStub, 8);

struct EventQueue {
    ps3::sys_lwmutex_t mutex;                          // 0x00
    ps3std::vector<EventCallback> callbacks;           // 0x18
    EventStub stub;                                    // 0x28
    ps3std::vector<render::SharedPtr<void>> holders;   // 0x30
    be<s32> inflight;                                  // 0x40
    be<u32> serial;                                    // 0x44
};
GOWC_OFFSET(EventQueue, callbacks, 0x18);
GOWC_OFFSET(EventQueue, stub, 0x28);
GOWC_OFFSET(EventQueue, holders, 0x30);
GOWC_OFFSET(EventQueue, inflight, 0x40);
GOWC_OFFSET(EventQueue, serial, 0x44);
GOWC_SIZE(EventQueue, 0x48);

struct EventSlot {
    render::SharedPtr<void> signal;   // 0x00
    assets::ConnectionList connections;   // 0x08
    be<u32> _18;                      // 0x18
    EventStub stub;                   // 0x1c
};
GOWC_SIZE(EventSlot, 0x24);

extern bep<EventQueue> g_event_queue;   // 0x810350
extern const assets::AnyHolderVt g_any_placeholder_vt;   // 0x4d86d0

u32 event_queue_probe_version();                 // 0x2749a0
u32 event_queue_needs_upgrade();                 // 0x273488

void event_callback_construct(EventCallback* c, u32 serial, const EventCallback* src, u32 arg0,
                              u32 arg1);         // 0x2734d4

struct EventBinder;
void event_callback_construct_now(EventCallback* c, const EventBinder* src, u32 arg0, u32 arg1);   // 0x2733b0
void event_queue_next_serial(EventQueue* q);     // 0x273420
void event_queue_nop();                          // 0x273480

void event_queue_drain(EventQueue* q);           // 0x27350c
void event_queue_flush(EventQueue* q);           // 0x2737bc
void event_queue_destruct(EventQueue* q);        // 0x27381c
void event_queue_construct(EventQueue* q, u32 slot_count);  // 0x273b6c
struct EventBinder {
    bep<void> object;    // 0x00
    be<u32> fn;          // 0x04
    be<u32> extra;       // 0x08
};
void event_queue_post(EventQueue* q, const EventBinder* fn, u32 arg0, u32 arg1);      // 0x274700
void event_queue_post_now(EventQueue* q, const EventBinder* fn, u32 arg0, u32 arg1);  // 0x2747dc
u8 event_queue_slot_called(EventQueue* q, u32 arg);   // 0x274908
u8 event_queue_callbacks_empty_flag(EventQueue* q);  // 0x2749a8

void event_slot_construct(EventSlot* s, const assets::Slot* slot);  // 0x274ab0
void vector_ptr_push_back(ps3std::vector<bep<void>>* v, const bep<void>& value);   // 0x405cd0
void event_slot_destruct(EventSlot* s);                   // 0x2749d8

}
