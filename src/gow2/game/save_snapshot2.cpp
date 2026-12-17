#include <cstring>

#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"
#include "gow1/mem/heap.h"
#include "gowc/arena.h"

extern "C" {
extern gowc::u8 g_00578810[];
extern gowc::be<gowc::u32> g_00581910;
extern gowc::u8 g_005775b8[];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::u8 g_00570588[];
extern gowc::u8 g_00577c30[];
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_0058b930;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_0057675c, g_00576760, g_00576768, g_0057676c, g_00576770, g_00576774, g_00576778,
    g_0057677c, g_00576780, g_00576784, g_00576788, g_0057678c;
extern gowc::be<gowc::u32> g_cam_volumes_on2;   // 0x5434b8
extern gowc::be<gowc::u32> g_00577e1c;
extern gowc::be<gowc::u32> g_00577ea0;
extern gowc::be<gowc::u32> g_00576738;
extern gowc::be<gowc::u32> g_005761c8;
extern gowc::be<gowc::u32> g_00575194, g_00575198, g_0057519c, g_005751a0, g_005751a4, g_005751a8, g_005751ac,
    g_005751b0, g_005751b4, g_005751b8, g_005751bc;
}

namespace gowc::orb {
void orbs_pending_points2(be<f32>* health, be<f32>* magic, be<f32>* rage, be<f32>* red);   // 0xc4148
}
namespace gowc::game {
struct FollowVols2;
void stream_write2(const void* src, u32 n);   // 0xca964
void player_state_restore2(const u8* src);   // 0x95224
void follow_cam_reset2(u8* s, const u8* rec);   // 0x597ec
void music_restore2(const u8* snap);   // 0xcd57c
void controls_lock_set2(s32 which, s32 on);   // 0x4475c
void prompt_queue_show2(s32 id, f32 t, u32, s32 kind);   // 0xb40a4
void prompt_queue_held2(s32 id, s32 a, s32 b, s32 c);    // 0xb3ffc
void prompt_queue_note2(s32 id, s32 kind);               // 0xb4054
void game_music_volume_set2(u8* g, s32 v);               // 0x33cd4
void game_sound_volume_set2(u8* g, s32 v);               // 0x33c84
void game_vibration_set2(u8* g, s32 v);                  // 0x33c08
void game_widescreen_set2(u8* g, s32 on);                // 0x33ba0
void game_sound_mode_set2(u8* g, s32 v);                 // 0x33b64
}
extern "C" gowc::game::FollowVols2 g_follow_vols2;   // 0x576c6c

namespace gowc::game {

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* gbl_table(u32 off) {
    u8* field = p8(u32(g_00576790) + off);
    const s32 o = s32(u32(w(field, 0)));
    return o ? field + (o >> 12) : nullptr;
}

constexpr bool kStatKept[22] = {true,  true, false, false, true,  true,  true,  true, true, false, true,
                                true, false, false, false, true, true, true, true, true, true, true};

u8* snap(u32 off) { return g_00578810 + off; }
}

// @gow2 00094f34
void player_state_snapshot2(u8* dst) {
    u8* hs = g_005775b8;
    u8* c = p8(w(p8(u32(g_00577968)), 4));
    w(hs, 0x58) = 0u;
    u8 s[0xa0];
    std::memcpy(s, hs, 0xa0);   // @lib gow2 0036ade0 memcpy
    be<f32> health, magic, rage, red;
    orb::orbs_pending_points2(&health, &magic, &rage, &red);
    f32 h = f32(f(c, 0x170)) + f32(health);
    if (!(h < f32(f(c, 0x174)))) h = f(c, 0x174);
    f(s, 0x5c) = h;
    f32 m = f32(f(s, 0x60)) + f32(magic);
    const f32 mmax = f32(s16(at<be<u16>>(gbl_table(4), u32(hs[0x87]) * 2)));
    if (!(m < mmax)) m = mmax;
    f(s, 0x60) = m;
    f32 r = f32(f(s, 0x64)) + f32(rage);
    const f32 rmax = f32(s16(at<be<u16>>(gbl_table(8), u32(hs[0x88]) * 2)));
    if (!(r < rmax)) r = rmax;
    f(s, 0x64) = r;
    u32 orbs = u32(s64(f32(red))) + u32(w(s, 0x70));
    if (orbs > 999998u) orbs = 999999u;
    w(s, 0x70) = orbs;
    std::memcpy(s, c + 0x10, 0x40);
    w(s, 0x48) = u32(w(c, 0x168)) & 0xffff7bffu;
    w(s, 0x4c) = u32(w(c, 0x16c)) & ~0xcu;
    std::memmove(dst, s, 0xa0);   // @lib gow2 0036b3a4 memmove
}

