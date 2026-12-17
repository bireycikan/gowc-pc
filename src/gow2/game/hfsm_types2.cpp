#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>

#include "gow1/core/behavior_types.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/statics.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/dyna_desc.h"

extern "C" {
extern gowc::u8 g_006b9ad8[0x20c];
}

namespace gowc::game {
void* player_create2(behavior::BehaviorType*);   // 0xfa6e8
void* save_point_create2(behavior::BehaviorType*);   // 0xfb4f8
void* beam_totter_create2(behavior::BehaviorType*);   // 0xf7b6c
void* pegasus_create2(behavior::BehaviorType*);   // 0xf9b48
void* arrow_emitter_create2(behavior::BehaviorType*);   // 0xf7860
void* hero_break_create2(behavior::BehaviorType*);   // 0xf8ea0
void* pegasus_enemy_create2(behavior::BehaviorType*);   // 0xfa03c
}

namespace gowc::engine {
void* io_csm_create2(behavior::BehaviorType*);   // 0xf9324
void* breakable_create2(behavior::BehaviorType*);   // 0xf8054
void* io_misc_create2(behavior::BehaviorType*);   // 0xfac50
void* io_tandf_create2(behavior::BehaviorType*);   // 0xf97f0
void* reactive_create2(behavior::BehaviorType*);   // 0xfafa8
void* enemy1_create2(behavior::BehaviorType*);   // 0xf83dc
void* default_hfsm_create(behavior::BehaviorType*);   // 0x41210c
}

namespace gowc::behavior {

struct BehaviorTypeVt2 {
    void* (*create)(BehaviorType* self);         // 0x00
    const char* (*name)(BehaviorType* self);     // 0x04
    u32 (*data_size)(BehaviorType* self);        // 0x08
    u32 (*dyna_count)(BehaviorType* self);       // 0x0c
    u32 (*dyna)(BehaviorType* self, s32 i);      // 0x10
};

extern const BehaviorTypeVt2 g_default_hfsm_type_vt2;
extern const BehaviorTypeVt2 g_save_point_type_vt2;
extern const BehaviorTypeVt2 g_reactive_type_vt2;
extern const BehaviorTypeVt2 g_io_misc_type_vt2;
extern const BehaviorTypeVt2 g_player_type_vt2;
extern const BehaviorTypeVt2 g_pegasus_enemy_type_vt2;
extern const BehaviorTypeVt2 g_pegasus_type_vt2;
extern const BehaviorTypeVt2 g_io_tand_f_type_vt2;
extern const BehaviorTypeVt2 g_io_csm_type_vt2;
extern const BehaviorTypeVt2 g_hero_break_type_vt2;
extern const BehaviorTypeVt2 g_enemy1_type_vt2;
extern const BehaviorTypeVt2 g_breakable_type_vt2;
extern const BehaviorTypeVt2 g_balance_geom_type_vt2;
extern const BehaviorTypeVt2 g_arrow_emitter_type_vt2;

namespace {
const BehaviorTypeVt2* vt2(BehaviorType* t) { return reinterpret_cast<const BehaviorTypeVt2*>(t->vt.get()); }
}

// @gow2 004120ec
const char* default_hfsm_type_name(BehaviorType*) { return "DefaultHFSM"; }
// @gow2 004120f4 @gow2 004120fc
u32 default_hfsm_type_zero(BehaviorType*) { return 0; }
// @gow2 00412104
u32 default_hfsm_type_dyna(BehaviorType*, s32) { return 0; }
const BehaviorTypeVt2 g_default_hfsm_type_vt2 = {engine::default_hfsm_create, default_hfsm_type_name,
                                                 default_hfsm_type_zero, default_hfsm_type_zero,
                                                 default_hfsm_type_dyna};

const char* save_point_type_name(BehaviorType*) { return "SavePoint"; }
u32 save_point_type_data_size(BehaviorType*) { return 4; }
u32 save_point_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000fb380
u32 save_point_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmSavePoint"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_save_point_type_vt2 = {game::save_point_create2, save_point_type_name, save_point_type_data_size, save_point_type_dyna_count,
                                         save_point_type_dyna};

// @gow2 000fae20
const char* reactive_type_name(BehaviorType*) { return "Reactive"; }
u32 reactive_type_data_size(BehaviorType*) { return 0x18; }
u32 reactive_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000fae30
u32 reactive_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmReactive"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_reactive_type_vt2 = {engine::reactive_create2, reactive_type_name, reactive_type_data_size, reactive_type_dyna_count,
                                         reactive_type_dyna};

// @gow2 000fa954
const char* io_misc_type_name(BehaviorType*) { return "IO_Misc"; }
u32 io_misc_type_data_size(BehaviorType*) { return 8; }
u32 io_misc_type_dyna_count(BehaviorType*) { return 3; }
// @gow2 000fa964
u32 io_misc_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmIO_Misc", "tHandleSystem", "goIO"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_io_misc_type_vt2 = {engine::io_misc_create2, io_misc_type_name, io_misc_type_data_size, io_misc_type_dyna_count,
                                         io_misc_type_dyna};

