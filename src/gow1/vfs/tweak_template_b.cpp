#include "gow1/vfs/tweak_template.h"
#include "gow1/engine/rb_tree.h"

namespace gowc::vfs {

// @gow1 001caba4 @gow1 001cabfc @gow1 001cac54
void tweak_template_destruct(TweakTemplate* t) {
    auto& root = *reinterpret_cast<bep<engine::RbNode>*>(&t->_34);
    if (root) engine::rb_free_subtree(&root, root.get());
    template_base_destruct(t);
}

}
