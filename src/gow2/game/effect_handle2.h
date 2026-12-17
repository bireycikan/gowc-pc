#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/orb/effect_handle.h"

namespace gowc::orb {

enum : u32 {
    kFx2Looped = 0x1,
    kFx2Stop = 0x2,
    kFx2Attached = 0x4,
    kFx2Dead = 0x80000000,
};

struct FxHandle2 : GameHandle {
    bep<const void> listener;            // 0x0c
    bep<engine::Instance> instance;      // 0x10
    bep<void> on_end;                    // 0x14
    be<u16> clips_left;                  // 0x18
    u8 _1a[2];
};
GOWC_SIZE(FxHandle2, 0x1c);

FxHandle2* fx_handle_alloc2(u8* level);                                  // 0xc683c
void fx_handle_free2(void* h);                                           // 0xc67dc
void fx_handle_construct2(FxHandle2* h, engine::Instance* in, u32 flags);   // 0xc9a54
void fx_handle_construct_def2(FxHandle2* h, const engine::ObjDef* def, u32 flags);   // 0xc8f04
void fx_handle_begin2(FxHandle2* h, engine::Instance* in, u32 flags, engine::Mat4 m, engine::Instance* parent,
                      s32 joint);                                        // 0xc74b8
void fx_handle_construct_up2(FxHandle2* h, engine::Instance* in, u32 flags, engine::Vec4 pos, engine::Vec4 up,
                             engine::Instance* parent, s32 joint);   // 0xc9174
void fx_handle_construct_def_at2(FxHandle2* h, const engine::ObjDef* def, u32 flags, engine::Mat4 m,
                                 engine::Instance* parent, s32 joint);   // 0xc8bdc
void fx_handle_set_bones2(FxHandle2* h, void* bd);                      // 0xc6888
void fx_handle_set_rate2(FxHandle2* h, f32 rate);                        // 0xc65ec
void fx_handle_register2(GameHandle* h);                                 // 0xc34d0

}