// @gow2 000fa560
const char* player_type_name(BehaviorType*) { return "Player"; }
u32 player_type_data_size(BehaviorType*) { return 0; }
u32 player_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000fa570
u32 player_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmPlayer"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_player_type_vt2 = {game::player_create2, player_type_name, player_type_data_size, player_type_dyna_count,
                                         player_type_dyna};

// @gow2 000f9eb4
const char* pegasus_enemy_type_name(BehaviorType*) { return "PegasusEnemy"; }
u32 pegasus_enemy_type_data_size(BehaviorType*) { return 0x18; }
u32 pegasus_enemy_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f9ec4
u32 pegasus_enemy_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmPegasusEnemy"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_pegasus_enemy_type_vt2 = {game::pegasus_enemy_create2, pegasus_enemy_type_name, pegasus_enemy_type_data_size, pegasus_enemy_type_dyna_count,
                                         pegasus_enemy_type_dyna};

// @gow2 000f99c0
const char* pegasus_type_name(BehaviorType*) { return "Pegasus"; }
u32 pegasus_type_data_size(BehaviorType*) { return 0x1c; }
u32 pegasus_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f99d0
u32 pegasus_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmPegasus"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_pegasus_type_vt2 = {game::pegasus_create2, pegasus_type_name, pegasus_type_data_size, pegasus_type_dyna_count,
                                         pegasus_type_dyna};

// @gow2 000f94f4
const char* io_tand_f_type_name(BehaviorType*) { return "IO_TandF"; }
u32 io_tand_f_type_data_size(BehaviorType*) { return 8; }
u32 io_tand_f_type_dyna_count(BehaviorType*) { return 3; }
// @gow2 000f9504
u32 io_tand_f_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmIO_TandF", "tHandleSystem", "goIO_TandF"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_io_tand_f_type_vt2 = {engine::io_tandf_create2, io_tand_f_type_name, io_tand_f_type_data_size, io_tand_f_type_dyna_count,
                                         io_tand_f_type_dyna};

// @gow2 000f9028
const char* io_csm_type_name(BehaviorType*) { return "IO_CSM"; }
u32 io_csm_type_data_size(BehaviorType*) { return 8; }
u32 io_csm_type_dyna_count(BehaviorType*) { return 3; }
// @gow2 000f9038
u32 io_csm_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmIO_CSM", "tHandleSystem", "goIO_CSM"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_io_csm_type_vt2 = {engine::io_csm_create2, io_csm_type_name, io_csm_type_data_size, io_csm_type_dyna_count,
                                         io_csm_type_dyna};

// @gow2 000f8d0c
const char* hero_break_type_name(BehaviorType*) { return "HeroBreak"; }
u32 hero_break_type_data_size(BehaviorType*) { return 0; }
u32 hero_break_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f8d28
u32 hero_break_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmHeroBreak"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_hero_break_type_vt2 = {game::hero_break_create2, hero_break_type_name, hero_break_type_data_size, hero_break_type_dyna_count,
                                         hero_break_type_dyna};

// @gow2 000f8254
const char* enemy1_type_name(BehaviorType*) { return "Enemy1"; }
u32 enemy1_type_data_size(BehaviorType*) { return 0x1c; }
u32 enemy1_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f8264
u32 enemy1_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmEnemy1"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_enemy1_type_vt2 = {engine::enemy1_create2, enemy1_type_name, enemy1_type_data_size, enemy1_type_dyna_count,
                                         enemy1_type_dyna};

const char* breakable_type_name(BehaviorType*) { return "Breakable"; }
u32 breakable_type_data_size(BehaviorType*) { return 4; }
u32 breakable_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f7edc
u32 breakable_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmBreakable"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_breakable_type_vt2 = {engine::breakable_create2, breakable_type_name, breakable_type_data_size, breakable_type_dyna_count,
                                         breakable_type_dyna};

const char* balance_geom_type_name(BehaviorType*) { return "BalanceGeom"; }
u32 balance_geom_type_data_size(BehaviorType*) { return 0xc; }
u32 balance_geom_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f79f4
u32 balance_geom_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmBalanceGeom"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_balance_geom_type_vt2 = {game::beam_totter_create2, balance_geom_type_name, balance_geom_type_data_size, balance_geom_type_dyna_count,
                                         balance_geom_type_dyna};

// @gow2 000f76cc
const char* arrow_emitter_type_name(BehaviorType*) { return "ArrowEmitter"; }
u32 arrow_emitter_type_data_size(BehaviorType*) { return 4; }
u32 arrow_emitter_type_dyna_count(BehaviorType*) { return 1; }
// @gow2 000f76e8
u32 arrow_emitter_type_dyna(BehaviorType*, s32 i) {
    const char* names[] = {"hfsmArrowEmitter"};
    return engine::name_hash(names[i], 0);
}
const BehaviorTypeVt2 g_arrow_emitter_type_vt2 = {game::arrow_emitter_create2, arrow_emitter_type_name, arrow_emitter_type_data_size, arrow_emitter_type_dyna_count,
                                         arrow_emitter_type_dyna};

