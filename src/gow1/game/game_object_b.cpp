#include <cstdio>

#include "gow1/engine/flash_player.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/object.h"
#include "gow1/engine/rumble.h"
#include "gow1/game/game_object.h"
#include "gow1/game/level_system.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_0053aaa4[];
extern gowc::be<gowc::u32> g_00539c68;
extern gowc::be<gowc::u32> g_00505054;
extern gowc::u8 g_0052b5c0[0x64];
extern gowc::u8 g_006cfe0c[0x194];
}

namespace gowc::render {
void set_screen_aa(u8 mode);   // 0x14d6ec
}
namespace gowc::engine {
void sound_set_playback_mode(s32 mode);                  // 0x1b3054
void sound_category_volume_set(u32 category, s32 volume);   // 0x1b29c8
}

namespace gowc::game {

struct FeedbackConfig;
extern FeedbackConfig g_feedback_config;              // 0x50e808
extern bep<engine::RumblePlayer> g_rumble_player;     // 0x53b64c
extern be<f32> g_rumble_time_left;                    // 0x53b650

s32 game_msg_lookup(u32 id, be<u32>* first);   // 0x2d054
void game_prompt_controls(Game* g, u32 on);    // 0x2cf1c

char g_menu_name[0x10];   // @gow1 00539748
char g_msg_name[0x10];    // @gow1 00539758

namespace {

be<u32>& var_at(Game* g, u32 off) { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(g) + off); }
be<f32>& float_at(Game* g, u32 off) { return *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(g) + off); }

u32 msg(u32 i) { return addr_of(g_game_statics.msgs.get()[i].get()); }

bool is_separator(u32 line) {
    const char* p = ptr<const char>(line);
    return p[0] == '-' && p[1] == '-';
}

}

// @gow1 0002c96c
void game_button_targets_set(Game*, u32 button, u32 target) {
    u8* b = ptr<u8>(button);
    for (u32 i = 0; i < u32(*reinterpret_cast<be<u16>*>(b + 2)); ++i) {
        u8* action = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(b + 4)) + i * 8);
        auto& t = *reinterpret_cast<be<u32>*>(action + 4);
        if (u32(t) != 0) t = target;
    }
}

// @gow1 0002cfc4
void game_message_type_on(Game*, s32 from, s32 to) {
    char* first = reinterpret_cast<char*>(g_game_statics._04 + 4);    // 0x539650
    char* last = reinterpret_cast<char*>(g_game_statics._04 + 0x24);  // 0x539670
    std::sprintf(first, "PS2_MessageTemplate_Line%d", from);
    std::sprintf(last, "PS2_MessageTemplate_Line%d", to);
    engine::flash_type_on_start(first, last);
}

