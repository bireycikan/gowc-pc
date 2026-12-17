#include "gowc/types.h"
#include <bit>
#include <cmath>
#include <initializer_list>
#include "gow1/engine/object.h"
#include "gow1/render/video.h"
namespace gowc::game { extern void (*const k_ai_actor_vt_c19[])(); extern void (*const k_ai_actor38_vt_c19[])(); }   // 0x511bf8

extern "C" {
extern gowc::be<gowc::f32> g_0057518c;
extern gowc::u8 g_005775b8[0x3b4];
}

namespace gowc::game {
u8 hero_item_byte2(u32 item);   // 0x89a50

namespace {
f32 fl(const void* p, u32 off) { return *reinterpret_cast<const be<f32>*>(static_cast<const u8*>(p) + off); }
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
}

// @gow2 000108a8 @gow2 0002e05c @gow2 0002e060 @gow2 0002f7a8 @gow2 000450a4 @gow2 0005afac @gow2 000722c0
// @gow2 00079000 @gow2 000816a8 @gow2 000c9d14 @gow2 000c9d18 @gow2 000c9d1c @gow2 000c9d28 @gow2 000cb5b0
void slot_nop_b173(void*) {}

// @gow2 0002f7a0 @gow2 000b45b8
u32 slot_ret0_b173(void*) { return 0; }

// @gow2 000f413c
u32 saved_data_offset_c_b173(void*) { return 0xc; }

// @gow2 000f414c
u32 saved_data_offset_14_b173(void*) { return 0x14; }

// @gow2 000f76dc @gow2 000f8d1c
u32 behaviour_enter_c_b173(u8* b, void*, void*) { return addr_of(b) + 0xc; }

// @gow2 000fae14
u32 hfsm_def_data_b173(const u8* h) { return word(ptr<u8>(word(h, 0x20)), 4); }

// @gow2 000152d8
s32 level_script_obj_f0_2(const u8* o) { return s32(word(o, 0xf0)); }
// @gow2 000152e4
s32 level_script_obj_f4_2(const u8* o) { return s32(word(o, 0xf4)); }

// @gow2 00017974
f32 script_time_get2() { return f32(g_0057518c); }

// @gow2 00088538
f32 float_50_b173(const u8* p) { return fl(p, 0x50); }
// @gow2 00088554
f32 float_48_b173(const u8* p) { return fl(p, 0x48); }
// @gow2 00088540
f32 float_28_14_b173(const u8* p) { return fl(ptr<u8>(word(p, 0x28)), 0x14); }

// @gow2 00089b28
u8 hero_item_byte_93_2() { return hero_item_byte2(g_005775b8[0x93]); }

}

extern "C" {
extern gowc::u8 g_00575260[8];
}

namespace gowc::game {
void script_groups_destroy2(u32 head, u32 level);   // 0x19a08
void pool_fe0e0_b173(void* rec);                    // 0xfe0e0

namespace {
u8 flag_byte_24(const u8* o) { return ptr<u8>(*reinterpret_cast<const be<u32>*>(o + 0x24))[0]; }
}

// @gow2 0008858c
u32 flags24_bit1_b173(const u8* o) { return flag_byte_24(o) & 1u; }
// @gow2 00088844
s32 flags24_bit2_b173(const u8* o) { return s32(flag_byte_24(o) & 2u); }
// @gow2 00088858
s32 flags24_bit4_b173(const u8* o) { return s32(flag_byte_24(o) & 4u); }

// @gow2 00072734
void actor_state_set2_b173(u8* a) {
    auto* s = reinterpret_cast<be<u32>*>(a + 0x168);
    *s = (u32(*s) & 0xffff0000u) | 2u;
}

// @gow2 00089e64
void hero_state_40_clear2() { *reinterpret_cast<be<u64>*>(g_005775b8 + 0x40) = 0ull; }

// @gow2 00089e50
void stamp_value_b173(u8* o, u32 v) {
    const u32 now = ::gowc::render::g_video.frame;
    *reinterpret_cast<be<u32>*>(o + 0x50) = v;
    *reinterpret_cast<be<u32>*>(o + 0x4c) = now;
}

// @gow2 000cb59c
void slot64_claim_b173(u32 v, u8* o) {
    auto* s = reinterpret_cast<be<s32>*>(o + 0x64);
    if (s32(*s) == -3) *s = s32(v);
}

// @gow2 00019bc4
void script_groups_destroy_main2(u32 level) { script_groups_destroy2(addr_of(g_00575260), level); }

// @gow2 000fe18c
void spart_array_drop2(const u8* o) {
    if (const u32 r = *reinterpret_cast<const be<u32>*>(o + 0x78)) pool_fe0e0_b173(ptr<void>(r));
}

}

