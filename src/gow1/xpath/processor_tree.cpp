#include "gow1/mem/heap.h"
#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

using gowc::xml::element_construct;
using gowc::xml::node_link_end_child;
using gowc::xml::to_element;

static void set_order(TiXmlNode* node, s32 order) {
    node->userData = reinterpret_cast<void*>(static_cast<std::uintptr_t>(u32(order)));
}

// @gow1 003080fc @gow2 00358fb4
void processor_stamp_subtree(XPathProcessor* , TiXmlNode* node, s32* counter) {
    set_order(node, *counter);
    ++*counter;
    for (TiXmlNode* child = node->firstChild; child; child = child->next) {
        processor_stamp_subtree(nullptr, child, counter);
    }
}

// @gow1 00308380 @gow2 00359238
void processor_stamp_document_order(XPathProcessor* self) {
    TiXmlNode* root = self->absolute_root;
    s32 counter = 2;
    set_order(root, 1);
    for (TiXmlNode* child = root->firstChild; child; child = child->next) {
        processor_stamp_subtree(self, child, &counter);
    }
}

// @gow1 003083fc @gow2 003592b4
void processor_tree_prepare(XPathProcessor* self) {
    TiXmlNode* root = self->root_node;
    if (!root) {
        self->absolute_root = nullptr;
        return;
    }
    *reinterpret_cast<bep<TiXmlNode>*>(reinterpret_cast<u8*>(self) + 0x84) = root->parent.get();
    *reinterpret_cast<bep<TiXmlNode>*>(reinterpret_cast<u8*>(self) + 0x88) = root->prev.get();
    *reinterpret_cast<bep<TiXmlNode>*>(reinterpret_cast<u8*>(self) + 0x8c) = root->next.get();
    root->parent = nullptr;
    root->prev = nullptr;
    root->next = nullptr;

    auto* wrap = static_cast<xml::TiXmlElement*>(mem::alloc(0x98));
    element_construct(wrap, "root");
    self->absolute_root = wrap;
    node_link_end_child(wrap, root);

    if (to_element(root)) self->context_node = to_element(root);

    processor_stamp_document_order(self);
}

// @gow1 003073e8 @gow2 003582a0
void processor_tree_restore(XPathProcessor* self) {
    TiXmlNode* wrap = self->absolute_root.get();
    if (!wrap) return;
    TiXmlNode* real = self->root_node.get();
    auto* base = reinterpret_cast<u8*>(self);
    real->prev = *reinterpret_cast<bep<TiXmlNode>*>(base + 0x88);
    real->parent = *reinterpret_cast<bep<TiXmlNode>*>(base + 0x84);
    real->next = *reinterpret_cast<bep<TiXmlNode>*>(base + 0x8c);
    wrap->lastChild = nullptr;
    wrap->firstChild = nullptr;
    xml::destroy(wrap);
}

// @gow1 00307390 @gow2 00358248
void processor_get_result_node(XPathProcessor* self, u32 i, bep<void>* node, u8* is_attrib) {
    *node = nullptr;
    *is_attrib = 0;
    if (s32(self->result.content_type) != kContentNodeSet) return;
    const NodeSet& ns = self->result.node_set;
    if (u32(ns.count) <= i) return;
    *is_attrib = ns.is_attrib.get()[i];
    *node = ns.nodes.get()[i].get();
}

// @gow1 00307474 @gow2 0035832c
void processor_set_context(XPathProcessor* self, TiXmlNode* node, u8 is_attrib) {
    processor_context_is_attrib(self) = is_attrib;
    self->context_node = node;
}

// @gow1 00307464 @gow2 0035831c
s32 processor_action_count(XPathProcessor* self) { return s32(self->actions.size); }

// @gow1 0030a878 @gow2 0035b730
void processor_op_not_equal(XPathProcessor* self, Expression** args) {
    processor_op_equal(self, args);
    u8 v = expression_stack_pop_bool(&self->stack);
    expression_stack_push_bool(&self->stack, u8(v ^ 1));
}

// @gow1 0030e380 @gow2 0035f238
void processor_skip_action_and_run(XPathProcessor* self) {
    self->actions.position = s32(self->actions.size) - 1;
    processor_execute_one(self,  0xe, false);
}

}
