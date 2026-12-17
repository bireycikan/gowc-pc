#include "gow2/engine/class3_level2.h"

#include <initializer_list>

#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"
#include "sdk/cxxrt.h"

extern "C" {
#define C3P(a) void fn_##a();

 C3P(0040f0c0) C3P(004113b0) C3P(0041143c)

#undef C3P
}

namespace gowc::game { void slot_nop_c6(void*); }   // 0x228960

namespace gowc::engine {

void class3_pose_channel_update2(u8* ch);   // 0x218990
void class3_channel_update2(u8* ch);        // 0x211274
void class3_follow_channel_update2(u8* ch);   // 0x2291cc
void class3_node_channel_changed2(u8* ch);  // 0x257798
PoolRing* world_pools2(u8* l, u32 cls);
mem::Pool* world_pool_create2(u8* l, u32 cls, u32 size, u32 count, u16 grow, u32 align);

// @gow2 00227f2c
void class3_ensure_pools2(Class3Level2* l) {
    u8* w = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(l) + 0x44);
    const u32 outer = u32(*reinterpret_cast<be<u32>*>(w + 0x1c0));
    PoolRing* ring = outer ? world_pools2(ptr<u8>(outer), 3) : ptr<PoolRing>(u32(*reinterpret_cast<be<u32>*>(w + 0xb8)));
    auto at = [&](u32 off) -> bep<mem::Pool>& { return *reinterpret_cast<bep<mem::Pool>*>(reinterpret_cast<u8*>(l) + off); };
    for (u32 i = 0; i < 17; ++i) {
        at(0xd0 + i * 4) = nullptr;
        at(0x48 + i * 4) = nullptr;
        at(0x8c + i * 4) = nullptr;
    }
    if (ring) {
        PoolRing* n = ring;
        auto take = [&]() -> mem::Pool* {
            n = n->next.get();
            return n->pool.get();
        };
        l->objects = take();
        at(0x48) = take();
        at(0x8c) = take();
        at(0xd0) = take();
        at(0x110) = nullptr;
        at(0x88) = nullptr;
        at(0xcc) = nullptr;
        mem::Pool* a = take();
        at(0x60) = a;
        mem::Pool* b = take();
        at(0xa4) = b;
        mem::Pool* c = take();
        at(0xe8) = c;
        for (u32 off : {0x5cu, 0x54u, 0x68u, 0x70u, 0x74u}) {
            at(off) = a;
            at(off + 0x44) = b;
            at(off + 0x88) = c;
        }
        at(0x78) = take();
        at(0xbc) = take();
        at(0x100) = take();
        at(0xf4) = c;
        at(0x6c) = a;
        at(0xb0) = b;
        at(0xc0) = b;
        at(0x7c) = b;
        at(0x104) = c;
        mem::heap_push(*reinterpret_cast<bep<mem::Heap>*>(w + 0x9c));
        l->sized = static_cast<bep<mem::Pool>*>(mem::alloc(u32(l->n_sized) * 4));
        for (u32 i = 0; i < u32(l->n_sized); ++i) l->sized.get()[i] = take();
    } else {
        auto make = [&](u32 size, u32 count, u16 grow, u32 align) {
            return world_pool_create2(w, 3, size, count, grow, align);
        };
        l->objects = make(0x3c, 0x10, 0x10, 8);
        at(0x48) = make(0x234, 0, 8, 8);
        at(0x8c) = make(0x1f8, 0, 8, 8);
        at(0xd0) = make(0x34, 0, 8, 4);
        at(0x110) = nullptr;
        at(0x88) = nullptr;
        at(0xcc) = nullptr;
        at(0x60) = make(0x6c, 0, 8, 4);
        at(0xa4) = make(0x70, 0, 8, 4);
        mem::Pool* c = make(0x38, 0, 8, 4);
        mem::Pool* a = at(0x60).get();
        mem::Pool* b = at(0xa4).get();
        at(0xe8) = c;
        for (u32 off : {0x74u, 0x5cu, 0x54u, 0x68u, 0x70u}) {
            at(off) = a;
            at(off + 0x44) = b;
            at(off + 0x88) = c;
        }
        at(0x78) = make(0x122c, 0, 8, 4);
        at(0xbc) = make(0x7c, 0, 8, 4);
        mem::Pool* d = make(0x44, 0, 8, 4);
        b = at(0xa4).get();
        c = at(0xe8).get();
        a = at(0x60).get();
        at(0xf4) = c;
        at(0x6c) = a;
        at(0xb0) = b;
        at(0xc0) = b;
        at(0x7c) = b;
        at(0x104) = c;
        at(0x100) = d;
        mem::heap_push(*reinterpret_cast<bep<mem::Heap>*>(w + 0x9c));
        const u32 count = u32(l->n_sized);
        u32 size = u32(l->stride);
        l->sized = static_cast<bep<mem::Pool>*>(mem::alloc(count * 4));
        for (u32 i = 0; i < count; ++i) {
            l->sized.get()[i] = make(size, 0, u16(u32(l->grow)), u32(l->align));
            size += u32(l->stride);
        }
    }
    mem::heap_pop();
}

