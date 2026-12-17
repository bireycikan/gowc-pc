#pragma once
#include "gowc/types.h"
#include "gow1/component/component.h"
#include "gow1/render/shared_count.h"

namespace gowc::core {
struct Reader;
}

namespace gowc::component {

template <class T>
struct CountedPtr {
    bep<T> px;                        // 0x00
    bep<render::SharedCount> pn;      // 0x04

    CountedPtr() = default;
    CountedPtr(const CountedPtr& o) : px(o.px), pn(o.pn) {
        if (render::SharedCount* c = pn.get()) render::shared_add_ref(c);
    }
    CountedPtr& operator=(const CountedPtr& o) {
        px = o.px.get();
        render::SharedCount* old = pn.get();
        if (old != o.pn.get()) {
            if (render::SharedCount* c = o.pn.get()) render::shared_add_ref(c);
            if (old) render::shared_release(old);
            pn = o.pn.get();
        }
        return *this;
    }
    ~CountedPtr() {
        if (render::SharedCount* c = pn.get()) render::shared_release(c);
    }
};
static_assert(sizeof(CountedPtr<int>) == 8);

struct TypeSource;
struct TypeSourceVt {
    void (*dtor)(TypeSource* self);                          // 0x00
    void (*destroy)(TypeSource* self);                       // 0x04
    u32 (*make_type)(TypeSource* self, core::Reader* r);     // 0x08
    u32 (*make_tag)(TypeSource* self, core::Reader* r);      // 0x0c
};
struct TypeSource {
    bep<const TypeSourceVt> vt;
};

struct TypeNode;
struct TypeNodeVt {
    void (*dtor)(TypeNode* self);       // 0x00
    void (*destroy)(TypeNode* self);    // 0x04
};

struct TypeNode {
    bep<const TypeNodeVt> vt;                            // 0x00
    ps3std::string name;                                 // 0x04
    be<u64> id[2];                                       // 0x20
    be<u32> kind;                                        // 0x30
    ps3std::vector<CountedPtr<ComponentType>> types;     // 0x34
    ps3std::vector<CountedPtr<TypeNode>> children;       // 0x44
    u8 _54[4];
};
GOWC_OFFSET(TypeNode, name, 0x04);
GOWC_OFFSET(TypeNode, id, 0x20);
GOWC_OFFSET(TypeNode, kind, 0x30);
GOWC_OFFSET(TypeNode, types, 0x34);
GOWC_OFFSET(TypeNode, children, 0x44);
GOWC_SIZE(TypeNode, 0x58);

extern const TypeNodeVt g_type_node_vt;   // 0x4d8608

void type_node_construct(TypeNode* self, const be<u64>* id, const ps3std::string* name, u32 kind,
                         const ps3std::vector<CountedPtr<ComponentType>>* types);
void type_node_destruct(TypeNode* self);   // 0x26dddc
void type_node_destroy(TypeNode* self);    // 0x26e0a8

TypeNode* type_node_read(core::Reader* r, TypeSource* src);                              // 0x26eb70
ps3std::vector<CountedPtr<TypeNode>>* type_nodes_read(ps3std::vector<CountedPtr<TypeNode>>* out,
                                                      core::Reader* r, TypeSource* src);  // 0x26fcf0
void type_tables_read(ComponentType* t, core::Reader* r, TypeSource* src);               // 0x26b220
PropEntry* prop_entry_read(PropEntry* out, core::Reader* r, TypeSource* src);            // 0x26ce64
s32 type_read_chunk(ComponentType* t, void* args, void* body);                           // 0x26acf0

void prop_vec_insert_n(ps3std::vector<PropEntry>* v, PropEntry* where, u32 n, const PropEntry* val);   // 0x3ffc28
bep<CountedPtr<TypeNode>>* node_vec_insert(bep<CountedPtr<TypeNode>>* out, ps3std::vector<CountedPtr<TypeNode>>* v,
                                           CountedPtr<TypeNode>* where, const CountedPtr<TypeNode>* val);   // 0x401878
bep<CountedPtr<ComponentType>>* type_vec_insert(bep<CountedPtr<ComponentType>>* out,
                                                ps3std::vector<CountedPtr<ComponentType>>* v,
                                                CountedPtr<ComponentType>* where,
                                                const CountedPtr<ComponentType>* val);                    // 0x402520

}
