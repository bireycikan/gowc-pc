#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

// @gow1 0030d3e0 @gow2 0035e298
u8 processor_eval_predicate(XPathProcessor* self, TiXmlNode* node, u8 is_attrib) {
    self->context_node = node;
    processor_context_is_attrib(self) = is_attrib;
    processor_execute_one(self,  8,  false);
    processor_context_is_attrib(self) = 0;
    self->context_node = nullptr;

    Expression* top = expression_stack_top(&self->stack);
    u32 t = u32(s32(top->content_type));
    if (t - 2u < 2u) {
        s32 want = expression_to_int(top);
        s32 pos = context_position(node, is_attrib);
        expression_stack_pop_n(&self->stack, 1);
        return (want == pos) ? 1 : 0;
    }
    u8 ok = expression_to_bool(top);
    expression_stack_pop_n(&self->stack, 1);
    return ok;
}

}
