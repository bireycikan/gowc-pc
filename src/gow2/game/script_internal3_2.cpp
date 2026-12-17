#include <bit>
#include <cstdio>
#include <cstdlib>

#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/game/script_entities.h"
#include "gow1/scream/plugin.h"
#include "gow2/game/level_system2.h"
#include "gow2/render/effects.h"
#include "gowc/types.h"
#include "sdk/libc.h"

namespace gowc {
void not_decompiled(u32 ps3_addr);
}
namespace gowc::engine { void list_entry_start_c14(u8* o, u32 a, u32 b, f32 v18, f32 v10, f32 v14); }   // 0x278794
namespace gowc::render {
u32 effect_find2(const char* name, engine::ObjClass* level);   // 0x278508
void render_effect_ramp_start2(RenderEffect* e, u32 owner, s32 key, f32 length, f32 ease_a, f32 ease_b);   // 0x278654
}

extern "C" {
extern gowc::be<gowc::u32> g_0058b930;
extern gowc::be<gowc::u32> g_00572178;
extern gowc::u8 g_005706cc[];
extern gowc::u8 g_0058cabc[];
extern gowc::be<gowc::u32> g_00575190;
extern gowc::be<gowc::u32> g_00575194;
extern gowc::be<gowc::u32> g_005752c0;
extern gowc::u8 g_00543398[0xa4];        // +0x50
extern gowc::be<gowc::u32> g_00575188;
extern gowc::be<gowc::f32> g_0057518c;
extern gowc::be<gowc::u32> g_005751b0;
extern gowc::be<gowc::f32> g_00575268;
extern gowc::be<gowc::f32> g_0057526c;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_005774f0;
extern gowc::be<gowc::u32> g_00576768;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_005752d8;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_005751a0;
extern gowc::be<gowc::u32> g_005751a4;
extern gowc::be<gowc::s32> g_005751b4;
extern gowc::be<gowc::s32> g_005751b8;
extern char g_00575398[0x18];
extern char g_005753b0[0x20];
extern gowc::be<gowc::u32> g_0057795c;
extern gowc::be<gowc::u32> g_00578158;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_00577968;
}

