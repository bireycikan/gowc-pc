#include <cstdlib>
#include <cstring>
#include <cstdio>

#include "engine/platform/movie.h"
#include "gow1/render/video.h"
#include "gow1/render/screen_fade.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/game/game_object.h"
#include "gow1/game/player.h"
#include "platform/pc_camera.h"
#include "gow1/platform/media.h"
#include "gow1/sound/sound_init.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/world_level.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#include "gow1/game/game_object.h"
#include "gow1/game/level_system.h"
#include "gow1/game/script_entities.h"
#include "gow1/platform/sysutil_manager.h"
#include "gow1/render/view.h"
#include "gow1/mem/heap.h"
#include "sdk/libc.h"
#include "gow1/platform/trophy.h"
#include "gow1/harness/harness_gow1.h"

extern "C" {
extern gowc::be<gowc::f32> g_00505718;
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053a6a0;
extern gowc::u8 g_0053b060[0x118];
extern char g_00505720[8];
extern gowc::u8 g_00505050[0x10];
extern gowc::be<gowc::u32> g_006d03ec;
extern gowc::be<gowc::u32> g_00505054;
extern gowc::be<gowc::u16> g_0052b284;
extern gowc::be<gowc::u32> g_00563a1c;
extern gowc::be<gowc::u32> g_0050571c;
extern gowc::be<gowc::u32> g_0053b0c4;
extern gowc::be<gowc::u32> g_0053b070, g_0053b074, g_0053b118, g_0053b11c, g_0053b128;
extern gowc::u8 g_006d074c[];
extern gowc::be<gowc::u32> g_00539c64;
extern gowc::be<gowc::f32> g_0052b750;
}
namespace gowc::game { void player_to_start(const char* level); struct LevelScriptObj; }
namespace gowc::game { const char* handler_level_name(LevelScriptObj* o); void player_place_at(LevelScriptObj* o, const char* volume); }
namespace gowc::game { struct LevelScriptObj; LevelScriptObj* start_point_find(const char* level); }
namespace gowc::game { struct Game; void game_choice_open(Game* g, s32 choice); }
extern "C" {

extern gowc::u8 g_0053aaa4[];
extern gowc::be<gowc::u32> g_player_obj;
}
namespace gowc::game { struct PlayerCtl; void player_stats_refill(PlayerCtl* p, u32 all); }   // 0x74be0
namespace gowc::game { void game_flow_pause_frame(); }   // 0xa5624

namespace gowc::engine {
void sound_groups_fade(s32 in, u32 mask);
}

namespace gowc::game {
void game_flow_save_check_frame();   // 0xa3c98
void game_flow_load_frame();   // 0xa6744
void game_flow_fade_out_frame();   // 0xa3bc0
void game_flow_load_back_frame();   // 0xa66cc
void game_flow_menu_over_game_frame();   // 0xa38d8
void game_flow_save_question_frame();   // 0xa3798
void game_flow_save_screens_frame();   // 0xa35dc
void game_flow_after_save_frame();   // 0xa34f8
u32 shell_camera_slide(s32 out);   // 0xa62f0
void game_flow_menu_frame();
void game_flow_new_game_frame();
void game_flow_level_in_frame();
void game_flow_level_wait_frame();
void game_flow_playing();
void pc_photo_camera_frame();    // PC: hero_camera.cpp
void game_flow_death_frame();
void game_flow_saved_game_frame();
}
namespace gowc::media { u32 pad_code_entered(void* pad, u32 code); }   // 0x1c06a0