extern "C" {
extern gowc::u8 g_00577c30[0x278];
extern gowc::u8 g_00576834[0x10];
}

namespace gowc::game {
void game_mode_set2(u32 front_end);   // 0xb8210
void game_play_mode2();               // 0xb6680
void visited_levels_reset2();         // 0xf4410
void handler_list_reset2();           // 0x19ff8
void script_requests_clear2();        // 0x17c44

namespace {
u32 self_rel(u32 at) {
    const u32 v = *ptr<be<u32>>(at);
    return v ? v + at : 0u;
}
}

// @gow2 000b94b0
void game_front_end_enter2() {
    game_mode_set2(1);
    game_play_mode2();
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x1b8) = 10u;
    *reinterpret_cast<be<u32>*>(g_00577c30 + 0x264) = 1u;
}

// @gow2 000888fc
void record_24_set2(u8* o, u32 p) {
    if (p) {
        *reinterpret_cast<be<u32>*>(o + 0x24) = p;
        return;
    }
    const u32 base = word(ptr<u8>(word(o, 0x20)), 0x5e0) + 0x10;
    *reinterpret_cast<be<u32>*>(o + 0x24) = self_rel(base);
}

// @gow2 000815a0
f32 record_14_scaled2(const u8* o) {
    const u32 r = self_rel(word(o, 0x5e0) + 0x14);
    return fl(ptr<u8>(r), 0x18) * 16.0f;
}

// @gow2 0001a04c
void script_start_reset2(u32 v) {
    *reinterpret_cast<be<u32>*>(g_00576834) = v;
    visited_levels_reset2();
    handler_list_reset2();
    script_requests_clear2();
}

}

extern "C" {
extern gowc::u8 g_005761f8[0x638];
}

namespace gowc::game {
void script_groups_destroy_main2(u32 level);   // 0x19bc4
void game_flow_continue2();                     // 0xb87f0
void actor_bind_instance2(u8* a, engine::Instance* in);   // 0x64840
s32 area_index2(s32 slot, s32 i);               // 0x3df88

// @gow2 0003f2c0
void game_script_groups_destroy2() {
    script_groups_destroy_main2(word(ptr<u8>(word(g_005761f8, 0x44c)), 0x14));
}

// @gow2 0003df9c
u32 game_area_word2(s32 slot, s32 i) { return word(g_005761f8, u32(area_index2(slot, i) * 4)); }

// @gow2 0003e1c0
void game_flow_continue_b173() { game_flow_continue2(); }

// @gow2 00053c68
s32 record_mode_1_or_2_b173(const u8* o) { return u32(ptr<u8>(word(o, 0x18))[0x16]) - 1u <= 1u ? 1 : 0; }

// @gow2 00064968
void actor_take_instance2(u8* a, const u8* src) {
    *reinterpret_cast<be<u32>*>(a + 4) = word(src, 0x18);
    *ptr<be<u16>>(word(src, 0x18) + 0xf0) = 2;
    actor_bind_instance2(a, ptr<engine::Instance>(word(a, 4)));
}

// @gow2 00088510
void value_38_ease2(u8* o, f32 rate, f32 k) {
    auto* v = reinterpret_cast<be<f32>*>(o + 0x38);
    const f32 cur = *v;
    const f32 d = cur * rate;
    f32 m = fl(o, 0x3c);
    if (d < m) m = d;
    *v = cur - m * k;
}

}

