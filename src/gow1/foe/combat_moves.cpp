#include <bit>
#include <cstdio>
#include <cstdlib>
#include "gow1/foe/combat_ctl.h"
#include "gow1/engine/util_rng.h"
#include "gow1/game/actor.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/mem/heap.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::bep<void> g_0053a6b4;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_0053aaa4[0x294];
}

namespace gowc::engine {
u8* anim_record_find_group(u8* record, u32 hash);
s32 anim_record_find_anim(u8* record, u32 hash, s32 any_kind);
}

namespace gowc::game {
struct CombatCtl;
void combat_ctl_stop(CombatCtl* c);
void combat_ctl_clear_targets(CombatCtl* c);
extern bep<mem::Pool> g_ai_instance_pool;
struct PlayerStatsState;
extern PlayerStatsState g_player_stats_state;
void player_move_used(PlayerStatsState* s, s16 move);
struct PlayerStatsTweaks;
extern PlayerStatsTweaks g_player_stats_tweaks;
extern bep<mem::Pool> g_creature_ai_pool;
}

namespace gowc::foe {

using engine::Actor;
using engine::Vec4;
using engine::vcall;

namespace {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

u8* handle_entry(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = ptr<u8>(addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12);
    return u32(fld<be<u32>>(e, 0)) == h ? e : nullptr;
}

u32 player_flags() { return fld<be<u32>>(ptr<u8>(u32(g_player_obj)), 0xc); }
s32 frame_now() { return s32(render::g_video.frame); }

bool loose_match(s32 have, s32 want, u32 bit, u32& score) {
    if (have == want) return true;
    if (want != -1 && have != -1) return false;
    score |= bit;
    return true;
}

f32 move_point(CombatCtl* c) {
    u8* ev = c->eval;
    u8* clip = fld<bep<u8>>(ev, 0x3c).get();
    const f32 len = clip ? f32(fld<be<f32>>(clip, 0x1c)) : 0.0f;
    f32 t = f32(fld<be<f32>>(ev, 0xc)) / len;
    if (!(t > 0.0f)) t = 0.0f;
    else if (!(t < 1.0f)) t = 1.0f;
    return t;
}

}

// @gow1 000c9c60
u32 combat_state_bits(Actor* a) {
    const u32 s = a->state;
    u32 r = (s & 3) ? 2u : 0u;
    if ((s & 0x4c) && !(s & 0x1000)) r |= 4;
    if (s & 0x380) r |= 0x10000;
    if ((s & 0x20) && !(s & 0x400000) && !(s & 0x300000)) r |= 0x20;
    if ((s & 0x400) && (s & 0x20000)) r |= 0x80;
    return r;
}

// @gow1 000cb0f8
u32 combat_link_matches(CombatCtl* c, const CombatLink* l, u32* score, s32 kind, u32 state, s32 x, s32 a, s32 b,
                        s32 y, s32 who) {
    u32 f;
    if (kind != -1) {
        const s32 k = l->kind;
        if (k != kind) return 0;
        if (k == 0x11 || k == 0x16) {
            if (k == 0x11) {
                if (l->_1d == 4) return 0;
                if (s32(c->_a4) != frame_now()) return 0;
            } else {
                if (s32(c->_a8) != frame_now()) return 0;
            }
            f = l->flags;
            if (!(f & 1)) return 0;
        } else {
            f = l->flags;
        }
    } else {
        f = l->flags;
    }
    if (!(f & state)) return 0;
    if (f & 0x400) {
        const u32 h = c->target;
        u8* e = ptr<u8>(addr_of(g_0053a6b4.get()) + 8 + (h & 0x1ff) * 12);
        if (u32(fld<be<u32>>(e, 0)) != h) return 0;
        if (u32(fld<be<u32>>(e, 4)) == 0) return 0;
    }
    if ((f & 0x800) && !(u32(c->flags) & 0x400)) return 0;
    if ((f & 8) && !(u32(c->flags) & 0x1000)) return 0;
    if (s32(g_0053aaa4[0x7d]) < s32(l->difficulty)) return 0;
    if (!(f & 0x8000)) {
        if (f & 0x2000) {
            if (!(player_flags() & 0x20)) return 0;
        } else if (player_flags() & 0x20) {
            return 0;
        }
    }
    if (!(f & 0x40000)) {
        if (f & 0x20000) {
            if (!(player_flags() & 8)) return 0;
        } else if (player_flags() & 8) {
            return 0;
        }
    }
    if (!(f & 0x100000)) {
        if (f & 0x80000) {
            if (!(player_flags() & 0x10)) return 0;
        } else if (player_flags() & 0x10) {
            return 0;
        }
    }
    if (!(f & 0x200)) {
        if (f & 0x100) {
            if (!(player_flags() & 2)) return 0;
        } else if (player_flags() & 2) {
            return 0;
        }
    }
    if (!(f & 0x40)) {
        Actor* who_a = c->creature;
        bool circle = false;
        if (s32(u32(who_a->state)) < 0) {
            who_a = nullptr;
            if (u8* e = handle_entry(c->target)) who_a = ptr<Actor>(u32(fld<be<u32>>(e, 8)));
        }
        if (who_a) circle = u32(fld<be<u32>>(who_a, 0x1a4)) != 0;
        if (f & 0x10) {
            if (!circle) return 0;
        } else if (circle) {
            return 0;
        }
    }
    if (c->playing) {
        const f32 t = combat_seen_point(c, move_point(c));   // PC: the point a fixed step would see (issue #6)
        if (f32(u16(l->start)) / 65535.0f > t) return 0;
        if (f32(u16(l->end)) / 65535.0f < t) return 0;
    }
    if (y != -1) {
        if (s32(l->range_lo) > y) return 0;
        if (s32(l->range_hi) < y) return 0;
    }
    Actor* cr = c->creature;
    const s32 hp = s32(f32(cr->_164));
    if (s32(l->health_lo) > hp) return 0;
    if (s32(l->health_hi) < hp) return 0;
    u32 sc = 0;
    if (!loose_match(s32(l->who), who, 1, sc)) return 0;
    if (!loose_match(s32(l->x), x, 2, sc)) return 0;
    const s32 la = l->a;
    if (la == a) {
        if (la != -1 && (f & 0x4000)) return 0;
    } else if (a == -1 || la == -1) {
        sc |= 4;
    } else if (!(f & 0x4000)) {
        return 0;
    }
    if (!loose_match(s32(l->b), b, 8, sc)) return 0;
    const s32 mode = s16(vcall<u32>(cr->listener.get(), 3));
    if (!loose_match(s32(l->mode), mode, 0x10, sc)) return 0;
    if (score) *score = sc;
    return 1;
}

namespace {

void collect_links(CombatCtl* c, u8* table, u32 count, s32 kind, u32 state, s32 x, s32 a, s32 b, s32 y, s32 who,
                   s32& best, u32& n, const CombatLink** list) {
    for (u32 i = 0; i < count; ++i) {
        u8* entry = table + i * 4;
        auto* l = reinterpret_cast<const CombatLink*>(entry + u16(fld<be<u16>>(entry, 0)));
        u32 score = 0;
        if (!combat_link_matches(c, l, &score, kind, state, x, a, b, y, who)) continue;
        if (s32(score) < best) {
            best = s32(score);
            n = 1;
            list[0] = l;
        } else if (s32(score) == best) {
            list[n++] = l;
        }
    }
}

}

// @gow1 000cb670
const CombatLink* combat_pick_link(CombatCtl* c, s32 kind, s32 x, s32 a, s32 b, s32 y, s32 who) {
    const CombatLink* list[64];
    const u32 state = combat_state_bits(c->creature);
    s32 best = 0x7fffffff;
    u32 n = 0;
    if (c->playing) {
        u8* move = c->move;
        const u32 count = move[0x14];
        if (count != 0) {
            collect_links(c, move + u16(fld<be<u16>>(move, 6)), count, kind, state, x, a, b, y, who, best, n, list);
            if (n > 0) return list[engine::rng_below(&engine::g_rng, n)];
        }
    }
    for (u32 k = 0; k < 8; ++k) {
        u8* set = ptr<u8>(u32(fld<be<u32>>(c->combat_file.get(), 0x44 + k * 4)));
        if (!set) continue;
        u8* data = ptr<u8>(u32(fld<be<u32>>(set, 8)));
        const u32 count = u16(fld<be<u16>>(data, 2));
        if (count == 0) continue;
        collect_links(c, data + u16(fld<be<u16>>(data, 4)) + 4, count, kind, state, x, a, b, y, who, best, n, list);
    }
    if (n == 0) return nullptr;
    return list[engine::rng_below(&engine::g_rng, n)];
}

// @gow1 000c9cf4
void combat_queue_link(CombatCtl* c, const CombatLink* l, f32 t) {
    if (s32(l->move) == -2) return;
    u8* slot = c->queue.get() + c->queue_tail * 8;
    fld<be<u32>>(slot, 0) = addr_of(l);
    fld<be<f32>>(slot, 4) = t;
    if (c->queue_head == 0xff) c->queue_head = c->queue_tail;
    c->queue_tail = u8((c->queue_tail + 1) & (c->queue_size - 1));
}

namespace {

struct MoveTable {
    u32 count;
    u8* base;
};

// @gow1 000ca020
u16 move_table_id(const MoveTable* t, s32 i) { return fld<be<u16>>(t->base + i * 0x18, 4); }

// @gow1 000ca044
u8* move_table_find(const MoveTable* t, u16 id) {
    const s32 n = s32(t->count);
    for (s32 i = 0; i < n;) {
        const s32 at = i++;
        const u16 v = move_table_id(t, at);
        if (id == v) return t->base + at * 0x18;
        if (id < v || i == n) break;
    }
    return nullptr;
}

}

// @gow1 000ca100
u8* combat_move_find(u8* set, u32 id) {
    u8* data = ptr<u8>(u32(fld<be<u32>>(set, 8)));
    const MoveTable t{u16(fld<be<u16>>(data, 0)), data + 8};
    return move_table_find(&t, u16(id));
}

// @gow1 000ca144
u8* combat_move_by_id(u8* combat_file, s32 id) {
    for (u32 k = 0; k < 8; ++k) {
        u8* set = ptr<u8>(u32(fld<be<u32>>(combat_file, 0x44 + k * 4)));
        if (!set) continue;
        if (u8* m = combat_move_find(set, u32(id))) return m;
    }
    return nullptr;
}

// @gow1 000bbca8
void stance_find_clip(u8* stance, u32 hash, ClipQuery* q) {
    u8* inst = ptr<u8>(u32(fld<be<u32>>(ptr<u8>(u32(fld<be<u32>>(stance, 0x88))), 4)));
    u8* model = ptr<u8>(u32(fld<be<u32>>(inst, 0xfc)));
    u8* record = ptr<u8>(u32(fld<be<u32>>(ptr<u8>(u32(fld<be<u32>>(model, 0x88))), 0x1c)));
    if (u8* g = engine::anim_record_find_group(record, hash)) {
        q->clip = s32(fld<be<u32>>(g, 4));
        q->count = fld<be<u32>>(g, 0xc);
        return;
    }
    const s32 a = engine::anim_record_find_anim(record, hash, 0);
    q->clip = a;
    q->count = a == -1 ? 0 : 1;
}

// @gow1 00011f98 @gow1 000132c8
void clip_query_free(ClipQuery* q) {
    engine::ObjLink* head = &q->ring;
    for (engine::ObjLink* l = head->next.get(); l != head;) {
        engine::ObjLink* next = l->next.get();
        mem::pool_free(game::g_ai_instance_pool.get(), l);
        l = next;
    }
}

namespace {

u32 clip_flags(u8* set, u32 clip) {
    const u32 groups = u16(fld<be<u16>>(set, 0x12));
    for (u32 g = 0; g < groups; ++g) {
        u8* grp = ptr<u8>(addr_of(set) + u32(fld<be<u32>>(set, 0x18 + g * 4)));
        const u32 n = fld<be<u32>>(grp, 0xc);
        if (clip < n) {
            if (u32(fld<be<u32>>(grp, 8)) & 0x20000) break;
            return fld<be<u32>>(ptr<u8>(addr_of(grp) + u32(fld<be<u32>>(grp, 0x30 + clip * 4))), 0);
        }
        clip -= n;
    }
    return 0;
}

}

// @gow1 000d1158
void combat_play_link(CombatCtl* c, const CombatLink* l) {
    game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(c));
    if (u32(l->flags) & 0x800) c->flags = u32(c->flags) & ~0x400u;
    if (u32(l->flags) & 8) c->flags = u32(c->flags) & ~0x1000u;
    s32 id = l->move;
    if (id == -1) return;
    f32 t;
    u8* move;
    if (u8(l->kind) == 0x12) {
        Actor* tied = combat_tied_creature(c);
        if (!tied) return;
        CombatCtl* oc = vcall<CombatCtl*>(tied, 12);
        if (!oc->playing) return;
        id = oc->move_id;
        t = move_point(oc);
        move = combat_move_by_id(c->combat_file, id);
    } else {
        t = f32(u16(l->start_at)) / 65535.0f;
        move = combat_move_by_id(c->combat_file, id);
    }
    if (!move) return;
    Actor* cr = c->creature;
    u8* stance = vcall<u8*>(cr, 11);
    ClipQuery q;
    q._00 = 0;
    q.ring.next = &q.ring;
    q.ring.prev = &q.ring;
    q._18 = 0;
    stance_find_clip(stance, fld<be<u32>>(move, 0), &q);
    game::script_event_post(0x40b, u32(id), 0, 0, cr->instance);
    if (s32(q.clip) != -1) {
        c->clip = u32(s32(q.clip));
        u8* set = ptr<u8>(u32(fld<be<u32>>(ptr<u8>(u32(fld<be<u32>>(stance, 0xa4))), 0x1c)));
        if (!(clip_flags(set, u32(c->clip)) & 0x108)) fld<be<u32>>(stance, 0xa8) = 1;
        const u16 hs = fld<be<u16>>(move, 0xc);
        const u32 bits = (u32(hs) << 16 & 0x80000000u) | (u32(hs) << 13 & 0x0fffe000u);
        const f32 speed = std::bit_cast<f32>(bits) / std::bit_cast<f32>(0x07800000u);
        c->eval = game::stance_play_clip(speed, t, stance, c->clip);
        if (s32(u32(cr->state)) < 0) {
            game::player_move_used(&game::g_player_stats_state, s16(id));
            fld<be<u32>>(ptr<u8>(u32(g_player_obj)), 0x50) = 0;
        }
        c->playing = l;
        c->fired = 0;
        c->_70 = u64(c->_70) | 0xffffffffull;
        c->move = move;
        c->_50 = frame_now();
        c->move_id = id;
        game::combat_ctl_clear_targets(reinterpret_cast<game::CombatCtl*>(c));
        const u16 mf = fld<be<u16>>(c->move.get(), 0xe);
        if (!(mf & 0x60)) {
            c->tie = 0;
        } else if (mf & 0x20) {
            u32 h = c->tie;
            bool fresh = false;
            if (h == 0) {
                h = c->target;
                c->tie = h;
                fresh = true;
                if (c->playing && (u16(fld<be<u16>>(c->move.get(), 0xe)) & 8)) c->target = 0;
                else h = c->tie;
            }
            if (u8* e = handle_entry(h)) {
                if (Actor* other = ptr<Actor>(u32(fld<be<u32>>(e, 8)))) {
                    CombatCtl* oc = vcall<CombatCtl*>(other, 12);
                    if (fresh) {
                        c->_1bc = 0.1f;
                        oc->_1bc = 0.1f;
                    }
                    u32 first = 0;
                    auto* head = ptr<engine::ObjLink>(u32(fld<be<u32>>(cr->instance.get(), 0xf4)));
                    if (head) {
                        for (engine::ObjLink* n = head->next.get(); n != head; n = n->next.get()) {
                            const u32 v = fld<be<u32>>(n, 8);
                            if (!(v & 0xe0000000u)) {
                                first = v;
                                break;
                            }
                        }
                    }
                    oc->tie = first;
                }
            }
        }
        c->stamp = -1;
        if (c->playing && frame_now() != -1) {
            c->stamp = frame_now();
            combat_events_update(c);
        }
    }
    clip_query_free(&q);
}

