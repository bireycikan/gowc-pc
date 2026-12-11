#include "gow1/assets/component_server.h"

#include "gow1/mem/heap.h"

extern "C" {
extern gowc::assets::ComponentId g_00810320;
extern gowc::be<gowc::s32> g_00810680;
}

namespace gowc::assets {

using component::Binder;
using component::ServerKeyNode;

static const component::KeyMapHostVt g_type_map_vt = {   // @gow1 004d9c10 @gow2 005187c8
    reinterpret_cast<u32 (*)(component::KeyMapHost*, void*)>(component::binder_tag_slot_10),
};

const ComponentServerVt g_component_server_vt = {   // @gow1 004d9b00 @gow2 005186b8
    server_destruct,
    server_delete,
    server_delete_retired,
    server_unregister,
};

// @gow1 002d6578 @gow2 00333b58 @gow1 002d71e4 @gow2 003347c4
void id_slot_vector_construct(ps3std::vector<IdSlot>* v) {
    v->end = nullptr;
    v->first = nullptr;
    v->last = nullptr;
}

// @gow1 002d658c @gow2 00333b6c @gow1 002d81dc @gow2 003357bc
void server_construct(ComponentServer* self, ServerHost* host, GameObject* record) {
    self->vt = &g_component_server_vt;
    self->map_04.construct();
    self->_18 = 0;
    self->host = host;
    self->record = record;
    self->_20 = 0;
    self->_10 = 99;
    self->_24 = 0;
    self->_28 = 0;

    self->types.vt = &g_type_map_vt;
    ServerKeyNode* th = ps3std::allocate<ServerKeyNode>(1);
    th->left = nullptr;
    th->parent = nullptr;
    th->right = nullptr;
    th->color = 1;
    self->types.map.head = th;
    th->isnil = 1;
    self->types.map.size = 0;
    th->parent = th;
    th->left = th;
    th->right = th;

    self->bindings.construct();
    self->components.construct();

    ComponentHash& h = self->instances;
    h.count = 0;
    h.buckets.first = nullptr;
    HashNode* lh = ps3std::allocate<HashNode>(1);
    lh->prev = lh;
    lh->next = lh;
    h.buckets.last = nullptr;
    h.head = lh;
    h.buckets.end = nullptr;
    bep<HashNode>* b = ps3std::allocate<bep<HashNode>>(9);
    for (u32 i = 0; i < 9; ++i) b[i] = lh;
    h.buckets.first = b;
    h.buckets.last = b + 9;
    h.maxidx = 1;
    h.buckets.end = b + 9;
    h.mask = 1;

    self->map_84.construct();

    auto* binder = static_cast<Binder*>(mem::alloc(0x5c));
    component::binder_construct(binder, self);
    self->binder = binder;
    self->retired.end = nullptr;
    self->retired.first = nullptr;
    self->retired.last = nullptr;
    g_00810680 = s32(g_00810680) + 1;

    GameObject* r = self->record.get();
    ps3std::vector<IdSlot> attached;
    id_slot_vector_construct(&attached);
    r->vt->attach(r, self, &g_00810320, &attached);
    id_slot_vector_destruct(&attached);
    component::keymap_insert_if(&self->types, self->record.get());
}

// @gow1 002d91c0 @gow2 003367a0 @gow1 002da7a4 @gow2 00337d84
void server_destruct(ComponentServer* self) {
    self->vt = &g_component_server_vt;
    server_delete_retired(self);
    if (self->retired.first) ps3std::deallocate(self->retired.first.get());
    self->retired.end = nullptr;
    self->retired.first = nullptr;
    self->retired.last = nullptr;
    if (Binder* binder = self->binder.get()) {
        component::binder_destruct(binder);
        mem::free_checked(binder);
    }

    u64_ptr_map_destruct(&self->map_84);

    ComponentHash& h = self->instances;
    if (h.buckets.first) ps3std::deallocate(h.buckets.first.get());
    h.buckets.end = nullptr;
    h.buckets.first = nullptr;
    h.buckets.last = nullptr;
    HashNode* lh = h.head.get();
    h.count = 0;
    HashNode* n = lh->next.get();
    lh->next = lh;
    lh->prev = lh;
    while (n != lh) {
        HashNode* next = n->next.get();
        ps3std::deallocate(n);
        n = next;
    }
    ps3std::deallocate(lh);
    h.head = nullptr;

    component_map_destruct(&self->components);
    binding_map_destruct(&self->bindings);

    self->types.vt = &g_type_map_vt;
    auto* th = static_cast<ServerKeyNode*>(self->types.map.head.get());
    type_map_erase_subtree(th->parent.get());
    self->types.map.size = 0;
    th->parent = th;
    th->left = th;
    th->right = th;
    ps3std::deallocate(th);
    self->types.map.size = 0;
    self->types.map.head = nullptr;

    u64_map_destruct(&self->map_04);
}

// @gow1 002d9968 @gow2 00336f48
void server_delete(ComponentServer* self) {
    server_destruct(self);
    mem::free_checked(self);
}

// @gow1 002d78b8 @gow2 00334e98
void server_unregister_type(ComponentServer* self, const ComponentId* type) {
    auto* key = reinterpret_cast<u64*>(const_cast<ComponentId*>(type));
    auto* r = reinterpret_cast<GameObject*>(component::keymap_find(&self->types, key));
    if (!r) return;
    bep<GameObject> held = r;
    r->vt->detach(r, self);
    component::keymap_erase(&self->types, key);
    object_vec_push_back(&self->retired, &held);
}

// @gow1 002d7964 @gow2 00334f44
void server_unregister(ComponentServer* self) {
    server_unregister_type(self, &self->record->id);
}

}

