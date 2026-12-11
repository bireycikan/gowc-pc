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

game::LevelScriptObj* spawn_handler_find(const char* name, engine::ObjClass* level);
void spawn_handler_params(game::LevelScriptObj* h, be<u16>* params);
engine::Instance* spawn_handler_spawn(game::LevelScriptObj* h, be<u16>* params, const engine::Mat4* at);

s32 spawn_handler_ready(game::LevelScriptObj* h);
s32 instance_available_named(const char* name);
s32 spawn_handler_count_reached(game::LevelScriptObj* h);

}