// @gow1 00033cfc
void game_choice_open(Game* g, s32 choice) {
    if (u32(var_at(g, 0x1528)) != 0) {
        var_at(g, 0x204) = 0u;
        game_prompts_redraw(g);
        game_flash_stop(g);
        var_at(g, 0x1548) = 0u;
        var_at(g, 0x1bc) = 1u;
        var_at(g, 0x1540) = 0u;
        var_at(g, 0x1528) = 0u;
    }
    if (u32(var_at(g, 0x152c)) != 0) {
        var_at(g, 0x208) = 0u;
        var_at(g, 0x278) = 1u;
        game_prompts_redraw(g);
        var_at(g, 0x152c) = 0u;
        var_at(g, 0x1bc) = 1u;
    }
    if (u32(var_at(g, 0x1530)) != 0) {
        var_at(g, 0x5c) = 0u;
        var_at(g, 0x1530) = 0u;
        var_at(g, 0x228) = 0u;
        game_prompts_redraw(g);
    }

    be<u32> first_be;
    const s32 n = game_msg_lookup(u32(choice), &first_be);
    if (n == 0) {
        std::sprintf(g_menu_name, "Menu %d", choice);
        var_at(g, 0xac) = addr_of("Yes");
        var_at(g, 0xb0) = addr_of("No");
        var_at(g, 0x208) = 0xcu;
        var_at(g, 0xa0) = addr_of(g_menu_name);
        var_at(g, 0x278) = 1u;
        game_prompts_redraw(g);
        game_hud_off(g, 1);
        var_at(g, 0x1bc) = 1u;
    } else {
        const u32 first = first_be;
        s32 heading = 0;
        s32 star = 0;
        for (s32 i = 0; i < n; ++i) {
            const u32 line = msg(first + u32(i));
            if (is_separator(line)) {
                heading = i;
                continue;
            }
            if (heading != 0 && *ptr<const char>(line) == '*') star = i - heading;
        }
        const s32 options = n - heading - 1;
        if (heading > 0) var_at(g, 0xa0) = msg(first);
        if (heading > 1) var_at(g, 0xa4) = msg(first + 1);
        if (heading > 2) var_at(g, 0xa8) = msg(first + 2);
        for (s32 k = 0; k < 5; ++k)
            if (options > k) var_at(g, 0xac + 4 * u32(k)) = msg(first + u32(heading) + 1 + u32(k));
        s32 chosen = options;
        if (star != 0) {
            chosen = star;
            if (star >= 1 && star <= 5) {
                be<u32>& option = var_at(g, 0xac + 4 * u32(star - 1));
                option = u32(option) + 1;
            }
        }
        var_at(g, 0x208) = u32(options + heading * 10);
        var_at(g, 0x278) = u32(chosen);
        game_prompts_redraw(g);
        if (heading != 0) game_hud_off(g, 1);
        else var_at(g, 0x152c) = 0u;
        var_at(g, 0x1bc) = 1u;
    }
    float_at(g, 0x153c) = -1.0f;
    var_at(g, 0x152c) = u32(choice);
    var_at(g, 0x27c) = 0u;
    game_prompt_controls(g, 1);
}