namespace gowc::assets {

using component::ComponentType;
using render::SharedPtr;

Binding::Binding(const ComponentId& t, const SharedPtr<ComponentType>& i, const SharedPtr<BindNode>& n)
    : type(t), item(i), node(n) {
    if (render::SharedCount* pn = item.pn.get()) render::shared_add_ref(pn);
    if (render::SharedCount* pn = node.pn.get()) render::shared_add_ref(pn);
}

Binding::Binding(const Binding& o) : type(o.type), item(o.item), node(o.node) {
    if (render::SharedCount* pn = item.pn.get()) render::shared_add_ref(pn);
    if (render::SharedCount* pn = node.pn.get()) render::shared_add_ref(pn);
}

// @gow1 0043039c @gow2 00478fcc
Binding::~Binding() {
    if (render::SharedCount* pn = node.pn.get()) render::shared_release(pn);
    if (render::SharedCount* pn = item.pn.get()) render::shared_release(pn);
}

namespace {

template <class T>
struct HeldPtr {
    SharedPtr<T> p;
    explicit HeldPtr(const SharedPtr<T>& o) : p(o) {
        if (render::SharedCount* pn = p.pn.get()) render::shared_add_ref(pn);
    }
    ~HeldPtr() {
        if (render::SharedCount* pn = p.pn.get()) render::shared_release(pn);
    }
    HeldPtr(const HeldPtr&) = delete;
};

}

// @gow1 002d5c1c @gow2 003331fc
void server_bind_items(ComponentServer* self, GameObject*, SharedPtr<BindNode>* node,
                       GameObject* owner) {
    BindNode* n = node->px.get();
    for (SharedPtr<ComponentType>* it = n->items.first.get(); it != n->items.last.get(); ++it) {
        ComponentType* item = it->px.get();
        const ComponentId zero{};
        if (*item_id(item) == zero) continue;
        BindingEntry entry{*item_id(item), Binding(owner->id, *it, *node)};
        self->bindings.insert_equal(entry);
    }
}

// @gow1 002d6994 @gow2 00333f74
void server_erase_binding(ComponentServer* self, const ComponentId* id, const ComponentId* type) {
    BindingMap& m = self->bindings;
    BindingMap::Node* last = m.upper_bound(*id);
    for (BindingMap::Node* n = m.lower_bound(*id); n != last; n = BindingMap::next(n)) {
        if (n->value.binding.type == *type) {
            binding_map_erase(&m, n);
            return;
        }
    }
}

// @gow1 002d6ba4 @gow2 00334184
void server_unbind_node(ComponentServer* self, SharedPtr<BindNode>* node, const ComponentId* type) {
    BindNode* n = node->px.get();
    for (SharedPtr<ComponentType>* it = n->items.first.get(); it != n->items.last.get(); ++it) {
        HeldPtr<ComponentType> item(*it);
        server_erase_binding(self, item_id(item.p.px.get()), type);
    }
    n = node->px.get();
    for (SharedPtr<BindNode>* c = n->children.first.get(); c != n->children.last.get(); ++c) {
        HeldPtr<BindNode> child(*c);
        server_unbind_node(self, &child.p, type);
    }
}

// @gow1 002d7060 @gow2 00334640
void server_unbind_nodes(ComponentServer* self, ps3std::vector<SharedPtr<BindNode>>* nodes,
                         const ComponentId* type) {
    for (SharedPtr<BindNode>* c = nodes->first.get(); c != nodes->last.get(); ++c) {
        HeldPtr<BindNode> node(*c);
        server_unbind_node(self, &node.p, type);
    }
}

}