namespace gowc::game {
namespace {
be<s32>& flow_slot(s32 a, s32 b) {
    return *reinterpret_cast<be<s32>*>(g_00577c30 + 0xb4 + s32((a * 6 + b) * 4));
}
}

// @gow2 000b42d0
void flow_table_set2(s32 a, s32 b, s32 v) { flow_slot(a, b) = v; }
// @gow2 000b42f8
s32 flow_table_get2(s32 a, s32 b) { return flow_slot(a, b); }

// @gow2 0008855c
u8* record_24_point2(u8* out, const u8* o) {
    const u8* p = ptr<u8>(word(o, 0x24));
    const f32 x = fl(p, 4), y = fl(p, 8), z = fl(p, 0xc);
    auto* d = reinterpret_cast<be<f32>*>(out);
    d[2] = z;
    d[0] = x;
    d[1] = y;
    *reinterpret_cast<be<u32>*>(out + 0xc) = 0u;
    return out;
}

// @gow2 0008874c
u8* owner_vec_b8_2(u8* out, const u8* o) {
    const u8* r = ptr<u8>(word(o, 0x20));
    auto* d = reinterpret_cast<be<f32>*>(out);
    for (u32 i = 0; i < 4; i++) d[i] = fl(r, 0xb8 + 4 * i);
    return out;
}

}

namespace gowc::engine {
struct Mat4;
}

extern "C" {
extern gowc::u8 g_00543398[0xa4];
}

namespace gowc::game {
engine::Mat4* handler_place2(engine::Mat4* out, u8* o);   // 0x294b4
s32 script_entity_id_of2(u32 instance);                   // 0x211c0
u32 held_target2();                                       // 0x11f430
void held_target_set2(u32 t);                             // 0x11fb3c
f32 damage_scale2(f32 v);                                 // 0x63bd4

// @gow2 0002c0bc
u8* handler_pos2(u8* out, u8* o) {
    be<f32> m[16];
    handler_place2(reinterpret_cast<engine::Mat4*>(m), o);
    auto* d = reinterpret_cast<be<f32>*>(out);
    const f32 x = m[12], y = m[13], z = m[14], w = m[15];
    d[2] = z;
    d[3] = w;
    d[1] = y;
    d[0] = x;
    return out;
}

// @gow2 00021200
s32 script_entity_index2(u32 instance) {
    const s32 forced = *reinterpret_cast<const be<s32>*>(g_00543398 + 0x58);
    if (forced >= 0) return forced;
    return s32(u16(script_entity_id_of2(instance))) - 0x4d2;
}

// @gow2 00010644
s32 binding_store2(u8* b, u16 v, s32 alt, s32 force) {
    if (!b) return 0;
    if ((u32(*reinterpret_cast<const be<u16>*>(b + 2)) & 3u) == 0 || force != 0) {
        *reinterpret_cast<be<u16>*>(b + 4) = v;
        return 1;
    }
    if (alt == 0) return 0;
    *reinterpret_cast<be<u16>*>(b + 6) = v;
    return 1;
}

// @gow2 000818ac
void held_target_drop_if2(u32 o) {
    if (held_target2() == o) held_target_set2(0);
}

// @gow2 00081958
f32 def_damage_scaled2(const u8* o, s32) {
    const u32 at = word(o, 0x40) + 8;
    const u32 v = *ptr<be<u32>>(at);
    return damage_scale2(fl(ptr<u8>(v ? v + at : 0u), 8));
}

}

namespace gowc::engine {
void* find_named2(const char* name, u8* level);   // 0x23301c
}

namespace gowc::game {
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);  // 0xec2e0
u8* screen_obj2();                                         // 0x11f528

