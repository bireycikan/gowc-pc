#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow2/game/vtables2.h"
#include "gow1/engine/touch_slots.h"

using namespace gowc;

namespace gowc::rope {
struct Creature;
u32 creature_slot14(Creature*);
}
namespace gowc::engine {
struct BehaviourVt;
extern const BehaviourVt k_behaviour_base_vt2;
extern const ObjClassVt g_c26_first_server_vt2;
void c26_server_dtor(ObjClass* c);
struct Instance;
void dyna_pool_create(u32 hash, mem::Heap* heap, u32 count, u16 grow);
}
namespace gowc::render {
void warp_state_construct(u8* s);
}
namespace gowc::game {
u32 script_instance_remove2(engine::Instance* in);
void pool_f77ac_b173(void* b);
void pool_f7ab8_b173(void* b);
void pool_f8dec_b173(void* b);
void pool_fb444_b173(void* b);
}

namespace gowc::game {
void ai_actor_base_destruct2(u8* o);
void pegasus_screen_dtor_c10(u8* s);
namespace {
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
void set_word(void* p, u32 off, u32 v) { *reinterpret_cast<be<u32>*>(static_cast<u8*>(p) + off) = v; }
u8* self_rel(u32 p) {
    const u32 off = word(ptr<u8>(p), 0);
    return off ? ptr<u8>(p + off) : nullptr;
}
}

// @gow2 00205e40 @gow2 0025bc68 @gow2 0028dea8 @gow2 002916ac @gow2 002b226c @gow2 002b4fbc @gow2 002b6dec @gow2 002b6dfc
// @gow2 002b6e0c @gow2 002ba978 @gow2 0039436c @gow2 003a5ed0 @gow2 003a7384 @gow2 003a75d4 @gow2 003ad700 @gow2 003ad70c
// @gow2 003add10 @gow2 003add74 @gow2 003ae538 @gow2 003ae59c @gow2 003b1ae4 @gow2 003b2920 @gow2 003b2984 @gow2 003b4058
// @gow2 003b6860 @gow2 003b6868 @gow2 003b6870 @gow2 003f9fc0 @gow2 00401ec0
// @gow2 0041b33c @gow2 0041b34c @gow2 0041b354 @gow2 0041e17c @gow2 004238b8 @gow2 004238c0 @gow2 004238fc @gow2 00428c24
// @gow2 0042dc48 @gow2 004663e4 @gow2 00475638 @gow2 0047e0dc @gow2 0047e0e4 @gow2 0048e258 @gow2 0048e268 @gow2 0048e3dc
// @gow2 0048e3e4 @gow2 00491c2c @gow2 004ad474
// @gow2 001878c8 @gow2 001939f8
u32 slot_ret0_c6(void*) { return 0; }

// @gow2 00228960 @gow2 00228964 @gow2 00269494 @gow2 00296f24 @gow2 002c5594 @gow2 002c6978 @gow2 002c85b4 @gow2 002c85b8
// @gow2 002c85bc @gow2 002c85c0 @gow2 002c85c4 @gow2 002daf10 @gow2 002de100 @gow2 003a6b5c
// @gow2 003a7380 @gow2 003a75d0 @gow2 003a8250 @gow2 003a8d30 @gow2 003aed68 @gow2 003af81c @gow2 003b2980 @gow2 003b31a8
// @gow2 003b4054 @gow2 003b4580 @gow2 003b6454 @gow2 0041b240 @gow2 0041b338
// @gow2 00135258 @gow2 0013525c @gow2 00135260 @gow2 00135264 @gow2 0012c9d0
// @gow2 0012c9d4 @gow2 0011543c @gow2 00141164 @gow2 00141168
void slot_nop_c6(void*) {}

// @gow2 003a1bf8 @gow2 003b6884 @gow2 003b688c
s32 slot_ret1_c6(void*) { return 1; }

// @gow2 003af814 @gow2 003b31a0
u32 saved_data_size_18_c6(void*) { return 0x18; }

// @gow2 0029db60 @gow2 00428c14
s32 sheet_no_point2(void*, u64, u64) { return 0; }

// @gow2 00264fa8
const char* camera_server_name2(void*) { return "Camera Server"; }
// @gow2 0020c0e0
const char* lib_version_c6() { return "1.2.3"; }
// @gow2 003b6fa8
const char* bad_weak_ptr_what2(const void*) { return "tr1::bad_weak_ptr"; }
// @gow2 00393368
const char* locale_c_name2() { return "C"; }
// @gow2 0039c594
double number_none2(void*) { return 0.0; }

// @gow2 002708ac
void set_dc_c70_c6(u8* o, u32 v) { set_word(ptr<u8>(word(o, 0xdc)), 0xc70, v); }
// @gow2 0027d01c
void clear_e4_c6(u8* o) { set_word(o, 0xe4, 0); }
// @gow2 002dae04
void clear_4c_c6(u8* o) { set_word(o, 0x4c, 0); }
// @gow2 002a34ac
void node_set_owner_c6(u32 owner, u8* n) {
    set_word(n, 0x10, owner);
    n[0xb] = 0;
}
// @gow2 002a367c
void set_9c_c6(u8* o, u32 v) { set_word(o, 0x9c, v); }
// @gow2 002a36b0
void set_b8_c6(u8* o, u8 v) { o[0xb8] = v; }
// @gow2 002a64f4
s32 get_2c_c6(const u8* o) { return s32(word(o, 0x2c)); }
// @gow2 002a6560
void handle_reset_c6(u8* h) { set_word(h, 0, 0xffffffffu); }
// @gow2 002e0ea0 @gow2 002e1080
void set_kind_12_c6(u8* o) { set_word(o, 0, 0x12); }
// @gow2 003b6878
u32 flag_4_bit0_c6(const u8* o) { return word(o, 4) & 1; }

// @gow2 003a1b78
u32 actor_word_5d8_c6(const u8* a) { return word(a, 0x5d8); }
// @gow2 003a1b98
u32 actor_word_5dc_c6(const u8* a) { return word(a, 0x5dc); }
// @gow2 003a1c7c
u8* actor_block_c6(const u8* a) { return self_rel(word(a, 0x40)); }
// @gow2 003a1bc8
f32 actor_block_f1c_c6(const u8* a) { return f32(*reinterpret_cast<const be<f32>*>(actor_block_c6(a) + 0x1c)); }
// @gow2 003a1ca8
f32 actor_block_f24_c6(const u8* a) { return f32(*reinterpret_cast<const be<f32>*>(actor_block_c6(a) + 0x24)); }
// @gow2 003a1cd8
f32 actor_block_f28_c6(const u8* a) { return f32(*reinterpret_cast<const be<f32>*>(actor_block_c6(a) + 0x28)); }

// @gow2 003a1b70
u32 actor38_word_5d8_c6(const u8* s) { return actor_word_5d8_c6(s - 0x38); }
// @gow2 003a1b90
u32 actor38_word_5dc_c6(const u8* s) { return actor_word_5dc_c6(s - 0x38); }
// @gow2 003a1b80 @gow2 003a1ba0 @gow2 003a1bb0 @gow2 003a1c00
u32 actor38_ret0_c6(u8* s) { return rope::creature_slot14(reinterpret_cast<rope::Creature*>(s - 0x38)); }
// @gow2 003a1bc0
f32 actor38_block_f1c_c6(const u8* s) { return actor_block_f1c_c6(s - 0x38); }
// @gow2 003a1bf0
s32 actor38_ret1_c6(u8* s) { return slot_ret1_c6(s - 0x38); }
// @gow2 003a1c74
u8* actor38_block_c6(const u8* s) { return actor_block_c6(s - 0x38); }
// @gow2 003a1ca0
f32 actor38_block_f24_c6(const u8* s) { return actor_block_f24_c6(s - 0x38); }
// @gow2 003a1cd0
f32 actor38_block_f28_c6(const u8* s) { return actor_block_f28_c6(s - 0x38); }

namespace {
void buffer_chain2(u8* a, const engine::HeapArrayVt* base, const engine::HeapArrayVt* root) {
    set_word(a, 0, addr_of(base));
    if (const u32 data = word(a, 8)) mem::free_checked(ptr<void>(data));
    set_word(a, 0, addr_of(root));
}
}
// @gow2 0039c628
void array32_root_dtor2(u8* a) { set_word(a, 0, addr_of(&k_array32_root_vt2)); }
// @gow2 0039c5f8
void array32_root_delete2(u8* a) {
    array32_root_dtor2(a);
    mem::free_checked(a);
}
// @gow2 0039c7e8
void array32_base_dtor2(u8* a) { buffer_chain2(a, &k_array32_base_vt2, &k_array32_root_vt2); }
// @gow2 0039c780
void array32_base_delete2(u8* a) {
    array32_base_dtor2(a);
    mem::free_checked(a);
}
// @gow2 0039c670
void array32_dtor2(u8* a) {
    set_word(a, 0, addr_of(&k_array32_vt2));
    buffer_chain2(a, &k_array32_base_vt2, &k_array32_root_vt2);
}
// @gow2 0039c838
void array32_delete2(u8* a) {
    array32_dtor2(a);
    mem::free_checked(a);
}
// @gow2 0039c664
void array16_root_dtor2(u8* a) { set_word(a, 0, addr_of(&k_array16_root_vt2)); }
// @gow2 0039c634
void array16_root_delete2(u8* a) {
    array16_root_dtor2(a);
    mem::free_checked(a);
}
// @gow2 0039c730
void array16_base_dtor2(u8* a) { buffer_chain2(a, &k_array16_base_vt2, &k_array16_root_vt2); }
// @gow2 0039c6c8
void array16_base_delete2(u8* a) {
    array16_base_dtor2(a);
    mem::free_checked(a);
}
// @gow2 0039c918
void array16_dtor2(u8* a) {
    set_word(a, 0, addr_of(&k_array16_vt2));
    buffer_chain2(a, &k_array16_base_vt2, &k_array16_root_vt2);
}
// @gow2 0039c8a8
void array16_delete2(u8* a) {
    array16_dtor2(a);
    mem::free_checked(a);
}

#define S(fn) reinterpret_cast<void (*)()>(fn)
const engine::HeapArrayVt k_array16_vt2 = {S(array16_dtor2), S(array16_delete2), engine::heap_array_grow_halves};   // @gow2 005113e8
const engine::HeapArrayVt k_array16_base_vt2 = {S(array16_base_dtor2), S(array16_base_delete2), nullptr};   // @gow2 00511400
const engine::HeapArrayVt k_array16_root_vt2 = {S(array16_root_dtor2), S(array16_root_delete2), nullptr};   // @gow2 00511410
const engine::HeapArrayVt k_array32_vt2 = {S(array32_dtor2), S(array32_delete2), engine::heap_array_grow_words};   // @gow2 00511420
const engine::HeapArrayVt k_array32_base_vt2 = {S(array32_base_dtor2), S(array32_base_delete2), nullptr};   // @gow2 00511438
const engine::HeapArrayVt k_array32_root_vt2 = {S(array32_root_dtor2), S(array32_root_delete2), nullptr};   // @gow2 00511448
#undef S

// @gow2 003a75b8
void behaviour_dtor_f77ac_c6(u8* b) {
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
    pool_f77ac_b173(b);
}
// @gow2 003a77c4
void behaviour_dtor_f7ab8_c6(u8* b) {
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
    pool_f7ab8_b173(b);
}
// @gow2 003ad8a8
void behaviour_dtor_f8dec_c6(u8* b) {
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
    pool_f8dec_b173(b);
}
// @gow2 003b40bc
void behaviour_dtor_fb444_c6(u8* b) {
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
    pool_fb444_b173(b);
}

// @gow2 002a9f40 @gow2 002a9f50
void c26_first_server_dtor2(engine::ObjClass* c) {
    set_word(c, 0, addr_of(&engine::g_c26_first_server_vt2));
    engine::c26_server_dtor(c);
}
// @gow2 002a9f00
void c26_first_server_destroy2(engine::ObjClass* c) {
    c26_first_server_dtor2(c);
    mem::free_checked(c);
}

// @gow2 003aed6c
void breakable_dtor_12c6c4_c6(u8* b) {
    pegasus_screen_dtor_c10(b + 4);
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
}
// @gow2 003af9ec
void breakable_dtor_826d0_c6(u8* b) {
    ai_actor_base_destruct2(b + 4);
    set_word(b, 0, addr_of(&engine::k_behaviour_base_vt2));
}

// @gow2 002c806c @gow2 002c8070
void warp_state_construct_c6(u8* s) { render::warp_state_construct(s); }
// @gow2 002ab64c
void dyna_pool_create_on_c6(u32 hash, const u8* owner, u32 count, u16 grow) {
    engine::dyna_pool_create(hash, ptr<mem::Heap>(word(owner, 0x9c)), count, grow);
}
// @gow2 0039bc64
u32 script_obj_remove_instance_c6(void*, const u8* o) {
    const u32 st = word(o, 0x50);
    const u32 s2 = word(ptr<u8>(st), 0x14);
    return script_instance_remove2(ptr<engine::Instance>(word(ptr<u8>(s2), 0x18)));
}

}
