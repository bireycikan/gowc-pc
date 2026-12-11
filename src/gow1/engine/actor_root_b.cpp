#include "gow1/game/actor.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

// @gow1 00353e7c @gow2 003a0e6c
void actor_root_destruct(void* a) { *static_cast<bep<const ActorFn>*>(a) = k_actor_root_vt; }

// @gow1 00353e88 @gow2 003a0e3c
void actor_root_destroy(void* a) {
    actor_root_destruct(a);
    mem::free(a);
}

// @gow1 00353eb8 @gow2 003a0e78
be<f32>* vec4_set_up(be<f32>* v) {
    v[3] = 0.0f;
    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    return v;
}

}