namespace gowc::assets {

// @gow1 002d71f8 @gow2 003347d8
GameObject* server_bind(ComponentServer* self, GameObject* parent, GameObject* owner, SharedPtr<BindNode>* node,
                        TypeFactory* factory, be<u32>* flags, ps3std::vector<IdSlot>* out,
                        ps3std::vector<bep<GameObject>>* created) {
    u32 f = *flags;
    bool make = true;
    if (!(f & 4)) make = (u32(node->px->_30) & 1) == 0;
    GameObject* rec = nullptr;
    if (f & 8) {
        make = false;
    } else if (make) {
        {
            HeldPtr<BindNode> arg(*node);
            rec = factory->vt->create(factory, &arg.p);
        }
        rec->vt->attach(rec, self, &owner->id, out);
        component::keymap_insert_if(&self->types, rec);
        game_object_add_child(parent, rec);
        f = *flags;
    }
    if (!(f & 2)) {
        server_bind_items(self, rec, node, owner);
        f = *flags;
    }
    if (!(f & 0x10)) {
        be<u32> child_flags = (make ? f : (f | 8)) & ~4u;
        ps3std::vector<bep<GameObject>>* child_created = (f & 0x20) ? nullptr : created;
        BindNode* n = node->px.get();
        for (SharedPtr<BindNode>* c = n->children.first.get(); c != n->children.last.get(); ++c) {
            HeldPtr<BindNode> child(*c);
            server_bind(self, rec, owner, &child.p, factory, &child_flags, out, child_created);
        }
    }
    if (created) {
        if (!rec) return nullptr;
        bep<GameObject> held = rec;
        object_vec_push_back(created, &held);
    }
    if (rec) self->_28 = u32(self->_28) + 1;
    return rec;
}

// @gow1 002d76e0 @gow2 00334cc0
void server_bind_nodes(ComponentServer* self, GameObject* parent, GameObject* owner,
                       ps3std::vector<SharedPtr<BindNode>>* nodes, TypeFactory* factory, be<u32>* flags,
                       ps3std::vector<IdSlot>* out, ps3std::vector<bep<GameObject>>* created) {
    for (SharedPtr<BindNode>* c = nodes->first.get(); c != nodes->last.get(); ++c) {
        HeldPtr<BindNode> node(*c);
        server_bind(self, parent, owner, &node.p, factory, flags, out, created);
    }
}

}

