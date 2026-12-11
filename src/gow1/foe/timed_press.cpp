#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "gow1/engine/pc_frames.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/foe/foe.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow1/engine/name_hash.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/combat_ctl.h"
#include "gow1/game/game_object.h"

extern "C" {
extern gowc::bep<gowc::vfs::TweakTemplate> g_00561f0c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_00561f1c;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::bep<void> g_0053a6b4;
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::engine {
struct C26Obj;
void c26_obj_play(C26Obj* o, u32 sound);
}

namespace gowc::game {
struct ConcussionStatics;
extern ConcussionStatics g_concussion;
}

namespace gowc::foe {

using engine::C4Obj;
using engine::ObjClass;
using engine::ObjHdr;
using engine::vcall;

namespace {
template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

struct PressStatics {
    bep<mem::Pool> timed_pool;     // 0x00
    bep<mem::Pool> repeat_pool;    // 0x04
    u8 sequences[6][5];            // 0x08
    u8 _26[2];
    bep<u8> repeat;                // 0x28
    be<f32> idle;                  // 0x2c
    be<f32> total;                 // 0x30
    be<f32> progress;              // 0x34
    be<f32> shown;                 // 0x38
    be<u32> clip_a;                // 0x3c
    be<u32> clip_b;                // 0x40
    be<u32> partner;               // 0x44
    be<u32> _48;                   // 0x48
    bep<u8> timed;                 // 0x4c
    be<u16> button;                // 0x50
    be<u16> wrong;                 // 0x52
    s8 step;                       // 0x54
    u8 last_zone;                  // 0x55
    s8 misses;                     // 0x56
    u8 failed;                     // 0x57
    be<u32> _58;                   // 0x58
};
static_assert(sizeof(PressStatics) == 0x5c);

PressStatics& ps() { return *reinterpret_cast<PressStatics*>(&game::g_concussion); }

struct TimedPress {
    u8 _00[0x14];
    be<u16> button;            // 0x14
    s8 max_wrong;              // 0x16
    char on_sound[0x18];       // 0x17
    char press_sound[0x18];    // 0x2f
};

struct RepeatPress {
    u8 _00[0x14];
    be<f32> forward;           // 0x14
    be<f32> push_back;         // 0x18
    be<f32> slip;              // 0x1c
    be<f32> total;             // 0x20
    be<f32> damping;           // 0x24
    be<f32> pressure;          // 0x28
    be<f32> quick_penalty;     // 0x2c
    be<u16> fail_move;         // 0x30
    be<u16> pass_move;         // 0x32
    be<u16> button;            // 0x34
    char master[0x18];         // 0x36
};

const u16 kButtons[10] = {6, 4, 7, 5, 0xf0, 0xf1, 0xf2, 0xf3, 0xf4, 0xf5};

u8* player_pad() {
    u8* pl = ptr<u8>(u32(g_player_obj));
    return ptr<u8>(u32(fld<be<u32>>(ptr<u8>(u32(fld<be<u32>>(pl, 8))), 4)));
}
u32 pad_pressed(u8* pad) { return u32(fld<be<u32>>(pad, 0x28)) & ~u32(fld<be<u32>>(pad, 0x2c)); }

u32 pad_bit(u32 v, u32 n) {
    n &= 0x3f;
    return n < 32 ? u32(s32(v) >> n) & 1 : u32(s32(v) < 0);
}

void play_named_clip(void* obj, const char* name) {
    u8* nav = vcall<u8*>(obj, 11);
    foe::ClipQuery l;
    l._00 = 0;
    l.ring.next = &l.ring;
    l.ring.prev = &l.ring;
    l._18 = 0;
    foe::stance_find_clip(nav, engine::name_hash(name, 0), &l);
    if (s32(l.clip) != -1)
        engine::anim_play_clip(fld<bep<engine::Obj>>(nav, 0xa4).get(), u32(s32(l.clip)), nullptr, 0, 1, 0);
    foe::clip_query_free(&l);
}

void both_play(void* ctl, void* partner, u16 move) {
    void* pctl = vcall<void*>(partner, 12);
    foe::combat_play_link(foe::combat_ctl(ctl), ptr<const foe::CombatLink>(addr_of(game::combat_file_link(ptr<u8>(u32(fld<be<u32>>(ctl, 0x3c))), u16(move)))));
    foe::combat_play_link(foe::combat_ctl(pctl), ptr<const foe::CombatLink>(addr_of(game::combat_file_link(ptr<u8>(u32(fld<be<u32>>(pctl, 0x3c))), u16(move)))));
}

void repeat_press_run(C4Obj* o);
void repeat_press_release(C4Obj* o);

bool auto_qte() {
    static const bool on = std::getenv("GOWC_AUTOQTE") != nullptr;
    return on;
}
u32 g_auto_qte_frames = 0;
f32 g_press_hold = 0.0f;   // PC: what is left of the 1/60 s of the last RepeatPress press (see repeat_press_run)
void timed_press_run(C4Obj* o);
}

// @gow1 000e6e88
u32 stick_zone(const u8* pad) {
    const f32 y = fld<be<f32>>(const_cast<u8*>(pad), 0x3c);
    const f32 x = fld<be<f32>>(const_cast<u8*>(pad), 0x38);
    const f32 ay = std::fabs(y), ax = std::fabs(x);
    u32 z;
    if (ax >= ay) z = x > 0.0f ? 2 : 4;
    else z = y <= 0.0f ? 3 : 1;
    if (ax < 0.6f && ay < 0.6f) z = 0;
    return z;
}

// @gow1 000e6ef0
void timed_press_fail(C4Obj* o) {
    u8* data = ptr<u8>(u32(fld<be<u32>>(o, 0x64)));
    if (u8* obj = handle_obj(fld<be<u32>>(o, 0x60))) {
        u8* ctl = vcall<u8*>(obj, 12);
        if (ctl && fld<be<u32>>(ctl, 0x54)) {
            if (void* other = gowc::foe::combat_tied_creature(reinterpret_cast<gowc::foe::CombatCtl*>(ctl))) {
                if (!(u32(fld<be<u16>>(fld<bep<u8>>(ctl, 0x54).get(), 0xe)) & 0x20)) ctl = vcall<u8*>(other, 12);
                u8* mv = fld<bep<u8>>(ctl, 0x54).get();
                const u32 n = mv[0x14];
                u8* slot = mv + u32(fld<be<u16>>(mv, 6));
                u8* pick = nullptr;
                const f32 lo = f32(u16(fld<be<u16>>(data, 8))) / 65535.0f;
                for (u32 i = 0; i < n; ++i, slot += 4) {
                    u8* e = slot + u32(fld<be<u16>>(slot, 0));
                    if (!(f32(u16(fld<be<u16>>(e, 4))) / 65535.0f <= lo)) continue;
                    if (!(f32(u16(fld<be<u16>>(e, 8))) / 65535.0f >= f32(u16(fld<be<u16>>(data, 0xa))) / 65535.0f)) continue;
                    if (e[0x1c] != 0) continue;
                    pick = e;
                    break;
                }
                game::combat_ctl_stop(reinterpret_cast<game::CombatCtl*>(ctl));
                if (pick) foe::combat_play_link(foe::combat_ctl(ctl), reinterpret_cast<const foe::CombatLink*>(pick));
            }
        }
    }
    game::prompt_set(3, -1);
}

// @gow1 000e7120
void press_sound(const void* tmpl, const char* name, void* actor) {
    (void)tmpl;
    auto* a = static_cast<u8*>(actor);
    ObjClass* c1 = g_006cffd0[1];
    auto* lvl = ptr<ObjClass>(u32(fld<be<u32>>(c1->vt->slot_50(c1, ptr<ObjHdr>(u32(fld<be<u32>>(a, 4)))), 0x88)));
    ObjClass* world = engine::world_class();
    const u32 cur = world->vt->slot_48(world);
    bool pushed = false;
    if (cur != addr_of(lvl)) {
        pushed = true;
        ObjClass* c = engine::obj_class_of(&lvl->hdr);
        c->vt->slot_40(c, &lvl->hdr);
    }
    if (void* snd = engine::find_named(name))
        engine::c26_obj_play(ptr<engine::C26Obj>(u32(fld<be<u32>>(a, 0x18c))), addr_of(snd));
    if (pushed) {
        world = engine::world_class();
        world->vt->slot_44(world);
    }
}

// @gow1 000e726c
void timed_press_tmpl_free(void* p) { mem::pool_free(ps().timed_pool.get(), p); }

// @gow1 000e729c
void repeat_press_tmpl_free(void* p) { mem::pool_free(ps().repeat_pool.get(), p); }

// @gow1 000e74c0
void scr_reset_hud(C4Obj* o) {
    game::prompt_set(3, -1);
    o->delay = -1;
}

namespace {

// @gow1 000e7500
void repeat_press_run(C4Obj* o) {
    u8* obj = handle_obj(fld<be<u32>>(o, 0x60));
    u8* ctl = vcall<u8*>(obj, 12);
    PressStatics& s = ps();
    const u32 ph = s.partner;
    if (ph & 0xe0000000) return;
    const u32 e = addr_of(g_0053a6b4.get()) + 8 + (ph & 0x1ff) * 12;
    if (u32(*ptr<be<u32>>(e)) != ph) return;
    u8* partner = ptr<u8>(u32(*ptr<be<u32>>(e + 8)));
    const f32 before = s.progress;
    u8* pad = player_pad();
    u32 pressed = pad_pressed(pad);
    if (!partner) return;
    if (auto_qte() && (g_auto_qte_frames++ % 10) == 0) pressed |= 1u << (u32(u16(reinterpret_cast<const RepeatPress*>(s.repeat.get())->button)) & 31);
    const f32 dt = g_0052b750;
    s.total = f32(s.total) + dt;
    auto* t = reinterpret_cast<const RepeatPress*>(s.repeat.get());
    const u32 b = u16(t->button);
    f32 p;
    if (pad_bit(pressed, b)) {
        // PC: a press counts at least one 60 Hz frame's worth, so the mash can be won unlocked (issue #2)
        const f32 step = f32(t->forward) * 60.0f * (dt < 1.0f / 60.0f ? 1.0f / 60.0f : dt);
        const f32 force = f32(pad[b + 0x10]) / 255.0f;
        p = std::fmaf(step, 1.0f - (1.0f - force * force) * f32(t->pressure), before);
        if (f32(s.idle) < f32(t->quick_penalty)) p = p - step * (1.0f - f32(s.idle) / f32(t->quick_penalty));
        s.idle = 0.0f;
        // PC: a shorter press frame's remainder is taken off the next frames, so mashing matches 60 FPS (issue #2)
        g_press_hold = dt < 1.0f / 60.0f ? 1.0f / 60.0f - dt : 0.0f;
    } else {
        f32 d = dt;
        if (g_press_hold > 0.0f) {
            const f32 use = g_press_hold < d ? g_press_hold : d;
            g_press_hold -= use;
            d -= use;
        }
        const f32 back = f32(t->push_back) * -60.0f;
        s.idle = d + f32(s.idle);
        p = std::fmaf(back, d, before);
    }
    if (p < 0.0f) {
        p = 0.0f;
        s.progress = 0.0f;
    } else {
        s.progress = p;
        if (!(p < 1.0f)) {
            if (std::getenv("GOWC_HITLOG")) std::fprintf(stderr, "repeatpress pass %u\n", u32(u16(t->pass_move)));
            both_play(ctl, partner, u16(t->pass_move));
            return;
        }
    }
    t = reinterpret_cast<const RepeatPress*>(s.repeat.get());
    if ((f32(s.idle) > f32(t->slip) || f32(s.total) > f32(t->total)) && u16(t->fail_move) != u16(t->pass_move)) {
        if (std::getenv("GOWC_HITLOG")) std::fprintf(stderr, "repeatpress fail %u\n", u32(u16(t->fail_move)));
        both_play(ctl, partner, u16(t->fail_move));
        return;
    }
    const f32 shown = std::fmaf(p - f32(s.shown), engine::pc_ease(t->damping), s.shown);   // PC: the damping is a share a 60 Hz frame
    s.shown = shown;
    u8* nav = vcall<u8*>(obj, 11);
    if (u32(fld<be<u32>>(nav, 0xb4)) == u32(s.clip_a)) stance_seek(nav, shown);
    u8* pnav = vcall<u8*>(partner, 11);
    if (u32(fld<be<u32>>(pnav, 0xb4)) != u32(s.clip_b)) return;
    stance_seek(pnav, shown);
}

// @gow1 000e790c
void repeat_press_release(C4Obj* o) {
    u8* obj = handle_obj(fld<be<u32>>(o, 0x60));
    if (!obj) return;
    auto* t = reinterpret_cast<const RepeatPress*>(ps().repeat.get());
    if (t->master[0]) play_named_clip(obj, t->master);
}

}

// @gow1 000e7a54
void scr_timed_press(C4Obj* o) {
    u8* obj = handle_obj(fld<be<u32>>(o, 0x60));
    PressStatics& s = ps();
    o->release = timed_press_fail;
    auto* t = reinterpret_cast<const TimedPress*>(
        vfs::template_instance(g_00561f0c.get(), u16(s32(fld<be<u32>>(o, 0x68))), true));
    s.failed = 0;
    s.step = 0;
    s.last_zone = 0;
    s.misses = 0;
    s.timed = reinterpret_cast<u8*>(const_cast<TimedPress*>(t));
    const u16 choice = t->button;
    switch (choice) {
    case 0xfb: s.button = kButtons[engine::rng_below(&engine::g_rng, 10)]; break;
    case 0xfc: s.button = kButtons[engine::rng_below(&engine::g_rng, 6) + 4]; break;
    case 0xfd: s.button = kButtons[engine::rng_below(&engine::g_rng, 4) + 4]; break;
    case 0xfe: s.button = kButtons[engine::rng_below(&engine::g_rng, 2) + 8]; break;
    case 0xff: s.button = kButtons[engine::rng_below(&engine::g_rng, 4)]; break;
    default: s.button = choice; break;
    }
    const u16 b = s.button;
    switch (b) {
    case 6: game::prompt_set(3, 0); s.button = b; s.wrong = 0xb0; break;
    case 4: game::prompt_set(3, 1); s.button = b; s.wrong = 0xe0; break;
    case 5: game::prompt_set(3, 2); s.button = b; s.wrong = 0xd0; break;
    case 7: game::prompt_set(3, 3); s.button = b; s.wrong = 0x70; break;
    case 0xf0: game::prompt_set(3, 4); s.wrong = 0; break;
    case 0xf1: game::prompt_set(3, 5); s.wrong = 0; break;
    case 0xf2: game::prompt_set(3, 6); s.wrong = 0; break;
    case 0xf3: game::prompt_set(3, 7); s.wrong = 0; break;
    case 0xf4: game::prompt_set(3, 8); s.wrong = 0; break;
    case 0xf5: game::prompt_set(3, 9); s.wrong = 0; break;
    default: break;
    }
    if (s.timed.get()[0x17]) press_sound(s.timed.get(), reinterpret_cast<const char*>(s.timed.get() + 0x17), obj);
    static const bool press_log = std::getenv("GOWC_HITLOG") != nullptr;
    if (press_log) std::fprintf(stderr, "presslog start btn %u\n", u32(u16(s.button)));
    g_auto_qte_frames = 0;
    o->run = timed_press_run;
}

namespace {

void timed_press_done(C4Obj* o, u8* obj, u32 release) {
    PressStatics& s = ps();
    if (s.timed.get()[0x2f]) press_sound(s.timed.get(), reinterpret_cast<const char*>(s.timed.get() + 0x2f), obj);
    game::prompt_set(3, -1);
    fld<be<u32>>(o, 0x30) = release;
    o->delay = -1;
}

// @gow1 000e7dc4
void timed_press_run(C4Obj* o) {
    u8* obj = handle_obj(fld<be<u32>>(o, 0x60));
    PressStatics& s = ps();
    const u32 b = u16(s.button);
    u8* pad = player_pad();
    const bool auto_now = auto_qte() && ++g_auto_qte_frames == 6;
    if (auto_now && b > 0xef) {
        timed_press_done(o, obj, 0);
        return;
    }
    if (b <= 0xef) {
        u32 pressed = pad_pressed(pad);
        if (auto_now) pressed |= 1u << (b & 31);
        if (pad_bit(pressed, b)) {
            timed_press_done(o, obj, 0);
            return;
        }
        if (!(u32(u16(s.wrong)) & pressed)) return;
        timed_press_fail(o);
        game::prompt_set(3, -1);
        fld<be<u32>>(o, 0x30) = 0;
        o->delay = -1;
        return;
    }
    const u32 zone = stick_zone(pad);
    const u8* seq = s.sequences[b - 0xf0];
    s8 step = s.step;
    bool fail = false;
    if (s.last_zone != u8(zone)) {
        if (seq[step] == u8(zone)) {
            step = s8(step + 1);
        } else {
            s.misses = s8(s.misses + 1);
            const s8 m = s.misses;
            if (step != 0 || m > s8(s.timed.get()[0x16])) {
                s.failed = 1;
                fail = true;
            }
        }
    }
    if (!fail && !s.failed) {
        if (step > 4 || seq[step] == 0xff) {
            timed_press_done(o, obj, u32(s32(s8(s.failed))));
            if (s.failed) fail = true;
        }
    } else {
        fail = true;
    }
    if (fail) game::prompt_set(3, -1);
    s.step = step;
    s.last_zone = u8(zone);
}

}

// @gow1 000e8094
void scr_repeat_press(C4Obj* o) {
    u8* obj = handle_obj(fld<be<u32>>(o, 0x60));
    u8* ctl = vcall<u8*>(obj, 12);
    u8* partner = handle_obj(fld<be<u32>>(ctl, 0x84));
    static const bool rp_log = std::getenv("GOWC_HITLOG") != nullptr;
    if (rp_log) std::fprintf(stderr, "repeatpress cmd partner %08x\n", addr_of(partner));
    if (!partner) return;
    u8* pctl = vcall<u8*>(partner, 12);
    u32 h = 0;
    u8* in = ptr<u8>(u32(fld<be<u32>>(obj, 4)));
    if (u8* ring = fld<bep<u8>>(in, 0xf4).get()) {
        for (u8* e = fld<bep<u8>>(ring, 0).get(); e != ring; e = fld<bep<u8>>(e, 0).get()) {
            if (!(u32(fld<be<u32>>(e, 8)) & 0xe0000000)) {
                h = fld<be<u32>>(e, 8);
                break;
            }
        }
    }
    if (rp_log) std::fprintf(stderr, "repeatpress hold %08x back %08x\n", h, u32(fld<be<u32>>(pctl, 0x84)));
    if (h != u32(fld<be<u32>>(pctl, 0x84))) return;
    PressStatics& s = ps();
    s.repeat = reinterpret_cast<u8*>(vfs::template_instance(g_00561f1c.get(), u16(s32(fld<be<u32>>(o, 0x68))), true));
    s.idle = 0.0f;
    s.total = 0.0f;
    s.progress = 0.0f;
    s.shown = 0.0f;
    s.partner = u32(fld<be<u32>>(ctl, 0x84));
    g_auto_qte_frames = 0;
    g_press_hold = 0.0f;
    u8* nav = vcall<u8*>(obj, 11);
    s.clip_a = u32(fld<be<u32>>(nav, 0xb4));
    stance_rate(nav, 0.0f);
    stance_seek(nav, 0.0f);
    u8* pc = vcall<u8*>(partner, 12);
    u8* play = fld<bep<u8>>(pc, 0x5c).get();
    f32 len = 0.0f;
    if (u8* clip = fld<bep<u8>>(play, 0x3c).get()) len = fld<be<f32>>(clip, 0x1c);
    const f32 k = f32(fld<be<f32>>(play, 0xc)) / len;
    if (rp_log) std::fprintf(stderr, "repeatpress k %.2f\n", k);
    if (k > 0.0f && (k >= 1.0f || k >= 0.5f)) return;
    u8* pnav = vcall<u8*>(partner, 11);
    s.clip_b = u32(fld<be<u32>>(pnav, 0xb4));
    stance_rate(pnav, 0.0f);
    stance_seek(pnav, 0.0f);
    o->release = repeat_press_release;
    o->run = repeat_press_run;
    auto* t = reinterpret_cast<const RepeatPress*>(s.repeat.get());
    if (t->master[0]) play_named_clip(obj, t->master);
}

}
