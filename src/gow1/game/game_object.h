#pragma once
#include "gowc/types.h"
#include "gow1/engine/flash_player.h"
#include "gow1/engine/object.h"

namespace gowc::game {

struct GameVar {
    bep<const char> name;    // 0x00
    be<u32> type;            // 0x04
    bep<be<u32>> value;      // 0x08
    be<u32> saved;           // 0x0c
    bep<void> on_change;     // 0x10
    be<u32> _14;             // 0x14
};
GOWC_SIZE(GameVar, 0x18);

constexpr u32 kGameVarCount = 170;
constexpr u32 kGameVarSlots = 0xbf;

struct Game {
    engine::FlashVarSource src;       // 0x0000
    be<u32> vars[kGameVarCount];      // 0x0014
    GameVar var_slots[kGameVarSlots]; // 0x02bc
    be<u32> _14a4[6];                 // 0x14a4
    be<s32> move_base;                // 0x14bc
    be<s32> move_pos;                 // 0x14c0
    be<s32> move_speed;               // 0x14c4
    be<s32> move_start;               // 0x14c8
    be<s32> move_count;               // 0x14cc
    be<u32> move_count_a;             // 0x14d0
    be<u32> move_count_b;             // 0x14d4
    be<u32> move_first_0;             // 0x14d8
    be<s32> move_n_0;                 // 0x14dc
    be<s32> move_n_h;                 // 0x14e0
    be<u32> move_first_h;             // 0x14e4
    be<s32> move_n_locked;            // 0x14e8
    be<u32> move_first_locked;        // 0x14ec
    be<u32> move_redraw;              // 0x14f0
    be<f32> move_time;                // 0x14f4
    be<s32> bonus_count;              // 0x14f8
    be<s32> bonus_pos;                // 0x14fc
    be<s32> bonus_speed;              // 0x1500
    be<s32> bonus_start;              // 0x1504
    be<u32> bonus_redraw;             // 0x1508
    be<f32> bonus_time;               // 0x150c
    bep<const char> bonus_code;       // 0x1510
    be<u32> credits_step;             // 0x1514
    bep<const char> bonus_movie;      // 0x1518
    be<u32> bonus_pending;            // 0x151c
    be<u32> _1520;                    // 0x1520
    be<u32> movie_playing;            // 0x1524
    be<u32> _1528[12];                // 0x1528
    bep<engine::FlashInst> prompts[3];   // 0x1558
    bep<engine::Obj> body;            // 0x1564
    be<u32> prompt_anim;              // 0x1568
    be<s32> prompt;                   // 0x156c
    u8 _1570[0x30];
    be<u32> timer_shown;              // 0x15a0
    be<u32> hit_mode;                 // 0x15a4
    u8 _15a8[0x08];
};
GOWC_OFFSET(Game, var_slots, 0x2bc);
GOWC_OFFSET(Game, move_base, 0x14bc);
GOWC_OFFSET(Game, bonus_count, 0x14f8);
GOWC_OFFSET(Game, movie_playing, 0x1524);
GOWC_OFFSET(Game, prompts, 0x1558);
GOWC_OFFSET(Game, timer_shown, 0x15a0);
GOWC_SIZE(Game, 0x15b0);

constexpr u32 kVarTimerValue = 9;      // 0x038
constexpr u32 kVarTimerSeconds = 10;   // 0x03c
constexpr u32 kVarTimerEvent = 141;    // 0x248

void game_set_prompt(Game* g, s32 which);   // 0x2ce18
void game_construct(Game* g);                // 0x2ff4c
u32 game_level_movie_start(Game* g, const char* level);   // 0x2ef10
void game_level_movie_stop(Game* g, const char* name);    // 0x2edf0
void game_hud_movie_stop();                                // 0x35b50
void game_shell_movie_stop();                              // 0x35b80
void game_shell_movie_start();                             // 0x35bb0
void game_memory_card_buttons_find(Game* g, const char* name);   // 0x2f428
void game_events_reset(Game* g);                           // 0x2c7f4
void game_prompts_redraw(Game* g);           // 0x2de10
void game_move_list_update(Game* g, u32 reset);   // 0x2d894
void game_bonus_update(Game* g, u32 reset);       // 0x2e5cc
void game_frame_begin(Game* g);                  // 0x34cfc
s32 game_src_get(Game* g, const char* name, u32* type, const void** val);   // 0x2f5b0
void game_play_sound(Game* g, u32 slot, const char* sound);   // 0x2e3b4
void game_hit_counter(Game* g, u32 mode, s32 value, s32 amount, s32 msg);   // 0x2de70
void game_hud_off(Game* g, u32 all);         // 0x2fa04
void game_flash_stop(Game* g);               // 0x2cfa0
void game_prompt_show(Game* g, s32 prompt, f32 time);   // 0x3468c
void game_prompt_drop(Game* g, u32 post);   // 0x34798
void game_hud_drop();                        // 0xa2cac
void game_flow_death();                      // 0xa475c
void game_flow_save(u32 arg);                // 0xa4824
void prompt_set(u32 slot, s32 id);           // 0xa4240
void prompts_reset();                        // 0xa2f64
void checkpoint_reach(s32 id);               // 0xb6c7c

struct MsgIndexEntry {
    be<s16> id;          // 0x00
    be<u16> msg;         // 0x02
};
GOWC_SIZE(MsgIndexEntry, 4);

struct GameStatics {
    be<u32> buttons_wait;            // 0x00
    u8 _04[0x44];
    be<u32> msg_index_count;         // 0x48
    bep<MsgIndexEntry> msg_index;    // 0x4c
    bep<bep<char>> msgs;             // 0x50
    be<u32> hit_shown;               // 0x54
    u8 _58[0x10];
    char sounds[4][0x20];            // 0x68
    bep<Game> game;                  // 0xe8
    be<u32> credits_music;           // 0xec
    bep<char> text;                  // 0xf0
    be<u32> text_owned;              // 0xf4
    be<u32> msg_count;               // 0xf8
};
GOWC_OFFSET(GameStatics, game, 0xe8);
GOWC_SIZE(GameStatics, 0xfc);
extern GameStatics g_game_statics;   // 0x539648

}
