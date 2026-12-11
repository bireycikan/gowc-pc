#pragma once
#include "gow1/game/script_entities.h"

namespace gowc::game {

extern const LevelScriptObjVt g_level_script_obj_vt;

void level_script_obj_construct(LevelScriptObj* o);
void level_script_obj_destruct(LevelScriptObj* o);
void level_script_obj_destroy(LevelScriptObj* o);
u32 level_script_obj_enabled(LevelScriptObj* o);
void params_begin(LevelScriptObj* o);
ScriptParam param_read(LevelScriptObj* o, u32 def, const be<u16>* pairs, u32 count, u32 kind);
void param_parse(ScriptParam* out, const be<u32>* code, u32 at, u32 def, u32 kind);

be<s32>& script_param_index();
bep<ScriptObj>& script_eval_obj();
void base_params_read(LevelScriptObj* o, const be<u16>* w, u32 n);
void params_read(LevelScriptObj* o, u32 first, u32 n, u32 def, u32 kind, const be<u16>* w, u32 count);
void act_none(LevelScriptObj*, engine::Instance*, ScriptEntity*);
void run_none(LevelScriptObj*, ScriptEntity*);
void message_none(LevelScriptObj*, void*, s32);
void run_act(LevelScriptObj* o, ScriptEntity*);
void init_d1038(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_d1060(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_d1088(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_d1128(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_d1150(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_d11c8(LevelScriptObj* o, const be<u16>* w, u32 n);
void init_base(LevelScriptObj* o, const be<u16>* w, u32 n);
struct SavedObj;
SavedObj* saved_for(ListHead& list, const LevelScriptObj* h);
void saved_drop(SavedObj* s);
void handler_state_restore(VisitedRecord* r, LevelScriptObj* h);
u32 enabled_counted(LevelScriptObj* o);

void trigger_message(LevelScriptObj* o, void* from, s32 what);
void trigger_message_e7c(LevelScriptObj* o, void* from, s32 what);
void trigger_message_flow(LevelScriptObj* o, void* from, s32 what);
void trigger_message_on6(LevelScriptObj* o, void* from, s32 what);
void trigger_message_on1(LevelScriptObj* o, void* from, s32 what);
void trigger_message_on4(LevelScriptObj* o, void* from, s32 what);
void trigger_message_on2(LevelScriptObj* o, void* from, s32 what);
void trigger_message_counted(LevelScriptObj* o, void* from, s32 what);
void trigger_message_counted11(LevelScriptObj* o, void* from, s32 what);
void trigger_fire(LevelScriptObj* o, ScriptEntity* e);
bool entity_names_handler(const ScriptEntity* e, const LevelScriptObj* o);
void handler_links_fire(LevelScriptObj* o, ScriptEntity* e);
void polled_message(LevelScriptObj* o, void* from, s32 what);
void level_data_message(LevelScriptObj* o, void* from, s32 what);
void global_data_message(LevelScriptObj* o, void* from, s32 what);
void handler_instance_keep(LevelScriptObj* o, engine::Instance* in);

LevelScriptObj* level_script_make_d1290();
LevelScriptObj* level_script_make_d1268();
LevelScriptObj* level_script_make_d1240();
LevelScriptObj* level_script_make_d1218();
LevelScriptObj* level_script_make_d11f0();
LevelScriptObj* level_script_make_d11c8();
LevelScriptObj* level_script_make_d11a0();
LevelScriptObj* level_script_make_d1178();
LevelScriptObj* level_script_make_d1150();
LevelScriptObj* level_script_make_d1128();
LevelScriptObj* level_script_make_d1100();
LevelScriptObj* level_script_make_d10d8();
LevelScriptObj* level_script_make_d10b0();
LevelScriptObj* level_script_make_d1088();
LevelScriptObj* level_script_make_d1060();
LevelScriptObj* level_script_make_d1038();

}
