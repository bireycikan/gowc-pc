#include <cstring>
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/render/video.h"
#include "gow2/game/c4_handle2.h"

namespace gowc::engine { struct C4Obj; }
namespace gowc::game {
void scr_shield2(engine::C4Obj* co);   // 0x13a5d4
void scr_ares_sky_first_run2(engine::C4Obj* o);   // 0x3b6b20
void scr_weather_first_run2(engine::C4Obj* o);   // 0x3b6eac
void scr_lens_flare_first_run2(engine::C4Obj* o);   // 0x3b610c
void scr_grid_run2(engine::C4Obj* o);   // 0x7165c
}

namespace gowc::engine { struct C4Obj; }
namespace gowc::rope { void scr_rope_skinned_first_run2(engine::C4Obj* obj); }   // 0x3b663c
namespace gowc::engine {
struct C4Obj;
}

namespace gowc::snd { void sound_mode_init(); }

extern "C" {
extern gowc::u8 g_005436a0[0x70];          // +0x50
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00576864;

extern gowc::u8 g_00577c30[0x278];

}

namespace gowc::engine {
using C4Fn = void(C4Obj*);
void script_type_register_run(const char* name, C4Fn* run);   // 0x2504f0
void record_types_init2();    // 0x2b9f70
void record_type_set(u32 type, void (*loader)(void*, void*));   // 0x2b970c
void servers_init();          // 0x2b66fc
}

namespace gowc::game {

void scr_break2(engine::C4Obj* obj);   // 0xfe97c
void rumble_handle_first_run2(u8* o);   // 0x3a66b0
void scr_shadow_first_run2(engine::C4Obj* o);   // 0x3b679c
void modulate_run2(engine::C4Obj* co);   // 0x11decc
void scr_virtual_wind_c10(engine::C4Obj* co);   // 0x140d90
void scr_sky_first_run2(engine::C4Obj* o);      // 0x3b6a00
void scr_far_clip_first_run2(engine::C4Obj* o);   // 0x3b5120
void scr_ghost_trail_first_run2(engine::C4Obj* o);   // 0x3b5960
void game_handles_frame2();   // 0xb7730
void game_construct2(void* g);   // 0x393c8
void game_set_prompt2(void* g, u32 hash);   // 0x2fdd4

// @gow2 000b3ef4
void flow_bytes_reset2() {
    g_00577c30[0x7a] = 0;
    g_00577c30[0x79] = 0xff;
}

// @gow2 000b62b4
void prompts_reset2() {
    auto* ids = reinterpret_cast<be<u32>*>(g_00577c30 + 0x7c);
    for (int i = 0; i < 8; ++i) ids[i] = 0;
    game_set_prompt2(ptr<void>(u32(g_005761f4)), 0);
}
void level_system_init2();   // 0x41d44
void tmove_init2();          // 0xe4964
void grapple_points_init2(); // 0x10f5fc
void c26_root_node_init2();  // 0x2a621c
void music_player_create2();
void viewport_init2();   // 0xb7654
void fullscreen_effect_register2();   // 0x10c038
void blood_spots_create2();   // 0xd3fc0
void hermes_effects_init2();   // 0x112cd8
void music_statics_clear2();   // 0xce12c
void save_stream_reset2();   // 0xca448
void script_entities_init2();   // 0x2db38
void follow_init2();   // 0x582f8
void player_controls_create2();   // 0x97800
void sound_group_init2();   // 0x13ef0c

namespace {
const char kDefaultName[0x18] = {};   // 0x4c8f18
}

// @gow2 00250e3c @gow2 00250f1c
void c4_handle_def_init2(C4HandleDef2* d, const C4HandleParams* p, void* cb) {
    d->_04 = 0;
    d->id = 4;
    d->_20 = u16(p->_1e);
    d->_22 = u16(p->_1c);
    d->_42 = u16(p->_20);
    d->_40 = u16(p->_22);
    char name[0x18];
    std::strncpy(name, kDefaultName, 0x18);
    name[0x17] = 0;
    d->_4c = 0;
    std::memcpy(d->name, name, 0x18);
    d->cb = cb;
    d->_24 = 0;
    d->_28 = 0;
    d->_2c = 0;
    d->_34 = 0;
    d->_38 = 0;
    d->_3c = 0;
    d->buf = nullptr;
    d->_48 = 0;
}

engine::ObjHdr* c4_handle_create2(u16 f1e, void* cb) {
    C4HandleParams params;
    params.id = 4;
    std::strncpy(params.name, "", 0x18);
    params.name[0x17] = 0;
    params._1e = f1e;
    params._22 = 0;
    params._1c = 0;
    params._20 = 0;
    C4HandleDef2 def;
    c4_handle_def_init2(&def, &params, cb);
    engine::ObjClass* c4 = engine::class_by_type(4);
    engine::ObjHdr* h = c4->vt->create(c4, reinterpret_cast<const engine::ObjDef*>(&def));
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0x1c) = 0;
    if (def.buf) mem::free_checked(def.buf.get());
    return h;
}