namespace gowc::game {

void music_play2(f32 fade, u32 player, const char* track, s32 cross, s32 flag, s32 sync);   // 0xcdd50
void music_stop_all2(void* player, f32 fade);   // 0xcd318
void music_fades_set2(f32 time, void* player, s32 mask, s32 level);   // 0xcbc6c
void music_switch2(f32 fade, f32 wait, f32 switch_fade, void* player, const char* track, s32 n);   // 0xcca08
void music_play_track2(f32 fade_in, f32 fade_out, void* player, const char* track, s32 mode);   // 0xcdf78
void visited_levels_keep_current2();   // 0xf4a70
void controls_lock_set2(s32 which, s32 on);     // 0x4475c
void hero_cam_set_volumes2(u32 on);             // 0x56650
void trophy_camera2(const char* volume);         // 0x14934c
void hero_swap_keep_c17(s32 n);                                   // 0x406f8
void follow_volume_kept_weight_c17(const char* name, f32 w);      // 0x570c4
void follow_volume_kept_drop_c17(const char* name);               // 0x57168
void follow_volume_keep_c17(const char* name);                    // 0x57274
u8* follow_list_find_c17(u8* list, u32 obj, s32 joint);           // 0x61224
void follow_entry_attach_c17(u8* e, engine::Instance* in, s32 joint, f32 t, engine::Vec4 off);   // 0x61b40
u8* follow_list_add2(u8* list, s32 prio);                         // 0x60c70
void follow_entry_fade2(f32 a, f32 b, f32 c, u8* e);              // 0x60918
void follow_entry_fade_out2(f32 a, f32 b, f32 c, u8* e, u8 keep); // 0x60fcc
void handler_camera_select2(u32 obj, const char* volume);   // 0x2301c
void trophy_prompt2(s32 id, f32 t);              // 0x148a3c
void prompt_queue_show2(s32 id, f32 t, u32, s32 kind);   // 0xb40a4
u32 handler_find2(const char* name, const char* level);           // 0x1fb60
void player_place_at2(u32 obj, const char* volume);               // 0x297b0
void prompt_queue_note2(s32 id, s32 kind);                        // 0xb4054
const char* follow_cam_volume_name2();                            // 0x573b0
const char* follow_cam_last_volume_name2();                       // 0x5739c
void game_zone_choice_set2(u8* g, s32 v);                         // 0x31ad8
void game_prompts_redraw2(u32 g);                                 // 0x31bc0
void music_player_mode_set2(void* player, u32 mode);              // 0xcbaec
void music_player_set_mix2(f32 fade, void* player, u32 mix);      // 0xcb810
void passive_target_message_c12(u32 msg);                         // 0x1492cc
void level_slot_post_activate2(s32 slot, s32 arg);                // 0x403d8
void level_zone_load2(const char* name, s32 slot);                // 0x3f2f0
void trophy_30_unlock_c7();                                       // 0x148a14
void save_player_to_record2(s32 d);                               // 0xbae58
void save_unlocks_set2(u32 v);                                    // 0xbaa98
const char* go_name2(const char* name);                           // 0x17f94
u8* grapple_point_find_c9(const char* name);                      // 0x10f514
void grapple_point_on2(u32 pt);                                   // 0x10fb6c
void grapple_point_off2(u32 pt);                                  // 0x10fd94
u8* hermes_obj_find_c9(const char* name);                         // 0x112ef8
void fates_mode_set2(s32 on, s32 drain, s32 follow, s32 restart); // 0x112968
u8* screen_obj2();                                                // 0x11f528
void lock_on_clear2(u8* s, f32 v);                                // 0x11fc64
s32 peg_flight_next_path_c11(u8* r, u8* arg);                     // 0x126c48

namespace {
struct Args2 {
    engine::ScriptStack* s;
    u32 pop() { return u32(s->v[--s->n]); }
    f32 popf() { return std::bit_cast<f32>(pop()); }
    const char* popstr() { return ptr<const char>(pop()); }
};
bool player_alive2() {
    const u32 pl = g_00577968;
    const u32 c = pl ? u32(*ptr<be<u32>>(pl + 4)) : 0u;
    return c != 0 && !(f32(*ptr<be<f32>>(c + 0x170)) <= 0.0f);
}
s32 running_level_slot2() {
    engine::ObjClass* c1 = engine::obj_class_by_index(1);
    u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(*ptr<be<u32>>(u32(g_00572178) + 0x5c)))));
    const u32 rec = u32(*reinterpret_cast<be<u32>*>(lvl + 0x88));
    LevelSystem2& ls = level_system2();
    if (addr_of(ls.levels[0]->level.get()) == rec) return 0;
    return addr_of(ls.levels[1]->level.get()) == rec ? 1 : 2;
}
}

const char* handler_level_name2(u32 obj);                         // 0x1f850
void script_movie_cancel2();                                      // 0x18030
s32 level_load_pair2(const char* a, const char* b, s32 arg);      // 0x3f684
void level_load_next2(const char* lv);                            // 0x1f8e8
void level_wait_for2(const char* level);                          // 0x40a28
void trophy_checkpoint2(const char* handler, const char* level);  // 0x148b0c
s32 gbl_level_index2(const char* name, be<u32>* hash_out);         // 0x443ec
s32 gbl_level_word2(s32 i);                                       // 0x4490c

// @gow2 00017be8
void script_call_request2(u32 enter) {
    if (enter) g_00575190 = 1u;
    g_00575194 = 1u;
}

