#include "gow1/assets/component_server.h"

#include "gow1/render/dinkum_tree.h"
#include "gow1/render/dinkum_vector.h"

namespace gowc::assets {

using component::ServerKeyNode;

namespace {
[[noreturn]] void vector_xlen() { ps3std::throw_length_error("vector<T> too long"); }
}

// @gow1 00430548 @gow2 00479178
void type_map_erase_subtree(ServerKeyNode* n) {
    while (!n->isnil) {
        type_map_erase_subtree(n->right.get());
        ServerKeyNode* l = n->left.get();
        ps3std::deallocate(n);
        n = l;
    }
}

// @gow1 00430818 @gow2 00479448
void u64_map_erase_subtree(U64Map* m, U64Map::Node* n) { m->erase_subtree(n); }

// @gow1 00430af8 @gow2 00479728
void component_map_erase_subtree(ComponentMap* m, ComponentMap::Node* n) { m->erase_subtree(n); }

// @gow1 00430dd0 @gow2 00479a00
void u64_ptr_map_erase_subtree(U64PtrMap* m, U64PtrMap::Node* n) {
    while (!n->isnil) {
        u64_ptr_map_erase_subtree(m, n->right.get());
        U64PtrMap::Node* l = n->left.get();
        if (render::SharedCount* pn = n->value.ptr.pn.get()) render::weak_release(pn);
        ps3std::deallocate(n);
        n = l;
    }
}

// @gow1 00434078 @gow2 0047cca8
void binding_map_erase_subtree(BindingMap* m, BindingMap::Node* n) { m->erase_subtree(n); }

template <class Tr, class EraseFn>
static void map_destruct(Tr* m, EraseFn erase_subtree) {
    typename Tr::Node* h = m->head.get();
    erase_subtree(m, h->parent.get());
    m->size = 0;
    h = m->head.get();
    h->parent = h;
    h->left = h;
    h->right = h;
    ps3std::deallocate(m->head.get());
    m->size = 0;
    m->head = nullptr;
}

// @gow1 004328c8 @gow2 0047b4f8
void component_map_destruct(ComponentMap* m) { map_destruct(m, component_map_erase_subtree); }

// @gow1 00434f40 @gow2 0047db70
void binding_map_destruct(BindingMap* m) { map_destruct(m, binding_map_erase_subtree); }

void u64_map_destruct(U64Map* m) { map_destruct(m, u64_map_erase_subtree); }
void u64_ptr_map_destruct(U64PtrMap* m) { map_destruct(m, u64_ptr_map_erase_subtree); }

// @gow1 00431750 @gow2 0047a380
BindingMap::Node* binding_map_erase(BindingMap* m, BindingMap::Node* where) {
    return render::dinkum::tree_erase_checked(m, where);
}

// @gow1 004320c0 @gow2 0047acf0
ComponentMap::Node* component_map_erase(ComponentMap* m, ComponentMap::Node* where) {
    return render::dinkum::tree_erase_checked(m, where);
}

// @gow1 00432990 @gow2 0047b5c0
void object_vec_push_back(ps3std::vector<bep<GameObject>>* v, const bep<GameObject>* val) {
    v->push_back(*val);
}

// @gow1 00432c9c @gow2 0047b8cc @gow1 00432fa8 @gow2 0047bbd8
void component_vec_push_back(ps3std::vector<bep<component::Component>>* v, const bep<component::Component>* val) {
    v->push_back(*val);
}

// @gow1 004332b8 @gow2 0047bee8
void bucket_vec_insert_n(ps3std::vector<bep<HashNode>>* v, bep<HashNode>* where, u32 count,
                         const bep<HashNode>* val) {
    render::dinkum::insert_n(v, where, count, *val, vector_xlen);
}

namespace {

void bucket_vec_resize(ps3std::vector<bep<HashNode>>* v, u32 n, bep<HashNode> val) {
    if (v->size() < n) {
        bucket_vec_insert_n(v, v->last.get(), n - v->size(), &val);
    } else if (v->first && n < v->size()) {
        bep<HashNode>* nl = v->first.get() + n;
        if (nl != v->last.get()) v->last = nl;
    }
}

void list_move_to_end(HashNode* head, HashNode* node) {
    HashNode* prev = node->prev.get();
    HashNode* next = node->next.get();
    HashNode* tail = head->prev.get();
    head->prev = node;
    prev->next = next;
    next->prev = prev;
    node->next = head;
    node->prev = tail;
    tail->next = node;
}

}

// @gow1 00433748 @gow2 0047c378
HashInsertResult* hash_insert(HashInsertResult* out, ComponentHash* h, const ComponentEntry* val) {
    ps3std::vector<bep<HashNode>>& vec = h->buckets;
    u32 maxidx = h->maxidx;
    if (maxidx <= u32(h->count) >> 2) {
        const u32 vsize_1 = vec.size() - 1;
        if (vsize_1 <= maxidx) {
            h->mask = ((vec.size() - 1) << 1) - 1;
            bucket_vec_resize(&vec, u32(h->mask) + 2, h->head.get());
        } else if (u32(h->mask) < maxidx) {
            h->mask = (u32(h->mask) << 1) + 1;
        }

        HashNode* end = h->head.get();
        const u32 mask = h->mask;
        const u32 bucket = maxidx - (mask >> 1) - 1;
        bep<HashNode>* b = vec.first.get();
        for (HashNode* p = b[bucket].get(); p != b[bucket + 1].get();) {
            if ((u32(u64(p->id.hi)) & mask) == bucket) {
                p = p->next.get();
                continue;
            }
            HashNode* pnext = p->next.get();
            if (pnext != end) {
                for (u32 idx = bucket; p == b[idx].get(); --idx) {
                    b[idx] = pnext;
                    if (idx == 0) break;
                }
                list_move_to_end(end, p);
                p = end->prev.get();
                b[maxidx + 1] = end;
            }
            for (u32 idx = maxidx; bucket < idx; --idx) {
                if (b[idx].get() != end) break;
                b[idx] = p;
            }
            if (pnext == end) break;
            p = pnext;
        }
        h->maxidx = maxidx + 1;
    }

    const ComponentId& key = val->id;
    u32 bucket = hash_bucket(h, &key);
    bep<HashNode>* b = h->buckets.first.get();
    HashNode* p = b[bucket + 1].get();
    while (p != b[bucket].get()) {
        p = p->prev.get();
        if (key < p->id) continue;
        if (p->id < key) {
            p = p->next.get();
            break;
        }
        out->where = p;
        out->inserted = 0;
        return out;
    }

    HashNode* n = ps3std::allocate<HashNode>(1);
    n->prev = p->prev;
    n->next = p;
    n->id = val->id;
    n->comp = val->comp;
    if (u32(h->count) == 0xaaaaaaau) ps3std::throw_length_error("list<T> too long");
    p->prev = n;
    h->count = u32(h->count) + 1;
    n->prev->next = n;
    for (; p == b[bucket].get(); --bucket) {
        b[bucket] = n;
        if (bucket == 0) break;
    }
    out->where = n;
    out->inserted = 1;
    return out;
}

}