engine::ObjHdr* c4_handle_spawn2(u16 f1e, void* cb) {
    engine::ObjHdr* h = c4_handle_create2(f1e, cb);
    engine::ObjClass* m = engine::obj_class_of(h);
    m->vt->activate(m, h);
    return h;
}

// @gow2 000c9ec8
void rumble_handle_spawn2() { c4_handle_spawn2(0x3e8, reinterpret_cast<void*>(rumble_handle_first_run2)); }

void player_type_register();
void enemy1_type_register();
void hero_break_type_register();
void balance_geom_type_register();
void arrow_emitter_type_register();
void save_point_type_register();
void pegasus_type_register();
void reactive_type_register();
void pegasus_enemy_type_register();
void io_misc_type_register();
void io_tandf_type_register();
void io_csm_type_register();
void breakable_type_register();
void handlers_init2();
void group_list_init2();
void pendulum_scripts_register();
void camera_sway_register();
void camera_shake_register();

void level_neighbours_record2(void* record, void* payload);   // 0x3fc3c

// @gow2 00040078
void level_loader_init2() { engine::record_type_set(0x12, level_neighbours_record2); }

// @gow2 000b775c
void game_init2() {
    engine::record_types_init2();
    engine::servers_init();
    render::video_arenas_init2();
    snd::sound_mode_init();
    level_loader_init2();
    engine::script_type_register_run("SCR_Sky", scr_sky_first_run2);
    engine::script_type_register_run("SCR_AresSky", game::scr_ares_sky_first_run2);
    engine::script_type_register_run("SCR_FarClip", scr_far_clip_first_run2);
    engine::script_type_register_run("SCR_RopeSkinned", rope::scr_rope_skinned_first_run2);
    engine::script_type_register_run("SCR_Weather", game::scr_weather_first_run2);
    engine::script_type_register_run("SCR_LensFlare", game::scr_lens_flare_first_run2);
    engine::script_type_register_run("SCR_GhostTrail", scr_ghost_trail_first_run2);
    engine::script_type_register_run("SCR_Shadow", scr_shadow_first_run2);
    engine::script_type_register_run("SCR_Break", game::scr_break2);
    engine::script_type_register_run("SCR_Shield", gowc::game::scr_shield2);
    engine::script_type_register_run("SCR_Modulate", modulate_run2);
    engine::script_type_register_run("SCR_Grid", game::scr_grid_run2);
    engine::script_type_register_run("SCR_VirtualWind", scr_virtual_wind_c10);
    pendulum_scripts_register();
    camera_sway_register();
    camera_shake_register();
    player_type_register();
    enemy1_type_register();
    hero_break_type_register();
    balance_geom_type_register();
    arrow_emitter_type_register();
    save_point_type_register();
    pegasus_type_register();
    reactive_type_register();
    pegasus_enemy_type_register();
    io_misc_type_register();
    io_tandf_type_register();
    io_csm_type_register();
    breakable_type_register();
    handlers_init2();
    group_list_init2();
    level_system_init2();   // 0x41d44
    char* name = reinterpret_cast<char*>(g_005436a0 + 0x50);
    if (name[0] == 0) {
        const u32 base = g_00576790;
        const u32 at = base + 0x408;
        const u32 off = *ptr<be<u32>>(at);
        std::strcpy(name, ptr<const char>(off ? off + at : 0));
    }
    tmove_init2();
    grapple_points_init2();
    rumble_handle_spawn2();   // 0xc9ec8
    c26_root_node_init2();
    music_player_create2();   // 0xcc1bc
    sound_group_init2();   // 0x13ef0c
    player_controls_create2();   // 0x97800
    follow_init2();   // 0x582f8
    script_entities_init2();   // 0x2db38
    save_stream_reset2();   // 0xca448
    music_statics_clear2();   // 0xce12c
    hermes_effects_init2();   // 0x112cd8
    blood_spots_create2();   // 0xd3fc0
    fullscreen_effect_register2();   // 0x10c038
    viewport_init2();   // 0xb7654
    void* o = mem::alloc(0x2024);
    game_construct2(o);   // 0x393c8
    g_005761f4 = addr_of(o);

    C4HandleParams params;
    params.id = 4;
    std::strncpy(params.name, "", 0x18);
    params.name[0x17] = 0;
    params._1e = 0x500;
    params._22 = 0;
    params._1c = 0;
    params._20 = 0;
    C4HandleDef2 def;
    c4_handle_def_init2(&def, &params, reinterpret_cast<void*>(game_handles_frame2));
    engine::ObjClass* c4 = engine::class_by_type(4);
    engine::ObjHdr* h = c4->vt->create(c4, reinterpret_cast<const engine::ObjDef*>(&def));
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0x1c) = 0;
    if (def.buf) mem::free_checked(def.buf.get());
    engine::ObjClass* m = engine::obj_class_of(h);
    m->vt->activate(m, h);
    g_00576864 = 0;
    flow_bytes_reset2();   // 0xb3ef4
    prompts_reset2();   // 0xb62b4
    *reinterpret_cast<be<u32>*>(g_005436a0 + 0x64) = 1;
}

}
