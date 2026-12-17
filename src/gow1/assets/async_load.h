#pragma once
#include "gow1/game/std_string.h"
#include "gow1/render/shared_count.h"
#include "sdk/ps3_api.h"
#include "sdk/ps3std/vector.h"

namespace gowc::assets {

struct AsyncLoadVt;

struct AsyncLoadShared {
    bep<const void> vt;   // 0x00
    be<u32> uses;         // 0x04
    be<u32> weaks;        // 0x08
    be<u32> _0c;
};

struct AsyncLoadSharedWords {
    be<u32> w0;
    be<u32> w1;
    be<u32> w2;
    bep<AsyncLoadShared> shared;
};

struct AsyncLoad {
    bep<const AsyncLoadVt> vt;          // 0x00
    game::StdString name;               // 0x04
    be<u32> w0;                         // 0x20
    be<u32> w1;                         // 0x24
    be<u32> w2;                         // 0x28
    bep<AsyncLoadShared> shared;        // 0x2c
    be<u32> field_30;                   // 0x30
    be<u32> field_34;                   // 0x34
    be<u32> flags;                      // 0x38
    be<s32> fd;                         // 0x3c
    CellFsAio aio;                      // 0x40
    be<s32> aio_id;                     // 0x68
    ps3std::vector<u8> data;            // 0x6c
    be<u32> buffer_size;                // 0x7c
    u8 build_done;                      // 0x80
    u8 _81[7];
};
GOWC_OFFSET(AsyncLoad, aio, 0x40);
GOWC_OFFSET(AsyncLoad, aio_id, 0x68);
GOWC_OFFSET(AsyncLoad, data, 0x6c);
GOWC_SIZE(AsyncLoad, 0x88);

struct AsyncLoadVt {
    void (*dtor)(AsyncLoad* self);       // 0x00
    void (*destroy)(AsyncLoad* self);    // 0x04
    void (*start)(AsyncLoad* self);      // 0x08
    s32 (*size_hint)(AsyncLoad* self);   // 0x0c
    void (*complete)(AsyncLoad* self);   // 0x10
};

extern const AsyncLoadVt g_async_load_vt;   // 0x4d99b8

void async_load_construct(AsyncLoad* self, const game::StdString* name, u32 field_34,
                          const AsyncLoadSharedWords* block, u32 field_30);   // 0x2c82a8

void async_load_start(AsyncLoad* self);   // 0x2c7024

inline u32 async_flag_31(const AsyncLoad* self) { return u32(self->flags) >> 31; }
inline u32 async_flag_30(const AsyncLoad* self) { return (u32(self->flags) >> 30) & 1; }
inline u32 async_flag_28(const AsyncLoad* self) { return (u32(self->flags) >> 28) & 1; }
inline void async_set_flag_30(AsyncLoad* self) { self->flags = u32(self->flags) | 0x40000000u; }

}
