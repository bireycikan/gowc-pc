#include "gow1/engine/name_hash.h"
#include "engine/platform/movie.h"
#include <cstdlib>
#include <cstring>
#include <cstdio>

#include "gowc/arena.h"
#include "gow1/platform/media.h"
#include "sdk/libc.h"
#include "gow1/mem/heap.h"
#include "gow2/game/c4_handle2.h"
#include "gow2/game/level_system2.h"
#include "gow2/harness/harness_gow2.h"
#include "platform/harness/harness.h"

namespace gowc::harness {
// PC: runtime variable form of GOWC_MOVIE_SKIP
Var g_var_movie_skip("movie_skip", "GOWC_MOVIE_SKIP", "allow skipping any movie");
}

namespace {
const bool g_var_movie_skip_env = [] {
    // PC: match old GOWC_MOVIE_SKIP predicate (first char == '1')
    if (const char* s = std::getenv("GOWC_MOVIE_SKIP"); s && *s)
        gowc::harness::g_var_movie_skip.set(s[0] == '1' ? 1 : 0);
    return true;
}();
}

extern "C" {
extern gowc::u8 g_00570588[0x364];
extern gowc::u8 g_005706cc[];
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::be<gowc::u32> g_00575248, g_00575254, g_005752b4, g_005752b8;
extern gowc::be<gowc::u32> g_005751a8, g_005751ac, g_005751bc, g_005752c4, g_00575314;
extern gowc::u8 g_005761f8[0x638];

extern gowc::be<gowc::u32> g_008223e4;
extern gowc::be<gowc::u32> g_00575198;
extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_005752c0;
extern gowc::be<gowc::u32> g_00575190;
extern gowc::be<gowc::u32> g_005752e4;
extern gowc::be<gowc::s32> g_005753dc;
extern char g_0058cbb4[0x2c];
extern gowc::u8 g_0058cbe0[2];
extern gowc::be<gowc::u32> g_00575194;
extern gowc::be<gowc::u32> g_0057519c;
extern gowc::be<gowc::u32> g_005751a0;
extern gowc::be<gowc::s32> g_005751a4;
extern gowc::be<gowc::u32> g_005751b0;
extern gowc::be<gowc::s32> g_005751b4;
extern gowc::be<gowc::s32> g_005751b8;
extern gowc::be<gowc::f32> g_00575268;
extern gowc::be<gowc::u32> g_005752d4;
extern gowc::be<gowc::u32> g_005708e4, g_005708e8;
extern char g_005753c8[0x14];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_0057623c;
extern gowc::be<gowc::u32> g_0057664c;
extern gowc::be<gowc::u32> g_00576860;
extern gowc::be<gowc::u32> g_0057678c;
extern const gowc::be<gowc::s32> g_004b9930[];
extern gowc::u8 g_00543398[0xa4];        // +0xa0
extern gowc::be<gowc::u32> g_0054ed08;
}

namespace gowc::game {
void game_flow_death_start2(s32 kind);   // 0xb71d4
void game_flow_save_ask2(s32 kind);      // 0xb6fd4
}
namespace gowc::engine {
struct C4Obj;
using C4Fn = void(C4Obj*);
void script_type_register_run(const char* name, C4Fn* run);   // 0x2504f0
}

