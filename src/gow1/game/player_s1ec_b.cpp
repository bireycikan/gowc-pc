#include "gow1/engine/instance.h"
#include "gow1/game/actor.h"
#include "gow1/game/creature_group_link.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/player.h"
#include "gow1/game/script_entities.h"
#include "gow1/rope/creature.h"

namespace gowc::game {

using engine::Hfsm;
using engine::HfsmMsg;
using engine::HfsmState;

// @gow1 0036865c
HfsmState* player_s1ec_handle(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    auto* s = static_cast<PlayerState1ec*>(self);
    PlayerCtl* p = &static_cast<Player*>(h->behaviour.get())->ctl;
    const u32 type = msg->type;
    if (type == 0x74) {
        if (s32(u32(s->_04)) == s32(u32(msg->a))) {
            u8* g = static_cast<u8*>(engine::vcall<void*>(p->creature.get(), 15));
            g[0x1a] = u8(g[0x1a] & ~3u);
        }
        return nullptr;
    }
    if (type == 0x64) {
        player_frame(p, 1);
        return nullptr;
    }
    if (type == 0x40c || type == 0x3f7) {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        auto* pl = reinterpret_cast<Player*>(reinterpret_cast<u8*>(s->parent.get()) - 0x1c8);
        pl->move._0c = -1;
        pl->move._08 = -1;
        pl->move._04 = 0;
        pl->idle._04 = 0;
        engine::actor_wake(p->creature.get());
        return &pl->idle;
    }
    if (type == 0x3f0 || type == 0x405) {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        rope::Creature* c = p->creature;
        engine::Instance* in = c->instance.get();
        engine::actor_set_164(c, 0.0f);
        engine::instance_deactivate_class(in, 0x11);
        group_link_set(static_cast<GroupLink*>(engine::vcall<void*>(c, 15)), nullptr);
        script_instance_died(in);
        return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(s->parent.get()) + 0x30);
    }
    HfsmState* parent = s->parent.get();
    return parent->vt->handle(parent, h, msg);
}

}