// @gow2 00029ad8
void internal3_call2(engine::ScriptVarTable*, u16 index, be<u32>* out, be<u32>* stack) {
    Args2 a{reinterpret_cast<engine::ScriptStack*>(stack)};
    *out = 0u;
    {   // PC: every function a level script calls
        static const bool lvllog = std::getenv("GOWC_LVLLOG") != nullptr;
        if (lvllog) {
            const u32 o = u32(g_00572178);
            std::fprintf(stderr, "lvlfn %u by %s\n", u32(index), o ? ptr<LevelScriptObj>(o)->name.get() : "-");
        }
    }
    switch (index) {
    case 0: {
        if (!player_alive2()) return;
        const f32 now = g_00575268;
        if (now - f32(g_0057526c) < 1.0f) return;
        const u32 o = g_00572178;
        if (u32(g_00575188) == o && !(f32(g_0057518c) <= now - 5.0f)) return;
        trophy_checkpoint2(ptr<const char>(u32(*ptr<be<u32>>(o + 0x58))), handler_level_name2(o));
        g_005751b0 = 1u;
        g_00575188 = o;
        *reinterpret_cast<be<s32>*>(g_00543398 + 0xa0) = gbl_level_word2(gbl_level_index2(handler_level_name2(u32(g_00572178)), nullptr));
        return;
    }
    case 3: {
        const char* lv = a.popstr();
        if (!player_alive2()) return;
        const char* here = handler_level_name2(u32(g_00572178));
        if (sdk::stricmp(lv, here) == 0) return;   // @lib gow2 00373190 stricmp
        script_movie_cancel2();
        level_load_pair2(lv, here, 0);
        g_00575190 = 0u;
        g_005752c0 = 0u;
        *reinterpret_cast<be<s32>*>(g_00543398 + 0x50) = -1;
        return;
    }
    case 4: {
        const char* lv = a.popstr();
        if (!player_alive2()) return;
        level_load_next2(lv);
        return;
    }
    case 6: {
        const char* lv = a.popstr();
        if (std::getenv("GOWC_LVLLOG")) std::fprintf(stderr, "lvlfn 6: wait for %s\n", lv);
        if (!player_alive2()) return;
        level_wait_for2(lv);
        return;
    }
    case 5:
        if (!player_alive2()) return;
        g_00575190 = 1u;
        if (u32(g_005752c0) != 0) script_call_request2(0);
        return;
    case 8: {
        const char* vol = a.popstr();
        trophy_camera2(vol);
        handler_camera_select2(u32(g_00572178), vol);
        return;
    }
    case 9:
        hero_cam_set_volumes2(a.pop() == 1 ? 1u : 0u);
        return;
    case 0xa: {
        const f32 t = a.popf();
        const s32 id = s32(a.pop());
        trophy_prompt2(id, t);
        prompt_queue_show2(id, t, 0, 0);
        return;
    }
    case 0xc: {
        const s32 on = s32(a.pop());
        if (std::getenv("GOWC_LVLLOG")) std::fprintf(stderr, "lvlfn 12: control lock %d\n", on);
        controls_lock_set2(0, on);
        return;
    }
    case 0x14: {
        const u32 secs = a.pop();
        u32 i = 0;
        while (i < 4 && g_005706cc[0x28 + i] != 0) ++i;
        *reinterpret_cast<be<u32>*>(g_005706cc + 8 + 4 * i) = secs;
        g_005706cc[0x28 + i] = 1;
        *reinterpret_cast<be<u32>*>(g_005706cc + 0x18 + 4 * i) = secs;
        *out = i + 1;
        return;
    }
    case 0x15: {
        u8& fl = g_005706cc[0x27 + a.pop()];
        if (fl) fl = u8(fl | 2);
        return;
    }
    case 0x16: {
        u8& fl = g_005706cc[0x27 + a.pop()];
        if (fl) fl = u8(fl & ~3u);
        return;
    }
    case 0x17: {
        u8& fl = g_005706cc[0x27 + a.pop()];
        if (fl) fl = 0;
        return;
    }
    case 0x18: {
        const s32 t = s32(a.pop());
        *out = u32(*reinterpret_cast<be<u32>*>(g_005706cc + u32(4 + 4 * t)));
        return;
    }
    case 0x19: {
        const s32 t = s32(a.pop());
        for (u32 off = 0x27; off <= 0x2a; ++off) g_005706cc[off] = u8(g_005706cc[off] & ~4u);
        if (t == 0) return;
        u8& fl = g_005706cc[u32(0x27 + t)];
        if (fl) fl = u8(fl | 4);
        return;
    }
    case 0x1b:
    case 0x37:
    case 0x54: {
        const f32 fade = a.popf();
        const char* track = a.popstr();
        music_play2(fade, u32(g_0058b930), track, index != 0x37, index != 0x54, 1);
        return;
    }
    case 0x1c:
        music_stop_all2(ptr<void>(u32(g_0058b930)), a.popf());
        return;
    case 0x2d: {
        const s32 n = s32(a.pop());
        if (u32(*ptr<be<u32>>(u32(g_005761f4) + 0x224)) != 0) return;
        hero_swap_keep_c17(n);
        return;
    }
    case 0x43:
    case 0x44:
    case 0x45: {
        const f32 wt = index == 0x45 ? a.popf() : 0.0f;
        const char* name = a.popstr();
        engine::ObjClass* c1 = engine::obj_class_by_index(1);
        const u32 so = u32(g_00572178);
        u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<engine::ObjHdr>(u32(*ptr<be<u32>>(so + 0x5c)))));
        const u32 rec = u32(*reinterpret_cast<be<u32>*>(lvl + 0x88));
        engine::ObjClass* cr = engine::obj_class_by_index(u16(*ptr<be<u16>>(rec + 6)));
        cr->vt->slot_40(cr, ptr<engine::ObjHdr>(rec + 4));
        if (index == 0x43) follow_volume_keep_c17(name);
        else if (index == 0x44) follow_volume_kept_drop_c17(name);
        else follow_volume_kept_weight_c17(name, wt);
        engine::ObjClass* c16 = engine::obj_class_by_index(0x16);
        c16->vt->slot_44(c16);
        return;
    }
    case 0x46: {
        const f32 t = a.popf();
        const f32 fade = a.popf();
        const u32 so = u32(g_00572178);
        const u16 joint = u16(*ptr<be<u16>>(so + 0x44));
        const u32 obj = u32(*ptr<be<u32>>(so + 0x5c));
        const engine::Vec4 off{f32(*ptr<be<f32>>(so + 0x34)), f32(*ptr<be<f32>>(so + 0x38)),
                               f32(*ptr<be<f32>>(so + 0x3c)), f32(*ptr<be<f32>>(so + 0x40))};
        u8* e = follow_list_add2(reinterpret_cast<u8*>(&g_005774f0), 0);
        if (!e) return;
        follow_entry_attach_c17(e, ptr<engine::Instance>(obj), joint, t, off);
        follow_entry_fade2(fade, 0.0f, 0.0f, e);
        return;
    }
    case 0x47:
    case 0x48: {
        const f32 v = a.popf();
        const u32 so = u32(g_00572178);
        u8* e = follow_list_find_c17(reinterpret_cast<u8*>(&g_005774f0), u32(*ptr<be<u32>>(so + 0x5c)),
                                     u16(*ptr<be<u16>>(so + 0x44)));
        if (!e) return;
        if (index == 0x47) follow_entry_fade_out2(v, 0.0f, 0.0f, e, 0);
        else *reinterpret_cast<be<f32>*>(e + 0x20) = v;
        return;
    }
    case 0x1d: {
        const f32 t = a.popf();
        const s32 level = s32(a.pop());
        const s32 mask = s32(a.pop());
        music_fades_set2(t, ptr<void>(u32(g_0058b930)), mask, level);
        return;
    }
    case 0x33: {
        const f32 sw = a.popf();
        const f32 fade = a.popf();
        const s32 n = s32(a.pop());
        const char* track = a.popstr();
        music_switch2(fade, -1.0f, sw, ptr<void>(u32(g_0058b930)), track, n);
        return;
    }
    case 0x34: {
        const f32 out = a.popf();
        const f32 in = a.popf();
        const s32 mode = s32(a.pop());
        const char* track = a.popstr();
        music_play_track2(in, out, ptr<void>(u32(g_0058b930)), track, mode);
        return;
    }
    case 0x36: {
        const f32 wait = a.popf();
        const f32 sw = a.popf();
        const f32 fade = a.popf();
        const s32 n = s32(a.pop());
        const char* track = a.popstr();
        music_switch2(fade, wait, sw, ptr<void>(u32(g_0058b930)), track, n);
        return;
    }
    case 0x67:
        visited_levels_keep_current2();
        return;
    case 0x6b:
        if (const u32 pl = g_00577968) engine::vcall<void>(ptr<u8>(u32(*ptr<be<u32>>(pl + 4))), 6);
        return;
    case 1:
        *out = std::bit_cast<u32>(f32(u32(g_00576768)));
        return;
    case 2: {
        const char* b = a.popstr();
        const char* lv = a.popstr();
        if (!player_alive2()) return;
        const char* here = handler_level_name2(u32(g_00572178));
        const bool b_here = sdk::stricmp(b, here) == 0;
        const bool a_here = sdk::stricmp(lv, here) == 0;
        if (b_here == a_here) return;
        script_movie_cancel2();
        level_load_pair2(b_here ? lv : b, here, 0);
        g_00575190 = 0u;
        g_005752c0 = 0u;
        *reinterpret_cast<be<s32>*>(g_00543398 + 0x50) = -1;
        return;
    }
    case 7: {
        const char* name = a.popstr();
        if (!player_alive2()) return;
        const u32 o = handler_find2(name, nullptr);
        if (!o) return;
        const u32 lvl = u32(*reinterpret_cast<be<u32>*>(g_0058cabc + 0x7c * s32(s16(u16(*ptr<be<u16>>(o + 0x4e)))) + 0x78));
        if (!(u16(*ptr<be<u16>>(lvl + 8)) & 4)) return;
        auto& code_at = *ptr<be<s32>>(o + 0xa8);
        if (s32(code_at) != -1) {
            g_00572178 = o;
            auto* code = ptr<be<u32>>(o + 0x60);
            *ptr<be<u32>>(o + 0xac) = engine::script_eval(code, u32(*code) + u32(s32(code_at)), 3);
        }
        player_place_at2(o, ptr<const char>(u32(*ptr<be<u32>>(o + 0xac))));
        return;
    }
    case 0xb:
        prompt_queue_note2(s32(a.pop()), 0);
        return;
    case 0xd:
    case 0xe: {
        char* dst = index == 0xd ? g_00575398 : g_005753b0;
        const char* src = index == 0xd ? follow_cam_volume_name2() : follow_cam_last_volume_name2();
        if (src) std::strcpy(dst, src);   // @lib gow2 00372ad8 strcpy
        else dst[0] = 0;
        *out = addr_of(dst);
        return;
    }
    case 0xf:
        g_005751b4 = s32(a.pop());
        return;
    case 0x10: {
        const s32 z = s32(a.pop());
        game_zone_choice_set2(ptr<u8>(u32(g_005761f4)), z);
        *ptr<be<u32>>(u32(g_005761f4) + 0x37c) = 1u;
        game_prompts_redraw2(u32(g_005761f4));
        return;
    }
    case 0x11: {
        const f32 v = a.popf();
        u32 target = 0;
        if (const u32 e = g_005752d8) {
            const u32 head = u32(*ptr<be<u32>>(u32(*ptr<be<u32>>(e + 0x18)) + 0xf4));
            u32 h = 0;
            if (head != 0) {
                for (u32 n = u32(*ptr<be<u32>>(head)); n != head; n = u32(*ptr<be<u32>>(n))) {
                    const u32 hv = u32(*ptr<be<u32>>(n + 8));
                    if ((hv & 0xe0000000u) == 0) {
                        h = hv;
                        break;
                    }
                }
            }
            if ((h & 0xe0000000u) == 0) {
                const u32 entry = u32(g_00577518) + (h & 0x1ffu) * 12 + 8;
                if (u32(*ptr<be<u32>>(entry)) == h) target = u32(*ptr<be<u32>>(entry + 8));
            }
        }
        if (target == 0) {
            const u32 pl = g_00577968;
            if (!pl) return;
            target = u32(*ptr<be<u32>>(pl + 4));
            if (!target) return;
        }
        *ptr<be<f32>>(target + 0x180) = v;
        return;
    }
    case 0x12: {
        const f32 v = a.popf();
        if (u32(g_00577968) == 0) return;
        *reinterpret_cast<be<f32>*>(g_005775b8 + 0x6c) = v;
        return;
    }
    case 0x13:
        g_005751a0 = 1u;
        return;
    case 0x1a:
        a.pop();
        return;
    case 0x1e:
        music_player_mode_set2(ptr<void>(u32(g_0058b930)), u32(s32(a.pop())));
        return;
    case 0x1f: {
        const s32 kind = s32(a.pop());
        const f32 t = a.popf();
        const s32 id = s32(a.pop());
        passive_target_message_c12(u32(id));
        prompt_queue_show2(id, t, 0, kind);
        return;
    }
    case 0x20: {
        if (!player_alive2()) return;
        level_slot_post_activate2(1 - running_level_slot2(), 0);
        g_00575190 = 0u;
        g_005752c0 = 0u;
        *reinterpret_cast<be<s32>*>(g_00543398 + 0x50) = -1;
        return;
    }
    case 0x2e: {
        a.pop();
        trophy_30_unlock_c7();
        const s32 d = s16(u16(g_005434a0));
        u32 bits = 0, flow = 0;
        if (d == 0) bits = 1, flow = 2;
        else if (d == 1) bits = 2, flow = 2;
        else if (d == 2) bits = 4, flow = 3;
        else if (d == 3) bits = 8, flow = 4;
        save_player_to_record2(d);
        save_unlocks_set2(bits | u32(g_00578158));
        g_005751b8 = s32(flow);
        return;
    }
    case 0x30: {
        const f32 fade = a.popf();
        const s32 mix = s32(a.pop());
        music_player_set_mix2(fade, ptr<void>(u32(g_0058b930)), u32(mix));
        return;
    }
    case 0x35: {
        const u32 value = a.pop();
        const char* name = a.popstr();
        struct {
            char name[0x18];
            be<u32> value;
            be<u32> _1c;
            be<u32> _20;
        } msg;
        std::memset(&msg, 0xed, sizeof msg);
        std::strncpy(msg.name, name, 0x18);
        msg.value = value;
        msg._20 = 0u;
        msg._1c = 0u;
        snd::plugin_call(0x534d5044, 0x1b, 0x24, addr_of(&msg));
        return;
    }
    case 0x39:
        *ptr<be<u32>>(u32(g_005761f4) + 0x208) = a.pop();
        return;
    case 0x3b: {
        const u32 v = a.pop();
        const u32 pl = g_00577968;
        if (!pl) return;
        auto& st = *ptr<be<u32>>(u32(*ptr<be<u32>>(pl + 4)) + 0x168);
        st = (u32(st) & 0xffff0000u) | (v == 0 ? 8u : 0x4000u);
        return;
    }
    case 0x3c:
    case 0x3d: {
        u8* g = grapple_point_find_c9(go_name2(a.popstr()));
        if (!g) return;
        if (index == 0x3c) grapple_point_on2(addr_of(g));
        else grapple_point_off2(addr_of(g));
        return;
    }
    case 0x41: {
        const s32 n = s32(a.pop());
        u32 r = 0;
        if (const u32 pl = g_00577968) {
            const u32 c = u32(*ptr<be<u32>>(pl + 4));
            const u32 st = u32(*ptr<be<u32>>(c + (n < 0 ? 0x16c : 0x168)));
            r = (st & (u32(n) & 0x7fffffffu)) != 0 ? 1u : 0u;
        }
        *out = r;
        return;
    }
    case 0x42: {
        const char* name = a.popstr();
        if (std::getenv("GOWC_LVLLOG")) std::fprintf(stderr, "lvlfn 0x42: zone %s slot %d\n", name, 1 - running_level_slot2());
        level_zone_load2(name, 1 - running_level_slot2());
        return;
    }
    case 0x49: {
        const f32 v = a.popf();
        if (const u32 e = g_0057795c) *ptr<be<f32>>(e + 0x20) = v;
        return;
    }
    case 0x4f: {
        if (!player_alive2()) return;
        g_00575190 = 1u;
        if (u32(g_005752c0) != 0) script_call_request2(0);
        u8* f = screen_obj2() + 0x30c;
        for (u32 off = 0x1cc; off <= 0x1f0; off += 4) *reinterpret_cast<be<u32>*>(f + off) = 0u;
        for (u32 off = 0x200; off <= 0x238; off += 4) *reinterpret_cast<be<u32>*>(f + off) = 0u;
        *reinterpret_cast<be<u32>*>(f + 0x1fc) = 1u;
        return;
    }
    case 0x50:
        lock_on_clear2(screen_obj2(), a.popf());
        return;
    case 0x51:
        g_00577658 = u32(g_00577658) | 0x10000u;
        return;
    case 0x52:
        g_00577658 = u32(g_00577658) & ~0x10000u;
        return;
    case 0x53:
        if (u8* s = screen_obj2()) peg_flight_next_path_c11(s + 0x30c, ptr<u8>(u32(*reinterpret_cast<be<u32>*>(s + 4))));
        return;
    case 0x56:
    case 0x57:
    case 0x59:
    case 0x5a: {
        const bool hermes = index == 0x56 || index == 0x57;
        const char* name = go_name2(a.popstr());
        u8* o = hermes ? hermes_obj_find_c9(name) : grapple_point_find_c9(name);
        if (!o) return;
        auto& fl = *reinterpret_cast<be<u32>*>(o + (hermes ? 0x14 : 0x10));
        fl = (index == 0x56 || index == 0x59) ? (u32(fl) | 1u) : (u32(fl) & ~1u);
        return;
    }
    case 0x5b: {
        const s32 follow = s32(a.pop());
        const s32 on = s32(a.pop());
        fates_mode_set2(on, 0, follow, 0);
        return;
    }
    case 0x5c:
        *ptr<be<u32>>(u32(g_005761f4) + 0x344) = a.pop();
        game_prompts_redraw2(u32(g_005761f4));
        return;
    case 0x5d: {
        const u32 v = a.pop();
        if (u32(g_00577968) == 0) return;
        g_00577658 = v == 0 ? (u32(g_00577658) | 0x40u) : (u32(g_00577658) & ~0x40u);
        return;
    }
    case 0x61:
        *out = screen_obj2() != nullptr ? 1u : 0u;
        return;
    case 0x62: {
        const u32 v = a.pop();
        if (u32(g_00577968) == 0) return;
        g_005775b8[0x95] = u8(v);
        return;
    }
    case 0x63: {
        const char* name = a.popstr();
        if (!player_alive2()) return;
        g_005751a4 = name[0] != 0 ? 2u : 3u;
        return;
    }
    case 0x64:
    case 0x65: {
        const f32 c = a.popf();
        const f32 b = a.popf();
        const f32 a0 = a.popf();
        const char* name = a.popstr();
        const u32 e = render::effect_find2(name, nullptr);
        if (!e) return;
        u8* rec = ptr<u8>(u32(*ptr<be<u32>>(e + 8)));
        if (index == 0x64) render::render_effect_ramp_start2(reinterpret_cast<render::RenderEffect*>(rec), e, 3, a0, b, c);
        else engine::list_entry_start_c14(rec, e, 3, a0, b, c);
        return;
    }
    case 0x66: {
        const s32 kind = s32(a.pop());
        const s32 id = s32(a.pop());
        prompt_queue_note2(id, kind);
        return;
    }
    case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2a:
    case 0x2b: case 0x2c: case 0x2f: case 0x31: case 0x32: case 0x38: case 0x3a: case 0x3e: case 0x3f: case 0x40:
    case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x55: case 0x58: case 0x5e: case 0x5f: case 0x60:
    case 0x68: case 0x69: case 0x6a:
        return;
    default:
        return;
    }
}

}
