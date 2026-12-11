#include "gow1/assets/signal.h"

#include <cstring>

#include "gow1/mem/heap.h"
#include "sdk/libc/ps3std/exception.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::assets {

void connection_ptr_reset(render::SharedPtr<ConnectionBody>* p, ConnectionBody* body);

namespace {

struct BoundObject {
    bep<void> obj;                                 // 0x00
    bep<void> data;                                // 0x04
    bfn<void(void* obj, void* data)> disconnect;   // 0x08
};
GOWC_SIZE(BoundObject, 0x0c);

using TrackableList = ConnectionList;

}

// @gow1 00426ad4 @gow2 00475a0c
void bound_object_destructed(void*, void*) {}

// @gow1 004277a0 @gow2 004766d8
void connection_list_incsize(ConnectionList* list, u32 n) {
    if (0x15555555u - u32(list->size) < n) ps3std::throw_length_error("list<T> too long");
    list->size = u32(list->size) + n;
}

// @gow1 002cde08 @gow2 00331718
void trackable_signal_disconnected(void* obj, void* data) {
    auto* self = static_cast<TrackableList*>(obj);
    auto* it = static_cast<bep<ConnectionNode>*>(data);
    if (!self->clearing) {
        ConnectionNode* n = it->get();
        if (self->head.get() != n) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            signal_connection_destruct(&n->conn);
            mem::free_checked(n);
            self->size = u32(self->size) - 1;
        }
    }
    mem::free_checked(it);
}

// @gow1 002cdf60 @gow2 00331870
void trackable_signal_connected(TrackableList* self, const SharedHandle* c, BoundObject* binding) {
    ConnectionNode* head = self->head.get();
    ConnectionNode* prev = head->prev.get();
    auto* n = static_cast<ConnectionNode*>(mem::alloc_aligned(0x14, 4));
    n->next = head;
    n->prev = prev;
    shared_handle_copy(&n->conn, c);
    connection_list_incsize(self, 1);
    head->prev = n;
    n->conn.flag0 = 1;
    binding->obj = self;
    n->prev->next = n;
    auto* it = static_cast<bep<ConnectionNode>*>(mem::alloc(4));
    binding->disconnect = trackable_signal_disconnected;
    *it = n;
    binding->data = it;
}

// @gow1 002cd708 @gow2 00331018
void slot_create_connection(Slot* slot) {
    auto* body = static_cast<ConnectionBody*>(mem::alloc(0x1c));
    auto* bound_head = static_cast<BoundObjectNode*>(mem::alloc_aligned(0x14, 4));
    body->signal_disconnect = bound_object_destructed;
    body->blocked = 0;
    bound_head->prev = bound_head;
    bound_head->next = bound_head;
    body->bound_size = 0;
    body->bound_head = bound_head;
    body->signal_data = nullptr;
    body->signal = slot;
    connection_ptr_reset(reinterpret_cast<render::SharedPtr<ConnectionBody>*>(&slot->data.px->watch), body);
    SharedHandle safe;
    shared_handle_copy_clear_flag1(&safe, &slot->data.px->watch);
    auto* objs = reinterpret_cast<ps3std::vector<bep<void>>*>(slot->data.px->bound_objects);
    for (bep<void>* i = objs->first.get(); i != objs->last.get(); ++i) {
        BoundObject binding;
        SharedHandle c;
        shared_handle_copy(&c, &slot->data.px->watch);
        trackable_signal_connected(static_cast<TrackableList*>(i->get()), &c, &binding);
        signal_connection_destruct(&c);
        BoundObjectNode* head = body->bound_head.get();
        BoundObjectNode* prev = head->prev.get();
        auto* n = static_cast<BoundObjectNode*>(mem::alloc_aligned(0x14, 4));
        n->obj = binding.obj;
        n->data = binding.data;
        n->next = head;
        n->prev = prev;
        n->disconnect = binding.disconnect.get();
        if (u32(body->bound_size) == 0x15555555u) ps3std::throw_length_error("list<T> too long");
        head->prev = n;
        body->bound_size = u32(body->bound_size) + 1;
        n->prev->next = n;
    }
    SharedHandle released;
    shared_handle_copy_set_flag1(&released, &safe);
    signal_connection_destruct(&released);
    slot->data.px->watch.flag0 = 1;
    scoped_connection_destruct(&safe);
}

// @gow1 0041ed48 @gow2 0046dc80
void bound_list_incsize(ConnectionList* list, u32 n) { connection_list_incsize(list, n); }

// @gow1 0041eb58 @gow2 0046da90 @gow1 0041eba4 @gow2 0046dadc @gow1 0041ebf0 @gow2 0046db28 @gow1 0041ec3c @gow2 0046db74 @gow1 00426fd8 @gow2 00475f10 @gow1 00427024 @gow2 00475f5c @gow1 00427070 @gow2 00475fa8
// @gow1 004270bc @gow2 00475ff4
void connection_list_construct(ConnectionList* list) {
    auto* head = static_cast<ConnectionNode*>(mem::alloc_aligned(0x14, 4));
    list->size = 0;
    head->prev = head;
    head->next = head;
    list->head = head;
}