namespace gowc::game {

struct MusicPlayer;
MusicPlayer* music_player();
void music_play(f32 fade, MusicPlayer* p, const char* track, u32 cross);
void music_frame(MusicPlayer* p);
u8* level_perm_or_innermost();
void game_flow_boot_frame();
void game_flow_shell_frame();
u32 save_check_restart();
u32 save_status_reset();
void save_apply_options(u32 options);
u32 level_savept_loaded();
u32 save_status_reset_for_load();
u32 save_notices_pending();
void game_set_interface(u32 menu);
void page_stack_reset();
void prompts_reset();
void music_player_stop(MusicPlayer* p, f32 fade);
void music_player_set_mix(f32 fade, MusicPlayer* p, u32 mix);
void game_prompt_controls(Game* g, u32 on);
void player_stats_timers_tick(u32 ms);
extern be<s32> g_prompt_ids[8];
u32 page_queue_take(void* out);

namespace {

be<s32>& flow_state() { return *reinterpret_cast<be<s32>*>(g_0053b060 + 0x20); }
be<u32>& flow_70() { return *reinterpret_cast<be<u32>*>(g_0053b060 + 0x70); }

void (*const kStateFrame[19])() = {
    game_flow_boot_frame, game_flow_shell_frame, game_flow_save_check_frame, game_flow_menu_frame, game_flow_new_game_frame, game_flow_load_frame, game_flow_fade_out_frame,
    game_flow_load_back_frame, game_flow_saved_game_frame, game_flow_level_in_frame, game_flow_level_wait_frame, game_flow_playing, game_flow_pause_frame, game_flow_menu_over_game_frame,
    game_flow_death_frame, game_flow_save_question_frame, nullptr,     game_flow_save_screens_frame, game_flow_after_save_frame,
};

}

// @gow1 000a269c
void deflicker_set(s32 on) { g_0052b284 = u16(on != 0 ? 1 : 0); }

// @gow1 00064398
void light_target_sync() {
    if (u32(g_00563a1c) == 0) return;
    u8* set = ptr<u8>(*ptr<be<u32>>(u32(g_00563a1c) + 0xf8));
    if (u32(*reinterpret_cast<be<u32>*>(set + 0x88)) == 0) return;
    *reinterpret_cast<be<u32>*>(set + 0x80) = u32(s32(render::g_video.frame));   // 0x6d09ac
}

namespace {
engine::ClassRegistry* registry() { return static_cast<engine::ClassRegistry*>(g_006cffd0[0].get()); }
}

// @gow1 000a2690
void game_set_menu_state(u32 v) { *reinterpret_cast<be<u32>*>(g_0053b060) = v; }

// @gow1 000a3268
void game_set_pause(s32 mode) {
    be<u32>& menu = *reinterpret_cast<be<u32>*>(g_0053b060);
    switch (mode) {
    case 0: {
        if (u32(menu) == 0) {
            if (u32(g_006d03ec) != 0) {
                registry()->resume_requested = 1;
                music_player_set_mix(1.0f, music_player(), 0);
            }
        } else if (u32(g_006d03ec) == 0) {
            registry()->pause_requested = 1;
        }
        if (u32(menu) != 0)
            engine::sound_groups_fade(1, 1);
        else if (u32(media::g_movie.stage) != 0xb)   // 0x6d12e4
            engine::sound_groups_fade(0, 0x7fff);
        level_queue_resume();
        deflicker_set(s32(u32(g_00505054)));
        if (u32(menu) != 0 || u32(g_006d03ec) != 0) light_target_sync();
        return;
    }
    case 1:
        if (u32(g_006d03ec) == 0) registry()->pause_requested = 1;
        engine::sound_groups_fade(1, 0x7ebf);
        deflicker_set(0);
        light_target_sync();
        return;
    case 2:
        if (u32(g_006d03ec) == 0) {
            registry()->pause_requested = 1;
            engine::sound_groups_fade(1, 0x7cbd);
            if (s32(flow_state()) == 0xd) music_player_set_mix(0.6f, music_player(), 1);
        }
        deflicker_set(s32(flow_state()) == 10 ? 1 : 0);
        light_target_sync();
        return;
    case 3:
        if (u32(g_006d03ec) != 0) registry()->resume_requested = 1;
        engine::sound_groups_fade(1, 0x7fff);
        level_queue_resume();
        deflicker_set(0);
        light_target_sync();
        return;
    default:
        return;
    }
}

// @gow1 0006376c @gow2-twin 0010bf7c
void viewports_set_far(f32 far_plane) {
    auto* v = static_cast<render::View*>(engine::find_named("The_Viewport"));
    v->far_plane = far_plane;
    v->dirty = 1;
    if (auto* v2 = static_cast<render::View*>(engine::find_named("The_Viewport2"))) {
        v2->dirty = 1;
        v2->far_plane = far_plane;
    }
}

struct ShellScene {
    bep<engine::Obj> mai_anim;     // 0x98
    bep<engine::Obj> cam_anim;     // 0x9c
    be<u32> extra_count;           // 0xa0
    bep<engine::Obj> extras[3];    // 0xa4
    bep<engine::Obj> fireplane;    // 0xb0
    be<u32> _b4;                   // 0xb4
    u8 _b8[0x18];
    bep<engine::Instance> mai;     // 0xd0
    engine::Mat4 mai_local;        // 0xd4
    bep<void> camera;              // 0x114
};
GOWC_SIZE(ShellScene, 0x80);
static ShellScene& shell_scene() { return *reinterpret_cast<ShellScene*>(g_0053b060 + 0x98); }

static engine::Obj* first_child(engine::Instance* in, u32 cls) {
    void* l = in->children[engine::child_slot(cls)].get();
    return l ? engine::obj_from_link(l) : nullptr;
}

static void deactivate_if_active(engine::Obj* o) {
    if (u16(o->state) & engine::kObjStateActive) {
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->deactivate(c, o);
    }
}

static engine::ObjClass* base_level(u32 cls) {
    engine::LevelSet* s = engine::lset(g_006cffd0[cls].get());
    return engine::sub_at(s, s->base_slot);
}

// @gow1 000a5a58
void shell_scene_start() {
    music_play(0.0f, music_player(), "SND_M_TIT1E1_2", 1);
    ShellScene& sc = shell_scene();
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0xac) = 0;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0x14) = 0;
    sc.fireplane = nullptr;
    sc.mai = nullptr;
    sc.mai_anim = nullptr;
    sc.extra_count = 0;
    sc.extras[0] = nullptr;
    sc.extras[1] = nullptr;
    s32 total = 0;
    for (engine::ObjLink* l = base_level(1)->active.get(); l; l = l->next.get())
        total += s32(*reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(engine::sub_of_hdr(engine::obj_from_active_link(l))) + 0x70));
    for (s32 i = 0; i < total; ++i) {
        engine::Instance* in = engine::instance_set_nth(g_006cffd0[1].get(), u32(i));
        const char* name = reinterpret_cast<const char*>(in->def.get()) + 0xc;
        if (sdk::stricmp(name, "gofireplane") == 0) {
            engine::Obj* m = first_child(in, 15);
            sc.fireplane = m;
            engine::c13_part_reset_colours(reinterpret_cast<engine::C13Part*>(m));
            sc._b4 = 0;
        } else if (sdk::stricmp(name, "gomai") == 0) {
            sc.mai = in;
            sc.mai_local = in->local;
            sc.mai_anim = first_child(in, 3);
        } else if (sdk::stricmp(name, "goBirds") == 0 || sdk::stricmp(name, "goDustRocks") == 0 ||
                   sdk::stricmp(name, "goDustPuff") == 0) {
            const u32 k = u32(sc.extra_count);
            sc.extras[k] = first_child(in, 3);
            deactivate_if_active(sc.extras[k].get());
            sc.extra_count = u32(sc.extra_count) + 1;
        }
    }
    if (sc.mai_anim) engine::anim_play_clip(sc.mai_anim.get(), 1, nullptr, 0, 1, 0);
    u32 lights = 0;
    for (engine::ObjLink* l = base_level(6)->active.get(); l; l = l->next.get())
        lights += u32(engine::sub_of_hdr(engine::obj_from_active_link(l))->active_count);
    for (u32 j = 0; j < lights; ++j) {
        u32 k = j;
        engine::ObjLink* found = nullptr;
        for (engine::ObjLink* l = base_level(6)->active.get(); l; l = l->next.get()) {
            engine::ObjClass* lv = engine::sub_of_hdr(engine::obj_from_active_link(l));
            if (k < u32(lv->active_count)) {
                found = lv->active.get();
                for (; found && k; --k) found = found->next.get();
                break;
            }
            k -= u32(lv->active_count);
        }
        u8* light = reinterpret_cast<u8*>(engine::obj_from_active_link(found));
        *reinterpret_cast<be<f32>*>(light + 0xe0) = u32(*reinterpret_cast<be<u32>*>(light + 0xe8)) ? 1.0f : 0.0f;
    }
    sc.cam_anim = nullptr;
    sc.camera = nullptr;
    auto* view = static_cast<u8*>(engine::find_named("The_Viewport"));
    if (!view) return;
    auto* ring = reinterpret_cast<bep<u8>*>(view + 0x360);
    u8* first = ring->get();
    if (first == view + 0x360) {
        sc.camera = nullptr;
        return;
    }
    auto* cam = ptr<engine::Obj>(u32(*reinterpret_cast<be<u32>*>(first + 8)));
    sc.camera = cam;
    if (!cam || !cam->owner) return;
    engine::Obj* anim = first_child(cam->owner.get(), 3);
    sc.cam_anim = anim;
    deactivate_if_active(anim);
}

