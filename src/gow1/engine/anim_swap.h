#pragma once
#include "gowc/types.h"

namespace gowc::engine {

void anim_swap_u16(void* p, s32 unused);
void anim_swap(u8* anim, s32 to_native);
u8* anim_record_find_group(u8* record, u32 hash);
s32 anim_record_find_anim(u8* record, u32 hash, s32 any_kind);
void anim_record_tween_vars(u8* record, const char* dir);
void anim_group_swap(u8* group, s32 to_native);
void anim_record_group_swap(u8* record, s32 to_native);
void anim_record_swap(u8* record, s32 to_native);
void anim_group_link(u8* record, u8* group);

}
