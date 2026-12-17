#pragma once
#include "gowc/types.h"
#include "sdk/spurs.h"

namespace gowc::edge {

u32 zlib_inflate_task_context_save_size();     // 0x264508
u32 zlib_inflate_queue_size(u32 max_entries);  // 0x264554
ps3::CellSpursLFQueue* zlib_create_inflate_queue(ps3::CellSpurs* spurs, u32 max_entries, void* buffer,
                                                u32 buffer_size);
void zlib_destroy_inflate_queue(ps3::CellSpursLFQueue* queue);   // 0x264518
u32 zlib_create_inflate_task(ps3::CellSpursTaskset* taskset, void* context_save, ps3::CellSpursLFQueue* queue);

bool zlib_try_add_inflate_queue_element(ps3::CellSpursLFQueue* q, const void* in, u32 in_size, void* out,
                                        u16 skip_before, u32 out_size, u16 skip_after, be<u32>* counter,
                                        ps3::CellSpursEventFlag* ef, u16 bits, u32 flags);
bool zlib_try_add_inflate_queue_element(ps3::CellSpursLFQueue* q, const void* in, u32 in_size, void* out, u32 out_size,
                                        be<u32>* counter, ps3::CellSpursEventFlag* ef, u16 bits, u32 flags);
void zlib_add_inflate_queue_element(ps3::CellSpursLFQueue* q, const void* in, u32 in_size, void* out, u16 skip_before,
                                    u32 out_size, u16 skip_after, be<u32>* counter, ps3::CellSpursEventFlag* ef,
                                    u16 bits, u32 flags);
void zlib_add_inflate_queue_element(ps3::CellSpursLFQueue* q, const void* in, u32 in_size, void* out, u32 out_size,
                                    be<u32>* counter, ps3::CellSpursEventFlag* ef, u16 bits, u32 flags);

}
