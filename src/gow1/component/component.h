#pragma once
#include "gowc/types.h"
#include "gow1/render/shared_count.h"
#include "sdk/libc/ps3std/string.h"
#include "sdk/libc/ps3std/vector.h"

namespace gowc::xml {
struct TiXmlElement;
struct TiXmlNode;
}

namespace gowc::component {

struct Component;
struct ComponentType;

struct BinderTag;

struct PropEntry {
    be<u32> id;                          // 0x00
    u8 _04[4];
    be<u64> key0;                        // 0x08
    be<u64> key1;                        // 0x10
    u8 origin[0x10];                     // 0x18
    be<f32> delay;                       // 0x28
    be<s32> flag;                        // 0x2c
    ps3std::string condition;            // 0x30
    ps3std::string condition_b;          // 0x4c
    render::SharedPtr<BinderTag> tag;    // 0x68

    PropEntry(const PropEntry& o);             // 0x3ff378
    PropEntry& operator=(const PropEntry& o);
    ~PropEntry();                              // 0x26c1e8
};
GOWC_OFFSET(PropEntry, key0, 0x08);
GOWC_OFFSET(PropEntry, origin, 0x18);
GOWC_OFFSET(PropEntry, delay, 0x28);
GOWC_OFFSET(PropEntry, condition, 0x30);
GOWC_OFFSET(PropEntry, condition_b, 0x4c);
GOWC_OFFSET(PropEntry, tag, 0x68);
GOWC_SIZE(PropEntry, 0x70);

void prop_entry_construct(PropEntry* self, u32 id, const be<u64>* key, const render::SharedPtr<BinderTag>* msg,
                          f64 delay, s32 flag, const ps3std::string* condition,
                          const ps3std::string* condition_b);
void prop_entry_destruct(PropEntry* self);
ps3std::vector<PropEntry>* prop_vec_assign(ps3std::vector<PropEntry>* d, const ps3std::vector<PropEntry>* s);

struct TypeChangeMessage {
    be<u32> arg;     // 0x00
    be<u32> stamp;   // 0x04
    be<u32> one;     // 0x08
};

struct ComponentTypeVt {
    void (*dtor)(ComponentType* self);                 // 0x00
    void (*destroy)(ComponentType* self);              // 0x04
    void (*on_change)(ComponentType* self, const TypeChangeMessage* msg, void* body);   // 0x08
    void (*after_change)(ComponentType* self);         // 0x0c
    s32 (*sub_kind)(ComponentType* self);              // 0x10
    s32 (*kind)(ComponentType* self);                  // 0x14
    void* (*slot_18)(ComponentType* self);             // 0x18
    const char* (*group_name)(ComponentType* self);    // 0x1c
    const char* (*type_name)(ComponentType* self);     // 0x20
};

struct ComponentType {
    bep<const ComponentTypeVt> vt;             // 0x00
    u8 _04[4];
    char name_bytes[1];                        // 0x08
};

inline ps3std::vector<PropEntry>* type_groups(ComponentType* t) {
    return reinterpret_cast<ps3std::vector<PropEntry>*>(reinterpret_cast<u8*>(t) + 0x18);
}
inline ps3std::vector<PropEntry>* type_props(ComponentType* t) {
    return reinterpret_cast<ps3std::vector<PropEntry>*>(reinterpret_cast<u8*>(t) + 0x28);
}
inline be<u32>* type_buffer_size(ComponentType* t) {
    return reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(t) + 0x38);
}

struct ComponentVt {
    void (*dtor)(Component* self);                                                        // 0x00
    void (*destroy)(Component* self);                                                     // 0x04
    void (*attach)(Component* self, void* server, void* owner, const u64* id, u32 arg);  // 0x08
    void (*slot_0c)(Component* self, void* server);                                       // 0x0c
    void (*detach)(Component* self, void* server);                                        // 0x10
    void (*slot_14)(Component* self, void* arg);                                          // 0x14
    void (*slot_18)(Component* self);                                                     // 0x18
    void (*slot_1c)(Component* self);                                                     // 0x1c
    u32 (*slot_20)(Component* self, void* pred_arg);                                      // 0x20
    void (*rebind)(Component* self);                                                      // 0x24
    xml::TiXmlElement* (*to_xml)(Component* self, void* unused, xml::TiXmlNode* parent); // 0x28
    const char* (*group_name)(Component* self);                                           // 0x2c
    const char* (*type_name)(Component* self);                                            // 0x30
};

