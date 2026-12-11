#pragma once
#include "gowc/types.h"
#include "gow1/component/binder.h"
#include "gow1/component/component.h"
#include "sdk/libc/ps3std/string.h"
#include "sdk/libc/ps3std/tree.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::assets {

struct ComponentId {
    be<u64> hi;   // 0x00
    be<u64> lo;   // 0x08
};
GOWC_SIZE(ComponentId, 0x10);
inline bool operator<(const ComponentId& a, const ComponentId& b) {
    return u64(a.hi) < u64(b.hi) || (u64(a.hi) == u64(b.hi) && u64(a.lo) < u64(b.lo));
}
inline bool operator==(const ComponentId& a, const ComponentId& b) {
    return u64(a.hi) == u64(b.hi) && u64(a.lo) == u64(b.lo);
}

struct BindNode {
    u8 _00[0x30];
    be<u32> _30;                                                 // 0x30
    ps3std::vector<render::SharedPtr<component::ComponentType>> items;   // 0x34
    ps3std::vector<render::SharedPtr<BindNode>> children;       // 0x44
};
GOWC_OFFSET(BindNode, items, 0x34);
GOWC_OFFSET(BindNode, children, 0x44);

inline ComponentId* item_id(component::ComponentType* t) {
    return reinterpret_cast<ComponentId*>(reinterpret_cast<u8*>(t) + 8);
}

struct Binding {
    ComponentId type;                                  // 0x00
    render::SharedPtr<component::ComponentType> item;  // 0x10
    render::SharedPtr<BindNode> node;                  // 0x18
    Binding(const ComponentId& t, const render::SharedPtr<component::ComponentType>& i,
            const render::SharedPtr<BindNode>& n);
    Binding(const Binding& o);
    ~Binding();
};
GOWC_SIZE(Binding, 0x20);
struct BindingEntry {
    ComponentId id;     // 0x00
    Binding binding;    // 0x10
};
GOWC_SIZE(BindingEntry, 0x30);
struct BindingKeyOf {
    const ComponentId& operator()(const BindingEntry& v) const { return v.id; }
};
using BindingMap = ps3std::Tree<BindingEntry, BindingKeyOf>;

struct ComponentEntry {
    ComponentId id;                    // 0x00
    bep<component::Component> comp;    // 0x10
    u8 _14[4];
};
GOWC_SIZE(ComponentEntry, 0x18);
struct ComponentKeyOf {
    const ComponentId& operator()(const ComponentEntry& v) const { return v.id; }
};
using ComponentMap = ps3std::Tree<ComponentEntry, ComponentKeyOf>;
static_assert(sizeof(ComponentMap::Node) == 0x30);
static_assert(sizeof(BindingMap::Node) == 0x48);

struct HashNode {
    bep<HashNode> next;                // 0x00
    bep<HashNode> prev;                // 0x04
    ComponentId id;                    // 0x08
    bep<component::Component> comp;    // 0x18
    u8 _1c[4];
};
GOWC_SIZE(HashNode, 0x20);
struct ComponentHash {
    u8 traits[4];                       // 0x00
    u8 list_pad[4];                     // 0x04
    bep<HashNode> head;                 // 0x08
    be<u32> count;                      // 0x0c
    ps3std::vector<bep<HashNode>> buckets;   // 0x10
    be<u32> mask;                       // 0x20
    be<u32> maxidx;                     // 0x24
};
GOWC_OFFSET(ComponentHash, head, 0x08);
GOWC_OFFSET(ComponentHash, buckets, 0x10);
GOWC_OFFSET(ComponentHash, mask, 0x20);
GOWC_SIZE(ComponentHash, 0x28);

inline u32 hash_bucket(const ComponentHash* h, const ComponentId* id) {
    u32 b = u32(h->mask) & u32(u64(id->hi));
    if (u32(h->maxidx) <= b) b = b - (u32(h->mask) >> 1) - 1;
    return b;
}
inline HashNode* hash_find(ComponentHash* h, const ComponentId* id) {
    u32 b = hash_bucket(h, id);
    bep<HashNode>* buckets = h->buckets.first.get();
    HashNode* end = buckets[b + 1].get();
    for (HashNode* n = buckets[b].get(); n != end; n = n->next.get()) {
        if (n->id < *id) continue;
        if (*id < n->id) return nullptr;
        return n == h->head.get() ? nullptr : n;
    }
    return nullptr;
}

struct ServerHost;
struct ServerHostVt {
    void* _00[6];
    u32 (*stamp)(ServerHost* self);   // 0x18
};
struct ServerHost {
    bep<const ServerHostVt> vt;
};

struct IdSlot {
    be<s32> id;                        // 0x00
    render::SharedPtr<void> ptr;       // 0x04
    be<s32> value;                     // 0x0c
};
GOWC_SIZE(IdSlot, 0x10);

struct ComponentServer;