namespace gowc::game {

void script_time_set2(f32 t);   // 0x17980
void level_swap_request_run2();   // 0x2c224
void script_requests_clear2();   // 0x17c44
s32 checkpoint_save2();   // 0xcb2f4
void checkpoint_reach2(s32 id);   // 0xcb508

void scr_entities_run2(u8* o);   // 0x215d0
void script_movie_cancel2();     // 0x18030
void game_flow_to_death2();      // 0xb7b20

void script_entities_frame2();   // 0x21f2c

namespace {
be<u32>& word(u8* b, u32 off) { return *reinterpret_cast<be<u32>*>(b + off); }
u32 make_pool(u32 size, u32 count, u32 grow) { return addr_of(mem::pool_create(mem::heap_current(), size, count, grow, 8)); }
}

// @gow2 00017e08
s32 script_movie_seen2(const char* name, s32 add) {
    if (sdk::strnicmp(name, "Bonus", 5) == 0) return 1;
    const u32 h = engine::name_hash(name, 0);
    auto& count_word = *reinterpret_cast<be<u16>*>(g_00570588 + 0x186);
    auto* seen = reinterpret_cast<be<u32>*>(g_00570588 + 0x188);
    const u16 count = count_word;
    for (u32 i = 0; i < count; ++i)
        if (u32(seen[i]) == h) return 1;
    if (add == 0) return 0;
    count_word = u16(count + 1);
    seen[count] = h;
    return 0;
}

// @gow2 00014e58
void script_counters_reset2() {
    u8* v = g_005706cc;
    for (int i = 0; i < 4; ++i) {
        word(v, 0x8 + 4 * i) = 0;
        word(v, 0x18 + 4 * i) = 0;
        v[0x28 + i] = 0;
    }
}

void script_level_changed2(s32 slot, s32 arg);   // 0x2c7dc
void visited_levels_reset2();   // 0xf4410

// @gow2 0002db38
void script_entities_init2() {
    c4_handle_spawn2(0x1000, reinterpret_cast<void*>(script_entities_frame2));
    g_00575200[2] = addr_of(mem::pool_create(mem::heap_current(), 0xa8, 0x20, 0x20, 0x10));
    g_00575200[1] = make_pool(0x1c, 0x10, 0x10);
    g_005752b8 = make_pool(0x0c, 0x10, 0x10);
    g_00575248 = make_pool(0x10, 0x20, 0x20);
    g_00575254 = make_pool(0x1c, 0x20, 0x10);
    g_00575200[14] = make_pool(0x20, 0x20, 0x20);
    g_005752b4 = make_pool(0x0c, 0x10, 0x10);
    g_00575200[0] = make_pool(0x40, 0x10, 0x10);
    g_00575200[13] = make_pool(0x40, 0x20, 0x20);
    g_00575200[12] = make_pool(0x40, 0x20, 0x20);
    g_00575200[11] = make_pool(0x28, 0x20, 0x20);
    g_00575200[10] = make_pool(0x18, 0x20, 0x20);
    g_00575200[9] = make_pool(0x18, 0x20, 0x20);
    g_00575200[8] = make_pool(0x10, 0x20, 0x20);
    g_00575200[7] = make_pool(0x10, 0x10, 0x10);
    g_00575200[6] = make_pool(0x24, 0x10, 0x10);
    g_00575200[5] = make_pool(0x20, 0x10, 0x10);
    g_00575200[4] = make_pool(0x1c, 0x10, 0x10);
    g_00575200[3] = make_pool(0x2c, 0x10, 0x10);
    engine::script_type_register_run("SCR_Entities", reinterpret_cast<engine::C4Fn*>(game::scr_entities_run2));
    g_005751ac = 0;
    g_005706cc[0x2c] = 0;
    g_00575314 = 0;
    g_005706cc[0x2d] = 0;
    g_005706cc[0x2e] = 0;
    g_005751bc = 0;
    g_005752c4 = 0;
    g_005751a8 = 0;
    word(g_005761f8, 0x554) = addr_of(reinterpret_cast<void*>(script_level_changed2));
    script_counters_reset2();
}

void handler_list_reset2();   // 0x19ff8

void front_end_start2();   // 0xb8904
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);   // 0x1fc8c

