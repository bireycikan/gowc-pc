#include <cstring>
#include "gow1/engine/record_types.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_006d03e4;
extern gowc::be<gowc::u32> g_006d03e8;
extern gowc::bep<void> g_006d03f0[16];
}

namespace gowc::engine {

be<u32>& level_stack_top_word() { return g_006d03e4; }
be<u32>& level_begin_word() { return g_006d03e8; }

// @gow1 001cda7c @gow2 002b996c
void level_value_record(void* record, void*) {
    auto* r = static_cast<RecordHeader*>(record);
    frame_register(current_frame(), r->name, r->size);
    r->size = 0;
}

// @gow1 001bb8cc @gow2 002b06ac
void level_begin_record(void*, void*) { g_006d03e8 = 1; }
// @gow1 001bb8dc @gow2 002b06bc
void level_end_record(void* rec, void*) {
    auto* top = static_cast<ObjHdr*>(g_006d03f0[u32(g_006d03e4)].get());
    ObjClass* c = obj_class_of(top);
    using Slot2c = void (*)(ObjClass*, void*, ObjHdr*);
    reinterpret_cast<Slot2c>(c->vt->slot_2c)(c, rec, top);
    g_006d03e4 = u32(g_006d03e4) + 1;
}
// @gow1 001bbbd0 @gow2 002b09c4
void named_object_record(void* rec, void*) {
    auto* def = ptr<ObjHdr>(frame_get(current_frame(), static_cast<const char*>(rec) + 8));
    ObjClass* c = obj_class_of(def);
    ObjHdr* o = c->vt->create(c, reinterpret_cast<const ObjDef*>(def));
    ObjClass* m = obj_class_of(o);
    m->vt->slot_40(m, o);
}
// @gow1 001bbb80 @gow2 002b0974
void manager_slot_44_record(void*, void* payload) {
    ObjClass* c = obj_class_of(static_cast<ObjHdr*>(payload));
    c->vt->slot_44(c);
}

// @gow1 001cd4bc @gow2 002b963c
void empty_record(void*, void*) {}

// @gow1 001cdc54 @gow2 002b9cf4
// @lib gow1 0031c028 memcpy
void named_string_record(void* record, void* payload) {
    auto* r = static_cast<RecordHeader*>(record);
    const u32 n = r->size;
    auto* copy = static_cast<char*>(mem::alloc(n + 1));
    std::memcpy(copy, payload, n);
    copy[n] = 0;
    frame_register(current_frame(), r->name, addr_of(copy));
}

// @gow1 001cdba0 @gow2 002b9c40
// @lib gow1 0031c028 memcpy
void named_blob_record(void* record, void* payload) {
    auto* r = static_cast<RecordHeader*>(record);
    const u32 n = r->size;
    auto* copy = static_cast<u8*>(mem::alloc(n + 5));
    *reinterpret_cast<be<u32>*>(copy) = n;
    std::memcpy(copy + 4, payload, n);
    copy[4 + n] = 0;
    frame_register(current_frame(), r->name, addr_of(copy));
}

// @gow1 001cdacc @gow2 002b9b6c
// @lib gow1 0031c028 memcpy
void named_heap_record(void* record, void* payload) {
    auto* r = static_cast<RecordHeader*>(record);
    if (find_named(r->name)) return;
    const u32 n = r->size;
    void* copy = mem::heap_alloc(mem::heap_current(), n, 0x10);
    std::memcpy(copy, payload, n);
    frame_register(current_frame(), r->name, addr_of(copy));
}

}
