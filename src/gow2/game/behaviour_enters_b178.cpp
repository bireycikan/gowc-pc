#include "gowc/types.h"
#include <cstdio>
#include <cstdlib>
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_005775b8[0x3b4];
}

namespace gowc::engine {
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);    // 0xf99b4
}

namespace gowc::game {
u8* actor_make_body2(engine::Instance* in, u8* src);                 // 0x64574
void hero_magic_level_set2(u8* player, u32 level);                   // 0x89b34
void peg_mount_c12(u8* so, u32 arg, s16 mode, s16 v, u32 hash);     // 0x12bcd0

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
}

// @gow2 000f7be8
engine::HfsmState* beam_totter_enter_b178(engine::Behaviour* self, engine::Hfsm* h, engine::HfsmMsg*) {
    u8* b = reinterpret_cast<u8*>(self);
    u8* owner = p8(u32(w(h, 0x1c)));
    engine::ObjClass* c = engine::obj_class_by_index(1);
    u8* level = static_cast<u8*>(c->vt->slot_50(c, reinterpret_cast<engine::ObjHdr*>(owner)));
    const u32 snd = engine::level_find(p8(u32(w(level, 0x88))), "SND_BEAM_TOTTER_LP");
    w(b, 0x14) = snd;
    if (snd == 0) {
        w(b, 0x10) = 0u;
    } else {
        w(b, 0x10) = addr_of(actor_make_body2(reinterpret_cast<engine::Instance*>(owner), nullptr));
    }
    b[0x18] = 0;
    return reinterpret_cast<engine::HfsmState*>(b + 0xc);
}

// @gow2 000f9cf8
engine::HfsmState* pegasus_enter_b178(engine::Behaviour* self, engine::Hfsm* h, engine::HfsmMsg*) {
    u8* b = reinterpret_cast<u8*>(self);
    u8* d = reinterpret_cast<u8*>(engine::push_pull_data(h));
    u8* ps = b + 0x310;
    w(ps, 0x200) = 0u;
    w(ps, 0x1f0) = 0u;
    for (u32 o = 0x238; o >= 0x204; o -= 4) w(ps, o) = 0u;
    w(ps, 0x1fc) = 1u;
    w(ps, 0x1cc) = 0u;
    for (u32 o = 0x1ec; o >= 0x1d0; o -= 4) w(ps, o) = 0u;
    u8* a = b + 4;
    if (std::getenv("GOWC_SPAWNLOG"))   // PC: test aid
        std::fprintf(stderr, "pegasus: enter mode %d path %d\n", s32(s16(u16(at<be<u16>>(d, 0xc)))), s32(s16(u16(at<be<u16>>(d, 4)))));
    peg_mount_c12(a, addr_of(h) + 4, s16(u16(at<be<u16>>(d, 0xc))), s16(u16(at<be<u16>>(d, 4))), u32(w(d, 8)));
    if (u16(at<be<u16>>(d, 0xc)) != 0) {
        a[0x6cc] = 0xff;
        return reinterpret_cast<engine::HfsmState*>(b + 0x6e0);
    }
    if (a[0x6cc] == 0xff || d[0x18] == 0xff) a[0x6cc] = d[0x18];
    const u8 lv = g_005775b8[0x87];
    hero_magic_level_set2(p8(u32(g_00577968)), lv > 0 ? u32(lv) : 1u);
    u8* c = p8(u32(w(p8(u32(g_00577968)), 4)));
    w(c, 0x168) = (u32(w(c, 0x168)) & 0xffff0000u) | 0x4000u;
    return reinterpret_cast<engine::HfsmState*>(b + 0x6e0);
}

}
