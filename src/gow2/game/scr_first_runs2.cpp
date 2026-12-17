#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/script_types.h"

extern "C" {
void scr_camera_shake_run2(gowc::engine::C4Obj* o);   // 0x3b45ec
void scr_camera_sway_run2(gowc::engine::C4Obj* o);    // 0x3b4594
void scr_hermes_beam_run2(gowc::engine::C4Obj* o);    // 0x3b5f3c
}

namespace gowc::game {
void air_current_frame_b177(u32 state, engine::C4Obj* o);          // 0xfbca8
void camera_shake_state_c9(u32 state, engine::C4Obj* o, u32 words);   // 0x100b78
void camera_sway_state_c9(u32 state, engine::C4Obj* o);              // 0x100ea4
void hermes_beam_state_c10(u32 state, engine::C4Obj* o, u32 rec);   // 0x112800
void hermes_beam_frame_c10(u32 state, engine::C4Obj* o);            // 0x113360
void anim_random_clip_reset_c10(u32 state, engine::C4Obj* o);        // 0x13ed9c
void anim_random_clip_c10(u32 state, engine::C4Obj* o);              // 0x13ea74
}

namespace gowc::rope {
void scr_rope_skinned_release2(u8* o);    // 0x3b60a8
}

namespace gowc::game {
u8* copy24_b173(u8* dst, void*, const u8* src);   // 0xfb7dc
void scr_state_free2(u8* o);              // 0x3b4304
void rumble_handle_release2(u8* o);       // 0x3b5ee8
void scr_cloth_release2(u8* o);           // 0x3b45f8
void camera_shake_frame2(u32 state, engine::C4Obj* o);   // 0x100b24
void weather_frame2(u32 state, engine::C4Obj* o);        // 0x141c28
void weather_state2(u32 state, engine::C4Obj* o, u32 words);   // 0x142634
void pendulum_frame2(engine::C4Obj* o);                         // 0x12d670
void lens_flare_state2(u32 state, engine::C4Obj* o, u32 words);  // 0x115550
void pendulum_state_init2(u32 p, engine::C4Obj* o, u32 d);   // 0x12cdc0

namespace {
using engine::C4Fn;
using engine::C4Obj;

template <class T> T& fld(C4Obj* o, u32 off) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(o) + off); }
u32 state_of(C4Obj* o) { return fld<be<u32>>(o, 0x50); }
u32 words_of(C4Obj* o) { return u32(fld<be<u32>>(o, 0x54)) + u32(fld<be<u32>>(o, 0x5c)); }
C4Fn* as_c4(void (*f)(u8*)) { return reinterpret_cast<C4Fn*>(f); }

bool first_run_rest(C4Obj* o, C4Fn* release, C4Fn* run) {
    fld<bfn<C4Fn>>(o, 0x48) = release;
    if (!(u32(fld<be<u16>>(o, 4)) & 4)) return false;
    if (const u32 owner = fld<be<u32>>(o, 0x18); owner && (u32(*ptr<be<u16>>(owner + 4)) & 1)) return false;
    fld<bfn<C4Fn>>(o, 0x3c) = run;
    return s16(u16(fld<be<u16>>(o, 0x2a))) >= 0;
}
}

// @gow2 003b42f8
void scr_air_current_run2(C4Obj* o) { air_current_frame_b177(state_of(o), o); }

// @gow2 003b4340
void scr_air_current_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::alloc(0x18);
        copy24_b173(static_cast<u8*>(s), o, ptr<u8>(words));
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(scr_state_free2), scr_air_current_run2)) air_current_frame_b177(state_of(o), o);
}

// @gow2 003b46dc
void scr_camera_sway_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        void* s = mem::heap_alloc(mem::heap_current(), 0x54, 0x10);
        camera_sway_state_c9(addr_of(s), o);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    fld<bfn<C4Fn>>(o, 0x48) = as_c4(scr_cloth_release2);
    if (!(u32(fld<be<u16>>(o, 4)) & 4)) return;
    if (const u32 owner = fld<be<u32>>(o, 0x18); owner && (u32(*ptr<be<u16>>(owner + 4)) & 1)) return;
    fld<bfn<C4Fn>>(o, 0x3c) = scr_camera_sway_run2;
}

// @gow2 003b4794
void scr_camera_shake_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::alloc(0x10);
        camera_shake_state_c9(addr_of(s), o, words);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(scr_state_free2), scr_camera_shake_run2)) camera_shake_frame2(state_of(o), o);
}

// @gow2 003b5f48
void scr_hermes_beam_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::alloc(0x18);
        hermes_beam_state_c10(addr_of(s), o, words);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(rumble_handle_release2), scr_hermes_beam_run2)) hermes_beam_frame_c10(state_of(o), o);
}

// @gow2 003b60a4
void scr_lens_flare_run2(C4Obj*) {}

// @gow2 003b610c
void scr_lens_flare_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::heap_alloc(mem::heap_current(), 0x30, 0x10);
        lens_flare_state2(addr_of(s), o, words);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    fld<bfn<C4Fn>>(o, 0x48) = as_c4(rope::scr_rope_skinned_release2);
    if (!(u32(fld<be<u16>>(o, 4)) & 4)) return;
    if (const u32 owner = fld<be<u32>>(o, 0x18); owner && (u32(*ptr<be<u16>>(owner + 4)) & 1)) return;
    fld<bfn<C4Fn>>(o, 0x3c) = scr_lens_flare_run2;
}

// @gow2 003b6450
void scr_pendulum_run2(C4Obj* o) { pendulum_frame2(o); }

// @gow2 003b6358
void scr_pendulum_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::alloc(0x58);
        pendulum_state_init2(addr_of(s), o, words);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(rumble_handle_release2), scr_pendulum_run2)) pendulum_frame2(o);
}

// @gow2 003b69f4
void scr_ares_sky_run2(C4Obj* o) { anim_random_clip_c10(state_of(o), o); }

// @gow2 003b6b20
void scr_ares_sky_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        void* s = mem::alloc(8);
        anim_random_clip_reset_c10(addr_of(s), o);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(scr_state_free2), scr_ares_sky_run2)) anim_random_clip_c10(state_of(o), o);
}

// @gow2 003b6ea0
void scr_weather_run2(C4Obj* o) { weather_frame2(state_of(o), o); }

// @gow2 003b6eac
void scr_weather_first_run2(C4Obj* o) {
    if (!state_of(o)) {
        const u32 words = words_of(o);
        void* s = mem::alloc(0x98);
        weather_state2(addr_of(s), o, words);
        fld<be<u32>>(o, 0x50) = addr_of(s);
    }
    if (first_run_rest(o, as_c4(rumble_handle_release2), scr_weather_run2)) weather_frame2(state_of(o), o);
}

}