// @gow1 00034164
void game_prompt_page_show(Game* g) {
    be<u32> first_be;
    const s32 n = game_msg_lookup(u32(s32(var_at(g, 0x1528))), &first_be);
    if (n == 0) {
        var_at(g, 0x1538) = 1u;
        std::sprintf(g_msg_name, "Msg %d", s32(var_at(g, 0x1528)));
        var_at(g, 0x88) = addr_of(g_msg_name);
        game_message_type_on(g, 1, 1);
        var_at(g, 0x204) = 1u;
        game_prompts_redraw(g);
        game_hud_off(g, 1);
        var_at(g, 0x1bc) = 1u;
    } else {
        var_at(g, 0x1538) = 1u;
        s32 pages = 1;
        s32 lines = 0;
        u32 start = 0;
        const u32 first = first_be;
        for (s32 i = 0; i < n; ++i) {
            const u32 line = msg(first + u32(i));
            if (is_separator(line)) {
                ++pages;
                var_at(g, 0x1538) = u32(pages);
                continue;
            }
            if (pages == s32(u32(var_at(g, 0x1534)) + 1)) {
                if (lines == 0) start = first + u32(i);
                ++lines;
            }
        }
        if (u32(lines - 1) > 2) {
            var_at(g, 0x204) = 0u;
            game_prompts_redraw(g);
            game_flash_stop(g);
            var_at(g, 0x1548) = 0u;
            var_at(g, 0x1bc) = 1u;
            var_at(g, 0x1528) = 0u;
            return;
        }
        const bool button = u32(var_at(g, 0x1548)) != 0 && u32(var_at(g, 0x154c)) != 0;
        if (pages <= 1 && !button) {
            var_at(g, 0x88) = msg(start);
            if (lines > 1) var_at(g, 0x8c) = msg(start + 1);
            if (lines > 2) var_at(g, 0x90) = msg(start + 2);
            game_message_type_on(g, 1, lines);
            var_at(g, 0x204) = u32(lines);
            game_prompts_redraw(g);
            if (lines == 0) {
                game_flash_stop(g);
                var_at(g, 0x1548) = 0u;
                var_at(g, 0x1528) = 0u;
            } else {
                game_hud_off(g, 1);
            }
            var_at(g, 0x1bc) = 1u;
        } else {
            if (lines == 1) {
                var_at(g, 0x88) = 0u;
                var_at(g, 0x90) = 0u;
                var_at(g, 0x8c) = msg(start);
                if (u32(var_at(g, 0x1550)) == 0 && !button) game_message_type_on(g, 2, 2);
            } else {
                var_at(g, 0x88) = msg(start);
                var_at(g, 0x8c) = msg(start + 1);
                var_at(g, 0x90) = lines > 2 ? msg(start + 2) : 0u;
                if (u32(var_at(g, 0x1550)) == 0 && !button) game_message_type_on(g, 1, lines);
            }
            if (u32(var_at(g, 0x1534)) == 0) {
                if (!button) {
                    var_at(g, 0x204) = 3u;
                    game_prompts_redraw(g);
                    game_hud_off(g, 1);
                    var_at(g, 0x1bc) = 1u;
                } else {
                    game_button_targets_set(g, var_at(g, 0x154c), var_at(g, 0x1548));
                    u32 arg = var_at(g, 0x1550);
                    if (arg != 0) {
                        const u8* player = ptr<u8>(u32(g_player_obj));
                        const u8* hero = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(player + 4)));
                        const s32 health = s32(f32(*reinterpret_cast<const be<f32>*>(hero + 0x164)));
                        if (s32(var_at(g, 0x14)) != health) {
                            var_at(g, 0x14) = u32(health);
                            var_at(g, 0x214) = 2u;
                            game_prompts_redraw(g);
                        }
                        const s32 magic = s32(f32(*reinterpret_cast<const be<f32>*>(g_0053aaa4 + 0x5c)));
                        if (s32(var_at(g, 0x18)) != magic) {
                            var_at(g, 0x18) = u32(magic);
                            var_at(g, 0x218) = 2u;
                            game_prompts_redraw(g);
                        }
                        const u32 orbs = *reinterpret_cast<const be<u16>*>(g_0053aaa4 + 0x68);
                        if (s32(var_at(g, 0x1d0)) != s32(orbs)) {
                            var_at(g, 0x1d0) = orbs;
                            var_at(g, 0x21c) = 2u;
                            game_prompts_redraw(g);
                        }
                        var_at(g, 0x1554) = u32(var_at(g, 0x1528));
                        arg = var_at(g, 0x1550);
                        var_at(g, 0x27c) = 0u;
                        var_at(g, 0x1528) = 0u;
                    }
                    var_at(g, 0x228) = 8u;
                    var_at(g, 0x1530) = 8u;
                    var_at(g, 0x5c) = arg;
                    game_prompts_redraw(g);
                    game_hud_off(g, 1);
                    var_at(g, 0x1550) = 0u;
                }
            }
        }
    }

    var_at(g, 0x27c) = 0u;
    var_at(g, 0x1578) = 0u;
    if (f32(float_at(g, 0x153c)) > 0.0f) {
        float_at(g, 0x1540) = 0.0f;
        var_at(g, 0x9c) = 0u;
    } else {
        game_prompt_controls(g, 1);
        if (u32(var_at(g, 0x1528)) - 500u <= 99u) {
            var_at(g, 0x9c) = 0u;
            var_at(g, 0x1578) = 1u;
        } else {
            var_at(g, 0x9c) = 1u;
        }
    }
    if (u32(var_at(g, 0x1530)) == 0) var_at(g, 0x1bc) = 0u;
}

// @gow1 0002c5f8
void game_progressive_scan_set(Game* g, u32 on) {
    var_at(g, 0x2a0) = on;
    g_00539c68 = on;
}

// @gow1 0002c608 @gow2-open 0002f3c8
void game_progressive_scan_changed(Game* g, GameVar* v) { game_progressive_scan_set(g, *v->value.get()); }