// @gow2 0025bb28
void* create2(int index) {
    BehaviorType* t = g_registry.types[index];
    return vt2(t)->create(t);
}

// @gow2 0025bad4
const char* name2(int index) {
    BehaviorType* t = g_registry.types[index];
    return vt2(t)->name(t);
}

// @gow2 0025bb7c
// @lib gow2 00372d28 strncmp
int find2(const char* type_name) {
    for (int i = 0; i < u8(g_registry.count); ++i) {
        BehaviorType* t = g_registry.types[i];
        if (std::strncmp(type_name, vt2(t)->name(t), 15) == 0) return i;
    }
    return -1;
}

}

namespace gowc::engine {

using behavior::BehaviorType;

// @gow2 0022e174
void hfsm_apply_setup2(const char* name, void* data) {
    const u32 h = name_hash(name, 0);
    const s32 n = s32(u32(*reinterpret_cast<be<u32>*>(g_006b9ad8 + 8)));
    if (n < 1) return;
    auto* e = reinterpret_cast<game::BehaviourSetupEntry*>(g_006b9ad8 + 0xc);
    for (s32 i = 0; i < n; ++i) {
        if (u32(e[i].name_hash) == h) {
            e[i].setup.get()(addr_of(data));
            return;
        }
    }
}

// @gow2 0022de08 @gow2 0022d6e8
void hfsm_def_construct2(HfsmDef* o, u8* p) {
    o->id = *reinterpret_cast<be<u32>*>(p);
    const s8 type = s8(behavior::find2(reinterpret_cast<char*>(p + 4)));
    o->type = type;
    u32 size;
    if (type == -1) {
        const int d = behavior::find2("DefaultHFSM");
        o->type = s8(d);
        BehaviorType* t = behavior::g_registry.types[d];
        size = behavior::vt2(t)->data_size(t);
    } else {
        BehaviorType* t = behavior::g_registry.types[type];
        const u32 n = behavior::vt2(t)->dyna_count(t);
        size = behavior::vt2(t)->data_size(t);
        for (u32 i = 0; i < n; ++i) dyna_reserve(behavior::vt2(t)->dyna(t, s32(i)), addr_of(mem::heap_current()), 1);
    }
    o->kind = 1;
    if (size == 0) {
        o->data = nullptr;
    } else {
        u8* data = static_cast<u8*>(mem::heap_alloc(mem::heap_current(), size, 8));
        o->data = data;
        std::memcpy(data, p + 0x20, size);
        hfsm_apply_setup2(reinterpret_cast<char*>(p + 4), o->data.get());
    }
    o->flags = *reinterpret_cast<be<u16>*>(p + 0x1c);
    o->owned = 0;
    if (std::getenv("GOWC_HFSMLOG")) {   // PC: each HFSM record: its name, id, type, data words
        const u8* d = o->data.get();
        std::fprintf(stderr, "hfsmdef %.16s id %u -> type %d %s flags %x data", reinterpret_cast<const char*>(p + 4), u32(o->id), s32(o->type),
                     behavior::name2(o->type), u32(u16(o->flags)));
        for (u32 i = 0; d && i < 16 && i + 4 <= size; i += 4) std::fprintf(stderr, " %08x", u32(*reinterpret_cast<const be<u32>*>(d + i)));
        std::fprintf(stderr, "\n");
    }
}

// @gow2 0022e5a0
ObjHdr* hfsm_record_load2(ObjClass*, void*, void* payload) {
    auto* p = static_cast<u8*>(payload);
    std::swap(p[0x1c], p[0x1d]);
    auto* o = static_cast<HfsmDef*>(mem::alloc(sizeof(HfsmDef)));
    hfsm_def_construct2(o, p);
    return reinterpret_cast<ObjHdr*>(o);
}

}

namespace gowc::game {

namespace {
void swap16(u8* p) { std::swap(p[0], p[1]); }
void swap32(u8* p) {
    std::swap(p[0], p[3]);
    std::swap(p[1], p[2]);
}
}

// @gow2 003b4024 @gow2 003a7350
void word_setup2(u32 arg) { swap32(ptr<u8>(arg)); }
// @gow2 003a8220
void breakable_setup2(u32 arg) { swap32(ptr<u8>(arg)); }

// @gow2 003b2928 @gow2 003ae540 @gow2 003add18
void io_setup2(u32 arg) {
    u8* p = ptr<u8>(arg);
    swap32(p);
    swap32(p + 4);
}

// @gow2 003b3a18 @gow2 003b0114 @gow2 003af310 @gow2 003aa2fc
void actor_setup2(u32 arg) {
    u8* p = ptr<u8>(arg);
    swap32(p);
    swap16(p + 4);
    swap16(p + 6);
    swap32(p + 8);
    swap16(p + 0xc);
    swap16(p + 0xe);
    swap32(p + 0x10);
    swap16(p + 0x14);
}

// @gow2 003a773c
void balance_geom_setup2(u32 arg) {
    u8* p = ptr<u8>(arg);
    swap32(p);
    swap32(p + 4);
    swap32(p + 8);
}

}
