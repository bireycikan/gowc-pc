#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/core/trig.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/script_entities.h"
#include "gow1/mem/heap.h"
#include "engine/mem/heap.h"
#include "gow2/game/saved_objs2.h"
#include "sdk/cxxrt.h"

extern "C" {
extern gowc::u8 g_00578810[];
extern gowc::u8 g_0058c6d0[0x4e4];
extern gowc::u8 g_0058cabc[];
extern gowc::be<gowc::s32> g_0054ed08;
extern gowc::be<gowc::f32> g_00575268;
extern gowc::be<gowc::u32> g_005433e8;
extern gowc::be<gowc::u32> g_00575190;
extern gowc::u8 g_00575260[8];
extern gowc::be<gowc::u32> g_00576644;
extern gowc::u8 g_005706cc[];
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::s32> g_0057216c;
extern gowc::be<gowc::s32> g_00572170;
extern gowc::u8 g_005708f4[];
extern gowc::u8 g_005710f4[];
extern gowc::u8 g_0057215c[0x10];
extern gowc::be<gowc::s32> g_00575180;
extern gowc::u8 g_00572180[];
extern gowc::u8 g_005751e8[0x18];
extern gowc::u8 g_00577520[];
extern gowc::u8 g_00577570[];
extern gowc::u8 g_00577aa8[];
extern gowc::be<gowc::f32> g_0057526c;
extern gowc::be<gowc::u32> g_005752c0;
extern gowc::u8 g_00575274[], g_0057527c[], g_00575284[], g_0057528c[], g_0057524c[], g_00575294[], g_00575258[],
    g_0057529c[];
extern gowc::be<gowc::u32> g_005752b8, g_00575248, g_005752b4, g_00575238, g_00575254;
extern gowc::u8 g_00821fc8[];
extern gowc::u8 g_005706cc[];
extern "C++" { namespace gowc::game { void scr_entities_release2(gowc::u8* o); } }   // 0x22ee0
}

namespace gowc::engine {
f32 anim_player_time2(void* anim);   // 0x20f250
void instance_def_release2(Instance* in);   // 0x24ea98
}