namespace {
Class3Level2* class3_level_of2(void* obj) {
    ObjClass* s = class_by_type(3);
    return static_cast<Class3Level2*>(static_cast<PooledServer*>(s->vt->slot_50(s, static_cast<ObjHdr*>(obj))));
}
}

// @gow2 0020e258
u32* class3_sized_info2(void* obj) {
    Class3Level2* l = class3_level_of2(obj);
    if (!l->sized) class3_ensure_pools2(l);
    return reinterpret_cast<u32*>(reinterpret_cast<u8*>(l) + 0x118);
}

// @gow2 0020e2d0
u8* class3_alloc_type2(void* obj, s32 type) {
    Class3Level2* l = class3_level_of2(obj);
    if (!l->sized) class3_ensure_pools2(l);
    auto* pools = reinterpret_cast<bep<mem::Pool>*>(reinterpret_cast<u8*>(l) + 0x48);
    return static_cast<u8*>(mem::pool_alloc(pools[type].get()));
}

using C3ChFn2 = void (*)();
#define C3K2(f) reinterpret_cast<C3ChFn2>(f)
u32 c3ch_kind_0(void*);
u32 c3ch_kind_3(void*);
u32 c3ch_kind_5(void*);
u32 c3ch_kind_6(void*);
u32 c3ch_kind_8(void*);
u32 c3ch_kind_9(void*);
u32 c3ch_kind_10(void*);
u32 c3ch_kind_11(void*);
u32 c3ch_kind_12(void*);
u32 c3ch_kind_13(void*);
u32 c3ch_ret0(void*);
u32 c3ch_ret1(void*);
void c3ch_nop(void*);
void class3_channel_init(u8* ch, u8* def, u8* anim, u32 off, u8 a, u8 b);   // 0x211d18
void* class3_track_make_9e02(void* ch, u32 flags);   // 0x4059b4
void* class3_track_make_dc02(void* ch, u32 flags);   // 0x405a7c
void* class3_track_make_8f82(void* ch, u32 flags);   // 0x405b44
void* class3_track_make_bb02(void* ch, u32 flags);   // 0x405c0c
void* class3_track_make_8102(void* ch, u32 flags);   // 0x405cd4
void* class3_track_make_cd82(void* ch, u32 flags);   // 0x405d9c
void* class3_track_make_ac82(void* ch, u32 flags);   // 0x405e64
void class3_channel_reset2(u8* ch, u32 keep_busy, u32);   // 0x211144
void class3_pose_channel_bind2(u8* ch, Model* m);         // 0x2184a0
void* class3_pose_track_make2(void* ch, u32 flags);   // 0x40f254
void* morph_track_make2(void* ch, u32 flags);   // 0x41143c
void morph_channel_update2(u8* ch);   // 0x228d0c
u8* class3_channel_play2(u8* ch, u8* set, u8* data, s32 a, s32 b, u32 c, f32 blend);   // 0x211e04
void class3_channel_reset_kind0_2(u8* ch, u32 a, u32 b);  // 0x217fdc
void class3_channel_apply(u8* ch);          // 0x2113c0
void class3_pose_channel_changed(u8* ch);   // 0x2182a0
void class3_pose_channel_apply(u8* ch);     // 0x21934c
void morph_channel_tell_done2(u8* ch, f32 a, f32 b);   // 0x4113b0
void morph_channel_apply(u8* ch);   // 0x229358
void class3_pose_channel_hold2(u8* ch, u32 on);   // 0x40f0c0

