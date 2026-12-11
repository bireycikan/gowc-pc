#pragma once
#include "gowc/types.h"
#include "gow1/engine/heap_array.h"

namespace gowc::engine {

struct ObjClass;
struct Instance;
struct System21;
struct Slot21;
struct Hfsm;

s32 timer_start(System21* s, u32 id, s32 ms);
void timer_stop(System21* s, u32 id, s32 index);
s32 timer_ms_left(System21* s, u32 index);
void handler_add(System21* s, u32 id, u8* owner);

void touch_slot_init(Slot21* slot, Instance* instance);
Slot21* touch_slot_start(System21* s, Instance* instance);
void touch_slot_stop(System21* s, Slot21* slot);
void touch_slot_release(Slot21* slot);
void touch_slot_frame(Slot21* slot);
s32 touch_slot_report();

Slot21* hfsm_touch_slot_start(Hfsm* h, Instance* instance);
void hfsm_timer_stop(Hfsm* h, s32 index);
s32 hfsm_timer_start(Hfsm* h, s32 ms);
void hfsm_handler_add(Hfsm* h, u8* owner);

extern const HeapArrayVt g_word_array_vt;
extern const HeapArrayVt g_word_array_base_vt;
extern const HeapArrayVt g_word_array_root_vt;
void heap_array_grow_words(HeapArray* a, u32 by);
void heap_array_grow_halves(HeapArray* a, u32 by);

}