namespace gowc::game {
void group_log2(const char* what, u32 g) {
    static const bool on = std::getenv("GOWC_GRPLOG") != nullptr;
    if (!on || !g) return;
    auto rd = [](u32 a) { return u32(*ptr<be<u32>>(a)); };
    const u32 ow = rd(g + 8);
    const u32 ld = ow ? rd(ow + 0x7c) : 0u;
    s32 n = 0;
    for (u32 e = rd(g + 0x14); e != g + 0x14 && n < 999; e = rd(e)) ++n;
    std::fprintf(stderr, "[grp] %s %08x key %08x owner %08x [%.24s] active %u ents %d\n", what, g, rd(g + 0xc), ow,
                 ld ? ptr<const char>(ld + 0x34) : "-", rd(g + 0x10), n);
}
void script_groups_destroy2(u32 head, u32 level);   // 0x19a08
void stream_write2(const void* src, u32 n);                     // 0xca964
void instance_set_save_mode2(engine::Instance* in, s32 mode);   // 0x17a94
s32 anim_player_clip2(engine::Obj* anim);                       // 0x183bc
u32 script_entity_saved_obj2(u32 level, ScriptEntity* e);       // 0x27ed4
u8* chest_open_flag2(u8* chest);                                // 0x77724
void saved_obj_save2(SavedObj* o);                              // 0x39bb30
void saved_obj_load2(SavedObj* o);                              // 0x39ba8c
void stream_read2(void* dst, u32 n);                            // 0xca72c
void script_group_init(ScriptGroup* g, u32 key);                // 0x1a5e8
ScriptGroup* script_group_alloc2(u32);                          // 0x19644
ScriptEntity* script_entity_alloc2(u32);                        // 0x19674
void* entity_pool12_alloc2(u32);                                // 0x199a8
void* entity_pool13_alloc2(u32);                                // 0x199d8
void* saved_broken_alloc2(u32);                                 // 0x19764
void* saved_chest_alloc2(u32);                                  // 0x19704
void* saved_tandf_alloc2(u32);                                  // 0x196d4
void* saved_reactive_alloc2(u32);                               // 0x196a4

namespace {
template <class T> T& at(void* p, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(p) + off); }
be<u32>& w(void* p, u32 off) { return at<be<u32>>(p, off); }
f32 f(void* p, u32 off) { return at<be<f32>>(p, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* stream() { return g_00578810; }
u32 store_base() { return addr_of(g_00578810 + 0x830); }
be<u32>& store_used() { return w(g_00578810, 0x824); }
be<u32>& stream_current() { return w(g_00578810, 0x828); }
s32 entry_count() { return s32(w(g_0058c6d0, 0)); }
u8* entry(s32 i) { return g_0058c6d0 + 4 + 0x14 * u32(i); }
u8* record(s32 i) { return g_0058cabc + 0x7c * u32(i); }

void write_word(u32 v) {
    const be<u32> b = v;
    stream_write2(&b, 4);
}
void write_byte(u8 v) { stream_write2(&v, 1); }

s32 list_length2(u8* head) {
    s32 n = 0;
    for (u32 l = w(head, 0); l != addr_of(head); l = w(p8(l), 0)) ++n;
    return n;
}
SavedObj* saved_of(u32 node) { return node ? ptr<SavedObj>(node - 4) : nullptr; }
void push_back2(u8* head, u8* o) {
    u8* link = o ? o + 4 : nullptr;
    const u32 tail = w(head, 4);
    w(head, 4) = addr_of(link);
    w(link, 0) = addr_of(head);
    w(link, 4) = tail;
    w(p8(tail), 0) = addr_of(link);
}
u8* first_child2(engine::Instance* in, u32 cls) {
    const u32 n = w(in, 0xb8 + 4 * u32(g_007eec74[cls]));
    return n ? p8(n - 0x14) : nullptr;
}
u8* next_child2(u8* o) {
    const u32 n = w(o, 0x14);
    return n ? p8(n - 0x14) : nullptr;
}
bool obj_active(u8* o) { return (at<be<u16>>(o, 4) & 4) != 0; }
u16 node_id2(engine::Instance* in) { return at<be<u16>>(p8(w(in, 0x1c)), 0x20); }
}

// @gow2 000f3f84
void store_slots_shift2(u8* gone) {
    const s32 n = entry_count();
    for (s32 i = 0; i < n; ++i) {
        u8* sl = entry(i) + 8;
        if (u32(w(gone, 0)) < u32(w(sl, 0))) {
            const u32 moved = u32(w(sl, 0)) - u32(w(gone, 8));
            w(sl, 4) = moved;
            w(sl, 0) = moved;
        }
    }
}

// @gow2 000f3fd0
void store_slots_shift_b2(u8* gone) { store_slots_shift2(gone); }

// @gow2 000ca4d8
void store_slot_drop2(u8* sl) {
    const u32 start = w(sl, 0);
    const u32 tail = start + u32(w(sl, 8));
    const u32 rest = u32(store_used()) - tail + store_base();
    if (rest != 0) {
        std::memmove(p8(start), p8(tail), rest);   // @lib gow2 0036b3a4 memmove
        store_slots_shift_b2(sl);
    }
    store_used() = u32(store_used()) - u32(w(sl, 8));
}

// @gow2 000ca568
void store_slot_begin2(u8* sl) {
    if (u32(w(sl, 8)) != 0) store_slot_drop2(sl);
    const u32 end = u32(store_used()) + store_base();
    stream_current() = addr_of(sl);
    w(sl, 8) = 0u;
    w(sl, 4) = end;
    w(sl, 0) = end;
}

// @gow2 000ca49c
void store_slot_end2(u8* sl) {
    w(sl, 4) = u32(w(sl, 0));
    stream_current() = 0u;
}

// @gow2 000caab8
void store_slot_write2(u8* sl) { stream_write2(p8(w(sl, 0)), u32(s32(w(sl, 8)))); }

// @gow2 000f46fc
void store_drop_old2() {
    const s32 limit = g_0054ed08;
    if (limit < 0) return;
    const s32 count = entry_count();
    if (count <= 0) {
        g_0054ed08 = -1;
        return;
    }
    auto rec_entry = [](s32 r) -> be<s16>& { return at<be<s16>>(record(r), 0x70); };
    s32 left = count;
    for (s32 i = 0; i < count; ++i) {
        if (rec_entry(0) == i || rec_entry(1) == i) continue;
        const s32 age = s32(w(entry(i), 4));
        if (age < 0 || limit <= age) continue;
        --left;
        w(entry(i), 4) = 0xffffffffu;
        w(entry(i), 0) = 0u;
    }
    if (count == left) {
        g_0054ed08 = -1;
        return;
    }
    s32 to = 0;
    for (s32 i = 0; i < count; ++i) {
        u8* e = entry(i);
        u8* sl = e + 8;
        const u32 name = w(e, 0);
        if (name == 0) {
            store_slot_drop2(sl);
            w(sl, 8) = 0u;
            w(sl, 4) = 0u;
            w(sl, 0) = 0u;
            continue;
        }
        if (i != to) {
            u8* d = entry(to);
            std::memcpy(d + 8, sl, 0xc);
            w(d, 0) = name;
            w(d, 4) = u32(w(e, 4));
            w(e, 0) = 0u;
            w(e, 4) = 0xffffffffu;
            w(sl, 8) = 0u;
            w(sl, 4) = 0u;
            w(sl, 0) = 0u;
            if (rec_entry(0) == i) rec_entry(0) = s16(to);
            else if (rec_entry(1) == i) rec_entry(1) = s16(to);
        }
        ++to;
    }
    w(g_0058c6d0, 0) = u32(left);
    g_0054ed08 = -1;
}

// @gow2 0039b55c
void* saved_obj_none_a2(void*) { return nullptr; }
// @gow2 0039b564
void* saved_obj_none_b2(void*) { return nullptr; }

void saved_obj_save2(SavedObj* o);   // 0x39bb30
void saved_obj_load2(SavedObj* o);   // 0x39ba8c
namespace {
void saved_obj_base_dtor2(SavedObj* o) { o->vt = &g_saved_obj_vt; }
void saved_obj_base_destroy2(SavedObj* o) {
    o->vt = &g_saved_obj_vt;
    mem::free_checked(o);
}
u32 saved_obj_pure2(SavedObj*) { sdk::pure_virtual_called(); }
void* saved_obj_base_none_a2(SavedObj*, void*) { return nullptr; }
engine::Instance* saved_obj_base_none_b2(SavedObj*, void*, be<u16>*, be<u16>*) { return nullptr; }
}
extern const SavedObjVt g_saved_obj_vt = {
    saved_obj_base_dtor2, saved_obj_base_destroy2, saved_obj_pure2, saved_obj_pure2, saved_obj_pure2,
    saved_obj_base_none_a2, saved_obj_base_none_b2, saved_obj_save2, saved_obj_load2, nullptr, nullptr, nullptr,
};

// @gow2 003a7260 @gow2 003a729c @gow2 003a72d8 @gow2 003a7314 @gow2 0039ba80 @gow2 003a70f8 @gow2 003a7224
void saved_obj_dtor2(void* o) { *static_cast<be<u32>*>(o) = addr_of(&g_saved_obj_vt); }
// @gow2 000f4144
u32 saved_data_offset_c2(void*) { return 0xc; }
// @gow2 000f4154 @gow2 000f415c @gow2 000f4164
u32 saved_data_offset_14_2(void*) { return 0x14; }
namespace {
void destroy_into(void* o, u32 pool) {
    saved_obj_dtor2(o);
    mem::pool_free(ptr<mem::Pool>(u32(g_00575200[pool])), o);
}
}
// @gow2 003a72e4
void saved_broken_destroy2(void* o) { destroy_into(o, 7); }
// @gow2 003a7230
void saved_chest_destroy2(void* o) { destroy_into(o, 5); }
// @gow2 003a726c
void saved_tandf_destroy2(void* o) { destroy_into(o, 4); }
// @gow2 003a72a8
void saved_reactive_destroy2(void* o) { destroy_into(o, 3); }
// @gow2 003a706c
u32 saved_broken_kind2(void*) { return 0x1b; }
// @gow2 003a708c
u32 saved_chest_kind2(void*) { return 0x23; }
// @gow2 003a709c
u32 saved_tandf_kind2(void*) { return 0x27; }
// @gow2 003a70ac
u32 saved_reactive_kind2(void*) { return 0x2b; }
// @gow2 003a7074
u32 saved_broken_data_size2(void*) { return 2; }
// @gow2 003a7094
u32 saved_chest_data_size2(void*) { return 9; }
// @gow2 003a70a4
u32 saved_tandf_data_size2(void*) { return 6; }
// @gow2 003a70b4
u32 saved_reactive_data_size2(void*) { return 0x16; }

// @gow2 003a70bc @gow2 003a7134
void saved_spawn_dtor(SavedObj* o) { *reinterpret_cast<be<u32>*>(o) = addr_of(&g_saved_obj_vt); }
// @gow2 003a6fcc @gow2 0048e260
u32 saved_spawn_kind(SavedObj*) { return 3; }
// @gow2 000f4114 @gow2 000f411c
u32 saved_spawn_data_offset(SavedObj*) { return 0xc; }
// @gow2 003a701c
u32 saved_level_obj_kind(SavedObj*) { return 7; }
// @gow2 003a7024
u32 saved_level_obj_data_size(SavedObj*) { return 0x32; }

namespace {
using VFn = void (*)();
const u32 kSavedObjBaseVt = addr_of(&g_saved_obj_vt);

void saved_instance_dtor2(SavedObj* o) { w(o, 0) = kSavedObjBaseVt; }   // @gow2 003a7170
void saved_instance_destroy2(SavedObj* o) {                              // @gow2 003a7140
    w(o, 0) = kSavedObjBaseVt;
    mem::pool_free(ptr<mem::Pool>(u32(g_00575200[11])), o);
}
u32 saved_instance_kind2(SavedObj*) { return 0xb; }        // @gow2 003a702c
u32 saved_data_offset_c2b(SavedObj*) { return 0xc; }       // @gow2 000f4124 @gow2 000f4134 @gow2 000f412c
u32 saved_instance_data_size2(SavedObj*) { return 0x1c; }  // @gow2 003a7034 @gow2 003a8d28 @gow2 003aed60
void saved_timer_dtor2(SavedObj* o) { w(o, 0) = kSavedObjBaseVt; }      // @gow2 003a71e8
void saved_timer_destroy2(SavedObj* o) {                                 // @gow2 003a71b8
    w(o, 0) = kSavedObjBaseVt;
    mem::pool_free(ptr<mem::Pool>(u32(g_00575200[9])), o);
}
u32 saved_timer_kind2(SavedObj*) { return 0x13; }          // @gow2 003a704c
u32 saved_timer_data_size2(SavedObj*) { return 0xa; }      // @gow2 003a7054

#define R(f) reinterpret_cast<VFn>(f)
const VFn k_saved_instance_vt2[] = {
    R(saved_instance_dtor2), R(saved_instance_destroy2), R(saved_instance_kind2), R(saved_data_offset_c2b),
    R(saved_instance_data_size2), R(saved_obj_none_a2), R(saved_obj_none_b2), R(saved_obj_save2),
    R(saved_obj_load2), nullptr, nullptr, nullptr};   // 0x512200
const VFn k_saved_timer_vt2[] = {
    R(saved_timer_dtor2), R(saved_timer_destroy2), R(saved_timer_kind2), R(saved_data_offset_c2b),
    R(saved_timer_data_size2), R(saved_obj_none_a2), R(saved_obj_none_b2), R(saved_obj_save2),
    R(saved_obj_load2), nullptr, nullptr, nullptr};   // 0x5121a0
void saved_delay_dtor2(SavedObj* o) { w(o, 0) = kSavedObjBaseVt; }      // @gow2 003a71ac
void saved_delay_destroy2(SavedObj* o) {                                 // @gow2 003a717c
    w(o, 0) = kSavedObjBaseVt;
    mem::pool_free(ptr<mem::Pool>(u32(g_00575200[10])), o);
}
u32 saved_delay_kind2(SavedObj*) { return 0xf; }           // @gow2 003a703c
u32 saved_delay_data_size2(SavedObj*) { return 0xa; }      // @gow2 003a7044
const VFn k_saved_delay_vt2[] = {
    R(saved_delay_dtor2), R(saved_delay_destroy2), R(saved_delay_kind2), R(saved_data_offset_c2b),
    R(saved_delay_data_size2), R(saved_obj_none_a2), R(saved_obj_none_b2), R(saved_obj_save2),
    R(saved_obj_load2), nullptr, nullptr, nullptr};   // 0x5121d0
#undef R
}

// @gow2 000197f4
u8* saved_delay_alloc2(u32) { return static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[10])))); }