// @gow1 000a61a0
void game_flow_shell_frame() {
    game_set_pause(3);
    if (u32(g_level_system.shell_loaded) == 0) return;   // 0x35340
    level_unload_areas();
    level_items_forget();
    script_player_drop();
    game::g_script_entity_lists.req_reset = 1;
    game_hud_movie_stop();
    level_shell_enter(1);
    level_savept_reload();
    if (u32(g_0050571c) != 0) level_hero_load(0);
    render::g_video._50 = 1;
    viewports_set_far(-10000.0f);
    shell_scene_start();
    engine::sound_groups_fade(0, 0x7fff);
    if (u32(g_0050571c) != 0 && save_notices_pending() != 0) {
        save_check_restart();
        flow_state() = 2;
        g_0053b0c4 = 0;
    } else {
        flow_state() = 3;
        render::g_video._4c = 1;
    }
    g_0050571c = 0;
}

// @gow1 000a5318 @gow1 000a5474
void game_flow_start() {
    // PC: drop any pending level_load or warp/glide when returning to the shell
    harness::gow1_level_load_clear();
    harness::gow1_clear_pending_motion();
    game_set_interface(1);
    level_back_to_shell();
    std::memcpy(g_00505720, "Athn01A", 8);
    g_0053b128 = 0;
    g_0053b074 = 0;
    g_0053b070 = 0;
    g_0053b11c = 0;
    *reinterpret_cast<be<u32>*>(g_0053b060) = 0;
    g_0053b118 = 1;
    page_stack_reset();
    prompts_reset();
    music_player_stop(music_player(), 0.0f);
    flow_state() = 1;
}

// @gow1 0002ca2c
s32 game_prompt_count(const Game* g) {
    s32 n = 0;
    for (const auto& p : g->prompts) n += p ? 1 : 0;
    return n;
}

// @gow1 000a3d50
u32 pad_removed_frame() {
    u8* f = g_0053b060;
    auto var_at = [](Game* g, u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + off); };
    auto word = [f](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(f + off); };
    Game* g = g_game_statics.game.get();
    if (!(u32(s32(flow_state()) - 3) <= 2)) {
        if (s32(var_at(g, 0x20c)) != -1) return 0;
        if (s32(var_at(g, 0x1574)) != 2) return 0;
    }
    const s32 status = *reinterpret_cast<be<s32>*>(g_006d074c + 0x10);
    const s32 now = s32(render::g_video.frame);
    const u32 gone_0 = status == 0 ? 1 : 0;
    const u32 not_7 = (status ^ 7) != 0 ? 1 : 0;
    if (u32(word(0x88)) != 0 || u32(word(0x74)) != 0) {
        const u32 gone = gone_0 | not_7;
        if (gone != 0 || !(now - 4 > s32(word(0x78)))) return 1;
        g = g_game_statics.game.get();
        var_at(g, 0x270) = gone;
        game_prompts_redraw(g);
        if (u32(word(0x7c)) == 0 && u32(word(0x80)) == 0) {
            word(0x74) = 0;
            word(0x88) = 0;
            render::g_video._4c = u32(word(0x84));
            game_set_pause(0);
            word(0x70) = 1;
        } else {
            word(0x74) = 0;
            word(0x88) = 0;
        }
        word(0x78) = u32(now);
        return 0;
    }
    if ((gone_0 | not_7) == 0) return 0;
    if (!(now - 4 > s32(word(0x78)))) return 0;
    game_set_pause(1);
    g = g_game_statics.game.get();
    var_at(g, 0x270) = 1;
    game_prompts_redraw(g);
    game_hud_off(g_game_statics.game.get(), 0);
    if (u32(word(0x7c)) == 0 && u32(word(0x80)) == 0) {
        word(0x84) = u32(render::g_video._4c);
        render::g_video._4c = 0;
    }
    word(0x78) = u32(now);
    word(0x88) = gone_0;
    word(0x74) = not_7;
    return 1;
}