struct GameObject;
struct GameObjectVt {
    void (*dtor)(GameObject* self);      // 0x00
    void (*destroy)(GameObject* self);   // 0x04
    void (*attach)(GameObject* self, ComponentServer* server, const ComponentId* owner, void* arg);   // 0x08
    void (*detach)(GameObject* self, ComponentServer* server);   // 0x0c
    const void* (*type_info)(GameObject* self);                  // 0x10
    void (*flush)(GameObject* self, void* arg);                  // 0x14
    void* (*to_xml)(GameObject* self, void* a, void* parent);    // 0x18
};
struct GameObject {
    bep<const GameObjectVt> vt;                    // 0x00
    be<u32> flags;                                 // 0x04
    be<s32> _08;                                   // 0x08
    u8 _0c[4];
    be<u64> _10;                                   // 0x10
    ps3std::vector<bep<GameObject>> children;      // 0x18
    ComponentId id;                                // 0x28
    bep<GameObject> parent;                        // 0x38
    u8 _3c[4];
    ComponentId owner;                             // 0x40
    render::SharedPtr<void> desc;                  // 0x50
    ps3std::vector<bep<component::Component>> components;   // 0x58
    ps3std::string name;                           // 0x68
};
GOWC_OFFSET(GameObject, children, 0x18);
GOWC_OFFSET(GameObject, id, 0x28);
GOWC_OFFSET(GameObject, parent, 0x38);
GOWC_OFFSET(GameObject, owner, 0x40);
GOWC_OFFSET(GameObject, desc, 0x50);
GOWC_OFFSET(GameObject, components, 0x58);
GOWC_OFFSET(GameObject, name, 0x68);
GOWC_SIZE(GameObject, 0x88);

struct U64Entry {
    be<u64> key;    // 0x00
    u8 value[8];    // 0x08
};
struct U64KeyOf {
    u64 operator()(const U64Entry& v) const { return u64(v.key); }
};
using U64Map = ps3std::Tree<U64Entry, U64KeyOf>;
static_assert(sizeof(U64Map::Node) == 0x28);

struct U64PtrEntry {
    be<u64> key;                   // 0x00
    render::SharedPtr<void> ptr;   // 0x08
};
struct U64PtrKeyOf {
    u64 operator()(const U64PtrEntry& v) const { return u64(v.key); }
};
using U64PtrMap = ps3std::Tree<U64PtrEntry, U64PtrKeyOf>;
static_assert(sizeof(U64PtrMap::Node) == 0x28);

struct ComponentServerVt {
    void (*dtor)(ComponentServer* self);       // 0x00
    void (*destroy)(ComponentServer* self);    // 0x04
    void (*delete_retired)(ComponentServer* self);   // 0x08
    void (*unregister)(ComponentServer* self);       // 0x0c
};

struct ComponentServer {
    bep<const ComponentServerVt> vt;           // 0x00
    U64Map map_04;                             // 0x04
    be<s32> _10;                               // 0x10
    u8 _14[4];
    be<u64> _18;                               // 0x18
    be<u32> _20, _24, _28;                     // 0x20
    bep<ServerHost> host;                      // 0x2c
    bep<GameObject> record;                    // 0x30
    component::KeyMapHost types;               // 0x34
    BindingMap bindings;                       // 0x44
    ComponentMap components;                   // 0x50
    ComponentHash instances;                    // 0x5c
    U64PtrMap map_84;                          // 0x84
    bep<component::Binder> binder;             // 0x90
    ps3std::vector<bep<GameObject>> retired;   // 0x94
};
GOWC_OFFSET(ComponentServer, _10, 0x10);
GOWC_OFFSET(ComponentServer, host, 0x2c);
GOWC_OFFSET(ComponentServer, types, 0x34);
GOWC_OFFSET(ComponentServer, bindings, 0x44);
GOWC_OFFSET(ComponentServer, components, 0x50);
GOWC_OFFSET(ComponentServer, instances, 0x5c);
GOWC_OFFSET(ComponentServer, map_84, 0x84);
GOWC_OFFSET(ComponentServer, binder, 0x90);
GOWC_OFFSET(ComponentServer, retired, 0x94);
GOWC_SIZE(ComponentServer, 0xa8);


struct TypeFactory;
struct TypeFactoryVt {
    void* _00[5];
    GameObject* (*create)(TypeFactory* self, render::SharedPtr<BindNode>* node);   // 0x14
};
struct TypeFactory {
    bep<const TypeFactoryVt> vt;
};

struct ComponentFilter {
    u8 _00[0x14];
    be<u32> active;   // 0x14
};

IdSlot* id_slot_find(ps3std::vector<IdSlot>* v, s32 id);
void server_post_type_change(ComponentServer* self, component::ComponentType* type, u32 arg);
component::Component* server_find_instance(ComponentServer* self, const ComponentId* id);
Binding* server_find_binding(ComponentServer* self, const ComponentId* id,
                                  const ComponentId* type);
