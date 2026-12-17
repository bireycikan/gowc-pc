#pragma once
#include "gowc/types.h"

namespace gowc::engine {
struct Mat4;
struct Instance;
struct ObjClass;
}
namespace gowc::game {
struct LevelScriptObj;
}

namespace gowc::foe {

game::LevelScriptObj* spawn_handler_find(const char* name, engine::ObjClass* level);   // 0x1ab00
void spawn_handler_params(game::LevelScriptObj* h, be<u16>* params);   // 0x1dfe8
engine::Instance* spawn_handler_spawn(game::LevelScriptObj* h, be<u16>* params, const engine::Mat4* at);   // 0x255fc

s32 spawn_handler_ready(game::LevelScriptObj* h);   // 0x21500
s32 instance_available_named(const char* name);     // 0x15aa74
s32 spawn_handler_count_reached(game::LevelScriptObj* h);   // 0x1e25c

}