// @gow2 000149c8 @gow2 0001ac64
void saved_delay_construct2(u8* s, u16 handler_id, f32 time, u16 a, u16 b) {
    w(s, 4) = 0u;
    w(s, 8) = 0u;
    w(s, 0) = kSavedObjBaseVt;
    at<be<u16>>(s, 0x14) = b;
    w(s, 0) = addr_of(k_saved_delay_vt2);
    at<be<u16>>(s, 0x10) = handler_id;
    at<be<f32>>(s, 0xc) = time;
    at<be<u16>>(s, 0x12) = a;
}

// @gow2 00019824
void saved_delay_keep2(f32 time, LevelScriptObj* h, u32 a, u32 b) {
    u8* hb = reinterpret_cast<u8*>(h);
    u8* list = g_0058cabc + 0x7c * s32(at<be<s16>>(hb, 0x4e)) + 0x30;
    const u16 id = at<be<u16>>(hb, 0x46);
    for (u32 n = w(list, 0); n != addr_of(list); n = w(p8(n), 0)) {
        u8* s = reinterpret_cast<u8*>(saved_of(n));
        if (at<be<u16>>(s, 0x10) != id) continue;
        at<be<f32>>(s, 0xc) = time;
        at<be<u16>>(s, 0x12) = u16(a);
        at<be<u16>>(s, 0x14) = u16(b);
        return;
    }
    u8* s = saved_delay_alloc2(0x18);
    saved_delay_construct2(s, id, time, u16(a), u16(b));
    push_back2(list, s);
}

// @gow2 0001495c @gow2 0001ac98
void saved_instance_construct2(u8* s, u16 node_id, u16 stopped, u32 joints, u8 paused, s16 clip, f32 scale,
                               f32 anim_time, f32 anim_rate, u32 anim_flags, u32 sounds) {
    w(s, 4) = 0u;
    w(s, 8) = 0u;
    w(s, 0) = kSavedObjBaseVt;
    at<be<s16>>(s, 0x16) = clip;
    w(s, 0x24) = sounds;
    w(s, 0) = addr_of(k_saved_instance_vt2);
    w(s, 0x20) = anim_flags;
    at<be<u16>>(s, 0xc) = node_id;
    at<be<u16>>(s, 0xe) = stopped;
    w(s, 0x10) = joints;
    s[0x15] = paused;
    at<be<f32>>(s, 0x18) = anim_time;
    at<be<f32>>(s, 0x1c) = anim_rate;
    s[0x14] = u8(s32(scale * 255.0f));
}

// @gow2 000149fc @gow2 0001ac30
void saved_timer_construct2(u8* s, f32 time, u16 handler_id, u16 entity_id, u16 node_id) {
    w(s, 4) = 0u;
    w(s, 8) = 0u;
    w(s, 0) = kSavedObjBaseVt;
    at<be<f32>>(s, 0xc) = time;
    w(s, 0) = addr_of(k_saved_timer_vt2);
    at<be<u16>>(s, 0x10) = handler_id;
    at<be<u16>>(s, 0x12) = entity_id;
    at<be<u16>>(s, 0x14) = node_id;
}

// @gow2 00019978
u8* saved_instance_alloc2(u32) { return static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[11])))); }
// @gow2 000197c4
u8* saved_timer_alloc2(u32) { return static_cast<u8*>(mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[9])))); }

// @gow2 00017a68
s32 instance_save_mode2(engine::Instance* in) {
    const u16 fl = at<be<u16>>(in, 0xf0);
    if (fl & 0x400) return 1;
    return (fl & 0x800) ? 2 : 0;
}