// @gow2 0005de64
void cam_mode_snapshot2(u8* mode, u8* dst) {
    u8* def = p8(w(mode, 0x4c));
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(w(def, 0x18)))));
    char name[0x18];
    std::strncpy(name, reinterpret_cast<const char*>(p8(w(p8(w(lvl, 0x88)), 0x34)) + 0x34), 0x18);   // @lib gow2 00372eec strncpy
    name[0x17] = 0;
    std::memcpy(dst + 0x18, name, 0x18);
    std::strncpy(name, reinterpret_cast<const char*>(p8(w(def, 0x1c)) + 0x74), 0x18);
    name[0x17] = 0;
    std::memcpy(dst, name, 0x18);
    std::memcpy(dst + 0x30, mode + 0x90, 0x40);
    f(dst, 0x70) = f32(f(mode, 0x54));
}

// @gow2 00056cc8
void follow_cam_snapshot2(u8* dst) {
    w(dst, 4) = 0u;
    w(dst, 0) = u32(g_cam_volumes_on2);
    u8* st = p8(w(reinterpret_cast<u8*>(&g_follow_vols2), 0));
    for (u32 b = w(st, 0xa4); b; b = w(p8(b), 0)) {
        const u32 n = w(dst, 4);
        w(dst, 4) = n + 1;
        u8* e = dst + 0x10 + n * 0x80;
        cam_mode_snapshot2(p8(w(p8(b), 0x14)), e);
        f(e, 0x74) = f32(f(p8(b), 0xc));
    }
}

// @gow2 000cb630
void music_channel_snapshot2(const u8* c, u8* dst) {
    if (c[0x55] == 0) {
        dst[0] = 0;
        for (u32 o = 0x18; o < 0x48; o += 4) f(dst, o) = 0.0f;
        dst[0x50] = 0;
        w(dst, 0x48) = 0u;
        w(dst, 0x4c) = 0u;
        return;
    }
    std::memcpy(dst, c + 0x3c, 0x18);
    std::memcpy(dst + 0x18, c + 0x0c, 0x30);
    std::memcpy(dst + 0x48, c, 8);
    dst[0x50] = c[0x54];
}

// @gow2 000cb724
void music_player_snapshot2(const u8* p, u8* dst) {
    std::memcpy(dst + 0xa8, p + 0xd8, 4);
    music_channel_snapshot2(p, dst);
    music_channel_snapshot2(p + 0x6c, dst + 0x54);
    std::memcpy(dst + 0xac, p + 0xdc, 0x10);
    std::memcpy(dst + 0xbc, p + 0xf0, 0x28);
}

// @gow2 000cb800
void music_snapshot2(u8* dst) { music_player_snapshot2(p8(u32(g_0058b930)), dst); }

// @gow2 00018894
void script_state_snapshot2(u8* dst) { std::memmove(dst, g_00570588 + 0x14c, 0x1cc); }

// @gow2 000b4a6c
void flow_state_snapshot2(u8* dst) { std::memmove(dst, g_00577c30 + 4, 0x98); }

// @gow2 000442fc
u32 play_switches2() {
    u32 r = u32(g_0057675c) != 0 ? 1u : 0u;
    if (u32(g_00576760) != 0) r |= 2u;
    return r & 3u;
}

// @gow2 00044354
void play_state_snapshot2(u8* dst) {
    w(dst, 0) = u32(g_00576768);
    dst[4] = u8(play_switches2());
    dst[5] = u8(u16(g_005434a0));
    const be<u32>* words[9] = {&g_0057676c, &g_00576770, &g_00576774, &g_00576778, &g_0057677c,
                               &g_00576780, &g_00576784, &g_00576788, &g_0057678c};
    for (u32 i = 0; i < 9; ++i) dst[6 + i] = u8(u32(*words[i]));
}