// @gow2 00210520
u8* class3_channel_play_index2(u8* ch, u32 index, s32 a, s32 b) {
    u8* bank = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(ch + 0xc)));
    u8* set = nullptr;
    u8* clip = nullptr;
    u32 sets = *reinterpret_cast<be<u16>*>(bank + 0x12);
    if (sets) {
        const be<u32>* next = reinterpret_cast<const be<u32>*>(bank + 0x1c);
        u8* s = bank + u32(*reinterpret_cast<be<u32>*>(bank + 0x18));
        bool found = true;
        while (index >= u32(*reinterpret_cast<be<u32>*>(s + 0xc))) {
            index -= u32(*reinterpret_cast<be<u32>*>(s + 0xc));
            if (--sets == 0) {
                found = false;
                break;
            }
            s = bank + u32(*next++);
        }
        if (found) {
            const u32 flags = *reinterpret_cast<be<u32>*>(s + 8);
            if (!(flags & 0x20000)) {
                clip = s + u32(*reinterpret_cast<be<u32>*>(s + 0x34 + index * 4));
                if (flags & 0x20) set = s;
            }
        }
    }
    using Play = u8* (*)(u8* ch, u8* set, u8* data, s32 a, s32 b, u32 c, f32 blend);
    const auto* vt = reinterpret_cast<bep<void (* const)()>*>(ch)->get();
    return reinterpret_cast<Play>(vt[11])(ch, set, clip, a, b, 0, -1.0f);
}

void class3_channel_destruct2(u8* ch);
void class3_pose_channel_destruct2(u8* ch);
void class3_channel12_destruct2(u8* ch);
void class3_sized_destruct_514878_2(u8* ch);
void class3_sized_destruct_514a48_2(u8* ch);
void class3_sized_destruct_514960_2(u8* ch);
void class3_sized_destruct_514b30_2(u8* ch);
void class3_sized_destruct_514c18_2(u8* ch);
void class3_sized_destruct_514d40_2(u8* ch);
void class3_sized_destruct_514d80_2(u8* ch);