// @gow2 0001c418
void instance_state_save2(u8* rec, engine::Instance* in) {
    u8* list = rec + 0x28;
    const u16 node = node_id2(in);
    for (u32 n = w(list, 0); n != addr_of(list); n = w(p8(n), 0)) {
        SavedObj* s = saved_of(n);
        if (at<be<u16>>(s, 0xc) != node) continue;
        u8* l = reinterpret_cast<u8*>(s) + 4;
        const u32 next = w(l, 0), prev = w(l, 4);
        w(p8(prev), 0) = next;
        w(l, 0) = 0u;
        w(p8(next), 4) = prev;
        w(l, 4) = 0u;
        s->vt->destroy(s);
        break;
    }

    static constexpr u32 k_stopped[] = {0x17, 0xf, 0x19, 0x20, 0x15, 0x14, 4};   // 0x4b9890
    u32 stopped = 0;
    for (u32 i = 0; i < 7; ++i) {
        const u32 cls = k_stopped[i];
        for (u8* o = first_child2(in, cls); o; o = next_child2(o)) {
            if (cls == 4 && u32(w(o, 0x48)) == bfn<void(u8*)>::to_addr(scr_entities_release2)) continue;
            if (!obj_active(o)) {
                stopped |= 1u << i;
                break;
            }
        }
    }
    for (u8* o = first_child2(in, 16); o; o = next_child2(o)) {
        if (obj_active(o)) continue;
        switch (engine::vcall<u32>(p8(w(o, 0x44)), 2)) {
        case 0: stopped |= 0x100; break;
        case 1: stopped |= 0x800; break;
        case 2: stopped |= 0x200; break;
        case 3: stopped |= 0x400; break;
        case 5: stopped |= 0x1000; break;
        default: break;
        }
    }

    u32 joints = 0xffffffffu;
    u8* model = p8(w(in, 0xfc));
    if (const u32 flags = w(model, 0x58)) {
        s32 n = at<be<u16>>(model, 0x60);
        if (n > 0x20) n = 0x20;
        for (s32 j = 0; j < n; ++j)
            if (u32(*ptr<be<u32>>(flags + 4 * u32(j))) == 0) joints &= ~(1u << j);
    }

    static constexpr u32 k_scale[] = {0x17, 0xf, 0x20};   // 0x4b98b0
    f32 scale = 1.0f;
    for (u32 cls : k_scale) {
        if (u8* o = first_child2(in, cls)) {
            scale = f(o, 0xbc);
            break;
        }
    }

    u8* anim = first_child2(in, 3);
    u32 paused = 0;
    s32 clip = -1;
    f32 anim_time = 0.0f, anim_rate = 0.0f;
    u32 anim_flags = 0;
    if (anim) {
        paused = (at<be<u16>>(anim, 4) >> 2) & 1;
        anim_time = engine::anim_player_time2(anim);
        anim_rate = f(anim, 0x2c);
        anim_flags = engine::anim_player_flags(reinterpret_cast<engine::Obj*>(anim));
        clip = anim_player_clip2(reinterpret_cast<engine::Obj*>(anim));
    }

    u32 sounds = 0;
    s32 count = 0;
    for (u8* o = first_child2(in, 0x15); o;) {
        u32 mode = w(o, 0x94);
        if (mode - 1 <= 3) {
            if (const u32 snd = w(o, 0x80 + 4 * mode))
                if (!engine::sound_loops(ptr<engine::ObjDef>(snd))) mode = 0;
        }
        sounds = sounds * 5 + mode;
        const bool last = count == 0xc;
        ++count;
        if (last) break;
        o = next_child2(o);
    }

    if (u16(stopped) == 0 && joints == 0xffffffffu && scale == 1.0f && !anim && count == 0) return;
    u8* s = saved_instance_alloc2(0x28);
    saved_instance_construct2(s, node, u16(stopped), joints, u8(paused), s16(clip), scale, anim_time, anim_rate,
                              anim_flags, sounds);
    push_back2(list, s);
}

// @gow2 0001c9a0
void level_handlers_keep_instances2(u8* rec) {
    u32 last = 0;
    for (s32 i = 0; i < s32(at<be<u16>>(rec, 0x72)); ++i) {
        const u32 o = *ptr<be<u32>>(u32(w(rec, 0x74)) + 4 * u32(i));
        if (!o) continue;
        const u32 in = w(p8(o), 0x5c);
        if (!in || in == last) continue;
        last = in;
        if (instance_save_mode2(ptr<engine::Instance>(in)) == 2) {
            instance_set_save_mode2(ptr<engine::Instance>(in), 1);
            instance_state_save2(rec, ptr<engine::Instance>(in));
        }
    }
}

// @gow2 0001ca88
void level_handlers_save2(u8* rec) {
    u32 last = 0;
    for (s32 i = 0; i < s32(at<be<u16>>(rec, 0x72)); ++i) {
        const u32 o = *ptr<be<u32>>(u32(w(rec, 0x74)) + 4 * u32(i));
        if (!o) continue;
        auto* h = ptr<LevelScriptObj>(o);
        if (static const char* kl = std::getenv("GOWC_KEEPLOG"); kl && std::strstr(h->name.get(), kl))   // PC: test aid
            std::fprintf(stderr, "[keep] save rec %d %s fired %.2f\n", s32(s16(at<be<s16>>(rec, 0x70))), h->name.get(), f32(h->fired_at));
        h->vt->message(h, nullptr, 7);
        const u32 in = w(p8(o), 0x5c);
        if (!in || in == last) continue;
        last = in;
        if (instance_save_mode2(ptr<engine::Instance>(in)) == 1) {
            instance_set_save_mode2(ptr<engine::Instance>(in), 2);
            instance_state_save2(rec, ptr<engine::Instance>(in));
        }
    }
    u8* timers_kept = rec + 0x38;
    for (u32 n = w(timers_kept, 0); n != addr_of(timers_kept);) {
        SavedObj* s = saved_of(n);
        n = w(p8(n), 0);
        if (s) s->vt->destroy(s);
    }
    w(timers_kept, 0) = addr_of(timers_kept);
    w(timers_kept, 4) = addr_of(timers_kept);
    u8* timers = g_005706cc;
    for (u32 n = w(timers, 0); n != addr_of(timers); n = w(p8(n), 0)) {
        u8* t = p8(n);
        u8* h = p8(w(t, 8));
        if (g_0058cabc + 0x7c * s32(at<be<s16>>(h, 0x4e)) != rec) continue;
        const u16 id = at<be<u16>>(h, 0x46);
        u8* s;
        if (u8* e = p8(w(t, 0xc))) {
            u16 node = 0xffff;
            if (const u32 ein = w(e, 0x18)) node = node_id2(ptr<engine::Instance>(ein));
            s = saved_timer_alloc2(0x18);
            saved_timer_construct2(s, f(t, 0x10), id, at<be<u16>>(e, 0x22), node);
        } else {
            s = saved_timer_alloc2(0x18);
            saved_timer_construct2(s, f(t, 0x10), id, 0xffff, 0xffff);
        }
        push_back2(timers_kept, s);
    }
}

// @gow2 00073818
const u8* push_object_state2(u8* o) {
    u8* s = g_00577520;
    if (s[0] == 0) s[0] = 1;
    at<be<f32>>(s, 8) = 0.0f;
    at<be<s16>>(s, 0x14) = 0;
    at<be<f32>>(s, 0x10) = 0.0f;
    at<be<f32>>(s, 0xc) = 0.0f;
    u8* in = p8(w(o, 4));
    auto anim_end = [&]() {
        f32 t = engine::anim_player_time2(p8(w(o, 0x294))) - 1.0e-6f;
        if (t < 0.0f) t = 0.0f;
        at<be<f32>>(s, 8) = t;
        at<be<f32>>(s, 0xc) = -1.0f;
    };
    switch (at<be<u16>>(o, 0x2bc)) {
    case 0: {
        at<be<f32>>(s, 8) = f(o, 0x110);
        at<be<f32>>(s, 0xc) = f(o, 0x114);
        at<be<f32>>(s, 0x10) = f(o, 0x118);
        auto* n = reinterpret_cast<engine::WorldNode*>(in);
        const engine::Mat4* m = &n->local;
        if (s16(n->joint) != -1) {
            if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
            m = &n->world;
        }
        const f32 a = math::atan2_xy(-f32(m->m[2]), m->m[0]);
        at<be<s16>>(s, 0x14) = s16(s32((a * 32767.0f) / 3.14159274f));
        break;
    }
    case 1:
    case 2: {
        u8* trig = p8(w(o, 0x290));
        if ((trig[3] & 4) || s32(u32(w(trig, 0x3c)) & 0xfff) > 0) {
            at<be<f32>>(s, 8) = engine::anim_player_time2(p8(w(o, 0x294)));
            at<be<f32>>(s, 0xc) = f(o, 0x2a4);
            at<be<f32>>(s, 0x10) = -1.0f;
        } else if ((o[0x2c1] & 4) || (u32(w(in, 0xec)) & 0x1000)) {
            anim_end();
        }
        break;
    }
    case 3:
        if (f(o, 0x2a0) < 0.0f || (u32(w(in, 0xec)) & 0x10000)) at<be<f32>>(s, 8) = 1.0f;
        break;
    case 4:
        if (f(o, 0x2a0) < 0.0f || (u32(w(in, 0xec)) & 0x20000)) at<be<f32>>(s, 8) = 1.0f;
        break;
    default:
        break;
    }
    return s + 8;
}

