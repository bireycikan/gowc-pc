#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

using PlayFunc = u32(SFXBlock* b, s32 index, s32 vol, s32 pan, s16 pm, s16 pb);

void set_print_func(void (*func)(const char*));
void set_grain_debug(s32 on);
s32 get_grain_debug();
void print_default(const char* text);
void init_handler_pool(Handler* pool, s32 count, u32 kind, s32 stride);
s32 run_effects(Effect* e, Handler* h);
void free_effects(Effect* e);
Effect* find_effect(Handler* h, u32 mask);
Effect* alloc_effect();
void add_effect(Handler* h, Effect* e);
void init_handler_types();
void init_handler_system();
PlayFunc* find_play_func(u32 type_id);
HandlerType* find_handler_type(u32 type_id);
f32 stream_group_gain(s32 group);
void update_streams();
void dump_handle_info(Handler* h);
void print_handler(Handler* h, u32 what);
void print_active_handlers(u32 what);
void unregister_handler_type(HandlerType* t);
void register_handler_type(HandlerType* t);
void remove_effect(Handler* h, Effect* e);
void remove_effect_by_mask(Handler* h, u32 mask);
void activate_handler(Handler* h);
Handler* alloc_handler_in(void* pool, s32 first, s32 end, u32 kind, s32 stride, u32 data);
Handler* alloc_handler(void* pool, s32 count, u32 kind, s32 stride, u32 data);
void stop_groups(u32 group_mask);
void continue_handler(Handler* h, s32 children);
void continue_groups(u32 group_mask);
void pause_handler(Handler* h, s32 children);
void pause_groups(u32 group_mask);
void attach_child(Handler* parent, u32 child_handle);
void free_handler(Handler* h, s32 children);
void stop_handler(Handler* h, s32 children, s32 immediate, s32 c);
void update_handlers();
s32 stop_child_with_data(Handler* parent, u32 data);
void stop_all_handlers();
void stop_handle(u32 handle, s32 children, s32 immediate, s32 c);
void stop_sounds_of(u32 data, s32 immediate, s32 c);
void set_tick(s32 tick);

}