// @gow1 000d16cc
void combat_play_queued(CombatCtl* c) {
    if (c->queue_head == 0xff) return;
    u32 l = 0;
    do {
        l = fld<be<u32>>(c->queue.get() + c->queue_head * 8, 0);
        c->queue_head = u8((c->queue_head + 1) & (c->queue_size - 1));
        if (c->queue_head == c->queue_tail) {
            c->queue_tail = 0;
            c->queue_head = 0xff;
        }
    } while (c->queue_head != 0xff);
    combat_play_link(c, ptr<const CombatLink>(l));
}

// @gow1 000d1758
f32 combat_hit(CombatCtl* c, f32 amount, s32 a, s32 b, s32 who, Vec4 push, s32 mask, s32 kind) {
    if (!(kind & 2)) {
        if (c->playing && s32(c->stamp) != frame_now()) {
            c->stamp = frame_now();
            combat_events_update(c);
        }
        if ((u32(c->flags) & 2) || game::game_var0() != 0) return 0.0f;
    }
    Actor* cr = c->creature;
    if (f32(cr->_164) <= 0.0f) return 0.0f;
    if (s32(u32(cr->state)) < 0 && (player_flags() & 2)) {
        const u32 d = g_0053aaa4[0x7d];
        amount = amount * f32(fld<be<f32>>(&game::g_player_stats_tweaks, 0x98 + d * 72));
    }
    bool taken = true;
    u32 reacted = 0;
    if (!(kind & 4) && (u32(mask) & u32(fld<be<u32>>(cr->instance.get(), 0xec)) & 3) != 0 &&
        (u32(c->flags) & 0x2000) == 0) {
        taken = false;
    } else {
        reacted = vcall<u32>(cr, 8, amount);
    }
    game::script_event_post(0x40f, u32(s64(amount)), u32(s64(f32(cr->_164))), 0, cr->instance);
    const CombatLink* next = nullptr;
    if (f32(cr->_164) <= 0.0f) next = combat_pick_link(c, 0xe, -1, a, b, -1, who);
    else if (reacted != 0) next = combat_pick_link(c, 0x15, -1, a, b, -1, who);
    else if (!(kind & 1)) next = combat_pick_link(c, 0xd, -1, a, b, -1, who);
    const f32 h = vcall<f32>(cr, 22);
    const f32 py = f32(push.y) / h * 16.0f;
    const f32 px = f32(push.x) / h * 16.0f;
    const f32 pz = f32(push.z) / h * 16.0f;
    vcall<void>(cr, 9, Vec4{px, py, pz, 0.0f});
    c->_34 = 0.0f;
    c->_2c = 1.0f;
    c->_30 = 1.0f;
    if (next) {
        c->queue_tail = 0;
        c->queue_head = 0xff;
        combat_queue_link(c, next, 0.0f);
        combat_play_queued(c);
    }
    return taken ? amount : 0.0f;
}