// @gow1 00428050 @gow2 00476f88 @gow1 00428788 @gow2 004776c0
void connection_list_insert_n(ConnectionList* list, ConnectionNode* where, u32 n, const SharedHandle* value) {
    for (; n != 0; --n) {
        ConnectionNode* prev = where->prev.get();
        auto* node = static_cast<ConnectionNode*>(mem::alloc_aligned(0x14, 4));
        node->prev = prev;
        node->next = where;
        shared_handle_copy(&node->conn, value);
        connection_list_incsize(list, 1);
        where->prev = node;
        node->prev->next = node;
    }
}

// @gow1 0041f440 @gow2 0046e378 @gow1 0041fb60 @gow2 0046ea98
void bound_list_insert_n(ConnectionList* list, ConnectionNode* where, u32 n, const u8* value) {
    for (; n != 0; --n) {
        ConnectionNode* prev = where->prev.get();
        auto* node = static_cast<ConnectionNode*>(mem::alloc_aligned(0x14, 4));
        std::memcpy(reinterpret_cast<u8*>(node) + 8, value, 12);
        node->prev = prev;
        node->next = where;
        bound_list_incsize(list, 1);
        where->prev = node;
        node->prev->next = node;
    }
}

// @gow1 00428fc0 @gow2 00477ef8 @gow1 004290c8 @gow2 00478000 @gow1 004291d0 @gow2 00478108 @gow1 004292d8 @gow2 00478210
void connection_list_construct_fill(ConnectionList* list, u32 n, const SharedHandle* value) {
    connection_list_construct(list);
    connection_list_insert_n(list, list->head->next.get(), n, value);
}

// @gow1 00420588 @gow2 0046f4c0 @gow1 00420690 @gow2 0046f5c8 @gow1 00420890 @gow2 0046f7c8 @gow1 00420998 @gow2 0046f8d0
void bound_list_construct_fill(ConnectionList* list, u32 n, const u8* value) {
    connection_list_construct(list);
    bound_list_insert_n(list, list->head->next.get(), n, value);
}

static void list_destruct(ConnectionList* list, bool connections) {
    ConnectionNode* head = list->head.get();
    list->size = 0;
    ConnectionNode* n = head->next.get();
    head->prev = head;
    head->next = head;
    while (list->head.get() != n) {
        ConnectionNode* next = n->next.get();
        if (connections) signal_connection_destruct(&n->conn);
        mem::free_checked(n);
        n = next;
    }
    mem::free_checked(n);
    list->head = nullptr;
}

// @gow1 00427108 @gow2 00476040 @gow1 004271b0 @gow2 004760e8 @gow1 00427258 @gow2 00476190
void connection_list_destruct(ConnectionList* list) { list_destruct(list, true); }

// @gow1 0041e5a8 @gow2 0046d4e0 @gow1 0041e638 @gow2 0046d570 @gow1 0041e6c8 @gow2 0046d600
void bound_list_destruct(ConnectionList* list) { list_destruct(list, false); }

// @gow1 0041ff38 @gow2 0046ee70 @gow1 00428b48 @gow2 00477a80
void list_reverse(ConnectionList* list) {
    if (u32(list->size) <= 1) return;
    ConnectionNode* head = list->head.get();
    ConnectionNode* n = head->next->next.get();
    while (n != head) {
        ConnectionNode* where = head->next.get();
        ConnectionNode* last = n->next.get();
        ConnectionNode* first_prev = n->prev.get();
        ConnectionNode* where_prev = where->prev.get();
        first_prev->next = last;
        ConnectionNode* last_prev = last->prev.get();
        where->prev = last_prev;
        last->prev = n->prev;
        last_prev->next = where;
        n->prev = where_prev;
        where_prev->next = n;
        n = last;
    }
}

// @gow1 00428668 @gow2 004775a0 @gow1 00428860 @gow2 00477798
void connection_list_copy_construct(ConnectionList* list, const ConnectionList* right) {
    connection_list_construct(list);
    ConnectionNode* where = list->head->next.get();
    const ConnectionNode* end = right->head.get();
    for (const ConnectionNode* n = end->next.get(); n != end; n = n->next.get())
        connection_list_insert_n(list, where, 1, &n->conn);
}

// @gow1 0041f318 @gow2 0046e250 @gow1 0041f818 @gow2 0046e750
void bound_list_copy_construct(ConnectionList* list, const ConnectionList* right) {
    connection_list_construct(list);
    ConnectionNode* where = list->head->next.get();
    const ConnectionNode* end = right->head.get();
    for (const ConnectionNode* n = end->next.get(); n != end; n = n->next.get())
        bound_list_insert_n(list, where, 1, reinterpret_cast<const u8*>(n) + 8);
}

// @gow1 00428ea8 @gow2 00477de0 @gow1 004293e0 @gow2 00478318
void connection_list_construct_n(ConnectionList* list, u32 n) {
    SharedHandle empty{};
    connection_list_construct(list);
    connection_list_insert_n(list, list->head->next.get(), n, &empty);
    signal_connection_destruct(&empty);
}

// @gow1 00420798 @gow2 0046f6d0 @gow1 00420aa0 @gow2 0046f9d8
void bound_list_construct_n(ConnectionList* list, u32 n) {
    const u8 zero[12] = {};
    connection_list_construct(list);
    bound_list_insert_n(list, list->head->next.get(), n, zero);
}

}