// @gow2 00078fd4
const u8* tandf_state2(u8* t) {
    u8* s = g_00577570;
    if (s[0] == 0) s[0] = 1;
    at<be<f32>>(s, 8) = f(t, 0x204);
    return s + 8;
}

// @gow2 00098584
void live9_state_fill2(u8* out, u8* o) {
    u8* c = p8(w(o, 4));
    u8* in = p8(w(c, 4));
    const f32 x = f(in, 0x50), z = f(in, 0x58);
    at<be<f32>>(out, 4) = f(in, 0x54);
    at<be<f32>>(out, 0) = x;
    at<be<f32>>(out, 8) = z;
    w(out, 0xc) = u32(w(o, 0x18));
    in = p8(w(c, 4));
    const f32 a = math::atan2_xy(-f(in, 0x28), f(in, 0x20));
    at<be<s16>>(out, 0x10) = s16(s32((a * 32767.0f) / 3.14159274f));
    at<be<s16>>(out, 0x12) = s16(s32(f(c, 0x170) + 0.5f));
}

// @gow2 00098634
const u8* live9_state2(u8* o) {
    live9_state_fill2(g_00577aa8, o);
    return g_00577aa8;
}

// @gow2 000f4e7c
void record_take_live_state2(u8* rec) {
    struct Kind {
        u32 list;
        const u8* (*state)(u8*);
        u32 at, n;
    };
    static const Kind k[] = {{0x50, push_object_state2, 0x16, 0xe},
                             {0x58, [](u8* c) -> const u8* { return chest_open_flag2(c); }, 0x1c, 1},
                             {0x60, tandf_state2, 0x16, 4},
                             {0x68, live9_state2, 0x16, 0x14}};
    for (const Kind& kd : k) {
        u8* head = rec + kd.list;
        for (u32 n = w(head, 0); n != addr_of(head); n = w(p8(n), 0)) {
            u8* s = reinterpret_cast<u8*>(saved_of(n));
            const u32 live = w(s, 0xc);
            if (!live) continue;
            const u8* st = kd.state(p8(live));
            std::memcpy(s + kd.at, st, kd.n);
            w(s, 0x10) = 1u;
        }
    }
}

// @gow2 000f5c20
void saved_list_write2(u8* head, s32 destroy) {
    write_word(u32(list_length2(head)));
    for (u32 n = w(head, 0); n != addr_of(head);) {
        SavedObj* o = saved_of(n);
        o->vt->save(o);
        n = w(p8(n), 0);
        if (destroy) o->vt->destroy(o);
    }
    if (destroy) {
        w(head, 4) = addr_of(head);
        w(head, 0) = addr_of(head);
    }
}

namespace {
void group_entities_write(u8* g) {
    u8* head = g + 0x14;
    for (u32 n = w(head, 0); n != addr_of(head); n = w(p8(n), 0)) {
        auto* e = ptr<ScriptEntity>(n);
        if (std::getenv("GOWC_GRPLOG")) {
            const u32 in = w(e, 0x18), d = in ? u32(w(p8(in), 0x1c)) : 0u;
            std::fprintf(stderr, "[grp]   ent %08x obj %08x inst %08x [%s] level %08x\n", n, u32(w(e, 0x1c)), in, d ? ptr<const char>(d + 8) : "-",
                         u32(w(e, 0x24)));
        }
        if (const u32 ob = w(e, 0x1c)) {
            auto* o = ptr<ScriptObj>(ob);
            write_byte(u8(o->vt->kind(o)));
            o->vt->save(o);
        } else if (w(e, 0x18)) {
            const u32 m = script_entity_saved_obj2(w(e, 0x24), e);
            if (!m) continue;
            auto* o = ptr<ScriptObj>(m);
            write_byte(u8(o->vt->kind(o)));
            o->vt->save(o);
            o->vt->release(o);
        }
    }
    write_byte(0);
}
}

// @gow2 000f5d28
void record_write2(u8* rec, u8* slot, s32 destroy) {
    store_slot_begin2(slot);
    stream_write2(rec + 8, 8);
    stream_write2(rec + 8, 8);
    for (u32 off = 0x10; off < 0x20; off += 4) write_word(w(rec, off));
    for (u32 k = 1; k < 10; ++k) saved_list_write2(rec + 0x20 + 8 * k, destroy);
    u8* groups = rec + 0x20;
    write_word(u32(list_length2(groups)));
    for (u32 n = w(groups, 0); n != addr_of(groups); n = w(p8(n), 0)) {
        group_log2("recsave", n);
        write_word(w(p8(n), 0xc));
        group_entities_write(p8(n));
    }
    if (destroy) script_groups_destroy2(addr_of(groups), 0);
    store_slot_end2(slot);
}

// @gow2 000f599c
void script_groups_write2(s32 destroy) {
    u8* head = g_00575260;
    if (std::getenv("GOWC_GRPLOG")) std::fprintf(stderr, "[grp] write count %d (list %d)\n", list_length2(head) - 1, list_length2(head));
    write_word(u32(list_length2(head) - 1));
    for (u32 n = w(head, 0); n != addr_of(head); n = w(p8(n), 0)) {
        u8* g = p8(n);
        if (const u32 lv = w(g, 8)) {
            u8* slot = p8(u32(g_00576644));
            const u32 zone = (u32(w(slot, 0x1c)) & 4) ? u32(w(slot, 0x14)) : 0u;
            if (zone != u32(w(p8(lv), 0x88))) {
                group_log2("skip", n);
                continue;
            }
        }
        group_log2("save", n);
        write_word(w(g, 0xc));
        group_entities_write(g);
    }
    if (destroy) script_groups_destroy2(addr_of(head), 0);
}

// @gow2 0001cdd0
void global_vars_save2() {
    write_word(u32(g_0057216c));
    write_word(u32(g_00572170));
    stream_write2(g_005708f4, u32(s32(g_0057216c) * 2));
    stream_write2(g_005710f4, u32(s32(g_00572170) * 0x1c));
    stream_write2(g_0057215c, 0x10);
}

// @gow2 0001d0fc
void level_vars_save2() {
    write_word(u32(g_00575180));
    stream_write2(g_00572180, u32(s32(g_00575180) * 8));
}

// @gow2 0001d034
void fade_save2() {
    for (u32 off = 0; off < 0x18; off += 4) stream_write2(g_005751e8 + off, 4);
}

// @gow2 0001d154
void script_vars_save2() {
    global_vars_save2();
    level_vars_save2();
    fade_save2();
}