// @gow1 0002c618
void game_deflicker_set(Game* g, u32 on) {
    var_at(g, 0x2a4) = on;
    g_00505054 = on;
}

// @gow1 0002c628
void game_deflicker_changed(Game* g, GameVar* v) { game_deflicker_set(g, *v->value.get()); }

// @gow1 0002f18c
void game_sound_mode_set(Game* g, s32 mode) {
    var_at(g, 0x2a8) = u32(mode);
    engine::sound_set_playback_mode(mode);
}

// @gow1 0002f1b8 @gow2-open 00031b40
void game_sound_mode_changed(Game* g, GameVar* v) { game_sound_mode_set(g, s32(u32(*v->value.get()))); }

// @gow1 0002f1c8
void game_widescreen_set(Game* g, s32 on) {
    render::set_screen_aa(on == 1 ? 1 : 0);
    var_at(g, 0x29c) = u32(on);
}

// @gow1 0002f220 @gow2-open 00033b90 @gow2-open 00033bf8
void game_widescreen_changed(Game* g, GameVar* v) { game_widescreen_set(g, s32(u32(*v->value.get()))); }

// @gow1 000b545c
void feedback_vibration_set(u32 on) {
    *reinterpret_cast<be<u32>*>(&g_feedback_config) = on;
    if (on == 0) {
        g_rumble_time_left = 0.0f;
        engine::rumble_player_release(g_rumble_player.get());
    }
}

// @gow1 0002f230
void game_vibration_set(Game* g, u32 on) {
    var_at(g, 0x298) = on;
    feedback_vibration_set(on);
}

// @gow1 0002f25c
void game_vibration_changed(Game* g, GameVar* v) {
    const u32 on = *v->value.get();
    game_vibration_set(g, on);
    if (on != 0) var_at(g, 0x15a8) = 1u;
}

// @gow1 0002f2ac
void game_sound_volume_set(Game* g, s32 v) {
    var_at(g, 0x294) = u32(v);
    engine::sound_category_volume_set(1, s32(u32(v) << 10) / 10);
}

// @gow1 0002f2fc
void game_music_volume_set(Game* g, s32 v) {
    var_at(g, 0x290) = u32(v);
    engine::sound_category_volume_set(0, s32(u32(v) << 10) / 10);
}

// @gow1 0002f34c @gow2-open 00033ea0
void game_volume_changed(Game* g, GameVar* v) {
    s32 level = s32(u32(*v->value.get()));
    if (level <= 0) level = 0;
    else if (level > 9) level = 10;
    if (v->name.get()[0] == 'M') game_music_volume_set(g, level);
    else game_sound_volume_set(g, level);
}

namespace {
u8* drop_shadow_target(Game* g) {
    for (auto& f : g->prompts) {
        if (!f) continue;
        const u8* player = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(f.get()) + 0xdc)));
        if (const u32 fmt = *reinterpret_cast<const be<u32>*>(player + 0xd30)) return ptr<u8>(fmt);
    }
    return nullptr;
}
}

// @gow1 0002f3b4
void game_drop_shadow_color_changed(Game* g, GameVar* v) {
    if (u8* t = drop_shadow_target(g)) *reinterpret_cast<be<u32>*>(t + 0x2c) = u32(*v->value.get());
}

// @gow1 0002f53c
void game_drop_shadow_offset_changed(Game* g, GameVar* v) {
    if (u8* t = drop_shadow_target(g)) *reinterpret_cast<be<u32>*>(t + 0x30) = u32(*v->value.get());
}

// @gow1 0002dbe4
s32 game_msg_line(Game*, u32 id, s32 line, be<u32>* out) {
    be<u32> first;
    const s32 n = game_msg_lookup(id, &first);
    if (line < n) *out = msg(u32(first) + u32(line));
    return n;
}

// @gow1 0002dc54
void game_zone_name_show(Game* g, s32 zone) {
    be<u32> name;
    if (game_msg_line(g, u32(zone + 800), 0, &name) > 0) var_at(g, 0x84) = u32(name);
    else var_at(g, 0x84) = addr_of("Unknown zone");
}

