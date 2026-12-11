#pragma once
#include "gow1/render/shared_count.h"

namespace gowc::assets {

struct SharedHandle {
    bep<void> px;                      // 0x00
    bep<render::SharedCount> pn;       // 0x04
    u8 flag0;                          // 0x08
    u8 flag1;                          // 0x09
    u8 _0a[2];
};
GOWC_SIZE(SharedHandle, 0x0c);

void shared_handle_copy(SharedHandle* dst, const SharedHandle* src);
void shared_handle_swap(SharedHandle* a, SharedHandle* b);
void shared_handle_copy_clear_flag1(SharedHandle* dst, const SharedHandle* src);
void shared_handle_copy_flags(SharedHandle* dst, const SharedHandle* src);
void shared_handle_swap_flags(SharedHandle* a, SharedHandle* b);
SharedHandle* shared_handle_copy_set_flag1(SharedHandle* dst, SharedHandle* src);
u8 shared_handle_px_less(const SharedHandle* a, const SharedHandle* b);
u8 shared_handle_px_equal(const SharedHandle* a, const SharedHandle* b);

}
