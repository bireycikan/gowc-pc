#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/game/statics.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {
struct C4Obj;
struct InstanceLevel;
struct Hfsm;
}

namespace gowc::game {

struct ScriptVarTableVt {
    void (*slot_00)();   // 0x00
    void (*slot_04)();   // 0x04
    void (*slot_08)();   // 0x08
    void (*slot_0c)();   // 0x0c
};
struct EntityListOwnerVt {
    void (*slot_00)();   // 0x00
};

enum : u8 {
    kCountdownOn = 0x01,
    kCountdownPaused = 0x02,
    kCountdownShown = 0x04,
};

struct GlobalVar {
    be<u32> value;      // 0x00
    be<u32> initial;    // 0x04
    char name[0x10];    // 0x08
    u8 type;            // 0x18
    u8 has_initial;     // 0x19
    u8 _1a[2];
};
GOWC_SIZE(GlobalVar, 0x1c);
struct LevelVar {
    be<u32> value;      // 0x00
    be<u32> name_type;  // 0x04
};
GOWC_SIZE(LevelVar, 8);

struct ScriptVariables {
    ListHead timers;                                 // +0x0000
    be<f32> countdown[4];                            // +0x0008
    be<f32> countdown_total[4];                      // +0x0018
    u8 countdown_flags[4];                           // +0x0028
    u8 movie_waiting;                                // +0x002c
    u8 movie_kind;                                   // +0x002d
    char movie_name[10];                             // +0x002e
    be<u16> movies_seen_count;                       // +0x0038
    u8 _unk_003a[2];
    be<u32> movies_seen[1];                          // +0x003c
    u8 _unk_0040[0x18c];
    be<s32> handler_count;                           // +0x01cc
    bfn<struct LevelScriptObj*()> handlers[16];      // +0x01d0
    be<s32> param_index;                             // +0x0210
    bep<const ScriptVarTableVt> global_data_vt;      // +0x0214
    be<s16> global_index[0x400];                     // +0x0218
    GlobalVar globals[0x80];                         // +0x0a18
    char global_strings[0x10][0x10];                 // +0x1818
    be<s32> global_next;                             // +0x1918
    be<s32> global_count;                            // +0x191c
    be<u32> global_defaults;                         // +0x1920
    bep<struct ScriptObj> eval_obj;                  // +0x1924
    bep<const ScriptVarTableVt> level_data_vt;       // +0x1928
    LevelVar levels[0x500];                          // +0x192c
    be<s32> level_next;                              // +0x412c
    bep<const ScriptVarTableVt> entity_vt;           // +0x4130
    be<f32> fade_rgb[3];                             // +0x4134
    be<s32> fade_frame;                              // +0x4140
    be<s32> fade_frames;                             // +0x4144
    be<u32> fade_mode;                               // +0x4148
    bep<const ScriptVarTableVt> internal3_vt;        // +0x414c
    be<u32> _4150;                                   // +0x4150
    be<f32> _4154;                                   // +0x4154
    be<u32> script_call_request;                     // +0x4158
};
GOWC_OFFSET(ScriptVariables, countdown_flags, 0x28);
GOWC_OFFSET(ScriptVariables, movie_name, 0x2e);
GOWC_OFFSET(ScriptVariables, movies_seen_count, 0x38);
GOWC_OFFSET(ScriptVariables, handlers, 0x1d0);
GOWC_OFFSET(ScriptVariables, param_index, 0x210);
GOWC_OFFSET(ScriptVariables, global_data_vt, 0x214);
GOWC_OFFSET(ScriptVariables, global_index, 0x218);
GOWC_OFFSET(ScriptVariables, globals, 0xa18);
GOWC_OFFSET(ScriptVariables, global_next, 0x1918);
GOWC_OFFSET(ScriptVariables, eval_obj, 0x1924);
GOWC_OFFSET(ScriptVariables, levels, 0x192c);
GOWC_OFFSET(ScriptVariables, level_next, 0x412c);
GOWC_OFFSET(ScriptVariables, level_data_vt, 0x1928);
GOWC_OFFSET(ScriptVariables, entity_vt, 0x4130);
GOWC_OFFSET(ScriptVariables, fade_mode, 0x4148);
GOWC_OFFSET(ScriptVariables, internal3_vt, 0x414c);
GOWC_SIZE(ScriptVariables, 0x415c);
extern ScriptVariables g_script_variables;   // 0x535340

struct ScriptEntityLists {
    be<u32> req_reset;                              // +0x00
    be<u32> req_new_game;                           // +0x04
    be<u32> req_flow_e;                             // +0x08
    be<u32> movie_request;                          // +0x0c
    be<u32> movie_stage;                            // +0x10
    be<u32> req_checkpoint;                         // +0x14
    be<s32> req_checkpoint_at;                      // +0x18
    be<s32> req_flow_f;                             // +0x1c
    be<u32> movie_flags;                            // +0x20
    bep<mem::Pool> pools[14];                       // +0x24
    ListHead list_5394f8;                           // +0x5c
    bep<mem::Pool> pool_64;                         // +0x64
    ListHead calls;                                 // +0x68
    be<u32> now;                                    // +0x70
    be<f32> time;                                   // +0x74
    be<f32> restart_time;                           // +0x78
    ListHead list_539518;                           // +0x7c
    ListHead list_539520;                           // +0x84
    ListHead list_539528;                           // +0x8c
    ListHead list_539530;                           // +0x94
    ListHead gone_levels;                           // +0x9c
    ListHead gone_defs;                             // +0xa4
    bep<const EntityListOwnerVt> owner_vt;          // +0xac
    ListHead owner_list;                            // +0xb0
    bep<void> player;                               // +0xb8
    be<u32> player_flag8_until;                     // +0xbc
    be<u32> skip_follow;                            // +0xc0
    bep<mem::Pool> pool_c4;                         // +0xc4
    bep<mem::Pool> pool_c8;                         // +0xc8
    be<u32> spawning;                               // +0xcc
    be<u32> handler_strings;                        // +0xd0
    be<s32> left_at;                                // +0xd4
    be<u32> _d8;                                    // +0xd8
    be<u32> _dc;                                    // +0xdc
    be<u32> _e0;                                    // +0xe0
    be<u16> listeners_left;                         // +0xe4
    u8 _unk_e6[2];
    bep<struct VisitedRecord> listeners_record;     // +0xe8
    bep<struct ScriptEntity> followed;              // +0xec
    bep<struct ScriptEntity> current;               // +0xf0
    be<u32> movie_end_stamp;                        // +0xf4
    be<u32> _f8;                                    // +0xf8
    be<u32> _fc;                                    // +0xfc
    be<u32> _100;                                   // +0x100
    u8 _unk_104[0x4c];
    be<u32> restart;                                // +0x150
    be<f32> followed_pos[4];                        // +0x154
};
GOWC_OFFSET(ScriptEntityLists, movie_flags, 0x20);
GOWC_OFFSET(ScriptEntityLists, list_5394f8, 0x5c);
GOWC_OFFSET(ScriptEntityLists, calls, 0x68);
GOWC_OFFSET(ScriptEntityLists, list_539518, 0x7c);
GOWC_OFFSET(ScriptEntityLists, owner_vt, 0xac);
GOWC_OFFSET(ScriptEntityLists, pools, 0x24);
GOWC_OFFSET(ScriptEntityLists, pool_c4, 0xc4);
GOWC_OFFSET(ScriptEntityLists, _d8, 0xd8);
GOWC_OFFSET(ScriptEntityLists, _e0, 0xe0);
GOWC_OFFSET(ScriptEntityLists, followed, 0xec);
GOWC_OFFSET(ScriptEntityLists, _f8, 0xf8);
GOWC_OFFSET(ScriptEntityLists, restart, 0x150);
GOWC_SIZE(ScriptEntityLists, 0x164);
extern ScriptEntityLists g_script_entity_lists;   // 0x53949c

struct ValueNode {
    ListHead link;        // 0x00
    bep<void> value;      // 0x08
};
GOWC_SIZE(ValueNode, 0x0c);

enum : u32 {
    kEntityStarting = 0x01,
    kEntityStarted = 0x02,
    kEntityEnding = 0x04,
    kEntityDead = 0x08,
    kEntityNoteDef = 0x10,
    kEntityFrozen = 0x20,
};

struct ScriptObj;
struct ScriptObjVt {
    void (*slot_00)(ScriptObj*);                          // 0x00
    void (*release)(ScriptObj*);                          // 0x04
    u32 (*kind)(ScriptObj*);                              // 0x08
    void (*slot_0c)();                                    // 0x0c
    void (*message)(ScriptObj*, void* from, s32 what);    // 0x10
    void (*run)(ScriptObj*, struct ScriptEntity* e);      // 0x14
    void (*slot_18)();                                    // 0x18
    void (*save)(ScriptObj*);                             // 0x1c
    void (*load)(ScriptObj*);                             // 0x20
};
struct ScriptObj {
    bep<const ScriptObjVt> vt;   // 0x00
};

struct ScriptEntity {
    ListHead link;                 // 0x00
    be<f32> offset[4];             // 0x08
    bep<engine::Instance> instance;   // 0x18
    bep<ScriptObj> obj;            // 0x1c
    be<u16> joint;                 // 0x20
    be<u16> id;                    // 0x22
    bep<void> level;               // 0x24
    be<u32> flags;                 // 0x28
    be<s32> timer_refs;            // 0x2c
    be<u32> _30[12];               // 0x30
    be<u16> _60[12];               // 0x60
    be<u32> _78[12];               // 0x78
};
GOWC_OFFSET(ScriptEntity, joint, 0x20);
GOWC_OFFSET(ScriptEntity, flags, 0x28);
GOWC_OFFSET(ScriptEntity, _60, 0x60);
GOWC_OFFSET(ScriptEntity, _78, 0x78);
GOWC_SIZE(ScriptEntity, 0xa8);

struct ScriptTimer {
    ListHead link;                 // 0x00
    bep<ScriptObj> obj;            // 0x08
    bep<ScriptEntity> entity;      // 0x0c
    be<f32> time;                  // 0x10
};
GOWC_SIZE(ScriptTimer, 0x14);

struct ScriptGroupOwner {
    u8 _unk_00[8];
    be<u16> flags;                 // 0x08
};
struct ScriptGroup {
    ListHead link;                 // 0x00
    bep<ScriptGroupOwner> owner;   // 0x08
    be<u32> key;                   // 0x0c
    be<u32> active;                // 0x10
    ListHead entities;             // 0x14
};
GOWC_SIZE(ScriptGroup, 0x1c);

struct PendingObj {
    ListHead link;                 // 0x00
    bep<ScriptObj> obj;            // 0x08
    be<s32> priority;              // 0x0c
};
GOWC_SIZE(PendingObj, 0x10);

struct SavedObj;
struct SavedObjVt {
    void (*dtor)(SavedObj*);              // 0x00
    void (*destroy)(SavedObj*);           // 0x04
    u32 (*kind)(SavedObj*);               // 0x08
    u32 (*data_offset)(SavedObj*);        // 0x0c
    u32 (*data_size)(SavedObj*);          // 0x10
    void* (*level_find)(SavedObj*, void* world);   // 0x14
    engine::Instance* (*respawn)(SavedObj*, void* level, be<u16>* joint, be<u16>* id);   // 0x18
    void (*save)(SavedObj*);              // 0x1c
    void (*load)(SavedObj*);              // 0x20
    void (*slot_24)();                    // 0x24
    void (*slot_28)();                    // 0x28
    void (*slot_2c)();                    // 0x2c
};
struct SavedObj {
    bep<const SavedObjVt> vt;    // 0x00
    ListHead link;               // 0x04
};
GOWC_SIZE(SavedObj, 0x0c);
extern const SavedObjVt g_saved_obj_vt;        // 0x4d12f0
void* saved_obj_slot_14(SavedObj*, void*);                                 // 0x34d884
engine::Instance* saved_obj_slot_18(SavedObj*, void*, be<u16>*, be<u16>*);   // 0x34d88c
extern const SavedObjVt g_saved_timer_vt;      // 0x4d2bb0
extern const SavedObjVt g_saved_instance_vt;   // 0x4d2c10

struct SavedSpawn : SavedObj {
    be<u16> handler_id;          // 0x0c
    be<u16> entity_id;           // 0x0e
    be<f32> pos[3];              // 0x10
    s8 quat[4];                  // 0x1c
    be<u16> scale;               // 0x20
    be<s16> ai1;                 // 0x22
    be<s16> site;                // 0x24
    be<s16> _26;                 // 0x26
    be<s16> _28;                 // 0x28
    be<s16> _2a;                 // 0x2a
    be<s16> patrol;              // 0x2c
    be<s16> _2e;                 // 0x2e
    u8 _30;                      // 0x30
    u8 _31;
    u8 _32[2];
};
GOWC_SIZE(SavedSpawn, 0x34);
extern const SavedObjVt g_saved_spawn_vt;      // 0x4d2c70
extern const SavedObjVt g_saved_level_obj_vt;  // 0x4d2c40
extern const SavedObjVt g_saved_delay_vt;      // 0x4d2be0
void* saved_spawn_alloc(u32);                  // 0x1a74c
void* saved_level_obj_alloc(u32);              // 0x1a71c
void saved_spawn_construct(SavedSpawn* s, u16 handler_id, const engine::Mat4* place, const be<u16>* params,
                           u16 entity_id);    // 0x24a70
engine::Instance* saved_spawn_respawn(SavedObj* s, void* spawner, be<u16>* joint, be<u16>* id);   // 0x22848
SavedObj* script_entity_saved_obj(void* handler, ScriptEntity* e);   // 0x24b84

struct SavedTimer : SavedObj {
    be<f32> time;                // 0x0c
    be<u16> handler_id;          // 0x10
    be<u16> entity_id;           // 0x12
    be<u16> node_id;             // 0x14
    u8 _16[2];
};
GOWC_SIZE(SavedTimer, 0x18);

struct SavedInstance : SavedObj {
    be<u16> node_id;             // 0x0c
    be<u16> stopped;             // 0x0e
    be<u32> joints;              // 0x10
    u8 scale;                    // 0x14
    u8 anim_paused;              // 0x15
    be<s16> clip;                // 0x16
    be<f32> anim_time;           // 0x18
    be<f32> anim_rate;           // 0x1c
    be<u32> anim_flags;          // 0x20
    be<u32> sounds;              // 0x24
};
GOWC_SIZE(SavedInstance, 0x28);

struct ScriptParam {
    be<s32> code;     // 0x00
    be<u32> value;    // 0x04
};
GOWC_SIZE(ScriptParam, 8);

struct LevelScriptObj;
struct LevelScriptObjVt {
    u32 (*enabled)(LevelScriptObj*);                          // 0x00
    void (*dtor)(LevelScriptObj*);                            // 0x04
    void (*destroy)(LevelScriptObj*);                         // 0x08
    void (*init)(LevelScriptObj*, const be<u16>* params, u32 count);   // 0x0c
    void (*message)(LevelScriptObj*, void* from, s32 what);   // 0x10
    void (*run)(LevelScriptObj*, struct ScriptEntity* e);     // 0x14
    void (*act)(LevelScriptObj*, engine::Instance* in, struct ScriptEntity* e);   // 0x18
    void (*slot_1c)();                                        // 0x1c
    void (*slot_20)();                                        // 0x20
    void (*slot_24)();                                        // 0x24
};
struct LevelScriptObj {
    bep<const LevelScriptObjVt> vt;   // 0x00
    be<f32> xform[16];           // 0x04
    be<u16> joint;               // 0x44
    be<u16> id;                  // 0x46
#if GOWC_GAME == 2
    be<u16> rec_type;            // 0x48
#endif
    be<u16> rec_4a;              // 0x48
    be<u16> rec_4c;              // 0x4a
    be<s16> record;              // 0x4c
    be<u16> link_count;          // 0x4e
    bep<be<u16>> links;          // 0x50
    bep<const char> name;        // 0x54
    bep<engine::Instance> instance;   // 0x58
    be<u32> code;                // 0x5c
#if GOWC_GAME == 1
    be<u32> _60;                 // 0x60
    be<u32> _64;                 // 0x64
    be<u32> _68;                 // 0x68
#endif
    be<f32> fired_at;            // 0x6c
    ScriptParam enabled;         // 0x70
    ScriptParam base[6];         // 0x78
};
GOWC_OFFSET(LevelScriptObj, joint, 0x44);
GOWC_OFFSET(LevelScriptObj, id, 0x46);
GOWC_OFFSET(LevelScriptObj, rec_4a, GOWC_PICK(0x48, 0x4a));
GOWC_OFFSET(LevelScriptObj, rec_4c, GOWC_PICK(0x4a, 0x4c));
GOWC_OFFSET(LevelScriptObj, record, GOWC_PICK(0x4c, 0x4e));
GOWC_OFFSET(LevelScriptObj, link_count, GOWC_PICK(0x4e, 0x50));
GOWC_OFFSET(LevelScriptObj, links, GOWC_PICK(0x50, 0x54));
GOWC_OFFSET(LevelScriptObj, name, GOWC_PICK(0x54, 0x58));
GOWC_OFFSET(LevelScriptObj, instance, GOWC_PICK(0x58, 0x5c));
GOWC_OFFSET(LevelScriptObj, code, GOWC_PICK(0x5c, 0x60));
GOWC_OFFSET(LevelScriptObj, fired_at, GOWC_PICK(0x6c, 0x64));
GOWC_OFFSET(LevelScriptObj, enabled, GOWC_PICK(0x70, 0x68));
GOWC_OFFSET(LevelScriptObj, base, GOWC_PICK(0x78, 0x70));
GOWC_SIZE(LevelScriptObj, GOWC_PICK(0xa8, 0xa0));

struct VisitedRecord {
    be<u32> words[8];            // 0x00
    ListHead lists[8];           // 0x20
    be<u16> entry;               // 0x60
    be<u16> handler_count;       // 0x62
    bep<bep<LevelScriptObj>> handlers;   // 0x64
    bep<engine::ObjClass> level; // 0x68
};
GOWC_SIZE(VisitedRecord, 0x6c);
extern VisitedRecord g_visited_records[2];   // 0x561d54

inline void unlink(ListHead* n) {
    ListHead* prev = n->prev.get();
    prev->next = n->next.get();
    ListHead* next = n->next.get();
    n->next = nullptr;
    next->prev = prev;
    n->prev = nullptr;
}

void script_entities_frame();                            // 0x2645c
void script_fade_update();                               // 0x186ec
void script_set_4154(f32 v);                             // 0x187d8
void script_entity_release(ScriptEntity* e);             // 0x15814
void script_entity_free(ScriptEntity* e);                // 0x19000
void script_group_free(ScriptGroup* g);                  // 0x18fd0
void script_entity_end(ScriptEntity* e, u32 ending);     // 0x158b8
void script_group_activate(ScriptGroup* g);              // 0x199ec
void script_group_deactivate(ScriptGroup* g);            // 0x254e8
void script_group_level_message(engine::InstanceLevel* l, void* msg, u32 group);   // 0x25550
void script_group_reclaim(engine::InstanceLevel* level); // 0x1adb0
void script_groups_destroy(ListHead* head);              // 0x1b100
void script_lists_clear();                               // 0x1cf38
void script_player_drop();                               // 0x209a4
engine::Vec4* script_entity_pos(engine::Vec4* out, const ScriptEntity* e);   // 0x1a9a8
u32 script_listener_id(ScriptObj* o);                    // 0x1d3b8
void script_entity_spawn_triggers(ScriptEntity* e);      // 0x1d424
void script_event_post(u32 event, u32 arg, u32 a, u32 b, engine::Instance* in);   // 0x1fab0
void script_event_queue(u32 event, u32 arg, u32 a, u32 b);   // 0x19df8
void script_call_run(ListHead* call);                    // 0x20a5c
void scr_entities_run(engine::C4Obj* o);                 // 0x27d1c
void scr_entities_release(engine::C4Obj* o);             // 0x21108
VisitedRecord* visited_record_of(engine::ObjClass* level);   // 0xdbec0
u32 saved_broken_take(engine::Instance* in);   // 0xdc190
void saved_broken_add(engine::Instance* in);   // 0xdc90c
void script_timer_add(f32 time, void* obj, ScriptEntity* e);   // 0x19a6c
ScriptEntity* script_entity_find(u16 id, u16 node_id);   // 0x18a10
ScriptEntity* script_entity_alloc();                     // 0x19ed0
ScriptGroup* script_group_alloc();                       // 0x19ea0
void script_entity_construct(ScriptEntity* e, engine::Instance* in, const engine::Vec4& offset, u16 joint, u16 id,
                             void* level);               // 0x15648
void script_group_construct(ScriptGroup* g, engine::ObjClass* level);   // 0x15a2c
ScriptEntity* script_entity_of(void* instance);          // 0x202a0
void script_entity_end_notify(ScriptEntity* e);          // 0x1f614
u32 script_instance_died(engine::Instance* in);          // 0x203b8
u32 hfsm_used_up(engine::Hfsm* h);                       // 0x207b4
void script_instance_callback(engine::Instance* in, u32 event, u32 arg);   // 0x201e8
u32 script_instance_end(engine::Instance* in);              // 0x208d4
u32 script_instance_remove(engine::Instance* in);           // 0x20438
struct LevelScriptObj;
LevelScriptObj* script_instance_handler(engine::Instance* in);   // 0x20f9c
void script_entity_add(ScriptEntity* e);                 // 0x20c2c
void hero_spawn();                                       // 0x220d8
ListHead* level_script_groups(engine::ObjClass* world_level);  // 0xdbf2c
ListHead* script_group_list(s32 i);                      // 0xdb704
void script_entity_forget_level(ScriptEntity* e, engine::ObjClass* level);   // 0x20dbc
void script_groups_forget_level(engine::ObjClass* level);                    // 0x20ea8
void script_level_release(engine::ObjClass* level);                          // 0x21338
void level_handlers_save(VisitedRecord* r);                                  // 0x1b69c
void instance_state_save(VisitedRecord* r, engine::Instance* in);            // 0x1a19c
void script_handler_forget(LevelScriptObj* o);                               // 0x1c994
void stream_slot_begin(be<s32>* slot);                   // 0xb6168
void stream_slot_end(be<s32>* slot);                     // 0xb60f0
void stream_write(const void* src, u32 n);               // 0xb669c
void stream_read(void* dst, u32 n);                      // 0xb6448
void stream_write_begin();                               // 0xb6088
s32 stream_flush();                                      // 0xb62e0
u32 stream_slot_size(const be<s32>* id);                 // 0xb60b8
void stream_set_current(be<s32>* id);                    // 0xb6124
void stream_slot_end_read(be<s32>* id);                  // 0xb6130
SavedTimer* saved_timer_alloc(u32);                      // 0x19fc0
SavedInstance* saved_instance_alloc(u32);                // 0x1a16c
void stream_write_slot(const be<s32>* id);               // 0xb680c
s32 checkpoint_save();                                   // 0xb6c64
s32 checkpoint_load(const char* name, s32 step);         // 0xb7148
void checkpoint_restart();                               // 0xb6aec
extern be<s32> g_checkpoint_load_step;                   // 0x50e814
void records_load();                                     // 0xdd28c
void level_pair_restore(const char (*names)[10], const u8* on);   // 0xdbba8
extern char g_level_pair_names[2][10];                   // 0x561e2c
extern u8 g_level_pair_on[2];                            // 0x561e40
extern u8 g_save_data_buffer[0x14000];                   // 0x54c840
void player_state_snapshot(u8* dst);                     // 0x79e54
void hero_cam_snapshot(u8* dst);                         // 0x51f94
void music_snapshot(u8* dst);                            // 0xb85f8
void player_state_restore(const u8* src);                // 0x79310
void save_snapshot_restore();                            // 0xb683c
void level_slots_snapshot(char (*names)[10], u8* flags); // 0x36890
void records_save();                                     // 0xdce5c
void level_handlers_keep_instances(VisitedRecord* r);    // 0x1b018
void script_vars_save();                                 // 0x1cf0c
s32 game_var0();                                         // 0x3999c
void object_list_destroy(ListHead* head);                // 0xdb79c
void level_records_release(engine::ObjClass* level);     // 0xdd034

}