void component_attach(Component* self, void* server, void* owner, const u64* id, u32 arg);
void component_slot_0c(Component* self, void* server);
void component_detach(Component* self, void* server);
void component_slot_14(Component* self, void* arg);
void component_slot_18(Component* self);
void component_slot_1c(Component* self);
u32 component_slot_20(Component* self, void* pred_arg);
const char* component_group_name(Component* self);
const char* component_type_name(Component* self);

struct Component {
    bep<const ComponentVt> vt;                     // 0x00
    bep<void> buffer;                              // 0x04
    be<u32> _08;                                   // 0x08
    u8 _0c[4];
    be<u64> _10;                                   // 0x10
    be<u64> _18;                                   // 0x18
    render::SharedPtr<ComponentType> type;         // 0x20
    render::SharedPtr<ComponentType> type_src;     // 0x28
    ps3std::vector<PropEntry> groups_local;        // 0x30
    ps3std::vector<PropEntry> props_local;         // 0x40
};
GOWC_OFFSET(Component, buffer, 0x04);
GOWC_OFFSET(Component, type, 0x20);
GOWC_OFFSET(Component, type_src, 0x28);
GOWC_OFFSET(Component, groups_local, 0x30);
GOWC_OFFSET(Component, props_local, 0x40);
GOWC_SIZE(Component, 0x50);

extern const ComponentVt g_component_vt;

inline bool prop_vector_active(const ps3std::vector<PropEntry>* v) {
    auto* first = v->first.get();
    if (!first) return false;
    return u32(addr_of(v->last.get())) - u32(addr_of(first)) > 0x6f;
}

struct BindState {
    bep<void> value_ptr;                 // 0x00
    bep<void> buffer;                    // 0x04
    be<f64> v0;                          // 0x08
    be<f32> v0f;                         // 0x10
    u8 _14[4];
    be<f64> v1;                          // 0x18
    be<f32> v1f;                         // 0x20
    u8 _24[4];
    be<f64> v1_copy;                     // 0x28
    be<f32> v1f_b;                       // 0x30
    bep<void> src_c;                     // 0x34
    bep<void> src_b;                     // 0x38
    render::SharedPtr<u8> buf_owner;     // 0x3c / 0x40
    u8 _44[4];
};
GOWC_OFFSET(BindState, v0, 0x08);
GOWC_OFFSET(BindState, src_b, 0x38);
GOWC_OFFSET(BindState, buf_owner, 0x3c);
GOWC_SIZE(BindState, 0x48);

ps3std::vector<PropEntry>* component_props(Component* c);
ps3std::vector<PropEntry>* component_groups(Component* c);

void component_construct(Component* self, const render::SharedPtr<ComponentType>* type);
void component_construct_empty_props(Component* self, const render::SharedPtr<ComponentType>* type);
void component_destruct(Component* self);
void component_destroy(Component* self);
void component_pull_type_tables(Component* self);
void component_bind_prop_keys(Component* self, void* a, void* b, void* c, u32* filter_id);
void component_ensure_buffer(Component* self);
bool component_types_differ(Component* self);
char* component_type_name_field(Component* self);
xml::TiXmlElement* component_to_xml(Component* self, void* unused, xml::TiXmlNode* parent);
void component_rebind(Component* self);

BindState* bind_state_from_pair(BindState* out, Component* c, void* timed);
BindState* bind_state_from_pair_zero(BindState* out, Component* c, void* timed);
BindState* bind_state_from_pair_alloc(BindState* out, Component* c, void* timed,
                                      u32* size_slot);
void* component_owner_field20(void* holder);
void component_post_prop_message(Component* self, void* server_obj, u32 msg_payload, void* key,
                                 void* ctx_a, f64 delay, s32 flag, void* extra_a, u32 extra_b,
                                 void* ctx_b);

}