// @gow1 000a3f90
u32 disc_removed_frame() {
    u8* f = g_0053b060;
    auto word = [f](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(f + off); };
    auto var_at = [](Game* g, u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + off); };
    Game* g = g_game_statics.game.get();
    if (!(u32(s32(flow_state()) - 3) <= 2)) {
        if (s32(var_at(g, 0x20c)) != -1) return 0;
        if (s32(var_at(g, 0x1574)) != 2) return 0;
    }
    const s32 now = s32(render::g_video.frame);
    const u32 disc = *reinterpret_cast<const be<u32>*>(sound::g_smpd_shared.state_ptr.get() + 0x54c);
    if (disc == 0) {
        if (u32(word(0x7c)) == 0 && u32(word(0x80)) == 0) return 0;
        if (!(now - 4 > s32(word(0x8c)))) return 0;
        g = g_game_statics.game.get();
        var_at(g, 0x26c) = 0;
        game_prompts_redraw(g);
        if (u32(word(0x88)) != 0 || u32(word(0x74)) != 0) {
            word(0x80) = 0;
            word(0x7c) = 0;
        } else {
            render::g_video._4c = u32(word(0x84));
            word(0x80) = 0;
            word(0x7c) = 0;
            game_set_pause(0);
            word(0x70) = 1;
        }
        word(0x8c) = u32(now);
        return 0;
    }
    if (disc == 1) return 0;
    const bool open = disc == 2;
    if (u32(word(open ? 0x7c : 0x80)) != 0) return 1;
    if (!(now - 4 > s32(word(0x8c)))) return 1;
    game_set_pause(1);
    g = g_game_statics.game.get();
    var_at(g, 0x26c) = open ? 1 : 2;
    game_prompts_redraw(g);
    game_hud_off(g_game_statics.game.get(), 0);
    if (u32(word(0x88)) == 0 && u32(word(0x74)) == 0 && u32(word(open ? 0x80 : 0x7c)) == 0) {
        word(0x84) = u32(render::g_video._4c);
        render::g_video._4c = 0;
    }
    word(0x8c) = u32(now);
    word(0x7c) = open ? 1 : 0;
    word(0x80) = open ? 0 : 1;
    return 1;
}

// @gow1 000a29b4
void game_flow_clear_08() { *reinterpret_cast<be<u32>*>(g_0053b060 + 8) = 0; }

// @gow1 000a29c4
void game_flow_menu_back() {
    auto word = [](u32 o) -> be<u32>& { return *reinterpret_cast<be<u32>*>(g_0053b060 + o); };
    const u32 now = u32(s32(render::g_video.frame));
    if (now - 4 <= u32(word(0xc))) return;
    const u32 was = word(0x14);
    word(0xc) = now;
    word(0x10) = 1;
    word(0x14) = was == 0 ? 1 : 0;
    game_flow_clear_08();
}

// @gow1 000a2db8
void game_flow_start_bonus() {
    *reinterpret_cast<be<f32>*>(g_0053b060 + 0x34) = 1.1f;
    music_player_stop(music_player(), 1.0f);
    flow_state() = 6;
}

// @gow1 000a67d8
void game_flow_menu_pending() {
    if (u32(g_0053b070) == 0) return;
    shell_camera_slide(s32(g_0053b074));
}

// @gow1 000a48dc
static void game_flow_new_game_scene() {
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0x94) = 0;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0x90) = 0;
    Game* g = g_game_statics.game.get();
    level_hero_load(s32(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + 0x1c4))));
    ShellScene& sc = shell_scene();
    if (sc.mai_anim) engine::anim_play_clip(sc.mai_anim.get(), 2, nullptr, 0, 1, 0);
    if (engine::Obj* cam = sc.cam_anim.get()) {
        engine::ObjClass* c = engine::obj_class_of(cam);
        c->vt->activate(c, cam);
    }
    for (s32 i = 0; i < s32(u32(sc.extra_count)); ++i) {
        engine::Obj* o = sc.extras[i].get();
        engine::ObjClass* c = engine::obj_class_of(o);
        c->vt->activate(c, o);
    }
}

// @gow1 000a67f4
void game_flow_menu_frame() {
    if (media::pad_code_entered(g_006d074c + 8 + 0x7c, 0x8b044410u)) save_apply_options(0x1f);
    game_set_pause(0);
    auto var_at = [](Game* g, u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + off); };
    if (const u32 bonus = *reinterpret_cast<be<u32>*>(g_0053b060 + 0xcc)) {
        std::strcpy(g_00505720, ptr<const char>(bonus));
        var_at(g_game_statics.game.get(), 0x1c4) = 0;
        var_at(g_game_statics.game.get(), 0x1c0) = 1;
        *reinterpret_cast<be<u16>*>(g_00505050) = 1;
        game_flow_start_bonus();
    }
    game_flow_menu_pending();
    Game* g = g_game_statics.game.get();
    if (u32(var_at(g, 0x27c)) == 0) return;
    var_at(g, 0x1a8) = 0;
    const s32 choice = s32(var_at(g_game_statics.game.get(), 0x278));
    if (choice == 1) {
        *reinterpret_cast<be<u16>*>(g_00505050) = u16(u32(var_at(g_game_statics.game.get(), 0x1c0)));
        game_flow_new_game_scene();
        music_player_stop(music_player(), 4.0f);
        flow_state() = 4;
    } else if (choice == 2) {
        if (!level_savept_loaded()) return;
        save_status_reset_for_load();
        game_flow_clear_08();
        flow_state() = 5;
    }
}

// @gow1 000a2ad0
u8 movie_cancel_check() { return 0; }

static u8* nth_light(u32 j) {
    u32 k = j;
    for (engine::ObjLink* l = base_level(6)->active.get(); l; l = l->next.get()) {
        engine::ObjClass* lv = engine::sub_of_hdr(engine::obj_from_active_link(l));
        if (k < u32(lv->active_count)) {
            engine::ObjLink* found = lv->active.get();
            for (; found && k; --k) found = found->next.get();
            return reinterpret_cast<u8*>(engine::obj_from_active_link(found));
        }
        k -= u32(lv->active_count);
    }
    return nullptr;
}

