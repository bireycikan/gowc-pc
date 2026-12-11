#include "gowc/types.h"
#include "gow1/engine/object.h"

using namespace gowc;

namespace gowc::game {
u32 ai_actor_rec_ptr_b180(u8* a, u8* rec, u32 kind);
u32 ai_actor_try_list_b180(u8* a, u8* list, s32 n);
void ai_actor_reset_b180(u8* a, u8* arg);
void ai_actor_delete_b180(u8* a);
s32 ai_screen_actor_frame_c18(u8* a);
void ai_move_request2(f32 speed, u8* out, u8* actor, engine::Vec4 to, u32 tag, s32 exact);

// @gow2 003a1c18
void ai_actor_move_request_c15(f32 speed, u8* a, engine::Vec4 to, u32 tag, s32 exact) {
    ai_move_request2(speed, a + 0x5bc, a, to, tag, exact);
}
// @gow2 003a1c10
void ai_actor38_move_request_c15(f32 speed, u8* s, engine::Vec4 to, u32 tag, s32 exact) {
    ai_actor_move_request_c15(speed, s - 0x38, to, tag, exact);
}
// @gow2 003a1c64
u32 ai_actor38_slot_815d4_c15(u8* s, const u8* rec, u32 kind) { return ai_actor_rec_ptr_b180(s - 0x38, const_cast<u8*>(rec), kind); }
// @gow2 003a1c6c
u32 ai_actor38_slot_819a8_c15(u8* s, u8* list, s32 n) { return ai_actor_try_list_b180(s - 0x38, list, n); }
// @gow2 003a1d00
void ai_actor38_slot_81d2c_c15(u8* s, u8* arg) { ai_actor_reset_b180(s - 0x38, arg); }
// @gow2 003a1d08
void ai_actor38_delete_c15(u8* s) { ai_actor_delete_b180(s - 0x38); }
// @gow2 003a2030
s32 ai_actor38_frame_c15(u8* s) { return ai_screen_actor_frame_c18(s - 0x38); }

}