// @gow2 0002f7c0
void game_options_snapshot2(u8* g, u8* dst) {
    dst[0] = u8(u32(w(g, 0x3a4)));
    dst[1] = u8(u32(w(g, 0x3a8)));
    dst[2] = u8(u32(w(g, 0x3ac)));
    dst[9] = u8(u32(w(g, 0x3b0)));
    dst[3] = u8(u32(w(g, 0x3b4)));
    dst[4] = u8(u32(w(g, 0x3c0)));
    dst[5] = u8(u32(w(g, 0x3bc)));
    dst[6] = u8(u32(w(g, 0x22c)));
    dst[7] = u8(u32(w(g, 0x224)));
    dst[8] = u8(u32(w(g, 0x208)));
    w(dst, 0x20) = u32(w(g, 0x14));
    w(dst, 0x24) = u32(w(g, 0x18));
    w(dst, 0x28) = u32(w(g, 0x1c));
    w(dst, 0x2c) = u32(w(g, 0x1f3c));
    w(dst, 0x30) = u32(w(g, 0x1f40));
    w(dst, 0x34) = u32(w(g, 0x1f44));
    w(dst, 0x38) = u32(w(g, 0x1f48));
    if (g_00577c30[0x79] != 0xff) {
        w(dst, 0x1c) = 0u;
        w(dst, 0x10) = 0u;
        w(dst, 0xc) = 0u;
        w(dst, 0x14) = 0u;
        w(dst, 0x18) = 0u;
        return;
    }
    w(dst, 0xc) = u32(w(g, 0x1f9c));
    f(dst, 0x10) = f32(f(g, 0x1fb0));
    w(dst, 0x14) = u32(w(g, 0x1fc4));
    w(dst, 0x18) = u32(w(g, 0x1fa0));
    w(dst, 0x1c) = u32(w(g, 0x1fa4));
}

// @gow2 000ce18c
void stats_snapshot2(u8* dst) {
    w(dst, 0) = 3u;
    u8* out = dst + 4;
    for (u32 i = 0; i < 22; ++i) {
        if (!kStatKept[i]) continue;
        w(out, 0) = u32(w(reinterpret_cast<u8*>(&g_0058b930) + 4, i * 4));
        out += 4;
    }
}

// @gow2 000cab5c
void save_snapshot_write2() {
    player_state_snapshot2(snap(0x8830));
    follow_cam_snapshot2(snap(0x88d0));
    music_snapshot2(snap(0x8ce0));
    script_state_snapshot2(snap(0x8dc8));
    flow_state_snapshot2(snap(0x8f98));
    play_state_snapshot2(snap(0x9030));
    game_options_snapshot2(p8(u32(g_005761f4)), snap(0x9040));
    stats_snapshot2(snap(0x9080));
    stream_write2(snap(0x8830), 0xa0);
    stream_write2(snap(0x88d0), 0x410);
    stream_write2(snap(0x8ce0), 0xe4);
    stream_write2(snap(0x8dc8), 0x1cc);
    stream_write2(snap(0x8f98), 0x98);
    stream_write2(snap(0x9030), 0x10);
    stream_write2(snap(0x9040), 0x3c);
    stream_write2(snap(0x9080), 0x80);
    g_00581910 = u32(g_00576768);
}

// @gow2 00059ce4
void follow_cam_restore2(const u8* src) { follow_cam_reset2(p8(u32(w(&g_follow_vols2, 0))), src); }

// @gow2 00017c44
void script_requests_clear2() {
    be<u32>* words[10] = {&g_00575194, &g_00575198, &g_0057519c, &g_005751a0, &g_005751a4,
                          &g_005751a8, &g_005751ac, &g_005751b0, &g_005751b4, &g_005751b8};
    for (be<u32>* p : words) *p = 0u;
}

// @gow2 0001bd9c
void script_state_restore2(const u8* src) {
    script_requests_clear2();
    u8 seen[0x190];
    u16 seen_n = 0;
    if (u32(g_00577e1c) == 0) {
        seen_n = *reinterpret_cast<be<u16>*>(g_00570588 + 0x186);
        std::memmove(seen, g_00570588 + 0x188, 0x190);
    }
    std::memmove(g_00570588 + 0x14c, src, 0x1cc);
    if (u32(g_00577e1c) == 0) {
        *reinterpret_cast<be<u16>*>(g_00570588 + 0x186) = seen_n;
        std::memmove(g_00570588 + 0x188, seen, 0x190);
    }
    if (g_00570588[0x172] == 0) return;
    const u32 heap = g_00576738;
    g_005751bc = heap;
    if (s32(mem::heap_largest_free(ptr<mem::Heap>(heap), 8)) <= 0x34b44f) return;
    g_005751ac = 0u;
    g_005751a8 = 1u;
}