// @gow1 00011f68 @gow2 00018624
void creature_ai_table_free(void* t) { mem::pool_free(game::g_creature_ai_pool.get(), t); }

// @gow1 000120fc @gow1 000121f4
void creature_ai_table_destruct(u8* t) {
    auto w = [&](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(t + off); };
    for (s32 k = 0; k < s32(u32(w(0x24))); ++k) {
        u8* states = ptr<u8>(u32(w(8 + k * 4)));
        if (!states) continue;
        for (s32 i = 0; i < s32(u32(w(0x20))); ++i) clip_query_free(reinterpret_cast<ClipQuery*>(states + i * 0x1c));
        mem::pool_free(ptr<mem::Pool>(u32(w(0x18))), states);
        w(8 + k * 4) = 0;
    }
}

// @gow1 00012000
void creature_ai_table_delete(u8* t) {
    creature_ai_table_destruct(t);
    creature_ai_table_free(t);
}

// PC: link windows are tested at t capped at last frame's forecast, so unlocked frames skip none (issue #6)
namespace {
struct Seen {
    const CombatCtl* ctl = nullptr;
    u32 move = 0, eval = 0;
    f32 point = 0.0f;
};
Seen g_seen;
}

void combat_seen_set(const CombatCtl* c, u32 move, u32 eval, f32 point) { g_seen = Seen{c, move, eval, point}; }

f32 combat_seen_point(CombatCtl* c, f32 t) {
    const Seen& f = g_seen;
    if (f.ctl != c || f.move != addr_of(c->move.get()) || f.eval != addr_of(c->eval.get())) return t;
    return t > f.point ? f.point : t;
}

}