// @gow2 000817c4
s32 is_held_in_mode2_b173(const u8* o) {
    if (u16(*reinterpret_cast<const be<u16>*>(o + 0x5ee)) != 2) return 0;
    screen_obj2();
    return held_target2() == addr_of(o) ? 1 : 0;
}

// @gow2 000ec4a8
void hit_volumes_set_named2(u8* hv, const char* name, s32 now) {
    void* set = engine::find_named2(name, ptr<u8>(word(ptr<u8>(word(hv, 0x30)), 0xc)));
    hit_volumes_set2(-1.0f, hv, static_cast<u8*>(set), u32(now));
}

// @gow2 00061170
void blend_start2(u8* o, f32 t, f32 b, f32 c) {
    if (t < 0.0f) {
        const u8* d = ptr<u8>(word(o, 0x44));
        c = fl(d, 0x34);
        t = fl(d, 0x2c);
        b = fl(d, 0x30);
    }
    auto F = [&](u32 off) -> be<f32>& { return *reinterpret_cast<be<f32>*>(o + off); };
    if (t == 0.0f) {
        F(0x5c) = 1.0f;
        *reinterpret_cast<be<u32>*>(o + 0x48) = 2u;
        return;
    }
    F(0x58) = c;
    F(0x50) = t;
    *reinterpret_cast<be<u32>*>(o + 0x48) = 1u;
    F(0x5c) = 0.0f;
    F(0x54) = b;
    F(0x4c) = 0.0f;
}

}

namespace gowc::engine {
void* find_named_hash2(u32 hash, u8* level);   // 0x232f44
}

namespace gowc::game {
s32 game_move_entry_find2(void* g, s32 id);   // 0x2f8d8

// @gow2 0002f95c
s32 game_move_entry_is2(u8* g, s32 id) {
    const s32 i = game_move_entry_find2(g, id);
    const u32 v = *reinterpret_cast<const be<u16>*>(g + s32(i * 4 + 0x1eb0) + 0xc);
    return u32(id) == v ? 1 : 0;
}

// @gow2 00081ad8
void creature_hit_set_hashed2(const u8* o, u32 hash, s32 now) {
    void* set = engine::find_named_hash2(hash, ptr<u8>(word(o, 0x44)));
    if (!set) return;
    hit_volumes_set2(-1.0f, ptr<void>(word(ptr<u8>(word(o, 4)), 0x1c0)), static_cast<u8*>(set), u32(now));
}

// @gow2 0008859c
u8* owner_plane_flipped2(u8* out, const u8* o) {
    const u8* r = ptr<u8>(word(o, 0x20));
    f32 y = fl(r, 0xac), x = fl(r, 0xa8), z = fl(r, 0xb0);
    const f32 d = -fl(r, 0xb4);
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        z = z * k;
        x = x * k;
        y = y * k;
    }
    auto* v = reinterpret_cast<be<f32>*>(out);
    v[3] = d;
    v[0] = -x;
    v[1] = -y;
    v[2] = -z;
    return out;
}

}

namespace gowc::game {
// @gow2 000890f8
u8* owner_plane_unit2(u8* out, const u8* o) {
    const u8* r = ptr<u8>(word(o, 0x20));
    const f32 y = fl(r, 0x9c), x = fl(r, 0x98), z = fl(r, 0xa0), d = fl(r, 0xa4);
    const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, y * y)));
    auto* v = reinterpret_cast<be<f32>*>(out);
    v[3] = d;
    if (len == 0.0f) {
        v[2] = z;
        v[1] = y;
        v[0] = x;
        return out;
    }
    const f32 k = 1.0f / len;
    v[2] = k * z;
    v[0] = k * x;
    v[1] = k * y;
    return out;
}
}

