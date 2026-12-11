#pragma once
#include "gowc/types.h"
#include "sdk/libc/ps3std/exception.h"
#include "sdk/libc/ps3std/tree.h"

namespace gowc::render::dinkum {

template <class Tr, class CopyFn>
typename Tr::Node* tree_copy(Tr* t, typename Tr::Node* root, typename Tr::Node* where, CopyFn copy) {
    using Node = typename Tr::Node;
    Node* h = t->head.get();
    Node* newroot = h;
    if (!root->isnil) {
        Node* n = ps3std::allocate<Node>(1);
        n->left = h;
        n->parent = where;
        n->right = h;
        ps3std::construct(&n->value, root->value);
        n->color = root->color;
        n->isnil = 0;
        if (newroot->isnil) newroot = n;
        n->left = copy(t, root->left.get(), n);
        n->right = copy(t, root->right.get(), n);
    }
    return newroot;
}

template <class Tr, class CopyFn>
void tree_copy_construct(Tr* d, const Tr* s, CopyFn copy) {
    d->construct();
    typename Tr::Node* h = d->head.get();
    h->parent = copy(d, s->head->parent.get(), h);
    d->size = u32(s->size);
    typename Tr::Node* root = h->parent.get();
    if (!root->isnil) {
        h->left = Tr::min(root);
        h->right = Tr::max(root);
    } else {
        h->left = h;
        h->right = h;
    }
}

template <class Tr, class K, class V, class InsertFn>
typename Tr::Node* tree_insert_unique(Tr* t, const K& k, const V* v, InsertFn insert_at) {
    using Node = typename Tr::Node;
    Node* h = t->head.get();
    Node* where = h;
    bool addleft = true;
    for (Node* n = h->parent.get(); !n->isnil;) {
        where = n;
        addleft = k < Tr::key(n);
        n = addleft ? n->left.get() : n->right.get();
    }
    Node* prev = where;
    if (addleft) {
        if (where == h->left.get()) return insert_at(t, true, where, v);
        prev = t->prev_node(where);
    }
    if (Tr::key(prev) < k) return insert_at(t, addleft, where, v);
    return prev;
}

template <class Tr, class K, class V, class Less, class InsertFn>
typename Tr::Node* tree_insert_unique_less(Tr* t, const K& k, const V* v, Less less, InsertFn insert_at) {
    using Node = typename Tr::Node;
    Node* h = t->head.get();
    Node* where = h;
    bool addleft = true;
    for (Node* n = h->parent.get(); !n->isnil;) {
        where = n;
        addleft = less(k, Tr::key(n));
        n = addleft ? n->left.get() : n->right.get();
    }
    Node* prev = where;
    if (addleft) {
        if (where == h->left.get()) return insert_at(t, true, where, v);
        prev = t->prev_node(where);
    }
    if (less(Tr::key(prev), k)) return insert_at(t, addleft, where, v);
    return prev;
}

template <class Tr>
typename Tr::Node* tree_erase_checked(Tr* t, typename Tr::Node* where) {
    if (where->isnil) ps3std::throw_out_of_range("invalid map/set<T> iterator");
    return t->erase(where);
}

template <class Tr, class EraseSubtreeFn>
typename Tr::Node* tree_erase_range(Tr* t, typename Tr::Node* first, typename Tr::Node* last,
                                    EraseSubtreeFn erase_subtree) {
    using Node = typename Tr::Node;
    Node* h = t->head.get();
    if (first == h->left.get() && last == h) {
        erase_subtree(t, h->parent.get());
        t->size = 0;
        h = t->head.get();
        h->parent = h;
        h->left = h;
        h->right = h;
        return h->left.get();
    }
    while (first != last) first = tree_erase_checked(t, first);
    return first;
}

}
