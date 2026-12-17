#include "gow1/engine/c4_object.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::s32> g_0058dd1c;
extern gowc::u8 g_0058dd20[0x14];
extern gowc::be<gowc::u32> g_007eec74[];
}

namespace gowc::engine {
struct Actor;
void actor_set_164(Actor* a, f32 v);   // 0x62228
ObjClass* obj_class_by_index(u32 i);
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
void enemy_ai_seen2(u8* a, u32 h);                                    // 0x457a0
}

namespace gowc::game {
u8* hv_target2(u8* hv);                       // 0xe35a0
void hit_volumes_clear2(u8* hv);              // 0xe56a0
void hv_anims_follow2(u32 hv);                // 0xe7cdc
void actor_wake_tree2(u8* a);                 // 0x65eac
void anim_ctl_add_player2(u8* ctl, u8* player);   // 0xce2f0
void anim_ctl_reset2(u8* ac);                 // 0xcf5a4
void actor_sleep_tree2(u8* a);                // 0x65c4c

namespace {
be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }
be<u32>& slot(s32 i) { return *reinterpret_cast<be<u32>*>(g_0058dd20 + i * 4); }

u8* handle_obj(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? p8(w(e, 8)) : nullptr;
}
u32 first_handle(u8* a) {
    u8* list = p8(w(p8(w(a, 4)), 0xf4));
    if (!list) return 0;
    for (u8* n = p8(w(list, 0)); n != list; n = p8(w(n, 0)))
        if (!(u32(w(n, 8)) & 0xe0000000u)) return w(n, 8);
    return 0;
}
template <class R, class... A> R vslot(u8* o, u32 off, A... a) { return engine::vcall<R>(o, off / 4, a...); }
}

// @gow2 0012fcd0
void rider_wait_remove2(s32 i) {
    const s32 n = s32(g_0058dd1c) - 1;
    g_0058dd1c = n;
    slot(i) = 0u;
    if (n > i) {
        const s32 moves = i + 1 > n ? 1 : n - i;
        for (s32 k = 0; k < moves; ++k) slot(i + k) = u32(slot(i + k + 1));
    }
    slot(n + 1) = 0u;
}

// @gow2 0012fd60
u32 rider_slot28_zero2(u8* o) {
    if (!o) return 0;
    const s32 v = vslot<s32>(o, 0x70);
    const s32 s = v >> 31;
    return u32(((v ^ s) - s) - 1) >> 31;
}

// @gow2 0012ffac
s32 rider_wait_add2(u8* mount) {
    const u32 h = first_handle(mount);
    for (s32 i = 0; i < 4; ++i)
        if (u32(slot(i)) == h) return 1;
    const s32 n = g_0058dd1c;
    if (n > 3) return 0;
    g_0058dd1c = n + 1;
    slot(n) = h;
    return 1;
}

// @gow2 0013008c
void rider_mount2(u8* rider, u8* mount) {
    w(rider, 0x168) = (u32(w(rider, 0x168)) & 0xffff0000u) | 0x2000u;
    w(rider, 0x1b4) = mount ? first_handle(mount) : 0u;
    w(mount, 0x1b8) = first_handle(rider);
    u8* mctl = vslot<u8*>(mount, 0x34);
    u8* rctl = vslot<u8*>(rider, 0x34);
    anim_ctl_add_player2(mctl, p8(w(rctl, 0x90)));
    hit_volumes_clear2(p8(w(rider, 0x1c0)));
    anim_ctl_reset2(vslot<u8*>(rider, 0x34));
    hv_anims_follow2(w(mount, 0x1c0));
    const u32 slot20 = u32(g_007eec74[20]);
    const auto child20 = [&](u8* a) -> u8* {
        const u32 link = w(p8(w(a, 4)), 0xb8 + slot20 * 4);
        return link != 0 && link != 0x14 ? p8(link - 0x18) : nullptr;
    };
    u8* rc = child20(rider);
    u8* mc = child20(mount);
    const u32 cls = addr_of(engine::obj_class_by_index(20));
    const u32 set = u32(w(p8(u32(w(p8(cls), 0x24)) + u32(w(p8(cls), 0x44)) * 12), 0));
    const u32 lc_link = w(p8(set + u32(w(p8(cls), 0xd4)) * 4), 0);
    u8* lc = lc_link ? p8(lc_link - 4) : nullptr;
    if (!lc) return;
    u8* group = nullptr;
    for (u32 gl = w(lc, 0x24); gl != 0 && !group;) {
        u8* g = gl != 8 ? p8(gl - 0xc) : nullptr;
        gl = w(p8(gl), 0);
        if (!g) continue;
        for (u32 ml = w(g, 0x24); ml != 0; ml = w(p8(ml), 0))
            if ((ml != 8 ? p8(ml - 0xc) : nullptr) == rc) {
                group = g;
                break;
            }
    }
    if (!group) return;
    be<u32>& head = w(group, 0x24);
    be<u32>& tail = w(group, 0x28);
    const auto unlink = [&](u32 l) {
        if (u32(w(p8(l), 4))) w(p8(u32(w(p8(l), 4))), 0) = u32(w(p8(l), 0));
        else head = u32(w(p8(l), 0));
        if (u32(w(p8(l), 0))) w(p8(u32(w(p8(l), 0))), 4) = u32(w(p8(l), 4));
        else tail = u32(w(p8(l), 4));
        w(p8(l), 4) = 0u;
        w(p8(l), 0) = 0u;
    };
    const u32 ml = mc ? addr_of(mc) + 0xc : 0u;
    const u32 rl = rc ? addr_of(rc) + 0xc : 0u;
    if (!ml) return;
    unlink(ml);
    if (rl) unlink(rl);
    if (u32(tail)) w(p8(tail), 0) = ml;
    else head = ml;
    w(p8(ml), 4) = u32(tail);
    tail = ml;
    if (!rl) return;
    w(p8(ml), 0) = rl;
    w(p8(rl), 4) = u32(tail);
    tail = rl;
}

