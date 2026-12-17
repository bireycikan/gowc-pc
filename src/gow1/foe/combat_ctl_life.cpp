#include <thread>

#include "gow1/foe/combat_ctl.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/collision.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/game/weapon_attachment.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::bep<void> g_00563984;
}

namespace gowc::game {
extern bep<mem::Pool> g_combat_ctl_pool;   // 0x560a14
}

namespace gowc::foe {

using engine::C4Obj;
using engine::ObjLink;

namespace {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

struct CmdNode {
    bep<CmdNode> next;   // 0x00
    bep<CmdNode> prev;   // 0x04
    bep<C4Obj> cmd;      // 0x08
};
GOWC_SIZE(CmdNode, 0x0c);

CmdNode* ring_head(CombatCtl* c) { return reinterpret_cast<CmdNode*>(&c->_90); }

void ring_free_all(ObjLink* head) {
    for (ObjLink* l = head->next.get(); l != head;) {
        ObjLink* next = l->next.get();
        mem::pool_free(mem::g_heaps.pool_12.get(), l);
        l = next;
    }
}

}

// @gow1 000ca234
void combat_ctl_free(CombatCtl* c) { mem::pool_free(game::g_combat_ctl_pool.get(), c); }

// @gow1 000ca264
void combat_file_set_free(void* inst) { mem::pool_free(game::g_weapon_attachments.pool_b.get(), inst); }

// @gow1 000ca294
void combat_file_free(void* inst) { mem::pool_free(game::g_weapon_attachments.pool_a.get(), inst); }

// @gow1 000ca918
void combat_ctl_pool_destroy() {
    mem::pool_destroy(game::g_combat_ctl_pool.get());
    game::g_combat_ctl_pool = nullptr;
}

// @gow1 000ca324
void combat_cmd_add(CombatCtl* c, C4Obj* cmd) {
    auto* n = static_cast<CmdNode*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    CmdNode* head = ring_head(c);
    n->cmd = cmd;
    n->prev = nullptr;
    CmdNode* last = head->prev.get();
    n->next = head;
    head->prev = n;
    n->prev = last;
    last->next = n;
}

// @gow1 000cab14
f32 combat_move_damage(CombatCtl* c, s32 kind) {
    if (!c->playing) return 0.0f;
    u8* ev = c->eval.get();
    f32 len = 0.0f;
    if (u8* clip = ptr<u8>(u32(fld<be<u32>>(ev, 0x3c)))) len = fld<be<f32>>(clip, 0x1c);
    f32 frac = f32(fld<be<f32>>(ev, 0xc)) / len;
    if (frac <= 0.0f)
        frac = 0.0f;
    else if (!(frac < 1.0f))
        frac = 1.0f;
    u8* move = c->move.get();
    const u32 count = fld<u8>(move, 0x15);
    u8* entry = move + u16(fld<be<u16>>(move, 8));
    for (u32 i = 0; i < count; ++i, entry += 4) {
        auto* e = reinterpret_cast<const CombatHitEvent*>(entry + u16(fld<be<u16>>(entry, 0)));
        if (kind != -1 && e->kind != kind) continue;
        if (!(f32(u16(e->start)) / 65535.0f <= frac)) continue;
        if (!(f32(u16(e->end)) / 65535.0f >= frac)) continue;
        return f32(e->damage) * combat_damage_scale(c);
    }
    return 0.0f;
}

// @gow1 000cad28
C4Obj* combat_cmd_find_like(CombatCtl* c, C4Obj* cmd, u32 flags) {
    u8* mine = ptr<u8>(u32(fld<be<u32>>(cmd, 0x64)));
    CmdNode* head = ring_head(c);
    for (CmdNode* n = head->next.get(); n != head; n = n->next.get()) {
        C4Obj* other = n->cmd.get();
        if (other == cmd) continue;
        u8* data = ptr<u8>(u32(fld<be<u32>>(other, 0x64)));
        while (!data) std::this_thread::yield();
        bool like = (flags & 1) ? data == mine : true;
        if (flags & 2) like = like && u32(fld<be<u32>>(data, 0)) == u32(fld<be<u32>>(mine, 0));
        if ((flags & 4) && s16(fld<be<s16>>(data, 0xc)) != s16(fld<be<s16>>(mine, 0xc))) continue;
        if (like) return other;
    }
    return nullptr;
}

// @gow1 000caea8
void combat_cmd_remove(CombatCtl* c, C4Obj* cmd) {
    CmdNode* head = ring_head(c);
    for (CmdNode* n = head->next.get(); n != head; n = n->next.get()) {
        if (n->cmd.get() != cmd) continue;
        CmdNode* prev = n->prev.get();
        prev->next = n->next;
        CmdNode* next = n->next.get();
        n->next = nullptr;
        next->prev = prev;
        n->prev = nullptr;
        mem::pool_free(mem::g_heaps.pool_12.get(), n);
        return;
    }
}

// @gow1 000cd1fc @gow1 000cd334
void combat_ctl_destruct(CombatCtl* c) {
    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c));
    engine::CollHandler h{};
    h.object = ptr<u8>(u32(fld<be<u32>>(c->creature.get(), 4)));
    engine::coll_handler_set(g_00563984.get(), &h);
    if (c->_1c7 && c->queue) mem::free_checked(c->queue.get());
    ring_free_all(&c->_90);
    c->_90.next = &c->_90;
    c->_90.prev = &c->_90;
    ring_free_all(&c->held);
    c->held.prev = &c->held;
    c->held.next = &c->held;
}

}
