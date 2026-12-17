#pragma once
#include "gow1/assets/shared_handle.h"
#include "gow1/render/shared_count.h"

namespace gowc::assets {

struct AnyHolder;
struct AnyHolderVt {
    void (*dtor)(AnyHolder* self);                  // 0x00
    void (*destroy)(AnyHolder* self);               // 0x04
    AnyHolder* (*clone)(const AnyHolder* self);     // 0x08
};
struct AnyHolder {
    bep<const AnyHolderVt> vt;
};
struct Any {
    bep<AnyHolder> content;
};

struct FunctionManagerVt {
    void (*manage)(const void* in, void* out, s32 op);   // 0x00
};
struct SignalFunction {
    bep<const FunctionManagerVt> manager;   // 0x00
    u8 functor[0x10];                       // 0x04
};
GOWC_SIZE(SignalFunction, 0x14);

struct BoundObjectNode {
    bep<BoundObjectNode> next;                   // 0x00
    bep<BoundObjectNode> prev;                   // 0x04
    bep<void> obj;                               // 0x08
    bep<void> data;                              // 0x0c
    bfn<void(void* obj, void* data)> disconnect; // 0x10
};
GOWC_SIZE(BoundObjectNode, 0x14);
struct ConnectionBody {
    bep<void> signal;                                        // 0x00
    bep<void> signal_data;                                   // 0x04
    bfn<void(void* signal, void* data)> signal_disconnect;   // 0x08
    u8 blocked;                                              // 0x0c
    u8 _0d[3];
    u8 bound_alloc[4];                                       // 0x10
    bep<BoundObjectNode> bound_head;                         // 0x14
    be<u32> bound_size;                                      // 0x18
};
GOWC_OFFSET(ConnectionBody, bound_head, 0x14);

struct BoundValue {
    be<u32> obj;          // 0x00
    be<u32> data;         // 0x04
    be<u32> disconnect;   // 0x08
};
GOWC_SIZE(BoundValue, 0x0c);

struct ConnectionNode {
    bep<ConnectionNode> next;   // 0x00
    bep<ConnectionNode> prev;   // 0x04
    SharedHandle conn;          // 0x08
};
GOWC_SIZE(ConnectionNode, 0x14);
struct ConnectionList {
    u8 alloc[4];                 // 0x00
    bep<ConnectionNode> head;    // 0x04
    be<u32> size;                // 0x08
    u8 clearing;                 // 0x0c
};
GOWC_OFFSET(ConnectionList, clearing, 0x0c);

struct SlotNode {
    bep<SlotNode> next;      // 0x00
    bep<SlotNode> prev;      // 0x04
    SharedHandle conn;       // 0x08
    bep<AnyHolder> slot;     // 0x14
};
GOWC_SIZE(SlotNode, 0x18);
struct StoredGroup {
    be<s32> kind;                    // 0x00
    render::SharedPtr<void> group;   // 0x04
};
GOWC_SIZE(StoredGroup, 0x0c);
struct GroupNode {
    bep<GroupNode> left;        // 0x00
    bep<GroupNode> parent;      // 0x04
    bep<GroupNode> right;       // 0x08
    StoredGroup key;            // 0x0c
    u8 slots_alloc[4];          // 0x18
    bep<SlotNode> slots_head;   // 0x1c
    be<u32> slots_size;         // 0x20
    u8 color;                   // 0x24
    u8 isnil;                   // 0x25
    u8 _26[2];
};
GOWC_SIZE(GroupNode, 0x28);
struct Signal {
    SignalFunction compare;   // 0x00
    bep<GroupNode> head;      // 0x14
    be<u32> size;             // 0x18
    bep<GroupNode> back;      // 0x1c
};
GOWC_SIZE(Signal, 0x20);

struct BoundSignal {
    be<s32> call_depth;       // 0x00
    be<u32> flags;            // 0x04
    Signal signal;            // 0x08
    bep<AnyHolder> tracked;   // 0x28
};
GOWC_SIZE(BoundSignal, 0x2c);

struct SlotIterator {
    bep<GroupNode> group;        // 0x00
    bep<GroupNode> last_group;   // 0x04
    bep<SlotNode> slot;          // 0x08
    u8 slot_assigned;            // 0x0c
    u8 _0d[3];
};
GOWC_SIZE(SlotIterator, 0x10);

struct SlotData {
    u8 bound_objects[0x10];   // 0x00
    SharedHandle watch;       // 0x10
};
GOWC_OFFSET(SlotData, watch, 0x10);
struct Slot {
    render::SharedPtr<SlotData> data;           // 0x00
    bep<const FunctionManagerVt> manager;       // 0x08
    u8 functor[0x0c];                           // 0x0c
};
GOWC_SIZE(Slot, 0x18);

void slot_create_connection(Slot* slot);
void bound_list_insert_at(ConnectionList* list, ConnectionNode* where, const BoundValue* v);   // 0x41f260

void signal_connection_disconnect(SharedHandle* c);                 // 0x2c868c
void signal_connection_destruct(SharedHandle* c);                   // 0x2c8858
void signal_copy_construct(Signal* dst, const SignalFunction* src); // 0x2c9c30
void signal_clear(Signal* s);                                       // 0x2c96c4
void signal_shared_ptr_release(render::SharedPtr<void>* p);         // 0x2ccba4
void signal_make_bound_shared(render::SharedPtr<BoundSignal>* out, const SignalFunction* compare,
                              const Any* tracked);                  // 0x2cd354
void signal_connection_list_clear(ConnectionList* list);            // 0x2cdd58
void connection_ptr_reset(render::SharedPtr<ConnectionBody>* p, ConnectionBody* body);   // 0x2c91b8

void scoped_connection_destruct(SharedHandle* c);                   // 0x2c8be8
u8 group_compare(const Signal* s, const StoredGroup* a, const StoredGroup* b);   // 0x422568
SlotIterator* named_slot_map_insert(SlotIterator* it, Signal* s, const StoredGroup* name,
                                    const SharedHandle* con, const Any* slot, s32 at);   // 0x2c9fc0
void slot_disconnected(void* signal, void* data);                   // 0x2cbf3c
void named_slot_map_erase(Signal* s, SlotIterator* it);             // 0x2c95e0
void group_map_erase_subtree(Signal* s, GroupNode* subtree);
void* group_map_subscript(Signal* s, const StoredGroup* key);
void group_map_destruct(Signal* s);                                 // 0x426748
GroupNode* group_map_erase(Signal* s, GroupNode* where);            // 0x425928
void named_slot_map_remove_disconnected(Signal* s);                 // 0x2cb5c0
SlotIterator* named_slot_map_begin(SlotIterator* it, Signal* s);
SlotIterator* named_slot_map_end(SlotIterator* it, Signal* s);
void slot_iterator_increment(SlotIterator* it);
bool slot_iterator_equal(const SlotIterator* a, const SlotIterator* b);
SlotIterator* slot_find_callable(SlotIterator* out, SlotIterator* first, const SlotIterator* last);   // 0x406978
bool signal1_call_bool(const render::SharedPtr<BoundSignal>* signal, u32 a1);
void bound_signal_disconnect_all(BoundSignal* b);
u32 bound_signal_num_slots(BoundSignal* b);
bool bound_signal_empty(BoundSignal* b);
void named_slot_map_disconnect_group(Signal* s, const StoredGroup* name);   // 0x2cb8b8
void bound_signal_construct(BoundSignal* b, const SignalFunction* compare, const Any* tracked);
void bound_signal_remove_disconnected(BoundSignal* b);
void bound_signal_disconnect_group(BoundSignal* b, const StoredGroup* name);
void call_notification_construct(render::SharedPtr<BoundSignal>* self, const render::SharedPtr<BoundSignal>* impl);
void call_notification_destruct(render::SharedPtr<BoundSignal>* self);
void bound_signal_destruct(BoundSignal* b);
SharedHandle* signal_connect_slot(SharedHandle* out, BoundSignal* impl, const Any* slot,
                                  const StoredGroup* name, const render::SharedPtr<SlotData>* data,
                                  s32 at);                          // 0x2ccd7c
SharedHandle* signal_connect(SharedHandle* out, const render::SharedPtr<BoundSignal>* signal,
                             const Slot* slot, s32 at);             // 0x4064b8

}
