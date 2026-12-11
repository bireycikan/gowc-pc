#pragma once
#include "gow1/xml/tinyxml.h"
#include "gowc/types.h"

namespace gowc::xpath {

using gowc::xml::ActionStore;
using gowc::xml::StdString;
using gowc::xml::TiXmlAttribute;
using gowc::xml::TiXmlElement;
using gowc::xml::TiXmlNode;

enum ContentType : s32 {
    kContentBool = 0,
    kContentString = 1,
    kContentInt = 2,
    kContentDouble = 3,
    kContentNodeSet = 4,
    kContentEmpty = 5,
};

struct NodeSet {
    be<u32> count;                         // 0x00
    bep<bep<void>> nodes;                  // 0x04
    bep<u8> is_attrib;                     // 0x08
};
GOWC_SIZE(NodeSet, 0x0c);

struct Expression {
    StdString string_value;                // 0x00
    u8 bool_value;                         // 0x1c
    u8 _pad_1d[3];
    be<s32> int_value;                     // 0x20
    be<f64> double_value;                  // 0x28
    NodeSet node_set;                      // 0x30
    be<s32> content_type;                  // 0x3c
    bep<Expression> next;                  // 0x40
    u8 _pad_44[4];
};
GOWC_SIZE(Expression, 0x48);

struct ExpressionStack {
    bep<Expression> top;                   // 0x00
    be<s32> count;                         // 0x04
};
GOWC_SIZE(ExpressionStack, 0x08);

struct XPathStream {
    bep<const void> vt;                    // 0x00
    be<u32> xpath_len;                     // 0x04
    bep<char> xpath_buf;                   // 0x08
    bep<char> xpath_cur;                   // 0x0c
    bep<char> xpath_end;                   // 0x10
    u8 xpath_ok;                           // 0x14
    u8 _pad_15[3];
    bep<void> token_tree;                  // 0x18
    u8 _pad_1c[4];
};
GOWC_SIZE(XPathStream, 0x20);

struct XPathProcessor {
    XPathStream stream;                    // 0x00
    ExpressionStack stack;                 // 0x20
    ActionStore actions;                   // 0x28
    bep<TiXmlNode> absolute_root;          // 0x38
    bep<TiXmlNode> context_node;           // 0x3c
    Expression result;                     // 0x40..0x87
    u8 _pad_88[8];
    bep<TiXmlNode> root_node;              // 0x90
};
GOWC_OFFSET(XPathProcessor, stack, 0x20);
GOWC_OFFSET(XPathProcessor, actions, 0x28);
GOWC_OFFSET(XPathProcessor, absolute_root, 0x38);
GOWC_OFFSET(XPathProcessor, context_node, 0x3c);
GOWC_OFFSET(XPathProcessor, result, 0x40);
GOWC_OFFSET(XPathProcessor, root_node, 0x90);

inline u8& processor_context_is_attrib(XPathProcessor* self) {
    return *reinterpret_cast<u8*>(&self->result.next);
}

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Expression, bool_value, 0x1c);
GOWC_OFFSET(Expression, int_value, 0x20);
GOWC_OFFSET(Expression, double_value, 0x28);
GOWC_OFFSET(Expression, node_set, 0x30);
GOWC_OFFSET(Expression, content_type, 0x3c);
GOWC_OFFSET(Expression, next, 0x40);
GOWC_OFFSET(NodeSet, nodes, 0x04);
GOWC_OFFSET(NodeSet, is_attrib, 0x08);
#pragma clang diagnostic pop

void expression_stack_construct(ExpressionStack* self);
Expression* expression_stack_at(ExpressionStack* self, u32 index);
Expression* expression_stack_top(ExpressionStack* self);
s32 expression_stack_top_as_int(ExpressionStack* self);
void expression_stack_pop(ExpressionStack* self);
void expression_stack_pop_n(ExpressionStack* self, s32 n);
void expression_stack_clear(ExpressionStack* self);
NodeSet* expression_stack_pop_node_set(NodeSet* out, ExpressionStack* self);
u8 expression_stack_pop_bool(ExpressionStack* self);
s32 expression_stack_pop_int(ExpressionStack* self);
void expression_stack_push(ExpressionStack* self, Expression* src);
void expression_stack_push_double(ExpressionStack* self, f64 value);
void expression_stack_push_int(ExpressionStack* self, s32 value, const char* name);
void expression_stack_push_bool(ExpressionStack* self, u8 value);
void expression_stack_push_string(ExpressionStack* self, const StdString* value);

void node_set_dump(NodeSet* self);
void node_set_sort_by_document_order(NodeSet* self);
void node_set_add(NodeSet* self, void* node_or_attrib, u8 is_attrib);
NodeSet* node_set_copy(NodeSet* dst, const NodeSet* src);
void node_set_add_children(NodeSet* self, TiXmlNode* parent, const char* name);
void node_set_add_descendants(NodeSet* self, TiXmlNode* parent, const char* name);
s32 node_set_compare(const void* a, const void* b);
void node_set_add_recursive(NodeSet* self, TiXmlNode* node, const char* name);
void node_set_add_recursive_all(NodeSet* self, TiXmlNode* node);
void node_set_add_if_name_or_star(NodeSet* self, TiXmlNode* node, StdString* name);
StdString* node_set_to_string(StdString* out, const NodeSet* self);
void node_set_add_following(NodeSet* self, TiXmlNode* node, const StdString* name);
void node_set_add_child_elements(NodeSet* self, TiXmlNode* node);