// @gow1 000a4a18
static u32 game_flow_new_game_wait() {
    auto word = [](u32 o) -> be<u32>& { return *reinterpret_cast<be<u32>*>(g_0053b060 + o); };
    ShellScene& sc = shell_scene();
    if (u32(word(0x90)) == 0) {
        HeroSlot* h = g_level_system.hero.get();
        Game* g = g_game_statics.game.get();
        if ((u32(h->flags) & kSlotLoaded) &&
            s32(h->index) == s32(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + 0x1c4)))) {
            hud_movie_start();
            hero_spawn();
            word(0x90) = 1;
            std::memcpy(g_00505720, "Athn01A", 8);
            if (const char* sl = std::getenv("GOWC_START_LEVEL"); sl && *sl && std::strlen(sl) < 8)
                std::strcpy(g_00505720, sl);
            word(0x94) = 0;
            level_load_with_shell(g_00505720);
        }
    } else if (u32(word(0x94)) == 0) {
        const s32 slot = level_slot_find(g_00505720);
        if (slot >= 0 && (u32(g_level_system.levels[slot]->flags) & kSlotActive)) {
            word(0x94) = 1;
            media::movie_start("Semo01", g_level_system.levels_heap.get(), 0x7eff, u32(g_00539c64) == 1 ? 1 : 0);
        }
    }
    if (sc.fireplane) {
        const s32 t = s32(u32(sc._b4));
        if (t > 30) {
            const f32 a = f32(t - 30) / 120.0f;
            auto* part = reinterpret_cast<engine::C13Part*>(sc.fireplane.get());
            if (!(a < 1.0f)) engine::c13_part_set_alpha(part, 0.0f);
            else if (a > 0.0f) engine::c13_part_set_alpha(part, 1.0f - a);
        }
        if (s32(u32(sc._b4)) > 60) {
            f32 v = f32(s32(u32(sc._b4)) - 60) / 120.0f;
            if (!(v < 1.0f)) v = 1.0f;
            u32 lights = 0;
            for (engine::ObjLink* l = base_level(6)->active.get(); l; l = l->next.get())
                lights += u32(engine::sub_of_hdr(engine::obj_from_active_link(l))->active_count);
            for (s32 j = 0; j < s32(lights); ++j) {
                u8* light = nth_light(u32(j));
                *reinterpret_cast<be<f32>*>(light + 0xe0) = u32(*reinterpret_cast<be<u32>*>(light + 0xe8)) ? 1.0f - v : v;
            }
        }
        sc._b4 = u32(sc._b4) + 1;
    }
    if (engine::Obj* cam = sc.cam_anim.get()) {
        if (engine::anim_player_time(cam) < engine::anim_player_length(cam)) return 1;
    }
    return u32(word(0x94)) == 0 ? 1 : 0;
}

// @gow1 000a4fb0
void game_flow_level_start(s32 arg, u32 menu) {
    // PC: drop any queued hero_warp / hero_glide when a level entry begins
    harness::gow1_clear_pending_motion();
    controls_lock_set(1, 0);
    if (menu != 0) {
        game_set_interface(1);
    } else {
        Game* g = g_game_statics.game.get();
        auto var_at = [g](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + off); };
        if (u32(var_at(0x1574)) != 1) {
            var_at(0x20c) = 1;
            for (u32 off = 0x157c; off <= 0x15a4; off += 4) var_at(off) = 0;
            var_at(0x1574) = 1;
            game_prompts_redraw(g);
        }
        render::g_video._4c = menu;
    }
    flow_state() = 9;
    *reinterpret_cast<be<s32>*>(g_0053b060 + 0xbc) = arg;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0xc0) = 60;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0x64) = 1;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0xb8) = 1;
}

// @gow1 000a2a0c
u32 save_point_ready() {
    const ItemSlot* s = g_level_system.items[0].get();
    u32 r = (u32(s->flags) >> 2) & 1;
    if ((u32(s->flags) & kSlotLoaded) == 0 || s32(g_0053aaa4[0x7d]) != s32(s16(u16(s->number)))) r = 0;
    return r;
}

// @gow1 000a577c
void game_flow_level_in_frame() {
    game_set_pause(3);
    u8* f = g_0053b060;
    auto word = [f](u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(f + off); };
    if (u32(word(0xb8)) != 0) return;
    const u32 player = u32(g_player_obj);
    if (player == 0) return;
    if (u32(word(0x90)) != 0) {
        if (u32(word(0xc4)) == 0) {
            const char* lv = g_00505720;
            // PC: apply the same entry-point / missing-start-point guard for level_load
            const bool custom_start = std::getenv("GOWC_START_LEVEL") != nullptr || harness::gow1_level_load_active();
            const char* custom_from = harness::gow1_level_load_from();
            if (!custom_from) custom_from = std::getenv("GOWC_START_FROM");
            if (custom_start && (custom_from || !start_point_find(lv))) {
                const char* from = custom_from;
                LevelScriptObj* entry = nullptr;
                ListHead& list = g_script_entity_lists.list_539518;
                for (ListHead* n = list.next.get(); n != &list && !entry; n = n->next.get()) {
                    auto* o = static_cast<LevelScriptObj*>(reinterpret_cast<ValueNode*>(n)->value.get());
                    if (u16(o->rec_4c) != 2 || sdk::stricmp(handler_level_name(o), lv) != 0) continue;
                    ScriptParam* p = reinterpret_cast<ScriptParam*>(o + 1);   // +0xa8
                    for (int i = 0; i < 2; ++i)
                        if (s32(p[i].code) != -1) {
                            g_script_variables.eval_obj = reinterpret_cast<ScriptObj*>(o);
                            p[i].value = engine::script_eval(&o->code, u32(o->code) + u32(s32(p[i].code)),
                                                             engine::kScriptString);
                        }
                    const char* f = ptr<const char>(u32(p[0].value));
                    std::fprintf(stderr, "start: entry point %s of %s from %s, camera %s\n", o->name.get(), lv,
                                 f ? f : "-", u32(p[1].value) ? ptr<const char>(u32(p[1].value)) : "-");
                    if (!from || (f && sdk::stricmp(from, f) == 0)) entry = o;
                }
                if (entry) {
                    ScriptEntity* pe = script_entity_of(g_script_entity_lists.player.get());
                    pe->flags = u32(pe->flags) & ~u32(kEntityFrozen);
                    player_place_at(entry, ptr<const char>(u32(reinterpret_cast<ScriptParam*>(entry + 1)[1].value)));
                    harness::gow1_level_load_clear();
                    word(0x90) = 0;
                    return;
                }
            }
            if (custom_start && !start_point_find(lv)) {
                lv = nullptr;
                std::fprintf(stderr, "start: no start point in %s, %s\n", g_00505720,
                             start_point_find(nullptr) ? "taking the first loaded one" : "none loaded");
            }
            if (lv || start_point_find(nullptr)) player_to_start(lv);
        }
        // PC: clear unconditionally before word(0x90) = 0 so a load-game path
        harness::gow1_level_load_clear();
        word(0x90) = 0;
        return;
    }
    if (u32(word(0xcc)) != 0) {
        word(0xcc) = 0;
        *reinterpret_cast<be<s32>*>(g_0053aaa4 + 0x50) = -1;
    }
    word(0x24) = 1;
    u8* actor = ptr<u8>(*ptr<be<u32>>(player + 4));
    if (f32(*reinterpret_cast<be<f32>*>(actor + 0x164)) < 1.0f) return;
    if (save_point_ready() == 0) return;
    if (u32(word(0xc0)) != 0 && (u32(*reinterpret_cast<be<u32>*>(actor + 0x160)) & 8) != 0) {
        word(0xc0) = u32(word(0xc0)) - 1;
        return;
    }
    if (u32(word(0x64)) != 0) {
        word(0x64) = u32(word(0x64)) - 1;
        return;
    }
    word(0x24) = 0;
    if (u32(word(0xbc)) != 0) {
        word(0xbc) = 0;
        const u8* node = ptr<u8>(*reinterpret_cast<be<u32>*>(actor + 4));
        std::memcpy(actor + 8, node + 0x20, 0x40);
        checkpoint_save();
    }
    game_set_interface(0);
    if (u32(word(0xc4)) != 0) word(0xc4) = 0;
    engine::sound_groups_fade(0, 0x7fff);
    flow_state() = 0xb;
}