namespace gowc::rope { struct Creature; u32 creature_slot14(Creature*); }
namespace gowc::engine { s32 listener_slot_4(void*); }
namespace gowc::game {
f32 def_damage_scaled2(const u8* o, s32);
double number_none2(void*);
u32 actor_word_5d8_c6(const u8* a);
u32 actor_word_5dc_c6(const u8* a);
f32 actor_block_f1c_c6(const u8* a);
f32 actor_block_f28_c6(const u8* a);
f32 actor_block_f24_c6(const u8* a);
u8* actor_block_c6(const u8* a);
s32 slot_ret1_c6(void*);
u32 actor38_word_5d8_c6(const u8* s);
u32 actor38_word_5dc_c6(const u8* s);
u32 actor38_ret0_c6(u8* s);
f32 actor38_block_f1c_c6(const u8* s);
f32 actor38_block_f28_c6(const u8* s);
f32 actor38_block_f24_c6(const u8* s);
u8* actor38_block_c6(const u8* s);
s32 actor38_ret1_c6(u8* s);
void ai_actor_base_destruct2(u8* o);
void ai_parts_release2(u8* o);
void ai_actor38_destruct_c13(u8* s);
void pegasus_screen_dtor_c10(u8* s);
void pegasus_screen_delete_c13(u8* s);
void pegasus_screen38_dtor_c13(u8* s);
void pegasus_screen38_delete_c13(u8* s);
void rider_release_c9(u8* o);
engine::Vec4* phys_actor_up2(engine::Vec4* out, u8* a);
void phys_actor_place2(u8* a, const engine::Mat4* m);
void actor_stop2(u8* a);
s32 actor_hurt2(u8* c, f32 dmg);
void actor_push2(u8* a, engine::Vec4 v, u32 hard);
engine::Vec4* phys_actor_aim_point2(engine::Vec4* out, u8* a, u32 head);
u32 phys_actor_sound2(u8* a, u32 hash);
u32 phys_actor_ret0_7_2(u8*);
void phys_actor_none_a2(u8*);
void phys_actor_nop_9_2(u8*);
void phys_actor_nop_17_2(u8*);
void phys_actor_nop_18_2(u8*);
void phys_actor_none_b2(u8*);
f32 phys_actor_zero_26_2(u8*);
f32 phys_actor_one_27_2(u8*);
u32 phys_actor_ret0_a2(u8*);
u32 phys_actor_ret0_b2(u8*);
u32 phys_actor_ret0_c2(u8*);
u32 phys_actor_ret0_d2(u8*);
u32 phys_actor_ret0_h2(u8*);

namespace {
// PC: the move request slots take the object first, as every native table passes it
void move_request_slot(u8* a, f32 speed, engine::Vec4 to, u32 tag, s32 exact) { ai_actor_move_request_c15(speed, a, to, tag, exact); }
void move_request38_slot(u8* s, f32 speed, engine::Vec4 to, u32 tag, s32 exact) { ai_actor38_move_request_c15(speed, s, to, tag, exact); }
}

using VFn = void (*)();
#define R(fn) reinterpret_cast<VFn>(fn)
#define AI_ACTOR_SLOTS_2_22                                                                                          \
    R(def_damage_scaled2), R(engine::listener_slot_4), R(engine::listener_slot_4), R(engine::listener_slot_4),      \
        R(number_none2), R(ai_actor_rec_ptr_b180), R(ai_actor_try_list_b180), R(ai_actor_reset_b180),               \
        R(actor_word_5d8_c6), R(rope::creature_slot14), R(actor_word_5dc_c6), R(rope::creature_slot14),             \
        R(rope::creature_slot14), R(actor_block_f1c_c6), R(actor_block_f28_c6), R(actor_block_f24_c6),             \
        R(actor_block_c6), R(move_request_slot), R(ai_screen_actor_frame_c18), R(slot_ret1_c6),                     \
        R(rope::creature_slot14)
#define AI_ACTOR38_SLOTS_2_37                                                                                        \
    R(ai_actor38_frame_c15), R(ai_actor38_slot_81d2c_c15), R(phys_actor_up2), R(phys_actor_place2), R(actor_stop2),  \
        R(phys_actor_ret0_7_2), R(phys_actor_none_a2), R(phys_actor_nop_9_2), R(actor_hurt2), R(actor_push2),         \
        R(actor38_ret0_c6), R(actor38_word_5d8_c6), R(actor38_ret0_c6), R(actor38_ret0_c6), R(actor38_word_5dc_c6), \
        R(phys_actor_nop_17_2), R(phys_actor_nop_18_2), R(phys_actor_none_b2), R(actor38_ret1_c6),                  \
        R(actor38_ret0_c6), R(move_request38_slot), R(actor38_block_f1c_c6), R(actor38_block_f28_c6),               \
        R(actor38_block_f24_c6), R(phys_actor_zero_26_2), R(phys_actor_one_27_2), R(phys_actor_ret0_a2),            \
        R(phys_actor_ret0_b2), R(phys_actor_ret0_c2), R(phys_actor_ret0_d2), R(phys_actor_aim_point2),              \
        R(actor38_block_c6), R(ai_actor38_slot_815d4_c15), R(ai_actor38_slot_819a8_c15), R(phys_actor_ret0_h2),     \
        R(phys_actor_sound2)
extern const VFn k_ai_actor_vt_c19[] = {R(ai_actor_base_destruct2), R(ai_actor_delete_b180), AI_ACTOR_SLOTS_2_22,
                                        R(ai_parts_release2)};
extern const VFn k_ai_actor38_vt_c19[] = {R(ai_actor38_destruct_c13), R(ai_actor38_delete_c15),
                                          AI_ACTOR38_SLOTS_2_37};
extern const VFn k_peg_screen_vt_c19[] = {R(pegasus_screen_dtor_c10), R(pegasus_screen_delete_c13), AI_ACTOR_SLOTS_2_22,
                                          R(rider_release_c9)};
extern const VFn k_peg_screen38_vt_c19[] = {R(pegasus_screen38_dtor_c13), R(pegasus_screen38_delete_c13),
                                            AI_ACTOR38_SLOTS_2_37};
static_assert(sizeof k_ai_actor_vt_c19 == 24 * sizeof(VFn) && sizeof k_peg_screen_vt_c19 == 24 * sizeof(VFn));
static_assert(sizeof k_ai_actor38_vt_c19 == 38 * sizeof(VFn) && sizeof k_peg_screen38_vt_c19 == 38 * sizeof(VFn));
#undef AI_ACTOR_SLOTS_2_22
#undef AI_ACTOR38_SLOTS_2_37
#undef R

}