// @gow2 000f6314
void records_save2() {
    store_drop_old2();
    stream_write2(&g_00575268, 4);
    write_word(u32(g_005433e8));
    write_word(u32(g_00575190));
    write_word(u32(entry_count()));
    for (s32 r = 0; r < 2; ++r) {
        u8* rec = record(r);
        if (!w(rec, 0x78)) continue;
        level_handlers_save2(rec);
        level_handlers_keep_instances2(rec);
        record_take_live_state2(rec);
        record_write2(rec, entry(s16(at<be<s16>>(rec, 0x70))) + 8, 0);
    }
    script_vars_save2();
    script_groups_write2(0);
    for (s32 i = 0; i < entry_count(); ++i) {
        u8* e = entry(i);
        write_word(w(e, 0));
        write_word(w(e, 4));
        write_word(w(e, 0x10));
        if (u32(w(e, 0x10)) != 0) store_slot_write2(e + 8);
    }
}

namespace {
void saved_push_destroy2(void* o) { destroy_into(o, 6); }      // @gow2 003a71f4
u32 saved_push_kind2(void*) { return 0x1f; }                   // @gow2 003a707c
u32 saved_push_data_size2(void*) { return 0x10; }              // @gow2 003a7084
void saved_k17_destroy2(void* o) { destroy_into(o, 8); }       // @gow2 003a7320
u32 saved_k17_kind2(void*) { return 0x17; }                    // @gow2 003a705c
u32 saved_k17_data_size2(void*) { return 2; }                  // @gow2 003a7064
#define R(f) reinterpret_cast<VFn>(f)
const VFn k_saved_push_vt2[] = {
    R(saved_obj_dtor2), R(saved_push_destroy2), R(saved_push_kind2), R(saved_data_offset_14_2),
    R(saved_push_data_size2), R(saved_obj_none_a2), R(saved_obj_none_b2), R(saved_obj_save2),
    R(saved_live_load2), nullptr, nullptr, nullptr};   // 0x512110
const VFn k_saved_k17_vt2[] = {
    R(saved_obj_dtor2), R(saved_k17_destroy2), R(saved_k17_kind2), R(saved_data_offset_c2),
    R(saved_k17_data_size2), R(saved_obj_none_a2), R(saved_obj_none_b2), R(saved_obj_save2),
    R(saved_obj_load2), nullptr, nullptr, nullptr};   // 0x512170
#undef R
}

// @gow2 00026054 @gow2 00026100 @gow2 000261ac @gow2 00026258
void saved_live_load2(void* o) {
    auto* s = static_cast<SavedObj*>(o);
    const u32 off = s->vt->data_offset(s);
    const u32 n = s->vt->data_size(s);
    stream_read2(static_cast<u8*>(o) + off, n);
    w(o, 0x10) = 1u;
}

// @gow2 00019734
void* saved_push_alloc2(u32) { return mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[6]))); }
u8* visited_record_of2(u32 level);   // 0xf4648

// @gow2 000f53e8
s32 saved_push_find2(engine::Instance* in, u8* state, void* push) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    auto* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(in)));
    u8* r = visited_record_of2(u32(*reinterpret_cast<be<u32>*>(lvl + 0x88)));
    if (!r) return 0;
    u8* head = r + 0x50;
    const u16 id = *reinterpret_cast<be<u16>*>(ptr<u8>(u32(w(in, 0x1c))) + 0x20);
    for (u32 n = w(head, 0); n != addr_of(head); n = w(ptr<u8>(n), 0)) {
        u8* o = n ? ptr<u8>(n - 4) : nullptr;
        if (u16(*reinterpret_cast<be<u16>*>(o + 0x14)) != id) continue;
        w(o, 0xc) = addr_of(push);
        if (u32(w(o, 0x10)) == 0) return 0;
        for (int i = 0; i < 0x0e; ++i) state[i] = o[0x16 + i];
        return 1;
    }
    auto* o = static_cast<u8*>(saved_push_alloc2(0x24));
    w(o, 4) = 0u;
    w(o, 8) = 0u;
    saved_obj_dtor2(o);
    w(o, 0xc) = addr_of(push);
    w(o, 0) = addr_of(k_saved_push_vt2);
    w(o, 0x10) = 0u;
    *reinterpret_cast<be<u16>*>(o + 0x14) = id;
    const u32 tail = w(head, 4);
    w(o, 4) = addr_of(head);
    w(head, 4) = addr_of(o + 4);
    w(o, 8) = tail;
    w(ptr<u8>(tail), 0) = addr_of(o + 4);
    return 0;
}

u32 saved_k17_table2() { return addr_of(k_saved_k17_vt2); }

// @gow2 00019794
void* saved_k17_alloc2(u32) { return mem::pool_alloc(ptr<mem::Pool>(u32(g_00575200[8]))); }

// @gow2 0001b800 @gow2 0001b888
void script_entity_init_obj2(u8* e, u32 obj) {
    w(e, 0) = 0u;
    w(e, 4) = 0u;
    w(e, 0x18) = 0u;
    at<be<f32>>(e, 8) = 0.0f;
    at<be<f32>>(e, 0x14) = 1.0f;
    at<be<f32>>(e, 0x10) = 0.0f;
    at<be<f32>>(e, 0xc) = 0.0f;
    w(e, 0x2c) = 0u;
    w(e, 0x1c) = obj;
    w(e, 0x28) = 1u;
    at<be<u16>>(e, 0x20) = 0;
    at<be<u16>>(e, 0x22) = 0;
    w(e, 0x24) = 0u;
    for (u32 i = 0; i < 12; ++i) {
        w(e, 0x30 + 4 * i) = 0u;
        w(e, 0x78 + 4 * i) = 0u;
        at<be<u16>>(e, 0x60 + 2 * i) = 0xffff;
    }
}

// @gow2 000ca48c
void store_reset2() { store_used() = 0u; }

// @gow2 000f4a70
void visited_levels_keep_current2() {
    s32 k = 0;
    for (u32 r = 0; r < 2; ++r) {
        u8* rec = g_0058cabc + r * 0x7c;
        if (w(rec, 0x78) == 0) continue;
        const s32 i = s16(at<be<u16>>(rec, 0x70));
        if (i != k) {
            u8* from = entry(i);
            u8* to = entry(k);
            for (u32 o = 0; o < 0x14; o += 4) w(to, o) = u32(w(from, o));
            at<be<u16>>(rec, 0x70) = u16(k);
        }
        u8* e = entry(k);
        w(e, 0x10) = 0u;
        w(e, 0xc) = 0u;
        w(e, 8) = 0u;
        ++k;
    }
    for (s32 i = k; i < entry_count(); ++i) {
        u8* e = entry(i);
        w(e, 4) = 0xffffffffu;
        w(e, 0) = 0u;
        w(e, 0x10) = 0u;
        w(e, 0xc) = 0u;
        w(e, 8) = 0u;
    }
    w(g_0058c6d0, 0) = u32(k);
    store_reset2();
}

// @gow2 000ca4b4
void store_slot_read_begin2(u8* sl) { stream_current() = addr_of(sl); }

// @gow2 000ca4c0
void store_slot_read_end2(u8* sl) {
    w(sl, 4) = u32(w(sl, 0));
    stream_current() = 0u;
}

// @gow2 000ca924
void store_slot_read_new2(u8* sl, u32 n) {
    w(sl, 0) = store_base() + u32(store_used());
    store_used() = u32(store_used()) + n;
    w(sl, 8) = n;
    w(sl, 4) = u32(w(sl, 0));
    stream_read2(p8(u32(w(sl, 0))), n);
}

