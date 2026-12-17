#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine { struct Actor; }
namespace gowc::game { struct PlayerBrain; }
namespace gowc::orb { struct AnimEffectHandle; }
namespace gowc::rope { struct Creature; }

namespace gowc::foe {

void instance_tint_models(engine::Instance* in, engine::Vec4 tint);   // 0x5f854
void actor_deactivate_c39_tree(engine::Actor* a);                     // 0x621a4
void actor_tint_tree(engine::Actor* a, engine::Vec4 tint);            // 0x62514

u32 ai_brain_fade(f32 start, f32 len, game::PlayerBrain* b, rope::Creature* c);   // 0xd4b44
u32 ai_brain_frame(game::PlayerBrain* b, rope::Creature* c);          // 0xd7664
void ai_brain_fx_end(orb::AnimEffectHandle* e);                       // 0xd49bc
u32 player_brain_frame(game::PlayerBrain* b, rope::Creature* c);      // 0xd4fbc
void player_brain_hurt_glow(game::PlayerBrain* b, rope::Creature* c);   // 0xd5018
void player_brain_land(game::PlayerBrain* b, rope::Creature* c);      // 0xd5168

}