// @gow1 000a573c
void game_flow_level_wait() {
    game_set_interface(1);
    g_0053b118 = 1;
    flow_state() = 10;
    render::g_video._4c = 1;
}

// @gow1 000a4f64
void game_flow_level_wait_frame() {
    game_set_pause(2);
    if (u32(g_0053b118) != 0) return;
    game_set_interface(0);
    flow_state() = 0xb;
}

// @gow1 000a51b0
void game_flow_new_game_frame() {
    game_set_pause(0);
    auto& delay = *reinterpret_cast<be<s32>*>(g_0053b060 + 0x64);
    const s32 n = delay;
    if (n == 0) {
        if (game_flow_new_game_wait() != 0) return;
        render::g_video._4c = 0;
        level_shell_leave();
        media::movie_set_skippable(0);
        media::movie_play(1);
    } else {
        delay = n - 1;
        if (n - 1 != 0) return;
        if (u32(g_script_entity_lists._d8) != 0) {
            game_flow_level_start(1, 0);
            controls_lock_set(0, std::getenv("GOWC_START_LEVEL") ? 0 : 1);
            level_slot_activate(level_slot_find(g_00505720));
            g_0053b118 = 0;
            return;
        }
    }
    delay = 2;
}

// @gow1 000a5624
void game_flow_continue();   // 0xa52a8
void game_flow_pause_frame() {
    if (media::pad_code_entered(g_006d074c + 8 + 0x7c, 0x8b044410u)) {
        save_apply_options(0x1f);
        player_stats_refill(ptr<PlayerCtl>(u32(g_player_obj)), 1);
    }
    game_set_pause(1);
    auto var_at = [](u32 off) -> be<u32>& {
        return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + off);
    };
    if (u32(var_at(0x280)) == 0) return;
    var_at(0x1bc) = u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0x28));
    const s32 choice = s32(u32(var_at(0x278)));
    if (choice == 1) {
        game_flow_continue();
    } else if (choice < 2) {
        if (choice == 0) {
            var_at(0x278) = u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0x2c));
            flow_state() = 0xb;
        }
    } else if (choice == 2) {
        var_at(0x1a8) = 0u;
        game_flow_start();
    } else if (choice == 3) {
        var_at(0x1a8) = 1u;
        game_flow_start();
    }
}

// @gow1 000a6948
}
extern "C" unsigned char g_00505040[];
namespace gowc::game {
namespace { const char* g_00505040_name() { return reinterpret_cast<const char*>(g_00505040); } }
void game_flow_frame() {
    {
        const int flow_ev = harness::g_var_flow_log.get();
        const u32 every = flow_ev > 0 ? u32(flow_ev) : 0u;
        static u32 n = 0;
        if (every && (n++ % every) == 0) {
            const LevelSystem& l = g_level_system;
            std::fprintf(stderr, "flowlog %u: state %u b8 %u 64 %u c0 %u c4 %u player %08x wait '%s' q cmd %u count %d slots '%s' %x '%s' %x paused %u\n", n,
                      u32(flow_state()), u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0xb8)),
                      u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0x64)), u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0xc0)),
                      u32(*reinterpret_cast<be<u32>*>(g_0053b060 + 0xc4)), u32(g_player_obj), g_00505040_name(),
                      u32(l.command), s32(l.count), l.levels[0]->name, u32(l.levels[0]->flags), l.levels[1]->name,
                      u32(l.levels[1]->flags), u32(l.paused));
            const ScriptEntityLists& s = g_script_entity_lists;
            auto lstate = [](const LevelSlot* sl) { return sl->level ? u32(u16(sl->level->hdr.state)) : 0xffffu; };
            std::fprintf(stderr, "flowlog-script: restart %u gone %u d8 %u step %d lvl state %x %x\n", u32(s.restart),
                         s.gone_levels.next.get() != &s.gone_levels ? 1u : 0u, u32(s._d8), s32(g_checkpoint_load_step),
                         lstate(l.levels[0].get()), lstate(l.levels[1].get()));
        }
    }
    flow_70() = 0;
    if (game_prompt_count(g_game_statics.game.get()) > 0) {
        if (pad_removed_frame() != 0) return;
        if (disc_removed_frame() != 0) return;
    }
    const u32 state = u32(flow_state());
    // PC: in play or a menu over it (pause 12, the menus over the game 13)
    platform::pc_camera::note_flow(state >= 11 && state <= 13);
    if (state > 18) return;
    if (void (*f)() = kStateFrame[state]) f();
}