namespace {
s32 read_count() {
    be<s32> n;
    stream_read2(&n, 4);
    return s32(n);
}

void saved_read_one(u8* head, u8* o, u32 vt, bool live) {
    w(o, 8) = 0u;
    w(o, 0) = kSavedObjBaseVt;
    if (live) w(o, 0x10) = 0u;
    w(o, 0) = vt;
    if (live) w(o, 0xc) = 0u;
    const u32 tail = w(head, 4);
    w(o, 4) = addr_of(head);
    w(head, 4) = addr_of(o + 4);
    w(o, 8) = tail;
    w(p8(tail), 0) = addr_of(o + 4);
    auto* s = reinterpret_cast<SavedObj*>(o);
    s->vt->load(s);
}

void groups_read(u8* head, s32 n) {
    while (n-- > 0) {
        be<u32> key;
        stream_read2(&key, 4);
        auto* g = reinterpret_cast<u8*>(script_group_alloc2(0x1c));
        script_group_init(reinterpret_cast<ScriptGroup*>(g), u32(key));
        const u32 tail = w(head, 4);
        w(g, 0) = addr_of(head);
        w(head, 4) = addr_of(g);
        w(p8(tail), 0) = addr_of(g);
        w(g, 4) = tail;
        u8* ents = g + 0x14;
        for (;;) {
            u8 kind;
            stream_read2(&kind, 1);
            if (kind == 0) break;
            u8* o = nullptr;
            if (kind == 3) {
                o = static_cast<u8*>(entity_pool13_alloc2(0x40));
                w(o, 8) = 0u;
                w(o, 4) = 0u;
                w(o, 0) = kSavedObjBaseVt;
                w(o, 0) = saved_spawn_vt_addr2();
            } else if (kind == 7) {
                o = static_cast<u8*>(entity_pool12_alloc2(0x40));
                w(o, 8) = 0u;
                w(o, 4) = 0u;
                w(o, 0) = kSavedObjBaseVt;
                w(o, 0) = saved_level_obj_vt_addr2();
            }
            auto* s = reinterpret_cast<SavedObj*>(o);
            s->vt->load(s);
            auto* e = reinterpret_cast<u8*>(script_entity_alloc2(0xa8));
            script_entity_init_obj2(e, addr_of(o));
            const u32 etail = w(ents, 4);
            w(e, 0) = addr_of(ents);
            w(ents, 4) = addr_of(e);
            w(e, 4) = etail;
            w(p8(etail), 0) = addr_of(e);
        }
        group_log2("read", addr_of(g));
    }
}
}

// @gow2 000f6c88
void record_read2(u8* rec, u8* slot) {
    if (u32(w(slot, 8)) == 0) return;
    store_slot_read_begin2(slot);
    stream_read2(rec, 8);
    stream_read2(rec + 8, 8);
    for (u32 off = 0x10; off < 0x20; off += 4) stream_read2(rec + off, 4);
    struct Kind {
        void* (*alloc)(u32);
        u32 size;
        u32 vt;
        bool live;
    };
    const Kind k[9] = {
        {reinterpret_cast<void* (*)(u32)>(saved_instance_alloc2), 0x28, addr_of(k_saved_instance_vt2), false},
        {reinterpret_cast<void* (*)(u32)>(saved_delay_alloc2), 0x18, addr_of(k_saved_delay_vt2), false},
        {reinterpret_cast<void* (*)(u32)>(saved_timer_alloc2), 0x18, addr_of(k_saved_timer_vt2), false},
        {saved_k17_alloc2, 0x10, addr_of(k_saved_k17_vt2), false},
        {saved_broken_alloc2, 0x10, saved_broken_vt_addr2(), false},
        {saved_push_alloc2, 0x24, addr_of(k_saved_push_vt2), true},
        {saved_chest_alloc2, 0x20, saved_chest_vt_addr2(), true},
        {saved_tandf_alloc2, 0x1c, saved_tandf_vt_addr2(), true},
        {saved_reactive_alloc2, 0x2c, saved_reactive_vt_addr2(), true},
    };
    for (u32 i = 0; i < 9; ++i) {
        s32 n = read_count();
        while (n-- > 0) saved_read_one(rec + 0x28 + 8 * i, static_cast<u8*>(k[i].alloc(k[i].size)), k[i].vt, k[i].live);
    }
    groups_read(rec + 0x20, read_count());
    store_slot_read_end2(slot);
}

// @gow2 000f696c
void script_groups_read2() {
    const s32 n = read_count();
    if (std::getenv("GOWC_GRPLOG")) std::fprintf(stderr, "[grp] read count %d\n", n);
    groups_read(g_00575260, n);
}

namespace {
void free_nodes(u8* head, be<u32>& pool) {
    for (u32 n = w(head, 0); n != addr_of(head);) {
        const u32 next = w(p8(n), 0);
        mem::pool_free(ptr<mem::Pool>(u32(pool)), p8(n));
        n = next;
    }
    w(head, 4) = addr_of(head);
    w(head, 0) = addr_of(head);
}
}

// @gow2 0001d2d0
void script_lists_clear2() {
    free_nodes(g_00575274, g_005752b8);
    free_nodes(g_0057527c, g_005752b8);
    free_nodes(g_00575284, g_005752b8);
    free_nodes(g_0057528c, g_005752b8);
    free_nodes(g_0057524c, g_00575248);
    free_nodes(g_00575294, g_005752b4);
    free_nodes(g_005706cc, g_00575238);
    free_nodes(g_00575258, g_00575254);
    u8* head = g_0057529c;
    for (u32 n = w(head, 0); n != addr_of(head);) {
        const u32 next = w(p8(n), 0);
        engine::instance_def_release2(ptr<engine::Instance>(u32(w(p8(n), 8))));
        mem::pool_free(ptr<mem::Pool>(u32(g_005752b4)), p8(n));
        n = next;
    }
    w(head, 4) = addr_of(head);
    w(head, 0) = addr_of(head);
}

// @gow2 000f4410
void visited_levels_reset2() {
    if (entry_count() == 0) return;
    script_lists_clear2();
    g_00575190 = 0u;
    g_005752c0 = 0u;
    g_005433e8 = 0xffffffffu;
    store_reset2();
    w(g_0058c6d0, 0) = 0u;
    for (s32 i = 0; i < 0x32; ++i) {
        u8* e = entry(i);
        w(e, 4) = 0xffffffffu;
        w(e, 0) = 0u;
        w(e, 0x10) = 0u;
        w(e, 0xc) = 0u;
        w(e, 8) = 0u;
    }
    for (s32 r = 0; r < 2; ++r) {
        u8* rec = record(r);
        for (u32 off = 0; off < 0x20; off += 4) w(rec, off) = 0u;
        at<be<s16>>(rec, 0x70) = -1;
        at<be<u16>>(rec, 0x72) = 0;
        if (const u32 h = w(rec, 0x74)) mem::free_checked(p8(h));
        w(rec, 0x78) = 0u;
        w(rec, 0x74) = 0u;
        for (u32 k = 1; k < 10; ++k) object_list_destroy(reinterpret_cast<ListHead*>(rec + 0x20 + 8 * k));
        script_groups_destroy2(addr_of(rec + 0x20), 0);
    }
}

