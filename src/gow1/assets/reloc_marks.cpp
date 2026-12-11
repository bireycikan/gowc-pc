#include "gow1/core/stream.h"

#include "sdk/libc/ps3std/tree.h"

namespace gowc::assets {

using core::RelocMark;
using core::RelocMarkMap;
using core::RelocMarkLess;
namespace game = gowc::game;
using MarkNode = RelocMarkMap::Node;

// @gow1 003faef0 @gow2 003dbfd8
void reloc_marks_erase_subtree(RelocMarkMap* m, MarkNode* n) { m->erase_subtree(n); }

// @gow1 003fb4e0 @gow2 003dc5c8
void reloc_marks_destruct(RelocMarkMap* m) {
    MarkNode* h = m->head.get();
    reloc_marks_erase_subtree(m, h->parent.get());
    m->size = 0;
    h->parent = h;
    h->left = h;
    h->right = h;
    ps3std::deallocate(m->head.get());
    m->size = 0;
    m->head = nullptr;
}

// @gow1 003fb640 @gow2 003dc728
void reloc_marks_insert_at(MarkNode** out, RelocMarkMap* m, bool addleft, MarkNode* where, const RelocMark* v) {
    *out = m->insert_at(addleft, where, *v);
}

static MarkNode* reloc_marks_insert_hint(RelocMarkMap* m, MarkNode* where, const RelocMark* v) {
    MarkNode* out;
    MarkNode* h = m->head.get();
    const RelocMarkLess less{};
    const game::StdString* k = &v->first;
    if (u32(m->size) == 0) {
        reloc_marks_insert_at(&out, m, true, h, v);
        return out;
    }
    if (where == h->left.get()) {
        if (less(k, &where->value.first)) {
            reloc_marks_insert_at(&out, m, true, where, v);
            return out;
        }
    } else if (where == h) {
        MarkNode* last = h->right.get();
        if (less(&last->value.first, k)) {
            reloc_marks_insert_at(&out, m, false, last, v);
            return out;
        }
    } else {
        MarkNode* prev = m->prev_node(where);
        if (less(&prev->value.first, k) && less(k, &where->value.first)) {
            if (prev->right->isnil) reloc_marks_insert_at(&out, m, false, prev, v);
            else reloc_marks_insert_at(&out, m, true, where, v);
            return out;
        }
    }
    MarkNode* at = h;
    bool addleft = true;
    for (MarkNode* n = h->parent.get(); !n->isnil;) {
        at = n;
        addleft = less(k, &n->value.first);
        n = addleft ? n->left.get() : n->right.get();
    }
    MarkNode* prev = at;
    if (addleft) {
        if (at == h->left.get()) {
            reloc_marks_insert_at(&out, m, true, at, v);
            return out;
        }
        prev = m->prev_node(at);
    }
    if (less(&prev->value.first, k)) {
        reloc_marks_insert_at(&out, m, addleft, at, v);
        return out;
    }
    return prev;
}

// @gow1 003fc130 @gow2 003dd218
be<s32>* reloc_marks_index(RelocMarkMap* m, const game::StdString* key) {
    MarkNode* where = m->lower_bound(key);
    if (where == m->head.get() || RelocMarkLess{}(key, &where->value.first)) {
        alignas(4) u8 raw[sizeof(RelocMark)];
        auto* v = reinterpret_cast<RelocMark*>(raw);
        game::copy_construct(&v->first, key);
        v->second = 0;
        where = reloc_marks_insert_hint(m, where, v);
        game::destruct(&v->first);
    }
    return &where->value.second;
}

}