namespace gowc::game {
f32 ease_hermite_inverse2(f32 y, f32 a, f32 b);   // 0x25b760
void blend_start2(u8* o, f32 t, f32 b, f32 c);    // 0x61170

// @gow2 00060b98
void blend_stop2(u8* o, f32 t, f32 b, f32 c) {
    if (t < 0.0f) {
        const u8* d = ptr<u8>(word(o, 0x44));
        c = fl(d, 0x34);
        t = fl(d, 0x2c);
        b = fl(d, 0x30);
    }
    auto F = [&](u32 off) -> be<f32>& { return *reinterpret_cast<be<f32>*>(o + off); };
    auto& mode = *reinterpret_cast<be<u32>*>(o + 0x48);
    if (t == 0.0f) {
        F(0x5c) = 0.00001f;
        mode = 5u;
        return;
    }
    const u32 was = mode;
    F(0x50) = t;
    F(0x54) = b;
    F(0x58) = c;
    if (was == 1) F(0x4c) = t * ease_hermite_inverse2(1.0f - f32(F(0x5c)), b, c);
    else F(0x4c) = 0.0f;
    mode = 4u;
}

// @gow2 0008a3d4
void hero_blend_3a4_stop2() {
    blend_stop2(ptr<u8>(word(g_005775b8, 0x3a4)), -1.0f, 0.0f, 0.0f);
}

// @gow2 0008a40c
void hero_blend_3a4_start2() {
    blend_start2(ptr<u8>(word(g_005775b8, 0x3a4)), -1.0f, 0.0f, 0.0f);
}
}

namespace gowc::game {
void cam_shake_at2(u32 cam, u8* def);   // 0x56794

// @gow2 000567bc
void cam_shake_named2(u32 cam, const char* name) {
    void* d = engine::find_named2(name, nullptr);
    if (!d) d = engine::find_named2("CSH_Default", nullptr);
    cam_shake_at2(cam, static_cast<u8*>(d));
}

// @gow2 00081828
void held_flag_update2(u8* o) {
    const u32 t = held_target2();
    u8* r = ptr<u8>(word(o, 0x1fc));
    if (t == 0 || t == addr_of(o) || u16(*reinterpret_cast<const be<u16>*>(o + 0x5ee)) == 4) r[0x1a] = u8(r[0x1a] & ~2u);
    else r[0x1a] = u8(r[0x1a] | 2u);
}
}

extern "C" {
extern gowc::be<gowc::u32> g_007eec80;
}

namespace gowc::engine {
f32 anim_player_length2(void* anim);           // 0x20ea10
void anim_player_seek2(void* anim, f32 time);  // 0x20e36c
}

namespace gowc::game {
// @gow2 000c6664
void instance_anim_seek_frac2(const u8* o, f32 frac) {
    const u32 in = word(o, 0x10);
    const u32 l = *ptr<be<u32>>(in + 0xb8 + u32(g_007eec80) * 4);
    if (!l || l == 0x14) return;
    void* a = ptr<void>(l - 0x14);
    engine::anim_player_seek2(a, engine::anim_player_length2(a) * frac);
}
}

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u16> g_005434a0;
}

namespace gowc::engine { void enemy_ai_base_destruct2(u8* a); }   // 0x479a0