extern const C3ChFn2 class3_channel_base_vt[];
const C3ChFn2 class3_channel_base_vt[] = {C3K2(class3_channel_destruct2), C3K2(class3_channel_destruct2), C3K2(c3ch_nop), C3K2(class3_channel_apply), sdk::pure_virtual_called, C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), sdk::pure_virtual_called, C3K2(c3ch_ret0), C3K2(c3ch_ret1), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
namespace {
const C3ChFn2 g_c3ch_514e88_2[] = {C3K2(class3_pose_channel_destruct2), C3K2(class3_pose_channel_destruct2), C3K2(class3_pose_channel_changed), C3K2(class3_pose_channel_apply), C3K2(class3_pose_track_make2), C3K2(class3_pose_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_0), C3K2(c3ch_ret1), C3K2(c3ch_ret1), C3K2(class3_channel_reset_kind0_2), C3K2(class3_channel_play2), C3K2(class3_pose_channel_hold2), C3K2(class3_pose_channel_bind2)};
const C3ChFn2 g_c3ch_514878_2[] = {C3K2(class3_sized_destruct_514878_2), C3K2(class3_sized_destruct_514878_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8102), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_5147d0_2[] = {C3K2(class3_sized_destruct_514878_2), C3K2(class3_sized_destruct_514878_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8102), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_3), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514a48_2[] = {C3K2(class3_sized_destruct_514a48_2), C3K2(class3_sized_destruct_514a48_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_9e02), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_5149a0_2[] = {C3K2(class3_sized_destruct_514a48_2), C3K2(class3_sized_destruct_514a48_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_9e02), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514960_2[] = {C3K2(class3_sized_destruct_514960_2), C3K2(class3_sized_destruct_514960_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8f82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_5148b8_2[] = {C3K2(class3_sized_destruct_514960_2), C3K2(class3_sized_destruct_514960_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8f82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_5), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514b30_2[] = {C3K2(class3_sized_destruct_514b30_2), C3K2(class3_sized_destruct_514b30_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_ac82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514a88_2[] = {C3K2(class3_sized_destruct_514b30_2), C3K2(class3_sized_destruct_514b30_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_ac82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_8), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514c18_2[] = {C3K2(class3_sized_destruct_514c18_2), C3K2(class3_sized_destruct_514c18_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_bb02), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514b70_2[] = {C3K2(class3_sized_destruct_514c18_2), C3K2(class3_sized_destruct_514c18_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_bb02), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_9), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514c58_2[] = {C3K2(class3_sized_destruct_514878_2), C3K2(class3_sized_destruct_514878_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8102), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_10), C3K2(c3ch_ret0), C3K2(c3ch_ret1), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514d40_2[] = {C3K2(class3_sized_destruct_514d40_2), C3K2(class3_sized_destruct_514d40_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_cd82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514c98_2[] = {C3K2(class3_sized_destruct_514d40_2), C3K2(class3_sized_destruct_514d40_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_cd82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_11), C3K2(c3ch_ret0), C3K2(c3ch_ret1), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_514d80_2[] = {C3K2(class3_sized_destruct_514d80_2), C3K2(class3_sized_destruct_514d80_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_dc02), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_515140_2[] = {C3K2(class3_channel12_destruct2), C3K2(class3_channel12_destruct2), C3K2(morph_channel_apply), C3K2(game::slot_nop_c6), C3K2(morph_track_make2), C3K2(morph_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_12), C3K2(c3ch_ret1), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop), C3K2(morph_channel_tell_done2)};
const C3ChFn2 g_c3ch_515100_2[] = {C3K2(class3_sized_destruct_514878_2), C3K2(class3_sized_destruct_514878_2), C3K2(c3ch_nop), C3K2(class3_channel_apply), C3K2(class3_track_make_8102), C3K2(class3_follow_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_13), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};
const C3ChFn2 g_c3ch_515e68_2[] = {C3K2(class3_sized_destruct_514960_2), C3K2(class3_sized_destruct_514960_2), C3K2(class3_node_channel_changed2), C3K2(class3_channel_apply), C3K2(class3_track_make_8f82), C3K2(class3_channel_update2), C3K2(class3_channel_play_index2), C3K2(c3ch_kind_6), C3K2(c3ch_ret0), C3K2(c3ch_ret0), C3K2(class3_channel_reset2), C3K2(class3_channel_play2), C3K2(c3ch_nop)};

void set_vt2(u8* ch, const C3ChFn2* vt) { *reinterpret_cast<bep<const C3ChFn2>*>(ch) = vt; }
be<u32>* words(u8* ch) { return reinterpret_cast<be<u32>*>(ch); }

mem::Pool* class3_info_pool2(const u32* info, u32 bytes) {
    const auto* w = reinterpret_cast<const be<u32>*>(info);
    return ptr<mem::Pool>(u32(*ptr<be<u32>>(u32(w[5]) + (bytes / u32(w[0])) * 4)));
}

void class3_sized_channel_destruct2(u8* ch, const C3ChFn2* vt) {
    set_vt2(ch, vt);
    class3_channel_reset2(ch, 0, 1);
    const u32* info = class3_sized_info2(ptr<u8>(u32(words(ch)[5])));
    mem::pool_free(class3_info_pool2(info, u32(words(ch)[9]) * 8), ptr<u8>(u32(words(ch)[0x18])));
    class3_channel_destruct2(ch);
}

}

// @gow2 0021125c @gow2 00211dd4 @gow2 00211dec
void class3_channel_destruct2(u8* ch) {
    *reinterpret_cast<bep<const C3ChFn2>*>(ch) = class3_channel_base_vt;
    class3_channel_reset2(ch, 0, 0);
}

void class3_channel_free_track2(u8* ch, u8* track);   // 0x210798

// @gow2 00218414 @gow2 00218388 @gow2 00218080
void class3_pose_channel_destruct2(u8* ch) {
    *reinterpret_cast<bep<const C3ChFn2>*>(ch) = g_c3ch_514e88_2;
    if (u32(words(ch)[0x1e]) != 0) {
        u8* track = ptr<u8>(u32(words(ch)[0x1d]));
        vcall<void>(track, 0);
        class3_channel_free_track2(ch, ptr<u8>(u32(words(ch)[0x1d])));
    }
    class3_channel_destruct2(ch);
}

// @gow2 0040cc70 @gow2 0040cbd4 @gow2 0040cb34 @gow2 00407678 @gow2 0040ea14 @gow2 0040e7f8 @gow2 00411fe8 @gow2 00411a20
void class3_sized_destruct_514878_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514878_2); }
// @gow2 0040da58 @gow2 0040d9bc @gow2 0040daf4 @gow2 0040e6b8
void class3_sized_destruct_514a48_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514a48_2); }
// @gow2 0040d880 @gow2 0040d7e4 @gow2 0040d91c @gow2 0040e758 @gow2 00421550 @gow2 004214ac
void class3_sized_destruct_514960_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514960_2); }
// @gow2 0040dc30 @gow2 0040db94 @gow2 0040dccc @gow2 0040e3fc
void class3_sized_destruct_514b30_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514b30_2); }
// @gow2 0040d6a8 @gow2 0040d60c @gow2 0040d744 @gow2 0040e49c
void class3_sized_destruct_514c18_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514c18_2); }
// @gow2 0040d4d0 @gow2 0040d434 @gow2 0040d56c @gow2 0040e35c
void class3_sized_destruct_514d40_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514d40_2); }
// @gow2 0040d398 @gow2 0040d2fc
void class3_sized_destruct_514d80_2(u8* ch) { class3_sized_channel_destruct2(ch, g_c3ch_514d80_2); }

// @gow2 00411e2c @gow2 00411ac0
void class3_channel12_destruct2(u8* ch) {
    auto* w = words(ch);
    set_vt2(ch, g_c3ch_515140_2);
    class3_channel_reset2(ch, 0, 1);
    const u32* info = ptr<u32>(u32(w[0x4a]));
    const u32 sizes = w[0x19];
    u32 n = w[9];
    for (u32 i = 0; i < n; n = w[9]) {
        const u32 size = *ptr<be<u32>>(sizes + i * 4);
        const u32 block = *ptr<be<u32>>(u32(w[0x1c]) + i * 4);
        ++i;
        mem::pool_free(class3_info_pool2(info, size * 4), ptr<u8>(block));
    }
    mem::pool_free(class3_info_pool2(info, n * 16 - n * 4), ptr<u8>(u32(w[0x1b])));
    mem::pool_free(class3_info_pool2(info, u32(w[0x1f]) * 2), ptr<u8>(u32(w[0x1e])));
    class3_sized_destruct_514d80_2(ch);
}

namespace {

void class3_link_channel2(u8* anim, u8* ch) {
    auto* head = reinterpret_cast<ObjLink*>(anim + 0x20);
    auto* link = reinterpret_cast<ObjLink*>(ch + 4);
    ObjLink* tail = *reinterpret_cast<bep<ObjLink>*>(anim + 0x24);
    *reinterpret_cast<bep<ObjLink>*>(anim + 0x24) = link;
    link->next = head;
    link->prev = tail;
    tail->next = link;
}

}

mem::Pool* class3_sized_pool2(u8* anim, u32 bytes) {
    const u32* info = class3_sized_info2(anim);
    const u32 stride = *reinterpret_cast<const be<u32>*>(info);
    auto* sized = ptr<bep<mem::Pool>>(u32(*reinterpret_cast<const be<u32>*>(info + 5)));
    return sized[bytes / stride].get();
}

namespace {

void class3_channel_sized2(u8* ch, const C3ChFn2* first, const C3ChFn2* vt) {
    be<u32>* w = words(ch);
    set_vt2(ch, first);
    w[0xb] = 6;
    w[0x1a] = 0;
    auto* buf = static_cast<u8*>(mem::pool_alloc(class3_sized_pool2(*reinterpret_cast<bep<u8>*>(ch + 0x14), u32(w[9]) * 8)));
    set_vt2(ch, vt);
    w[0x19] = addr_of(buf) + u32(w[9]) * 4;
    w[0x18] = addr_of(buf);
}
}

// @gow2 0020f968
void class3_bind_channels2(u8* anim) {
    u8* def = *reinterpret_cast<bep<u8>*>(anim + 0x1c);
    if (u16(*reinterpret_cast<be<u16>*>(def + 0x10)) == 0) return;
    u32 off = 0;
    for (u32 i = 0; i < u16(*reinterpret_cast<be<u16>*>(def + 0x10)); ++i) {
        const u8* desc = def + 0x18 + (i * 2 + u16(*reinterpret_cast<be<u16>*>(def + 0x12))) * 4;
        const u16 type = *reinterpret_cast<const be<u16>*>(desc);
        u8* ch = nullptr;
        auto make = [&](s32 size_class) {
            const u8 a = desc[3];
            const u8 b = desc[2];
            ch = class3_alloc_type2(anim, size_class);
            class3_channel_init(ch, def, anim, off, a, b);
        };
        switch (type) {
        case 0:
            make(0);
            set_vt2(ch, g_c3ch_514e88_2);
            words(ch)[0x1f] = 0;
            words(ch)[0x18] = 0;
            words(ch)[0xb] = 0;
            words(ch)[0x1e] = 0;
            break;
        case 3:
            make(3);
            class3_channel_sized2(ch, g_c3ch_514878_2, g_c3ch_5147d0_2);
            words(ch)[0xb] = 3;
            break;
        case 4:
            make(6);
            class3_channel_sized2(ch, g_c3ch_514a48_2, g_c3ch_5149a0_2);
            break;
        case 5:
            make(6);
            class3_channel_sized2(ch, g_c3ch_514960_2, g_c3ch_5148b8_2);
            break;
        case 8:
            make(8);
            class3_channel_sized2(ch, g_c3ch_514b30_2, g_c3ch_514a88_2);
            words(ch)[0xb] = 8;
            break;
        case 9:
            make(6);
            class3_channel_sized2(ch, g_c3ch_514c18_2, g_c3ch_514b70_2);
            break;
        case 10:
            make(10);
            class3_channel_sized2(ch, g_c3ch_514878_2, g_c3ch_514c58_2);
            words(ch)[0xb] = 10;
            break;
        case 11:
            make(11);
            class3_channel_sized2(ch, g_c3ch_514d40_2, g_c3ch_514c98_2);
            words(ch)[0xb] = 11;
            break;
        case 12: {
            make(12);
            class3_channel_sized2(ch, g_c3ch_514d80_2, g_c3ch_515140_2);
            be<u32>* w = words(ch);
            w[0xb] = 12;
            w[0x1a] = 2;
            w[0x40] = 0;
            for (u32 z = 0; z < 0x20; ++z) w[0x20 + z] = 0;
            const u32 n = w[9];
            w[0x1b] = 0;
            w[0x1d] = 0;
            w[0x1f] = (n << 6) - (n << 1);
            w[0x1c] = 0;
            w[0x1e] = addr_of(mem::pool_alloc(class3_sized_pool2(*reinterpret_cast<bep<u8>*>(ch + 0x14), u32(w[0x1f]) * 2)));
            w[0x49] = 0;
            w[0x43] = 0;
            w[0x45] = 0;
            w[0x44] = 0;
            w[0x47] = 0;
            w[0x46] = 0;
            break;
        }
        case 13:
            make(13);
            class3_channel_sized2(ch, g_c3ch_514878_2, g_c3ch_5147d0_2);
            words(ch)[0xb] = 3;
            set_vt2(ch, g_c3ch_515100_2);
            words(ch)[0xb] = 13;
            words(ch)[0x1b] = 0;
            break;
        case 15:
            make(6);
            class3_channel_sized2(ch, g_c3ch_514960_2, g_c3ch_515e68_2);
            break;
        default:
            continue;
        }
        class3_link_channel2(anim, ch);
        def = *reinterpret_cast<bep<u8>*>(anim + 0x1c);
        off += def[0x18 + (i * 2 + u16(*reinterpret_cast<be<u16>*>(def + 0x12))) * 4 + 3];
    }
}

// @gow2 00210330 @gow2 002103dc
void class3_obj_init2(u8* o, const ObjDef* def, u16 slot) {
    *reinterpret_cast<be<u32>*>(o) = (u32(*reinterpret_cast<const be<u32>*>(def)) & 0x0fffffff) | 0x40000000;
    *reinterpret_cast<be<u16>*>(o + 4) = 0x20;
    *reinterpret_cast<be<u32>*>(o + 0xc) = 0;
    *reinterpret_cast<be<u32>*>(o + 8) = 0;
    *reinterpret_cast<be<u32>*>(o + 0x10) = 0xdeadbeef;
    *reinterpret_cast<be<u32>*>(o + 0x18) = 0;
    *reinterpret_cast<bep<const ObjDef>*>(o + 0x1c) = def;
    auto* head = reinterpret_cast<be<u32>*>(o + 0x20);
    head[1] = addr_of(head);
    head[0] = addr_of(head);
    *reinterpret_cast<be<u16>*>(o + 6) = slot;
    class3_bind_channels2(o);
    *reinterpret_cast<be<f32>*>(o + 0x2c) = 1.0f;
    *reinterpret_cast<be<u16>*>(o + 0x28) = 4;
    *reinterpret_cast<be<u16>*>(o + 0x2a) = 0;
    *reinterpret_cast<be<u32>*>(o + 0x30) = 0;
}

// @gow2 00410f4c
ObjHdr* class3_obj_alloc2(ObjClass* c, const ObjDef* def) {
    auto* l = static_cast<Class3Level2*>(static_cast<PooledServer*>(c));
    if (!l->sized) class3_ensure_pools2(l);
    auto* o = static_cast<u8*>(mem::pool_alloc(l->objects.get()));
    class3_obj_init2(o, def, u16(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x20))));
    return reinterpret_cast<ObjHdr*>(o);
}

}
