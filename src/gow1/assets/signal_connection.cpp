#include "gow1/assets/signal.h"

#include "gow1/mem/heap.h"

namespace gowc::assets {

// @gow1 002c868c @gow2 0032bf9c
void signal_connection_disconnect(SharedHandle* c) {
    auto* body = static_cast<ConnectionBody*>(c->px.get());
    if (!body || !body->signal_disconnect) return;
    render::SharedCount* pn = c->pn.get();
    if (pn) render::shared_add_ref(pn);
    auto* cb = body->signal_disconnect.get();
    body->signal_disconnect = nullptr;
    cb(body->signal.get(), body->signal_data.get());
    for (BoundObjectNode* n = body->bound_head->next.get(); n != body->bound_head.get(); n = n->next.get())
        n->disconnect(n->obj.get(), n->data.get());
    if (pn) render::shared_release(pn);
}

// @gow1 002c8858 @gow2 0032c168 @gow1 002c895c @gow2 0032c26c
void signal_connection_destruct(SharedHandle* c) {
    if (c->flag0) signal_connection_disconnect(c);
    if (render::SharedCount* pn = c->pn.get()) render::shared_release(pn);
}

// @gow1 002cdd58 @gow2 00331668 @gow1 002cdeb0 @gow2 003317c0
void signal_connection_list_clear(ConnectionList* list) {
    list->clearing = 1;
    list->size = 0;
    ConnectionNode* head = list->head.get();
    ConnectionNode* n = head->next.get();
    head->prev = head;
    head->next = head;
    while (n != list->head.get()) {
        ConnectionNode* next = n->next.get();
        signal_connection_destruct(&n->conn);
        mem::free_checked(n);
        n = next;
    }
    mem::free_checked(list->head.get());
    list->head = nullptr;
}

namespace {

// @gow1 0041e59c @gow2 0046d4d4
void connection_count_dtor(render::SharedCount* self) { self->vt = &render::g_shared_count_base_vt; }
// @gow1 0041e37c @gow2 0046d2b4
void connection_count_destroy_self(render::SharedCount* self) {
    self->vt = &render::g_shared_count_base_vt;
    mem::free_checked(self);
}
// @gow1 0041ec88 @gow2 0046dbc0
void connection_count_dispose(render::SharedCount* self) {
    auto* body = static_cast<ConnectionBody*>(static_cast<render::SharedCountPtr*>(self)->px.get());
    if (!body) return;
    BoundObjectNode* h = body->bound_head.get();
    body->bound_size = 0;
    BoundObjectNode* n = h->next.get();
    h->next = h;
    body->bound_head->prev = body->bound_head;
    while (n != body->bound_head.get()) {
        BoundObjectNode* next = n->next.get();
        mem::free_checked(n);
        n = next;
    }
    mem::free_checked(n);
    body->bound_head = nullptr;
    mem::free_checked(body);
}
void connection_count_destroy(render::SharedCount* self) {
    if (self) self->vt->destroy_self(self);
}
// @gow1 0041e274 @gow2 0046d1ac
void* connection_count_get_deleter(render::SharedCount*) { return nullptr; }

const render::SharedCountVt g_connection_count_vt = {   // @gow1 004d99d8 @gow2 00518678
    connection_count_dtor, connection_count_destroy_self, connection_count_dispose, connection_count_destroy,
    connection_count_get_deleter,
};

}

// @gow1 002c91b8 @gow2 0032cac8
void connection_ptr_reset(render::SharedPtr<ConnectionBody>* p, ConnectionBody* body) {
    auto* pn = static_cast<render::SharedCountPtr*>(mem::alloc(0x10));
    pn->vt = &render::g_shared_count_base_vt;
    pn->vt = &g_connection_count_vt;
    render::SharedCount* old = p->pn.get();
    pn->px = body;
    pn->weak_count = 1;
    p->pn = pn;
    p->px = body;
    pn->use_count = 1;
    if (old) render::shared_release(old);
}

// @gow1 002c8a60 @gow2 0032c370
SharedHandle* connection_assign(SharedHandle* self, const SharedHandle* other) {
    SharedHandle tmp;
    shared_handle_copy(&tmp, other);
    void* px = tmp.px.get();
    render::SharedCount* pn = tmp.pn.get();
    tmp.px = self->px.get();
    tmp.pn = self->pn.get();
    u8 f0 = self->flag0;
    self->pn = pn;
    tmp.flag0 = f0;
    self->px = px;
    self->flag0 = other->flag0;
    signal_connection_destruct(&tmp);
    return self;
}

// @gow1 002c8e30 @gow2 0032c740
SharedHandle* scoped_connection_assign(SharedHandle* self, const SharedHandle* other) {
    SharedHandle tmp;
    shared_handle_copy_flags(&tmp, other);
    shared_handle_swap_flags(self, &tmp);
    scoped_connection_destruct(&tmp);
    return self;
}

// @gow1 002c8ff8 @gow2 0032c908
SharedHandle* scoped_connection_assign_connection(SharedHandle* self, const SharedHandle* other) {
    SharedHandle tmp;
    shared_handle_copy_clear_flag1(&tmp, other);
    shared_handle_swap_flags(self, &tmp);
    scoped_connection_destruct(&tmp);
    return self;
}

// @gow1 002c92f4 @gow2 0032cc04
void connection_add_bound_object(SharedHandle* self, const BoundValue* b) {
    auto* body = static_cast<ConnectionBody*>(self->px.get());
    auto* list = reinterpret_cast<ConnectionList*>(body->bound_alloc);
    bound_list_insert_at(list, reinterpret_cast<ConnectionNode*>(body->bound_head.get()), b);
}

}