// @gow1 000a6b84
u32 game_update() {
    mem::heap_watch_frame();
    music_frame(music_player());
    auto* level = reinterpret_cast<engine::ObjClass*>(level_perm_or_innermost());
    engine::ObjClass* m = g_006cffd0[engine::obj_class(level->hdr.id)];
    m->vt->slot_40(m, &level->hdr);
    game_flow_frame();
    engine::ObjClass* world = engine::world_class();
    world->vt->slot_44(world);
    return 0;
}

namespace {
be<u32>& game_word(u32 off) { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g_game_statics.game.get()) + off); }
be<u32>& flow_word(u32 off) { return *reinterpret_cast<be<u32>*>(g_0053b060 + off); }

struct PromptRequest {
    be<s32> prompt;     // 0x00
    be<s32> choice;     // 0x04
    be<s32> held;       // 0x08
    be<f32> time;       // 0x0c
    be<u32> flag;       // 0x10
    be<u32> arg;        // 0x14
    be<s32> hint_a;     // 0x18
    be<s32> hint_b;     // 0x1c
};
}

// @gow1 000a2c58
void game_death_fade() {
    *reinterpret_cast<be<f32>*>(g_0053b060 + 0x18) = f32(g_00505718);
    u8* t = reinterpret_cast<u8*>(vfs::template_instance(g_0053a6a0.get(), 0x3e7, true));
    render::fade_start(reinterpret_cast<const render::FadeKeys*>(t + 0x14));
}

// @gow1 000a2cac @gow2-open 000b46dc
void game_hud_drop() {
    game_prompt_drop(g_game_statics.game.get(), 1);
    game_hud_off(g_game_statics.game.get(), 1);
}

// @gow1 000a475c
void game_flow_death() {
    if (s32(flow_state()) != 0xb) return;
    game_hud_drop();
    music_player_stop(music_player(), 0.5f);
    music_player_set_mix(3.0f, music_player(), 1);
    game_word(0x278) = 0u;
    game_word(0x25c) = 1u;
    game_prompts_redraw(g_game_statics.game.get());
    game_word(0x27c) = 0u;
    game_death_fade();
    flow_state() = 0xe;
}

// @gow1 000a2a50
void death_timer_clear() {
    render::g_video._4c = 0u;
    *reinterpret_cast<be<u32>*>(g_0053b060 + 0x18) = 0u;
}

// @gow1 000a2a6c @gow2-twin 000b4538
s32 death_timer_running() { return *reinterpret_cast<be<f32>*>(g_0053b060 + 0x18) > 0.0f ? 1 : 0; }

// @gow1 000a2a90 @gow2-twin 000b455c
s32 death_timer_tick() {
    be<f32>& t = *reinterpret_cast<be<f32>*>(g_0053b060 + 0x18);
    const f32 left = f32(t) - f32(g_0052b74c);
    t = left;
    return left <= 0.0f ? 1 : 0;
}

void checkpoint_restart();

// @gow1 000a52a8
void game_flow_continue() {
    // PC: drop any pending level_load or warp/glide when continuing from a checkpoint
    harness::gow1_level_load_clear();
    harness::gow1_clear_pending_motion();
    page_stack_reset();
    prompts_reset();
    game_prompt_drop(g_game_statics.game.get(), 0);
    music_player_stop(music_player(), 0.0f);
    flow_word(0xc4) = 0u;
    checkpoint_restart();
    game_flow_level_start(0, 1);
}

u32 player_death_offer(u32 player);

// @gow1 000a50d0
void game_flow_saved_game_frame() {
    game_set_pause(3);
    HeroSlot* h = g_level_system.hero.get();
    const u32 costume = game_word(0x1c4);
    if (!(u32(h->flags) & kSlotLoaded) || s32(h->index) != s32(costume)) return;
    hud_movie_start();
    hero_spawn();
    flow_word(0x90) = 1u;
    if (u32(flow_word(0xc4)) != 0) checkpoint_restart();
    else level_load_fresh(g_00505720, nullptr, 0);
    game_flow_level_start(u32(flow_word(0xc4)) == 0 ? 1 : 0, flow_word(0x30));
}

// @gow1 000a5478
void game_flow_death_frame() {
    const s32 running = death_timer_running();
    if (running != 0) {
        game_set_pause(0);
        if (death_timer_tick() == 0) return;
        u32 screen = 2;
        if (player_death_offer(u32(g_player_obj)) != 0) {
            bool arena = false;
            for (const auto& slot : g_level_system.levels) {
                const LevelSlot* l = slot.get();
                if (l && (u32(l->flags) & 1) && sdk::strnicmp(l->name, "Arena", 5) == 0) {
                    arena = true;
                    break;
                }
            }
            if (!arena) {
                platform::trophy_unlock(0x14);
                screen = 3;
            }
        }
        game_word(0x278) = 0u;
        game_word(0x25c) = screen;
        game_prompts_redraw(g_game_statics.game.get());
        game_word(0x27c) = 0u;
        death_timer_clear();
        return;
    }
    game_set_pause(1);
    if (u32(game_word(0x27c)) == 0) return;
    music_player_set_mix(1.0f, music_player(), 0);
    const u32 choice = game_word(0x278);
    if (choice == 1) {
        game_word(0x1a8) = u32(running);
        game_flow_start();
        return;
    }
    if (choice == 2) {
        flow_word(0xc8) = 1u;
    } else if (choice != 0) {
        return;
    }
    game_flow_continue();
}

