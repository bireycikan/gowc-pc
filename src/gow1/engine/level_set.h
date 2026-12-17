#pragma once
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gowc/game.h"

namespace gowc::engine {

struct Bank {
    bep<bep<ObjHdr>> items;   // 0x00
    be<u32> count;            // 0x04
    be<u32> cap;              // 0x08
};

struct ClassSet {
    bep<const ObjClassVt> vt;   // 0x00
    ObjHdr hdr;                 // 0x04
    be<u32> max_active;         // 0x18
    be<u32> _1c;                // 0x1c
    be<s32> _20;                // 0x20
    bep<Bank> banks;            // 0x24
    bep<void> _28;              // 0x28
    be<u32> _2c, _30;           // 0x2c
    bep<be<u32>> free_slots;    // 0x34
    be<u32> free_used;          // 0x38
    be<u32> free_count;         // 0x3c
    be<u32> bank_count;         // 0x40
    be<u32> bank;               // 0x44
};
GOWC_SIZE(ClassSet, 0x48);

struct LevelSet : ClassSet {
    bep<ObjClass> levels[32];   // 0x48
#if GOWC_GAME == 1
    be<s32> top;                // 0xc8
#else
    s8 top;                     // 0xc8
    u8 _c9[3];
#endif
    be<u32> _cc;                // 0xcc
    be<u32> _d0;                // 0xd0
    be<u32> base_slot;          // 0xd4
};
GOWC_SIZE(LevelSet, 0xd8);

struct World : LevelSet {
    bep<mem::Pool> pool;        // 0xd8
    be<u32> _dc;                // 0xdc
};
GOWC_SIZE(World, 0xe0);

struct InstanceSet : LevelSet {
#if GOWC_GAME == 1
    be<u32> _d8;                // 0xd8
#else
    u8 _d8[0x40];               // 0xd8
    s8 _118;                    // 0x118
    u8 _119[3];
#endif
};
GOWC_SIZE(InstanceSet, GOWC_PICK(0xdc, 0x11c));

struct LevelClass : ObjClass {
    be<u32> world; // 0x30
    be<u32> _34;   // 0x34
    be<u32> _38;   // 0x38
    be<u32> _3c;   // 0x3c
};
GOWC_SIZE(LevelClass, 0x40);
ObjClass* level_class_first(LevelClass* l);   // 0x1cf33c
ObjClass* level_class_next(LevelClass* l);    // 0x1cf1bc

struct LevelLinkRing {
    bep<LevelLinkRing> next, prev;
    bep<ObjClass> object;
};

struct LevelObjDef {
    be<u32> id;            // 0x00
    bep<void> deps;        // 0x04
    be<u32> _08;           // 0x08
    be<u32> max_active;    // 0x0c
    be<u32> _10;           // 0x10
    be<u32> unshared;      // 0x14
    bep<ObjHdr> level;     // 0x18
    char parent[0x18];     // 0x1c
    char name[0x18];       // 0x34
#if GOWC_GAME == 2
    be<u32> cls;           // 0x4c
#endif
};
GOWC_SIZE(LevelObjDef, GOWC_PICK(0x4c, 0x50));

struct LevelObj : ObjClass {
    be<u32> refs;                  // 0x30
    be<u32> active_refs;           // 0x34
    bep<LevelObjDef> def;          // 0x38
    bep<LevelLinkRing> ring_next;  // 0x3c
    bep<LevelLinkRing> ring_prev;  // 0x40
    bep<ObjClass> parent;          // 0x44
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(LevelObj, parent, 0x44);
#pragma clang diagnostic pop

inline ObjClass* world_class() { return g_006cffd0[GOWC_PICK(27, 0x16)]; }

ClassSet* set(ObjClass* c);
LevelSet* lset(ObjClass* c);
ObjClass* sub_of_hdr(ObjHdr* h);
void levels_update_all(ObjClass* c, u32 has_off, u32 parent_off);
void level_update_all(ObjClass* c);
void instance_level_update_all(ObjClass* c);
void level_base_update_all(ObjClass* c);
void c30_level_update_all(ObjClass* c);
void c4_levels_update_all(ObjClass* c);
void class3_update_all(ObjClass* c);
void c0f_set_update_all(ObjClass* c);
ObjHdr* hdr_of_sub(ObjClass* c);
ObjClass* sub_at(ClassSet* s, u32 slot);
World* world(ObjClass* c);
Bank& cur_bank(ClassSet* s);
ObjClass* sub_for(ObjClass* c, ObjHdr* o);
ObjClass* base_level(ObjClass* c);
void set_free_tables(ClassSet* s);
void set_destroy_self(ObjClass* c);
void set_register(ObjClass* c);
void set_update_all(ObjClass*);
void world_dtor(ObjClass* c);
void world_destroy_self(ObjClass* c);
ObjClass* world_make_default(ObjClass* c);
void level_register(ObjClass*);
extern const ObjClassVt g_default_level_vt;
#if GOWC_GAME == 2
extern const ObjClassVt g_default_level_vt2;
#endif

void set_dtor(ObjClass* c);
void set_shutdown(ObjClass* c);
ObjHdr* set_create(ObjClass* c, const ObjDef* def);
bool set_activate(ObjClass* c, ObjHdr* o);
void set_update(ObjClass* c, ObjHdr* o);
bool set_deactivate(ObjClass* c, ObjHdr* o);
void set_destroy(ObjClass* c, ObjHdr* o);
ObjHdr* set_slot_28(ObjClass* c, void* rec, const ObjDef* def);
void set_slot_2c(ObjClass* c, void* rec, const ObjDef* def);
void* set_slot_50(ObjClass* c, ObjHdr* o);
void set_free(ObjClass*, ObjHdr*);
void class_set_construct(void* obj, const ObjDef* def);

void world_register(ObjClass* c);
void world_update_all(ObjClass* c);
ObjHdr* instance_level_find_existing(ObjClass* c, const ObjDef* def);
ObjHdr* find_loaded_level(const ObjDef* def, u32 refs_off);
ObjHdr* level_find_existing(ObjClass*, const ObjDef* def);
void world_pause_all(ObjClass* c);
void world_resume_all(ObjClass* c);
u32 world_slot_38(ObjClass* c, ObjHdr* o);
void levelset_push(ObjClass* c, ObjHdr* level);
ObjHdr* levelset_pop(ObjClass* c);
u32 world_current(ObjClass* c);
u32 world_pick(ObjClass* c, const ObjDef* def);
void level_set_construct(LevelSet* w, const ObjDef* def, const ObjClassVt* vt);
void child_slot_assign(u32 cls);

void level_base_dtor(ObjClass* c);
void level_base_destroy_self(ObjClass* c);
void level_base_register(ObjClass*);
void level_base_update_all(ObjClass* c);
ObjHdr* level_base_find_existing(ObjClass*, const ObjDef* def);
ObjClass* make_default_level(ObjClass* c, u32 id, const ObjClassVt* vt, u32 size = 0x3c);
void level_server_free(ObjClass* c, ObjHdr* o);
ObjHdr* level_base_make_def(ObjClass* c, void* level, const ObjDef* def);   // 0x3503b4
u32 level_base_slot_38(ObjClass* c);                                      // 0x35051c
bool level_base_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def);  // 0x351a28
bool level_base_can_free(ObjClass* c, ObjHdr* o);                          // 0x3512c0
bool level_base_can_deactivate(ObjClass* c, ObjHdr* o);                    // 0x35166c
bool level_base_can_activate(ObjClass* c, ObjHdr* o);                      // 0x351570

#define GOWC_LEVEL_SET_VT(dtor, destroy, update_all, make_default)                                            {dtor, destroy, world_register, update_all, set_shutdown, set_create, set_activate, set_update,             set_deactivate, set_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(set_slot_28),                 reinterpret_cast<void (*)(ObjClass*)>(set_slot_2c), world_pause_all, world_resume_all,                    reinterpret_cast<u32 (*)(ObjClass*)>(world_slot_38), obj_class_slot_3c, levelset_push,                   reinterpret_cast<u32 (*)(ObjClass*)>(levelset_pop), world_current,                                       reinterpret_cast<ObjHdr* (*)(ObjClass*, const ObjDef*)>(world_pick), set_slot_50, set_free,               reinterpret_cast<bool (*)(ObjClass*, ObjHdr*, const ObjDef*)>(make_default), nullptr, nullptr,            nullptr, nullptr}

void render_set_frame_begin(ObjClass* c);   // 0x38946c
void render_set_frame_end(ObjClass* c);     // 0x38955c
inline void render_set_call_frame_begin(ObjClass* c) { reinterpret_cast<void (*)(ObjClass*)>(c->vt->can_free)(c); }
inline void render_set_call_frame_end(ObjClass* c) { reinterpret_cast<void (*)(ObjClass*)>(c->vt->can_deactivate)(c); }
void render_level_frame_begin(ObjClass* level);   // 0x18780c
void render_level_frame_end(ObjClass* level);     // 0x1878f4
void render_level_update_all(ObjClass* level);    // 0x187aa0

struct RenderServerVt : ObjClassVt {
    void (*frame_begin)(ObjClass* self);   // 0x6c
    void (*frame_end)(ObjClass* self);     // 0x70
};
#define GOWC_RENDER_SET_VT(dtor, destroy, update_all, make_default)                                            {dtor, destroy, world_register, update_all, set_shutdown, set_create, set_activate, set_update,             set_deactivate, set_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(set_slot_28),                 reinterpret_cast<void (*)(ObjClass*)>(set_slot_2c), world_pause_all, world_resume_all,                    reinterpret_cast<u32 (*)(ObjClass*)>(world_slot_38), obj_class_slot_3c, levelset_push,                   reinterpret_cast<u32 (*)(ObjClass*)>(levelset_pop), world_current,                                       reinterpret_cast<ObjHdr* (*)(ObjClass*, const ObjDef*)>(world_pick), set_slot_50, set_free,               reinterpret_cast<bool (*)(ObjClass*, ObjHdr*, const ObjDef*)>(make_default), reinterpret_cast<bool (*)(ObjClass*)>(render_set_frame_begin),                 reinterpret_cast<bool (*)(ObjClass*, ObjHdr*)>(render_set_frame_end), nullptr, nullptr}

void sound_pairs_set(u32 mask, u32 a, u32 b);   // 0x1ae7c0

void level_collide_pairs(ObjClass* level);   // 0x13e4e8
s32 level_hit_point(ObjClass* level, Vec4 p);   // 0x13f940
void level_view_begin(ObjClass* level);                          // 0x13d6dc
void level_view_pass(ObjClass* level, u32 view_bits);            // 0x13d768
void level_view_no_camera(ObjClass* level, u32 view_bits);       // 0x13d804
void level_view_at(ObjClass* level, Vec4 eye, u32 view_bits);    // 0x13d8a0

struct ModelDrawRec;
struct ModelPass {
    be<u32> _00;              // 0x00
    bep<ModelDrawRec> rec;    // 0x04
    be<u32> stream;           // 0x08
    bep<u8> scratch;          // 0x0c
#if GOWC_GAME == 2
    be<f32> scale;            // 0x10
    be<f32> sphere[4];        // 0x14
#else
    be<f32> sphere[4];        // 0x10
    be<f32> scale;            // 0x20
#endif
    be<f32> depth;            // 0x24
    be<u32> _28;              // 0x28
};
GOWC_SIZE(ModelPass, 0x2c);
GOWC_OFFSET(ModelPass, scale, GOWC_PICK(0x20, 0x10));
extern ModelPass g_model_pass;   // 0x6a20e8

}