void processor_op_mul_div_mod(XPathProcessor* self, Expression** args, s32 op);
void processor_op_subtract(XPathProcessor* self, Expression** args);
void processor_op_add(XPathProcessor* self, Expression** args);
void processor_fn_count(XPathProcessor* self, Expression** unused, Expression** args);
void processor_op_relational(XPathProcessor* self, Expression** args, u32 op);
void processor_fn_true(XPathProcessor* self);
void processor_fn_false(XPathProcessor* self);
void processor_op_and(XPathProcessor* self, Expression** args);
void processor_op_or(XPathProcessor* self, Expression** args);
void processor_op_not(XPathProcessor* self, Expression** unused, Expression** args);
void processor_fn_position(XPathProcessor* self);
void processor_fn_last(XPathProcessor* self);
void processor_fn_floor(XPathProcessor* self, Expression** unused, Expression** args);
void processor_fn_ceiling(XPathProcessor* self, Expression** unused, Expression** args);
void processor_pop_action(XPathProcessor* self, s32* action, s32* a1, s32* a2, StdString* lit);
void processor_v_action(XPathProcessor* self, s32 action, s32 a1, s32 a2, const char* literal);
void processor_tree_restore(XPathProcessor* self);
void* processor_result_attrib_at(XPathProcessor* self, u32 index);
void* processor_result_node_at(XPathProcessor* self, u32 index);

s32 context_last(TiXmlNode* node);
s32 context_position(TiXmlNode* node, u8 is_attrib);
s32 lex_test_id(const char* text, u32 len, s32 next_lex);
StdString* string_from_double(StdString* out, f64 value);
StdString* string_from_int(StdString* out, s32 value);
u8 node_set_contains(const NodeSet* self, void* node);
void processor_equal_nodeset(XPathProcessor* self, Expression* ns_expr, Expression* other);
void processor_construct(XPathProcessor* self, TiXmlNode* root, const char* xpath);
void stream_construct(XPathStream* self, const char* xpath);

enum XPathConstruct : s32 {
    kXcUnknown = 0,
    kXcLocationPath = 1,
    kXcAbsoluteLocationPath = 2,
    kXcRelativeLocationPath = 3,
    kXcStep = 4,
    kXcAxisSpecifier = 5,
    kXcAxisName = 6,
    kXcNodeTest = 7,
    kXcPredicate = 8,
    kXcPredicateExpr = 9,
    kXcExpr = 14,
    kXcPrimaryExpr = 15,
    kXcFunctionCall = 16,
    kXcArgument = 17,
    kXcUnionExpr = 18,
    kXcPathExpr = 19,
    kXcFilterExpr = 20,
    kXcOrExpr = 21,
    kXcAndExpr = 22,
    kXcEqualityExpr = 23,
    kXcRelationalExpr = 24,
    kXcAdditiveExpr = 25,
    kXcMultiplicativeExpr = 26,
    kXcUnaryExpr = 27,
    kXcNameTest = 37,
    kXcXmlQName = 206,
    kXcXmlPrefix = 207,
    kXcXmlLocalPart = 208,
};

void processor_op_equal(XPathProcessor* self, Expression** args);
void processor_op_not_equal(XPathProcessor* self, Expression** args);
void processor_op_unary_minus(XPathProcessor* self);
u8 processor_eval_predicate(XPathProcessor* self, TiXmlNode* node, u8 is_attrib);
void processor_execute_one(XPathProcessor* self, s32 expected_rule, bool skip_only);
void processor_execute_absolute(XPathProcessor* self, s32 end_pos, s32 do_it, u8 abbrev);
void processor_execute_step(XPathProcessor* self, s32* relative_action, u8 skip_only);
void processor_execute_function(XPathProcessor* self, StdString* name, u32 nargs,
                                Expression** args);
Expression* processor_evaluate(Expression* out, XPathProcessor* self);
f64 processor_compute_double(XPathProcessor* self);
s32 processor_compute_int(XPathProcessor* self);
StdString* processor_compute_string(StdString* out, XPathProcessor* self);
NodeSet* processor_compute_node_set(NodeSet* out, XPathProcessor* self);
u32 processor_compute_node_set_size(XPathProcessor* self);
void processor_stamp_subtree(XPathProcessor* self, TiXmlNode* node, s32* counter);
void processor_stamp_document_order(XPathProcessor* self);
void processor_tree_prepare(XPathProcessor* self);

xml::StdString* expression_stack_pop_string(xml::StdString* out, ExpressionStack* self);
void expression_stack_push_node_set(ExpressionStack* self, const NodeSet* src);

struct TokenSyntaxDecoder;
bool token_recognize(TokenSyntaxDecoder* decoder, s32 rule, bool o_final);
void stream_syntax_decode(void* decoder);
void stream_tokenize_expression(void* decoder);
bool lex_is_axis_name(s32 lex);
s32 lex_class_from_byte(u32 ch);
const char* lex_string_from_id(u32 lex);

xml::StdString* expression_to_string(xml::StdString* out, Expression* e);
f64 expression_to_double(Expression* e);
s32 expression_to_int(Expression* e);
u8 expression_to_bool(Expression* e);

}

namespace gowc::ps3std {
void node_set_add_if_named(xpath::NodeSet* ns, xml::TiXmlNode* node, xml::StdString* name);
void expression_copy(xpath::Expression* dst, xpath::Expression* src);
void expression_destruct(xpath::Expression* e);
f64 ceil_d(f64 x);
f64 floor_d(f64 x);
void qsort_wrap(void* base, u32 n, u32 width, int (*cmp)(const void*, const void*));
}