namespace gowc::assets {

using component::Component;

// @gow1 002d7a28 @gow2 00335008 @gow1 002d7e70 @gow2 00335450
u32 server_collect(ComponentServer* self, const ComponentId* id, ps3std::vector<bep<Component>>* out) {
    if (id_is_instance(id)) {
        HashNode* n = hash_find(&self->instances, id);
        if (!n || !n->comp) return 0;
        out->reserve(1);
        bep<Component> c = n->comp;
        component_vec_push_back(out, &c);
        return 1;
    }
    ComponentMap& m = self->components;
    ComponentMap::Node* last = m.upper_bound(*id);
    u32 count = 0;
    for (ComponentMap::Node* n = m.lower_bound(*id); n != last; n = ComponentMap::next(n), ++count) {
        bep<Component> c = n->value.comp;
        component_vec_push_back(out, &c);
    }
    return count;
}

// @gow1 002d8c50 @gow2 00336230
void server_add(ComponentServer* self, const ComponentId* id, Component* c) {
    ComponentEntry value{*id, c, {}};
    HashInsertResult result;
    hash_insert(&result, &self->instances, &value);
    const ComponentId zero{};
    auto* type = reinterpret_cast<ComponentId*>(component::component_type_name_field(c));
    if (*type == zero) return;
    ComponentEntry entry{*reinterpret_cast<ComponentId*>(component::component_type_name_field(c)), c, {}};
    self->components.insert_equal(entry);
}

// @gow1 002d85e4 @gow2 00335bc4
void server_remove(ComponentServer* self, const ComponentId* id) {
    ComponentHash& h = self->instances;
    HashNode* found = hash_find(&h, id);
    if (!found) found = h.head.get();
    auto* type = reinterpret_cast<ComponentId*>(component::component_type_name_field(found->comp.get()));
    const ComponentId zero{};
    if (!(zero == *type)) {
        ComponentMap& m = self->components;
        ComponentMap::Node* last = m.upper_bound(*type);
        for (ComponentMap::Node* n = m.lower_bound(*type); n != last; n = ComponentMap::next(n)) {
            Component* c = n->value.comp.get();
            if (u64(c->_10) == u64(id->hi) && u64(c->_18) == u64(id->lo)) {
                component_map_erase(&m, n);
                break;
            }
        }
    }

    HashNode* end = h.head.get();
    HashNode* first = end;
    HashNode* last = end;
    {
        u32 b = hash_bucket(&h, id);
        bep<HashNode>* buckets = h.buckets.first.get();
        HashNode* bend = buckets[b + 1].get();
        for (HashNode* n = buckets[b].get(); n != bend; n = n->next.get()) {
            if (n->id < *id) continue;
            if (!(*id < n->id)) {
                first = n;
                last = n;
                while ((last = last->next.get()) != end && !(*id < last->id)) {}
            }
            break;
        }
    }
    if (end->next.get() == first && last == end) {
        h.count = 0;
        HashNode* n = end->next.get();
        end->next = end;
        end->prev = end;
        while (n != end) {
            HashNode* next = n->next.get();
            ps3std::deallocate(n);
            n = next;
        }
        if (h.buckets.last.get() != h.buckets.first.get()) h.buckets.last = h.buckets.first;
        {
            bep<HashNode> e = end;
            bucket_vec_insert_n(&h.buckets, h.buckets.last.get(), 9, &e);
        }
        h.maxidx = 1;
        h.mask = 1;
        return;
    }
    if (first == last) return;
    for (HashNode* n = first;;) {
        HashNode* next = n->next.get();
        u32 b = hash_bucket(&h, &n->id);
        bep<HashNode>* buckets = h.buckets.first.get();
        if (buckets[b].get() == n) {
            for (u32 i = b + 1;;) {
                buckets[b] = buckets[b]->next;
                if (--i == 0) break;
                if (buckets[--b].get() != n) break;
            }
        }
        if (n != end) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            ps3std::deallocate(n);
            h.count = u32(h.count) - 1;
        }
        if (next == last) return;
        n = next;
    }
}

}
