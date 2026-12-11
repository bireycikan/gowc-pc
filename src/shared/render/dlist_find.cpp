#include "gow1/engine/instance.h"
#include "gow1/render/material.h"

namespace gowc::render {

// @gow1 001e17a8 @gow2 002da600
void* dlist_find(void* head, const void* value) {
    auto* h = static_cast<engine::DList*>(head);
    for (engine::DList* n = h->next; n != h; n = n->next) {
        if (n->value.get() == value) return n->value.get();
    }
    return nullptr;
}

}