// @gow2 0002c3d8
void script_requests_run2() {
    if (u32(g_008223e4) != 0) return;
    if (u32(g_00575198) != 0) {
        visited_levels_reset2();
        handler_list_reset2();
        script_requests_clear2();
        script_movie_cancel2();
        return;
    }
    const s32 state = g_00577de8;
    if (!(state == 0xb || u32(state - 2) <= 5)) return;
    u8* v = g_005706cc;
    char* name = reinterpret_cast<char*>(v + 0x2e);
    if (u32(g_005751a0) != 0) {
        gowc::game::game_flow_to_death2();
        script_requests_clear2();
    }
    if (const s32 arg = g_005751a4; arg != 0) {
        game_flow_death_start2(arg);
        script_requests_clear2();
    }
    if (u32(g_005751a8) != 0) {
        const u32 stage = g_005751ac;
        if (stage == 1) {
            if (u8(media::movie_reading()) != 0) g_005751ac = u32(g_005751ac) + 1;
        } else if (stage == 2) {
            if (v[0x2c] != 0) {
                // PC: test option GOWC_MOVIE_SKIP=1 / harness var movie_skip: every movie may be skipped
                const bool skippable = u32(g_005752c4) != 0 || u32(g_0057678c) != 0 || script_movie_seen2(name, 1) != 0 ||
                                       bool(gowc::harness::g_var_movie_skip);
                media::movie_set_skippable(skippable ? 1 : 0);
                media::movie_play(0);
                if (u32 player = g_00577968; player != 0) {
                    std::strncpy(g_005753c8, name, 0x13);
                    g_005753c8[0x13] = 0;
                    const u32 inst = *ptr<be<u32>>(u32(*ptr<be<u32>>(player + 4)) + 4);
                    script_event_post2(0x1f5, addr_of(g_005753c8), 0, 0, inst);
                }
                name[0] = 0;
                g_005751ac = 0;
                g_005708e4 = u32(g_005708e8);
                v[0x2c] = 0;
                v[0x2d] = 0;
                g_005751bc = 0;
                g_005751a8 = 0;
            }
        } else if (stage == 0) {
            if (sdk::stricmp(name, "IntroHUD") != 0 || u32(g_0057623c) == 0) {
                s32 e = 0;
                const u32 bits = *ptr<be<u32>>(u32(g_0057664c) + 0x24);
                if (bits & 2) e = ((bits ^ 8) >> 3) & 1;
                media::movie_start2(name, g_005751bc, u32(s32(g_004b9930[v[0x2d]])), u32(g_00576860) == 1 ? 1 : 0, u32(e));
                g_005751ac = u32(g_005751ac) + 1;
            }
        }
    }
    if (u32(g_005751b0) != 0) {
        if (u32 player = g_00577968; player != 0 && u32(g_005752d4) == 0) {
            const u32 actor = *ptr<be<u32>>(player + 4);
            const u32 st = *ptr<be<u32>>(actor + 0x168);
            if ((st & (2 | 4 | 8 | 0x1000 | 0x400 | 0x8000 | 0x10)) == 0 &&
                !(f32(*ptr<be<f32>>(actor + 0x170)) <= 0.0f)) {
                g_0054ed08 = u32(*reinterpret_cast<be<u32>*>(g_00543398 + 0xa0));
                checkpoint_save2();
                script_time_set2(g_00575268);
                g_005751b0 = 0;
            }
        }
    }
    if (u32(g_0057519c) != 0) {
        script_requests_clear2();
        front_end_start2();
    }
    if (const s32 id = g_005751b4; id != 0) {
        checkpoint_reach2(id);
        script_requests_clear2();
    }
    if (const s32 arg = g_005751b8; arg != 0) {
        game_flow_save_ask2(arg);
        g_005751b8 = 0;
    }
    if (u32(g_00575194) != 0) level_swap_request_run2();
}

void level_slot_activate2(s32 slot);   // 0x41c48
s32 level_load_pair2(const char* a, const char* b, s32 arg);   // 0x3f684

// @gow2 0002c7dc
void script_level_changed2(s32 slot, s32 arg) {
    if (arg == 1) {
        g_005752c0 = u32(arg);
        if (u32(g_00575190) == 0) return;
        level_swap_request_run2();
        return;
    }
    if (u32(arg) < 1) {
        g_005752c0 = 0;
        level_slot_activate2(slot);
        return;
    }
    if (arg == 3) {
        g_005752c0 = 0;
        if (u32(g_005751bc) != 0) g_005751a8 = 1;
        return;
    }
    if (arg != 2) return;
    const char* names[2] = {g_0058cbb4, g_0058cbb4 + 0x14};
    for (;;) {
        g_005753dc = s32(g_005753dc) - 1;
        if (s32(g_005753dc) <= 0) break;
        if (level_load_pair2(names[0], names[1], 2) == 0) return;
    }
    LevelSystem2& g = level_system2();
    bool held = false;
    for (u32 i = 0; i < 2 && !held; ++i) {
        const LevelSlot2* l = g.levels[i].get();
        if ((u32(l->flags) & kSlot2Loading) && l != nullptr && sdk::stricmp(names[i], l->name) == 0) held = true;   // @lib gow2 00373190 stricmp
    }
    u8 on[2];
    on[held ? 0 : 1] = g_0058cbe0[0];
    on[held ? 1 : 0] = g_0058cbe0[1];
    be<s32>& pick = *reinterpret_cast<be<s32>*>(g_00543398 + 0x50);
    if (s32 p = pick; p >= 0) {
        if (!held) pick = 1 - p;
        g_005752c0 = 1;
    }
    if ((u32(g.levels[0]->flags) & kSlot2Loaded) && on[0] != 0) level_slot_activate2(0);
    if ((u32(g.levels[1]->flags) & kSlot2Loaded) && on[1] != 0) level_slot_activate2(1);
    g_005752e4 = 1;
}

// @gow2 000f42d4
void level_pair_restore2(const char* names, const u8* on) {
    for (u32 i = 0; i < 2; ++i) {
        std::strcpy(g_0058cbb4 + 0x14 * i, names + 0x14 * i);   // @lib gow2 00372ad8 strcpy
        g_0058cbe0[i] = on[i];
    }
    g_005753dc = (names[0] == 0 || names[0x14] == 0) ? 1 : 2;
    script_movie_cancel2();
    const char* first = names[0] != 0 ? names : names + 0x14;
    if (level_load_pair2(first, nullptr, 2) != 0) script_level_changed2(0, 2);
}

}
