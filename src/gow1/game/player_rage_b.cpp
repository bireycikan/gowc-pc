#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/game/player.h"
#include "gow1/rope/creature.h"

namespace gowc::game {

namespace {

be<u32>& word_at(PlayerCtl* p, u32 off) { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(p) + off); }

void obj_deactivate(engine::ObjHdr* o) {
    engine::ObjClass* c = engine::obj_class_of(o);
    c->vt->deactivate(c, o);
}

}

// @gow1 00076f10
void player_rage_attach(PlayerCtl* p) {
    engine::Instance* in = p->creature->instance.get();
    for (u32 i = 0; i < 8; ++i) {
        auto* o = ptr<engine::ObjHdr>(u32(word_at(p, 0x24 + i * 4)));
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->activate(c, o);
        *reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(o) + 0xf8) = -1;
        const s16 joint = *reinterpret_cast<be<s16>*>(reinterpret_cast<u8*>(p) + 0x14 + i * 2);
        engine::instance_attach(in, reinterpret_cast<engine::Node*>(o), joint);
    }
    word_at(p, 0x44) = addr_of(engine::instance_from_name("goStrikeGrp"));
    word_at(p, 0x48) = addr_of(engine::instance_from_name("goFlashGrp"));
}

// @gow1 00077afc
void player_rage_release(PlayerCtl* p) {
    engine::Instance* in = p->creature->instance.get();
    for (u32 off = 0x24; off <= 0x40; off += 4) {
        auto* o = ptr<engine::ObjHdr>(u32(word_at(p, off)));
        engine::instance_detach(in, reinterpret_cast<engine::Node*>(o));
        obj_deactivate(o);
    }
    for (u32 off = 0x44; off <= 0x48; off += 4) {
        const u32 w = word_at(p, off);
        if (w == 0) continue;
        auto* o = ptr<engine::ObjHdr>(w);
        obj_deactivate(o);
        engine::instance_def_release(o);
        word_at(p, off) = 0u;
    }
}

}

