#include "gow1/core/behavior_types.h"
#include "gow1/mem/heap.h"
#include "gow1/game/hfsm.h"

namespace gowc::game {

// @gow1 00361bb0 @gow1 00366a98 @gow1 0036717c @gow1 003679cc @gow1 00368204 @gow1 00368f08 @gow1 00369858
void behaviour_type_destruct(behavior::BehaviorType* t) { behavior::destruct(t); }

// @gow1 00361d7c @gow1 00366bc8 @gow1 00367218 @gow1 00367a68 @gow1 003685b0 @gow1 00368fa4 @gow1 003696e8
void behaviour_type_destroy(behavior::BehaviorType* t) {
    behavior::destruct(t);
    mem::pool_free(behavior::g_registry.factory_pool.get(), t);
}

// @gow1 00361dc8 @gow1 00369888 @gow1 00380c3c @gow2 004122b8
void behaviour_base_destroy(engine::Behaviour* b) { engine::behaviour_destroy(b); }

}

using gowc::behavior::BehaviorType;
extern "C" {
}
