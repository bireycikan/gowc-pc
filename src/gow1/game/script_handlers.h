#pragma once
#include "gow1/game/script_entities.h"

namespace gowc::game {

extern const LevelScriptObjVt g_level_script_obj_vt;   // 0x4d1010

void level_script_obj_construct(LevelScriptObj* o);    // 0x15e78
void level_script_obj_destruct(LevelScriptObj* o);     // 0x189f8
void level_script_obj_destroy(LevelScriptObj* o);      // 0x189c8
u32 level_script_obj_enabled(LevelScriptObj* o);       // 0x26f38
void params_begin(LevelScriptObj* o);                  // 0x15f2c
ScriptParam param_read(LevelScriptObj* o, u32 def, const be<u16>* pairs, u32 count, u32 kind);   // 0x15f58
void param_parse(ScriptParam* out, const be<u32>* code, u32 at, u32 def, u32 kind);              // 0x15b00

be<s32>& script_param_index();
bep<ScriptObj>& script_eval_obj();
void base_params_read(LevelScriptObj* o, const be<u16>* w, u32 n);
void params_read(LevelScriptObj* o, u32 first, u32 n, u32 def, u32 kind, const be<u16>* w, u32 count);
void act_none(LevelScriptObj*, engine::Instance*, ScriptEntity*);
void run_none(LevelScriptObj*, ScriptEntity*);
void message_none(LevelScriptObj*, void*, s32);
void run_act(LevelScriptObj* o, ScriptEntity*);
void init_d1038(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x16044
void init_d1060(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x162f0
void init_d1088(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x16360
void init_d1128(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x170cc
void init_d1150(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x171a8
void init_d11c8(LevelScriptObj* o, const be<u16>* w, u32 n);   // 0x179e8
void init_base(LevelScriptObj* o, const be<u16>* w, u32 n);    // 0x17e34
struct SavedObj;
SavedObj* saved_for(ListHead& list, const LevelScriptObj* h);
void saved_drop(SavedObj* s);
void handler_state_restore(VisitedRecord* r, LevelScriptObj* h);   // 0x18868
u32 enabled_counted(LevelScriptObj* o);                         // 0x26fa4

void trigger_message(LevelScriptObj* o, void* from, s32 what);        // 0x22c18
void trigger_message_e7c(LevelScriptObj* o, void* from, s32 what);    // 0x22e7c
void trigger_message_flow(LevelScriptObj* o, void* from, s32 what);   // 0x231a4
void trigger_message_on6(LevelScriptObj* o, void* from, s32 what);    // 0x235f4
void trigger_message_on1(LevelScriptObj* o, void* from, s32 what);    // 0x238a8
void trigger_message_on4(LevelScriptObj* o, void* from, s32 what);    // 0x23bdc
void trigger_message_on2(LevelScriptObj* o, void* from, s32 what);    // 0x23ce4
void trigger_message_counted(LevelScriptObj* o, void* from, s32 what);   // 0x27080
void trigger_message_counted11(LevelScriptObj* o, void* from, s32 what);   // 0x28df8
void trigger_fire(LevelScriptObj* o, ScriptEntity* e);                // 0x23034
bool entity_names_handler(const ScriptEntity* e, const LevelScriptObj* o);   // 0x159a4
void handler_links_fire(LevelScriptObj* o, ScriptEntity* e);          // 0x23dec
void polled_message(LevelScriptObj* o, void* from, s32 what);         // 0x1c844
void level_data_message(LevelScriptObj* o, void* from, s32 what);     // 0x1db40
void global_data_message(LevelScriptObj* o, void* from, s32 what);    // 0x1dd90
void handler_instance_keep(LevelScriptObj* o, engine::Instance* in);   // 0x18840

LevelScriptObj* level_script_make_d1290();   // 0x34e088
LevelScriptObj* level_script_make_d1268();   // 0x34e024
LevelScriptObj* level_script_make_d1240();   // 0x34dfc0
LevelScriptObj* level_script_make_d1218();   // 0x34df4c
LevelScriptObj* level_script_make_d11f0();   // 0x34e8d0
LevelScriptObj* level_script_make_d11c8();   // 0x34e834
LevelScriptObj* level_script_make_d11a0();   // 0x34e774
LevelScriptObj* level_script_make_d1178();   // 0x34e664
LevelScriptObj* level_script_make_d1150();   // 0x34e5d4
LevelScriptObj* level_script_make_d1128();   // 0x34e550
LevelScriptObj* level_script_make_d1100();   // 0x34e454
LevelScriptObj* level_script_make_d10d8();   // 0x34e344
LevelScriptObj* level_script_make_d10b0();   // 0x34e2a4
LevelScriptObj* level_script_make_d1088();   // 0x34e204
LevelScriptObj* level_script_make_d1060();   // 0x34e1a0
LevelScriptObj* level_script_make_d1038();   // 0x34e0ec

}