// @gow1 000a4824
void game_flow_save(u32 arg) {
    if (s32(flow_state()) != 0xb) return;
    game_hud_drop();
    flow_word(0x5c) = arg;
    game_word(0x278) = 0u;
    game_word(0x268) = u32(flow_word(0x5c));
    game_prompts_redraw(g_game_statics.game.get());
    game_word(0x27c) = 0u;
    render::g_video._4c = 0u;
    flow_state() = 0xf;
}

// @gow1 000a2cf4
void game_menu_hud_off() {
    game_word(0x280) = 0;
    game_word(0x284) = 0;
    flow_word(0x28) = u32(game_word(0x1bc));
    game_word(0x1bc) = 1;
    flow_word(0x2c) = u32(game_word(0x278));
    game_word(0x278) = 0;
    game_hud_off(g_game_statics.game.get(), 0);
    render::g_video._4c = 0;
}

// @gow1 000a2ee0
void game_prompt_show_queued() {
    Game* g = g_game_statics.game.get();
    if (u32(game_word(0x1528)) != 0 || u32(game_word(0x152c)) != 0 || u32(game_word(0x1530)) != 0) return;
    s32 id = -1;
    for (s32 i = 7; i >= 0; --i) {
        id = g_prompt_ids[i];
        if (id != -1) break;
    }
    // PC: GOWC_PROMPT_TEST=<a>[-<b>] shows HUD prompt a (or a..b
    static const char* const test = std::getenv("GOWC_PROMPT_TEST");
    if (test && id == -1) {
        static u32 calls = 0;
        const s32 a = std::atoi(test);
        const char* dash = std::strchr(test, '-');
        const s32 b = dash ? std::atoi(dash + 1) : a;
        id = a + s32((calls++ / 120) % u32(b - a + 1));
    }
    game_set_prompt(g, id);
}

// @gow1 000a3090
u32 game_prompt_take_request() {
    Game* g = g_game_statics.game.get();
    if (s32(game_word(0x20c)) != -1 || u32(game_word(0x1574)) != 2 || u32(game_word(0x1528)) != 0 ||
        u32(game_word(0x152c)) != 0 || u32(game_word(0x1530)) != 0)
        return 0;
    PromptRequest r;
    if (page_queue_take(&r) == 0) return 0;
    if (s32(r.prompt) >= 0) {
        game_word(0x1548) = u32(r.flag);
        game_word(0x1550) = u32(r.arg);
        game_prompt_show(g, s32(r.prompt), r.time);
        return 1;
    }
    if (s32(r.choice) >= 0) {
        game_choice_open(g, s32(r.choice));
        return 1;
    }
    const s32 held = r.held;
    if (held < 0) return 1;
    if (s32(r.hint_a) != 0) {
        if (s32(game_word(0x14)) != s32(r.hint_a)) {
            game_word(0x14) = u32(r.hint_a);
            game_word(0x214) = 2;
            game_prompts_redraw(g);
        }
    } else if (s32(r.hint_b) != 0 && s32(game_word(0x18)) != s32(r.hint_b)) {
        game_word(0x18) = u32(r.hint_b);
        game_word(0x218) = 2;
        game_prompts_redraw(g);
    }
    game_word(0x5c) = u32(r.arg);
    game_word(0x1530) = u32(held);
    game_word(0x228) = u32(held);
    game_prompts_redraw(g);
    if (held == 0) return 1;
    game_hud_off(g, 1);
    *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(g) + 0x153c) = -1.0f;
    game_prompt_controls(g, 1);
    game_word(0x27c) = 0;
    return 1;
}

// @gow1 000a3954
void game_flow_playing() {
    // PC: photo mode (platform/pc_camera.h) holds the world as the pause menu does, without the menu
    if (platform::pc_camera::photo_active()) {
        game_set_pause(1);
        pc_photo_camera_frame();
        return;
    }
    platform::pc_camera::note_play_frame();
    game_set_pause(0);
    if (u32(render::g_video._4c) == 0) render::g_video._4c = 1;
    player_stats_timers_tick(u32(s64(f32(g_0052b750) * 1000.0f)));
    const auto* pad = reinterpret_cast<const be<u32>*>(g_006d074c + 8 + 0x28);
    const u32 held = pad[0];
    const u32 changed = held ^ u32(pad[1]);
    const u32 pressed = held & changed;
    if (pressed & 0x100) flow_word(0x68) = 1;
    if (pressed & 0x800) flow_word(0x6c) = 1;
    const u32 released = changed & ~held;
    bool menu = u32(flow_word(0x70)) != 0;
    const u32 start_down = flow_word(0x68);
    if (!menu && start_down != 0 && u32(flow_word(0x6c)) == 0 && (released & 0x100)) menu = true;
    if (!menu && platform::g_sysutil->pads_intercepted != 0) menu = true;
    if (menu) {
        u32 page = 1;
        for (s32 i = 0; i < 2; ++i) {
            LevelSlot* s = g_level_system.levels[i].get();
            if (!s || !(u32(s->flags) & 1)) continue;
            if (sdk::strnicmp(s->name, "Arena", 5) == 0 || sdk::stricmp(s->name, "Olymp04") == 0) {
                page = 2;
                break;
            }
        }
        game_menu_hud_off();
        game_word(0x254) = page;
        game_prompts_redraw(g_game_statics.game.get());
        flow_word(0x68) = 0;
        flow_word(0x20) = 0xc;
        flow_word(0x6c) = 0;
        return;
    }
    if (u32(flow_word(0x6c)) != 0 && start_down == 0 && (released & 0x800)) {
        game_menu_hud_off();
        game_word(0x258) = 1;
        game_prompts_redraw(g_game_statics.game.get());
        flow_word(0x68) = 0;
        flow_word(0x20) = 0xd;
        flow_word(0x6c) = 0;
        return;
    }
    if (released & 0x100) flow_word(0x68) = 0;
    if (released & 0x800) flow_word(0x6c) = 0;
    if (game_prompt_take_request() != 0) return;
    game_prompt_show_queued();
}

}
