#pragma once
#include "gow1/engine/heap_array.h"
#include "gow1/game/actor.h"
#include "gow1/game/listener.h"
#include "gow2/game/effect_handle2.h"

namespace gowc::engine {

extern void (*const k_enemy_ai_base_vt2[7])();

}

namespace gowc::game {

extern void (*const k_actor_vt2[38])();
extern void (*const k_phys_actor_vt2[38])();
extern const engine::HeapArrayVt k_array16_vt2, k_array16_base_vt2, k_array16_root_vt2;
extern const engine::HeapArrayVt k_array32_vt2, k_array32_base_vt2, k_array32_root_vt2;

}