// @gow2 00130e18
s32 rider_seek_mount2(u8* rider, u32 msg, s8 kind) {
    for (s32 i = s32(g_0058dd1c) - 1; i >= 0; --i) {
        const u32 h = slot(i);
        u8* m = handle_obj(h);
        if (!rider_slot28_zero2(m) || u32(w(m, 0x1c4)) == 0) {
            rider_wait_remove2(i);
            continue;
        }
        if (kind != -1) {
            u8* rec = p8(w(m, 8) + 8);
            const s32 rel = s32(u32(w(rec, 0)));
            u8* tmpl = rel ? rec + rel : nullptr;
            if (s8(tmpl[0xc]) != kind) continue;
        }
        rider_wait_remove2(i);
        if (msg == 0) {
            actor_wake_tree2(rider);
            rider_mount2(rider, m);
            return 1;
        }
        u8* ai = p8(w(rider, 0x1b0));
        engine::enemy_ai_seen2(ai, h);
        struct {
            be<u16> id;
            u8 _2[2];
            be<u32> kind, data, handle, zero;
        } note{};
        note.id = 0x401;
        note.kind = 9u;
        note.data = msg;
        note.handle = h;
        note.zero = 0u;
        engine::message_post2(engine::obj_class_by_index(19), p8(w(p8(w(ai, 4)), 4)), &note);
        w(m, 0x1b8) = rider ? first_handle(rider) : 0u;
        return 1;
    }
    return 0;
}

// @gow2 00130ca0
void scr_seek_rider2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* mount = handle_obj(w(o, 0x64));
    if (u8* rider = handle_obj(w(mount, 0x1b8))) {
        const u8* rm = handle_obj(w(rider, 0x1b4));
        const u32 on = rm == mount ? (u32(w(rider, 0x168)) >> 13) & 1 : 0u;
        if (hv_target2(p8(w(rider, 0x1c0))) == mount || on) {
            *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
            return;
        }
        w(mount, 0x1b8) = 0u;
    }
    if (rider_wait_add2(mount)) *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}

// @gow2 001305cc
void scr_attach_to_mount2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* rider = handle_obj(w(o, 0x64));
    if (!rider) return;
    u8* mount = hv_target2(p8(w(rider, 0x1c0)));
    if (rider_slot28_zero2(mount)) rider_mount2(rider, mount);
}

// @gow2 00131100
void scr_seek_mount2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* rider = handle_obj(w(o, 0x64));
    u32 msg = 0;
    if (u32 t = w(o, 0x6c)) {
        u8* at = p8(t + 0xc);
        const s32 rel = s32(u32(w(at, 0)));
        msg = rel ? addr_of(at) + u32(rel) : 0u;
    }
    const s8 kind = u32(w(o, 0x78)) ? s8(o[0x7f]) : s8(-1);
    if (!rider || handle_obj(w(rider, 0x1b4)) || rider_seek_mount2(rider, msg, kind))
        *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}

// @gow2 0012fe7c
void scr_kill_rider2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* m = handle_obj(w(o, 0x64));
    u8* r = m ? handle_obj(w(m, 0x1b8)) : nullptr;
    if (r) {
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(r), 0.0f);
        actor_sleep_tree2(r);
    }
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0xffff;
}

}
