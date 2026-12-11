#pragma once
#include "gowc/types.h"

namespace gowc::engine {
struct Mat4;
}

namespace gowc::game {

struct GroupLink;

GroupLink* group_link_alloc(u32 size);
void group_link_construct(GroupLink* l, u8* owner);
void group_link_reset(GroupLink* l);
void group_link_set(GroupLink* l, u8* group);
void* walker_alloc(u32 size);
void walker_set_matrix(u8* w, const engine::Mat4* m);
void walker_free(void* w);

}
