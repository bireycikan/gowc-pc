#include <cstring>

#include "gow1/mem/heap.h"
#include "gow1/xpath/xpath.h"

extern "C" {
gowc::f64 fn_003211ac(const char* s, char** end, int base);
}

namespace gowc::xpath {

using gowc::xml::action_store_get;
using gowc::xml::str_assign;
using gowc::xml::str_construct;
using gowc::xml::str_destruct;

enum : s32 {
    kSubMultSimple = 0x36,
    kSubMultStar = 0x37,
    kSubMultDiv = 0x38,
    kSubMultMod = 0x39,
    kSubAddPlus = 0x27,
    kSubAddMinus = 0x28,
    kSubUnaryMinus = 0x35,
    kSubRelLt = 0x30,
    kSubRelGt = 0x31,
    kSubRelLe = 0x32,
    kSubRelGe = 0x33,
    kSubEqEqual = 0x21,
    kSubEqNotEqual = 0x22,
};

static Expression* clone_top(ExpressionStack* st) {
    Expression* top = expression_stack_top(st);
    auto* c = static_cast<Expression*>(mem::alloc(0x40));
    std::memset(c, 0, 0x40);
    ps3std::expression_copy(c, top);
    expression_stack_pop_n(st, 1);
    return c;
}

static void free_clone(Expression* e) {
    if (!e) return;
    ps3std::expression_destruct(e);
    mem::free_checked(e);
}

static Expression** make_arg2(Expression* a, Expression* b) {
    auto* args = static_cast<Expression**>(mem::alloc(8));
    args[0] = a;
    args[1] = b;
    return args;
}

static void free_arg2(Expression** args) {
    if (!args) return;
    free_clone(args[0]);
    free_clone(args[1]);
    mem::free_checked(args);
}

// @gow1 0030b5b0 @gow2 0035c468
void processor_execute_one(XPathProcessor* self, s32 , bool skip_only) {
    StdString literal;
    str_construct(&literal);
    s32 action = 0, sub = 0, variable = 0;
    action_store_get(&self->actions, self->actions.position, &action, &sub, &variable, &literal);
    self->actions.position = s32(self->actions.position) - 1;

    if (u32(action) > 0xd0u) {
        str_destruct(&literal);
        return;
    }

    switch (action) {
    case kXcExpr:
        processor_execute_one(self, kXcOrExpr, skip_only);
        break;

    case kXcPredicateExpr:
    case kXcArgument:
        processor_execute_one(self, kXcExpr, skip_only);
        break;

    case kXcOrExpr: {
        if (sub == 0x2c) {
            processor_execute_one(self, kXcAndExpr, skip_only);
            Expression** args = nullptr;
            if (!skip_only) {
                args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
            }
            processor_execute_one(self, kXcAndExpr, skip_only);
            if (!skip_only) {
                args[0] = clone_top(&self->stack);
                processor_op_or(self, args);
                free_arg2(args);
            }
        } else {
            processor_execute_one(self, kXcAndExpr, skip_only);
        }
        break;
    }

    case kXcAndExpr: {
        if (sub == 0x2e) {
            processor_execute_one(self, kXcEqualityExpr, skip_only);
            if (skip_only) {
                processor_execute_one(self, kXcEqualityExpr, skip_only);
            } else {
                Expression** args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
                processor_execute_one(self, kXcEqualityExpr, skip_only);
                args[0] = clone_top(&self->stack);
                processor_op_and(self, args);
                free_arg2(args);
            }
        } else {
            processor_execute_one(self, kXcEqualityExpr, skip_only);
        }
        break;
    }

    case kXcEqualityExpr: {
        processor_execute_one(self, kXcRelationalExpr, skip_only);
        if (sub == kSubEqEqual || sub == kSubEqNotEqual) {
            if (skip_only) {
                processor_execute_one(self, kXcRelationalExpr, skip_only);
            } else {
                Expression** args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
                processor_execute_one(self, kXcRelationalExpr, skip_only);
                args[0] = clone_top(&self->stack);
                if (sub == kSubEqNotEqual) processor_op_not_equal(self, args);
                else processor_op_equal(self, args);
                free_arg2(args);
            }
        }
        break;
    }

    case kXcRelationalExpr: {
        processor_execute_one(self, kXcAdditiveExpr, skip_only);
        if (sub >= kSubRelLt && sub <= kSubRelGe) {
            if (skip_only) {
                processor_execute_one(self, kXcAdditiveExpr, skip_only);
            } else {
                Expression** args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
                processor_execute_one(self, kXcAdditiveExpr, skip_only);
                args[0] = clone_top(&self->stack);
                processor_op_relational(self, args, u32(sub));
                free_arg2(args);
            }
        }
        break;
    }

    case kXcAdditiveExpr: {
        processor_execute_one(self, kXcMultiplicativeExpr, skip_only);
        if (sub == kSubAddPlus || sub == kSubAddMinus) {
            if (skip_only) {
                processor_execute_one(self, kXcMultiplicativeExpr, skip_only);
            } else {
                Expression** args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
                processor_execute_one(self, kXcMultiplicativeExpr, skip_only);
                args[0] = clone_top(&self->stack);
                if (sub == kSubAddMinus) processor_op_subtract(self, args);
                else processor_op_add(self, args);
                free_arg2(args);
            }
        }
        break;
    }

    case kXcMultiplicativeExpr: {
        if (sub == kSubMultSimple) {
            processor_execute_one(self, kXcUnaryExpr, skip_only);
            break;
        }
        if (sub >= kSubMultStar && sub <= kSubMultMod) {
            processor_execute_one(self, kXcUnaryExpr, skip_only);
            if (skip_only) {
                processor_execute_one(self, kXcUnaryExpr, false);
            } else {
                Expression** args = static_cast<Expression**>(mem::alloc(8));
                std::memset(args, 0, 8);
                args[1] = clone_top(&self->stack);
                processor_execute_one(self, kXcUnaryExpr, false);
                args[0] = clone_top(&self->stack);
                processor_op_mul_div_mod(self, args, sub);
                free_arg2(args);
            }
        }
        break;
    }

    case kXcUnaryExpr: {
        if (sub == kSubUnaryMinus) {
            processor_execute_one(self, kXcUnaryExpr, skip_only);
            if (!skip_only) processor_op_unary_minus(self);
        } else {
            processor_execute_one(self, kXcUnionExpr, skip_only);
        }
        break;
    }

    case kXcUnionExpr:
        processor_execute_one(self, kXcPathExpr, skip_only);
        break;

    case kXcPathExpr:
        if (sub == 0x15 || sub == 0x16) processor_execute_one(self, kXcLocationPath, skip_only);
        else processor_execute_one(self, kXcFilterExpr, skip_only);
        break;

    case kXcFilterExpr:
        processor_execute_one(self, kXcPrimaryExpr, skip_only);
        break;

    case kXcPrimaryExpr: {
        if (sub >= 8 && sub <= 12) {
            if (!skip_only && literal.c_str()[0]) {
                const char* s = literal.c_str();
                if (std::strchr(s, '.')) {
                    expression_stack_push_double(&self->stack, fn_003211ac(s, nullptr, 0));
                } else {
                    bool digits = true;
                    for (const char* p = s; *p; ++p) {
                        if (*p < '0' || *p > '9') {
                            if (!(*p == '-' && p == s)) {
                                digits = false;
                                break;
                            }
                        }
                    }
                    if (digits && *s) {
                        expression_stack_push_int(&self->stack, s32(fn_003211ac(s, nullptr, 0)), s);
                    } else {
                        Expression tmp{};
                        std::memset(&tmp, 0, sizeof(tmp));
                        str_construct(&tmp.string_value);
                        tmp.content_type = kContentString;
                        str_assign(&tmp.string_value, s);
                        expression_stack_push(&self->stack, &tmp);
                        str_destruct(&tmp.string_value);
                    }
                }
            }
        } else if (sub == 12 ) {
            processor_execute_one(self, kXcFunctionCall, skip_only);
        } else {
            processor_execute_one(self, kXcExpr, skip_only);
        }
        break;
    }

    case kXcFunctionCall: {
        if (!skip_only) {
            processor_execute_function(self, &literal, u32(variable), nullptr);
        }
        break;
    }

    case kXcLocationPath:
        if (sub  ) processor_execute_one(self, kXcAbsoluteLocationPath, skip_only);
        else processor_execute_one(self, kXcRelativeLocationPath, skip_only);
        break;

    case kXcAbsoluteLocationPath:
        processor_execute_absolute(self, variable,  1,  0);
        break;

    case kXcRelativeLocationPath:
    case kXcStep: {
        s32 scratch = 1;
        processor_execute_step(self, &scratch, skip_only ? 1 : 0);
        break;
    }

    case kXcAxisSpecifier:
        if (!skip_only && sub == 0x12) {
            expression_stack_push_int(&self->stack, 1, "axis specifier is at");
        }
        break;

    case kXcAxisName:
    case kXcNodeTest:
    case kXcNameTest:
    case kXcXmlQName:
    case kXcXmlPrefix:
    case kXcXmlLocalPart:
        break;

    case kXcPredicate:
        processor_execute_one(self, kXcPredicateExpr, skip_only);
        break;

    default:
        break;
    }

    str_destruct(&literal);
}

}
