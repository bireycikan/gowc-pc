#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/game/script_entities.h"

namespace gowc::game {

struct SpawnBehaviour {
    bep<const char> name;   // 0x00
    bep<const void> data;   // 0x04
};
GOWC_SIZE(SpawnBehaviour, 8);

struct SavedLevelObj : SavedObj {
    be<u32> name_hash;           // 0x0c
    be<u16> handler_id;          // 0x10
    be<u16> entity_id;           // 0x12
    be<f32> pos[3];              // 0x14
    s8 quat[4];                  // 0x20
    be<u16> scale;               // 0x24
    be<s16> clip;                // 0x26
    be<f32> anim_time;           // 0x28
    be<f32> anim_rate;           // 0x2c
    be<u32> anim_flags;          // 0x30
    be<s16> push_pull;           // 0x34
    be<s16> breakable;           // 0x36
    be<s16> io_csm;              // 0x38
    be<s16> state;               // 0x3a
    u8 script_anim;              // 0x3c
    u8 save_point;               // 0x3d
    u8 _3e[2];
};
GOWC_SIZE(SavedLevelObj, 0x40);

engine::Instance* script_spawn(void* spawner, const engine::Mat4* xform, u32 hash, s32 no_level, u32 id,
                               s32 make_entity, s32 behaviour_count, const SpawnBehaviour* behaviours);   // 0x21920
engine::Mat4* place_unpack(f32 x, f32 y, f32 z, engine::Mat4* out, u16 scale, s8 bx, s8 by, s8 bz, s8 bw);   // 0x153b0
void saved_level_obj_construct(SavedLevelObj* s, u16 handler_id, const engine::Mat4* place, const char* name,
                               s16 clip, s16 unused1, s16 unused2, u32 anim_flags, f32 anim_time, f32 anim_rate,
                               u8 script_anim, u16 entity_id, s16 push_pull, s16 breakable, s16 io_csm,
                               s16 state);   // 0x24738
const char* go_name(const char* name);   // 0x192b0
engine::Instance* saved_level_obj_respawn(SavedObj* o, void* level, be<u16>* joint, be<u16>* id);   // 0x22290

}
