#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

namespace gowc::engine {
struct PushPullData;
PushPullData* push_pull_data(Hfsm* h);    // 0xf9ea8
}

namespace gowc::game {
void ai_actor_init2(u8* o, u8* src, s32 site, u32 hash, u8 tag);   // 0x82dd8
void ai_speeds_plain_b178(u8* a);    // 0x816ac
void ai_circle_start_b178(u8* a);    // 0x820b8
void ai_hold_start_b178(u8* a);      // 0x81b40
void set_1f4_c7(u8* o, u32 v);       // 0x11f428
u8* screen_obj2();                   // 0x11f528
u32 held_target2();                  // 0x11f430
u32 body_find_named2(u8* body, u32 hash);                    // 0xe3bcc
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);    // 0xec2e0
void breakable_dtor_826d0_c6(u8* b);   // 0x3af9ec
void pegasus_enemy_behaviour_delete_c13(u8* b);   // 0x3b0204

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<u16>& h16(void* base, u32 off) { return at<be<u16>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
engine::HfsmState* state(u8* p) { return reinterpret_cast<engine::HfsmState*>(p); }
u8* data_of(engine::Hfsm* h) { return reinterpret_cast<u8*>(engine::push_pull_data(h)); }
}

// @gow2 000fa2c8
engine::HfsmState* pegasus_enemy_enter_b179(engine::Behaviour* self, engine::Hfsm* h, engine::HfsmMsg*) {
    u8* b = reinterpret_cast<u8*>(self);
    u8* o = b + 4;
    w(b, 0x5fc) = u32(w(data_of(h), 8));
    {
        u8* d = data_of(h);
        ai_actor_init2(o, reinterpret_cast<u8*>(h) + 4, s32(s16(u16(h16(d, 4)))), u32(w(d, 0)), d[7]);
    }
    b[0x604] = 1;
    h16(b, 0x606) = u16(h16(data_of(h), 0xe));
    u8* pend = p8(w(b, 0x60c));
    if (pend[0xc] != 0 && u32(w(pend, 4)) != 0) {
        pend[0xc] = 0;
        u8* hv = p8(w(p8(w(o, 4)), 0x1c0));
        const u32 hash = w(p8(w(p8(w(b, 0x618)), 4)), 4);
        w(b, 0x614) = body_find_named2(hv, hash);
        w(o, 0x5e4) = u32(w(o, 0x5e4)) | 0x20u;
        if (const u32 set = w(b, 0x614)) hit_volumes_set2(-1.0f, hv, p8(set), 1);
        return state(b + 0x610);
    }
    const u16 mode = h16(data_of(h), 0xc);
    if (s16(mode) == 2) {
        const u16 id = h16(p8(w(p8(w(b, 0x620)), 4)), 0xe);
        h16(o, 0x5ee) = 1;
        h16(o, 0x34) = id;
        set_1f4_c7(o + 0x30c, u32(s32(s16(id))));
        return state(b + 0x61c);
    }
    if (s16(mode) == 6) {
        w(o, 0x5e4) = u32(w(o, 0x5e4)) | 1u;
        if (screen_obj2() && (screen_obj2(), held_target2() == 0)) {
            ai_hold_start_b178(o);
            return state(b + 0x624);
        }
    }
    if (u16(h16(data_of(h), 0xc)) == 8) {
        ai_circle_start_b178(o);
        return state(b + 0x62c);
    }
    ai_speeds_plain_b178(o);
    return state(b + 0x634);
}

namespace {
void pe_dtor(engine::Behaviour* b) { breakable_dtor_826d0_c6(reinterpret_cast<u8*>(b)); }
void pe_delete(engine::Behaviour* b) { pegasus_enemy_behaviour_delete_c13(reinterpret_cast<u8*>(b)); }
}

// @gow2 00512768
extern const engine::BehaviourVt k_pegasus_enemy_vt_b179 = {pe_dtor, pe_delete, pegasus_enemy_enter_b179};

}