void server_delete_retired(ComponentServer* self);
component::Component* server_find(ComponentServer* self, const ComponentId* id);
void server_register_type(ComponentServer* self, void* type_record);
u32 server_find_instance_08(ComponentServer* self, const ComponentId* id);
render::SharedPtr<void>* id_slot_get_ptr(render::SharedPtr<void>* out, ps3std::vector<IdSlot>* v,
                                         s32 id);
s32 id_slot_get_value(ps3std::vector<IdSlot>* v, s32 id);
bool server_refresh(ComponentServer* self, const ComponentId* id, u32 arg, u32 notify);
void id_slot_vector_destruct(ps3std::vector<IdSlot>* v);
component::Component* server_find_filtered(ComponentServer* self, const ComponentId* id,
                                           ComponentFilter* filter);
void id_slot_vector_construct(ps3std::vector<IdSlot>* v);
void server_construct(ComponentServer* self, ServerHost* host, GameObject* record);
void server_destruct(ComponentServer* self);
void server_delete(ComponentServer* self);
void server_unregister_type(ComponentServer* self, const ComponentId* type);
void server_unregister(ComponentServer* self);
void server_bind_items(ComponentServer* self, GameObject* unused, render::SharedPtr<BindNode>* node,
                       GameObject* owner);
void server_erase_binding(ComponentServer* self, const ComponentId* id, const ComponentId* type);
void server_unbind_node(ComponentServer* self, render::SharedPtr<BindNode>* node,
                        const ComponentId* type);
void server_unbind_nodes(ComponentServer* self, ps3std::vector<render::SharedPtr<BindNode>>* nodes,
                         const ComponentId* type);
GameObject* server_bind(ComponentServer* self, GameObject* parent, GameObject* owner,
                        render::SharedPtr<BindNode>* node, TypeFactory* factory, be<u32>* flags,
                        ps3std::vector<IdSlot>* out, ps3std::vector<bep<GameObject>>* created);
void server_bind_nodes(ComponentServer* self, GameObject* parent, GameObject* owner,
                       ps3std::vector<render::SharedPtr<BindNode>>* nodes, TypeFactory* factory,
                       be<u32>* flags, ps3std::vector<IdSlot>* out,
                       ps3std::vector<bep<GameObject>>* created);
u32 server_collect(ComponentServer* self, const ComponentId* id,
                   ps3std::vector<bep<component::Component>>* out);
void server_add(ComponentServer* self, const ComponentId* id, component::Component* c);
void server_remove(ComponentServer* self, const ComponentId* id);
extern const ComponentServerVt g_component_server_vt;

extern const GameObjectVt g_game_object_vt;
void game_object_construct(GameObject* self, const ComponentId* id);
void game_object_add_child(GameObject* self, GameObject* child);
void game_object_remove_child(GameObject* self, GameObject* child);
component::Component* game_object_find_component(GameObject* self, const ComponentId* type);
component::Component* game_object_find_component_deep(GameObject* self, void* unused, const ComponentId* type);
char* game_object_desc_name(GameObject* self);
void game_object_post_tag(GameObject* self, ComponentServer* server);

struct HashInsertResult {
    bep<HashNode> where;    // 0x00
    u8 inserted;            // 0x04
    u8 _05[3];
};
void type_map_erase_subtree(component::ServerKeyNode* n);
void u64_map_erase_subtree(U64Map* m, U64Map::Node* n);
void component_map_erase_subtree(ComponentMap* m, ComponentMap::Node* n);
void u64_ptr_map_erase_subtree(U64PtrMap* m, U64PtrMap::Node* n);
void binding_map_erase_subtree(BindingMap* m, BindingMap::Node* n);
void component_map_destruct(ComponentMap* m);
void binding_map_destruct(BindingMap* m);
void u64_map_destruct(U64Map* m);
void u64_ptr_map_destruct(U64PtrMap* m);
BindingMap::Node* binding_map_erase(BindingMap* m, BindingMap::Node* where);
ComponentMap::Node* component_map_erase(ComponentMap* m, ComponentMap::Node* where);
void object_vec_push_back(ps3std::vector<bep<GameObject>>* v, const bep<GameObject>* val);
void component_vec_push_back(ps3std::vector<bep<component::Component>>* v,
                             const bep<component::Component>* val);
void bucket_vec_insert_n(ps3std::vector<bep<HashNode>>* v, bep<HashNode>* where, u32 count,
                         const bep<HashNode>* val);
HashInsertResult* hash_insert(HashInsertResult* out, ComponentHash* h, const ComponentEntry* val);

bool id_is_instance(const ComponentId* id);
component::Component* id_find_instance(const ComponentId* id, ComponentServer* s);
component::Component* id_find_filtered(const ComponentId* id, ComponentServer* s, ComponentFilter* f);

}