// @gow2 0001ce80
void global_vars_load2() {
    for (u32 i = 0; i < 0x400; ++i) at<be<s16>>(g_005708f4, 2 * i) = -1;
    for (u32 i = 0; i < 0x96; ++i) {
        u8* e = g_005710f4 + 0x1c * i;
        e[8] = 0;
        e[0x19] = 0;
        w(e, 0) = 0u;
        w(e, 4) = 0u;
        e[0x18] = 0;
    }
    stream_read2(&g_0057216c, 4);
    stream_read2(&g_00572170, 4);
    stream_read2(g_005708f4, u32(s32(g_0057216c) * 2));
    stream_read2(g_005710f4, u32(s32(g_00572170) * 0x1c));
    stream_read2(g_0057215c, 0x10);
}

// @gow2 0001cf7c
void level_vars_load2() {
    for (u32 i = 0; i < 0x600; ++i) {
        w(g_00572180, 8 * i) = 0u;
        w(g_00572180, 8 * i + 4) = 0u;
    }
    stream_read2(&g_00575180, 4);
    stream_read2(g_00572180, u32(s32(g_00575180) * 8));
}

// @gow2 0001cd40
void fade_load2() {
    for (u32 off = 0; off < 0x14; off += 4) stream_read2(g_005751e8 + off, 4);
    be<u32> v;
    stream_read2(&v, 4);
    w(g_005751e8, 0x14) = u32(v);
}

// @gow2 0001d008
void script_vars_load2() {
    global_vars_load2();
    level_vars_load2();
    fade_load2();
}

// @gow2 000f6b84
void records_load2() {
    visited_levels_reset2();
    stream_read2(&g_0057526c, 4);
    stream_read2(&g_005433e8, 4);
    stream_read2(&g_00575190, 4);
    stream_read2(g_0058c6d0, 4);
    script_vars_load2();
    script_groups_read2();
    for (s32 i = 0; entry_count() > i; ++i) {
        u8* e = entry(i);
        stream_read2(e, 4);
        stream_read2(e + 4, 4);
        be<u32> size;
        stream_read2(&size, 4);
        store_slot_read_new2(e + 8, u32(size));
    }
}

namespace {
void node_unlink(u8* n) {
    u8* prev = p8(w(n, 4));
    w(prev, 0) = u32(w(n, 0));
    u8* next = p8(w(n, 0));
    w(n, 0) = 0u;
    w(next, 4) = addr_of(prev);
    w(n, 4) = 0u;
}
}

u32 script_group_list2(s32 i);   // 0xf3fd4

void entity_release2(u32 e);                      // 0x14c04
void entity_pool_free2(u32 i, void* p);
void script_instance_callback2(engine::Instance* in, u32 event, u32 arg);   // 0x205dc

// @gow2 00019a08
void script_groups_destroy2(u32 head, u32 level) {
    for (u32 n = w(p8(head), 0); n != head;) {
        u8* g = p8(n);
        n = w(g, 0);
        if (level != 0) {
            if (const u32 o = w(g, 8); o != 0 && w(p8(o), 0x88) != level) continue;
        }
        const u32 sub = addr_of(g) + 0x14;
        for (u32 m = w(p8(sub), 0); m != sub;) {
            u8* e = p8(m);
            m = w(e, 0);
            if (const u32 in = w(e, 0x18)) {
                const bool keep = w(e, 0x24) != 0 || (w(e, 0x28) & 0x20);
                engine::instance_set_callback(ptr<engine::Instance>(in), keep ? script_instance_callback2 : nullptr, 0);
            }
            entity_release2(addr_of(e));
            entity_pool_free2(2, e);
        }
        w(p8(sub), 4) = sub;
        w(p8(sub), 0) = sub;
        if (const u32 o = w(g, 8)) engine::instance_level_set_callback(ptr<engine::InstanceLevel>(o), 0, 0);
        node_unlink(g);
        entity_pool_free2(1, g);
    }
}

u32 object_level2(u32 obj) {
    u8* levels = p8(w(g_00821fc8, 4));
    return w(engine::vcall<u8*>(levels, 20, obj), 0x88);
}

// @gow2 0001c2b0
void script_handler_forget2(u8* o) {
    engine::vcall<void>(o, 4, 0u, 6u);
    for (u32 n = w(g_0057524c, 0); n != addr_of(g_0057524c); n = w(p8(n), 0)) {
        if (w(p8(n), 8) != addr_of(o)) continue;
        node_unlink(p8(n));
        mem::pool_free(ptr<mem::Pool>(u32(g_00575248)), p8(n));
        break;
    }
    for (u32 n = w(g_005706cc, 0); n != addr_of(g_005706cc);) {
        u8* t = p8(n);
        n = w(t, 0);
        if (w(t, 8) != addr_of(o)) continue;
        if (const u32 e = w(t, 0xc)) w(p8(e), 0x2c) = u32(w(p8(e), 0x2c)) - 1;
        node_unlink(t);
        mem::pool_free(ptr<mem::Pool>(u32(g_00575238)), t);
    }
}

// @gow2 000f60b4
void level_records_release2(u32 level) {
    for (s32 i = 0; i < 2; ++i) {
        u8* rec = record(i);
        if (w(rec, 0x78) != level) continue;
        level_handlers_save2(rec);
        record_take_live_state2(rec);
        record_write2(rec, entry(s16(at<be<s16>>(rec, 0x70))) + 8, 1);
        for (s32 k = 0; k < s32(u16(at<be<u16>>(rec, 0x72))); ++k) {
            be<u32>& h = w(p8(w(rec, 0x74)), u32(k) * 4);
            u8* o = p8(h);
            if (!o) continue;
            script_handler_forget2(o);
            engine::vcall<void>(o, 2);
            w(p8(w(rec, 0x74)), u32(k) * 4) = 0u;
        }
        const u32 handlers = w(rec, 0x74);
        w(rec, 0) = 0u;
        w(rec, 8) = 0u;
        at<be<u16>>(rec, 0x70) = 0xffff;
        w(rec, 4) = 0u;
        w(rec, 0x10) = 0u;
        w(rec, 0x18) = 0u;
        at<be<u16>>(rec, 0x72) = 0;
        w(rec, 0xc) = 0u;
        w(rec, 0x14) = 0u;
        w(rec, 0x1c) = 0u;
        if (handlers) mem::free_checked(p8(handlers));
        w(rec, 0x78) = 0u;
        w(rec, 0x74) = 0u;
    }
}

// @gow2 00021b60
void script_entity_forget_level2(u8* e, u32 level) {
    if (const u32 x = w(e, 0x24)) {
        u8* rec = record(s16(at<be<s16>>(p8(x), 0x4e)));
        if (w(rec, 0x78) == level) {
            w(e, 0x24) = 0u;
            w(e, 0x28) = u32(w(e, 0x28)) | 0x20;
        }
    }
    for (u32 i = 0; i < 12; ++i) {
        const u32 in = w(e, 0x30 + i * 4);
        if (!in || object_level2(in) != level) continue;
        w(e, 0x30 + i * 4) = 0u;
        at<be<u16>>(e, 0x60 + i * 2) = 0xffff;
    }
}

// @gow2 00021ca0
void script_groups_forget_level2(u32 level) {
    for (s32 i = 0;; ++i) {
        const u32 list = script_group_list2(i);
        if (!list) return;
        for (u32 g = w(p8(list), 0); g != list; g = w(p8(g), 0)) {
            const u32 ents = g + 0x14;
            for (u32 n = w(p8(ents), 0); n != ents; n = w(p8(n), 0)) script_entity_forget_level2(p8(n), level);
        }
    }
}

}