// @gow2 000b4a0c
void flow_state_restore2(const u8* src) {
    std::memmove(g_00577c30 + 4, src, 0x98);
    w(g_00577c30, 0x74) = addr_of(g_00577c30 + 4);
    w(g_00577c30, 0) = 0u;
    w(g_00577c30, 0x8c) = 0u;
    w(g_00577c30, 0x88) = 0u;
    w(g_00577c30, 0x84) = 0u;
}

// @gow2 000447c4
void play_switches_set2(u32 bits) {
    for (s32 i = 0; i < 2; ++i) controls_lock_set2(i, s32((bits >> i) & 1));
}

// @gow2 00044814
void play_state_restore2(const u8* src) {
    play_switches_set2(src[4]);
    if (u32(g_00577e1c) != 0) {
        g_00577ea0 = 0u;
        g_00576768 = u32(*reinterpret_cast<const be<u32>*>(src));
        w(p8(u32(g_005761f4)), 0x20c) = u32(src[0xe]);
        w(p8(u32(g_005761f4)), 0x228) = u32(src[0xe]);
    }
    g_005434a0 = u16(u32(g_00577ea0) != 0 ? 0 : src[5]);
    be<u32>* words[9] = {&g_0057676c, &g_00576770, &g_00576774, &g_00576778, &g_0057677c,
                         &g_00576780, &g_00576784, &g_00576788, &g_0057678c};
    for (u32 i = 0; i < 9; ++i) *words[i] = u32(src[6 + i]);
}

// @gow2 00033d24
void game_options_restore2(u8* g, const u8* src) {
    auto rs = [src](u32 off) { return s32(*reinterpret_cast<const be<s32>*>(src + off)); };
    if (u32(g_00577e1c) == 0) {
        if (rs(0xc) != 0)
            prompt_queue_show2(rs(0xc), f32(*reinterpret_cast<const be<f32>*>(src + 0x10)), 0, rs(0x14));
        else if (rs(0x18) != 0)
            prompt_queue_note2(rs(0x18), rs(0x14));
        else if (rs(0x1c) != 0)
            prompt_queue_held2(rs(0x1c), rs(0x14), rs(0x20), rs(0x24));
    } else {
        game_music_volume_set2(g, s32(src[0]));
        game_sound_volume_set2(g, s32(src[1]));
        game_vibration_set2(g, s32(src[2]));
        w(g, 0x3b0) = u32(src[9]);
        game_widescreen_set2(g, s32(src[3]));
        w(g, 0x3c0) = u32(src[4]);
        game_sound_mode_set2(g, s32(src[5]));
        w(g, 0x22c) = u32(src[6]);
        for (u32 i = 0; i < 4; ++i) w(g, 0x1f3c + 4 * i) = u32(*reinterpret_cast<const be<u32>*>(src + 0x2c + 4 * i));
    }
    w(g, 0x224) = u32(src[7]);
    w(g, 0x208) = u32(src[8]);
    w(g, 0x1fec) = 0u;
    w(g, 0x220) = u32(s32(s16(u16(g_005434a0))));
    g_005761c8 = 0u;
}

// @gow2 000ce1d8
void stats_restore2(const u8* src) {
    if (u32(*reinterpret_cast<const be<u32>*>(src)) != 3) return;
    const auto* in = reinterpret_cast<const be<u32>*>(src + 4);
    auto* stats = reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(&g_0058b930) + 4);
    const bool load = u32(g_00577e1c) != 0;
    for (u32 i = 0; i < 22; ++i) {
        if (!kStatKept[i]) continue;
        const u32 v = *in++;
        if (!load) {
            if (i > 1) stats[i] = v;
            continue;
        }
        stats[i] = v;
        if (i == 1) {
            stats[2] = v + 1;
            i = 2;
        }
    }
}

// @gow2 000caac8
void save_snapshot_restore2() {
    player_state_restore2(snap(0x8830));
    follow_cam_restore2(snap(0x88d0));
    music_restore2(snap(0x8ce0));
    script_state_restore2(snap(0x8dc8));
    flow_state_restore2(snap(0x8f98));
    play_state_restore2(snap(0x9030));
    game_options_restore2(p8(u32(g_005761f4)), snap(0x9040));
    stats_restore2(snap(0x9080));
}

}