// @gow1 0002dcbc
void game_zone_choice_changed(Game* g, GameVar* v) { game_zone_name_show(g, s32(u32(*v->value.get()))); }

// @gow1 0002df88
void game_pickup_line_show(f32 fade, Game* g, s32 which) {
    if (which < 0) {
        float_at(g, 0x1544) = 0.0f;
        var_at(g, 0x24c) = 0u;
        game_prompts_redraw(g);
        return;
    }
    be<u32> first;
    if (game_msg_lookup(u32(which), &first) == 0)
        std::sprintf(reinterpret_cast<char*>(g_game_statics._58), "Msg %d", which);
    else
        var_at(g, 0x40) = msg(first);
    float_at(g, 0x1544) = fade;
    var_at(g, 0x24c) = 1u;
    game_prompts_redraw(g);
}

// @gow1 0002c9bc
void game_memory_card_targets_reset(Game* g) {
    for (u32 i = 0; i < 4; ++i) game_button_targets_set(g, g->_14a4[2 + i], g->_14a4[1]);
}

// @gow1 0002dccc
void game_memory_card_images_set(Game* g, const be<s32>* ids) {
    const u32 obj = g->_14a4[0];
    if (obj == 0) return;
    auto* hdr = ptr<engine::ObjHdr>(obj + 4);
    engine::ObjClass* c = engine::obj_class_of(hdr);
    c->vt->slot_40(c, hdr);
    for (u32 i = 0; i < 4; ++i) {
        u32 target;
        const s32 id = ids[i];
        if (id > 0) {
            char name[24];
            std::sprintf(name, "TXR_SavePt%02d", id);
            target = addr_of(engine::find_named(name));
        } else {
            target = g->_14a4[1];
        }
        game_button_targets_set(g, g->_14a4[2 + i], target);
    }
    engine::ObjClass* c27 = g_006cffd0[27].get();
    c27->vt->slot_44(c27);
}

// @gow1 00035340
s32 level_shell_loaded() { return s32(u32(g_level_system.shell_loaded)); }

struct EmptyHolder;
struct EmptyHolderVt {
    void (*dtor)(EmptyHolder* self);      // 0x00
    void (*destroy)(EmptyHolder* self);   // 0x04
};
struct EmptyHolder {
    bep<const EmptyHolderVt> vt;   // 0x00
    be<u32> _04;                   // 0x04
    be<u32> _08;                   // 0x08
};
GOWC_SIZE(EmptyHolder, 0xc);

void empty_holder_destruct(EmptyHolder* self);
void empty_holder_destroy(EmptyHolder* self);
const EmptyHolderVt g_empty_holder_vt = {   // @gow1 004d13a0 @gow2-twin 00511368
    empty_holder_destruct, empty_holder_destroy,
};

// @gow1 00034e80 @gow1 00034e98 @gow2-twin 0003dc4c @gow2-twin 0003dc64
void empty_holder_construct(EmptyHolder* self) {
    self->_08 = 0u;
    self->vt = &g_empty_holder_vt;
    self->_04 = 0u;
}

// @gow1 00034f6c @gow1 00034f78 @gow2-twin 0003dd38 @gow2-twin 0003dd44
void empty_holder_destruct(EmptyHolder* self) { self->vt = &g_empty_holder_vt; }

// @gow1 00034f3c @gow2-twin 0003dd08
void empty_holder_destroy(EmptyHolder* self) {
    self->vt = &g_empty_holder_vt;
    mem::free_checked(self);
}

}

namespace gowc::engine {
// @gow1 001b29c8
void sound_category_volume_set(u32 category, s32 volume) {
    *reinterpret_cast<be<u32>*>(g_0052b5c0) = 1u;
    *reinterpret_cast<be<u32>*>(g_006cfe0c + 0x10 + 4 * category) = u32(volume);
}
}