namespace gowc::game {
void held_target_drop_if2(u32 o);   // 0x818ac
void hit_volumes_destruct2(u8* hv);   // 0xe5a24
void hit_volumes_free2(u8* hv);       // 0xe42c8
void actor_destruct2(u8* a);          // 0x670d4

namespace {
be<u32>& w176(u8* o, u32 off) { return *reinterpret_cast<be<u32>*>(o + off); }
be<u16>& h176(u8* o, u32 off) { return *reinterpret_cast<be<u16>*>(o + off); }
}

// @gow2 00081bd4
void ai_charge_return2(u8* o) {
    u8* e = ptr<u8>(u32(w176(o, 0x14)));
    if (!e) return;
    if (const u32 pl = u32(g_00577968)) {
        if (u8* hv = ptr<u8>(u32(w176(ptr<u8>(u32(w176(ptr<u8>(pl), 4))), 0x1c4)))) {
            for (u32 k : {0x10u, 0x12u}) {
                e = ptr<u8>(u32(w176(o, 0x14)));
                const u16 cost = u16(s16(u16(h176(e, k))));
                const u16 have = h176(hv, k + 2);
                h176(hv, k + 2) = cost > have ? u16(0) : u16(have - cost);
            }
            e = ptr<u8>(u32(w176(o, 0x14)));
        }
    }
    const u32 hf = u16(h176(e, 0x14));
    const f32 v = std::bit_cast<f32>(((hf << 16) & 0x80000000u) | ((hf << 13) & 0x0fffe000u)) /
                  std::bit_cast<f32>(0x07800000u);
    u8* gbl = ptr<u8>(u32(g_00576790)) + 0xc4;
    const s32 rel = s32(u32(w176(gbl, 0)));
    u8* tab = rel ? gbl + (rel >> 12) : nullptr;
    const s32 d = s16(u16(g_005434a0));
    const f32 k = tab ? fl(tab + d * 0x38, 0x30) : 0.0f;
    *reinterpret_cast<be<f32>*>(o + 0x5e8) = v * k;
    w176(o, 0x14) = 0u;
}

u8* screen_obj2();   // 0x11f528

// @gow2 000816f8
s32 target_in_screen_reach2(u8* t) {
    const f32 z = fl(t, 0xc0), y = fl(t, 0xbc), x = fl(t, 0xb8);
    u8* c = ptr<u8>(u32(w176(screen_obj2(), 4)));
    const f32 dx = x - fl(c, 0x80), dz = z - fl(c, 0x88), dy = y - fl(c, 0x84);
    const u32 rec = u32(w176(t, 0x5e0)) + 0x10;
    const u32 off = u32(w176(ptr<u8>(rec), 0));
    f32 lim = 0.0f;
    if (off != 0 && rec + off != 0) {
        const f32 r = fl(ptr<u8>(rec + off), 0x18);
        lim = (r * r) * 256.0f;
    }
    return lim > std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy)) ? 1 : 0;
}

// @gow2 00081e4c
void ai_parts_release2(u8* o) {
    ai_charge_return2(o);
    held_target_drop_if2(addr_of(o));
    if (u8* x = ptr<u8>(u32(w176(o, 0x5dc)))) engine::vcall<void>(x, 1);
    w176(o, 0x5dc) = 0u;
    if (u8* x = ptr<u8>(u32(w176(o, 0x5d8)))) engine::vcall<void>(x, 2);
    w176(o, 0x5d8) = 0u;
    if (u8* hv = ptr<u8>(u32(w176(o, 0x1f8)))) {
        hit_volumes_destruct2(hv);
        hit_volumes_free2(hv);
    }
    w176(o, 0x1f8) = 0u;
    if (u8* x = ptr<u8>(u32(w176(o, 0x1fc)))) engine::vcall<void>(x, 1);
    w176(o, 0x1fc) = 0u;
}

// @gow2 00081f68 @gow2 000826d0
void ai_actor_base_destruct2(u8* o) {
    w176(o, 0x38) = addr_of(k_ai_actor38_vt_c19);   // 0x511c60
    w176(o, 0) = addr_of(k_ai_actor_vt_c19);        // 0x511bf8
    ai_charge_return2(o);
    held_target_drop_if2(addr_of(o));
    if (u8* x = ptr<u8>(u32(w176(o, 0x5dc)))) engine::vcall<void>(x, 1);
    if (u8* x = ptr<u8>(u32(w176(o, 0x5d8)))) engine::vcall<void>(x, 2);
    if (u8* hv = ptr<u8>(u32(w176(o, 0x1f8)))) {
        hit_volumes_destruct2(hv);
        hit_volumes_free2(hv);
    }
    if (u8* x = ptr<u8>(u32(w176(o, 0x1fc)))) engine::vcall<void>(x, 1);
    w176(o, 0x38) = 0x00511800u;
    actor_destruct2(o + 0x38);
    engine::enemy_ai_base_destruct2(o);
}

}
