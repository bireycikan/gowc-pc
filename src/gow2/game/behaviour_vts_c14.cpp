#include "gowc/types.h"
#include "gow1/game/hfsm.h"

extern "C" {
void behaviour_base_destruct2(gowc::engine::Behaviour* b);   // 0x3a75dc
}

namespace gowc::game {
void behaviour_dtor_f7ab8_c6(u8* b);        // 0x3a77c4
void breakable_dtor_12c6c4_c6(u8* b);       // 0x3aed6c
void pegasus_behaviour_delete_c13(u8* b);   // 0x3af400
engine::HfsmState* beam_totter_enter_b178(engine::Behaviour* self, engine::Hfsm* h, engine::HfsmMsg*);   // 0xf7be8
engine::HfsmState* pegasus_enter_b178(engine::Behaviour* self, engine::Hfsm* h, engine::HfsmMsg*);       // 0xf9cf8

namespace {
void beam_totter_destroy(engine::Behaviour* b) { behaviour_dtor_f7ab8_c6(reinterpret_cast<u8*>(b)); }
void pegasus_dtor(engine::Behaviour* b) { breakable_dtor_12c6c4_c6(reinterpret_cast<u8*>(b)); }
void pegasus_delete(engine::Behaviour* b) { pegasus_behaviour_delete_c13(reinterpret_cast<u8*>(b)); }
}

// @gow2 00512320
extern const engine::BehaviourVt k_beam_totter_vt_c14 = {behaviour_base_destruct2, beam_totter_destroy,
                                                         beam_totter_enter_b178};
// @gow2 00512700
extern const engine::BehaviourVt k_pegasus_behaviour_vt_c14 = {pegasus_dtor, pegasus_delete, pegasus_enter_b178};

}
