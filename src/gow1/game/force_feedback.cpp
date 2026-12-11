#include "gow1/engine/object.h"
#include "gow1/engine/rumble.h"
#include "gow1/mem/heap.h"
#include "gow1/scream/plugin.h"
#include "gow1/sound/sound_init.h"
#include "gow1/vfs/tweak_template.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b658;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053a6a4;
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::u8 g_006d074c[];
}

namespace gowc::game {

namespace {

constexpr u32 kSmpd = 0x534d5044;
constexpr s32 kSmpdStopSound = 0xc;

struct SmpdEffectChannel {
    be<s32> id;          // 0x00
    be<u32> volume;      // 0x04
    be<s32> instance;    // 0x08
    be<s32> sound;       // 0x0c
};
GOWC_SIZE(SmpdEffectChannel, 0x10);

SmpdEffectChannel& smpd_channel(u32 offset) {
    return *reinterpret_cast<SmpdEffectChannel*>(sound::g_smpd_shared.state_ptr.get() + offset);
}

struct FeedbackTracker {
    be<s32> vibration_id;   // 0x00
    be<s32> shake_id;       // 0x04
};
GOWC_SIZE(FeedbackTracker, 0x8);

struct CameraShakeSlot {
    be<f32> time;           // 0x8d8
    be<u32> instance;       // 0x8dc
    be<f32> scale;          // 0x8e0
};
CameraShakeSlot& camera_shake(u8* camera) { return *reinterpret_cast<CameraShakeSlot*>(camera + 0x8d8); }

}

struct FeedbackConfig {
    be<u32> vibration;      // 0x00
    be<f32> rumble_volume;  // 0x04
    be<f32> shake_volume;   // 0x08
};
GOWC_SIZE(FeedbackConfig, 0xc);
FeedbackConfig g_feedback_config = {1, 0.09765625f, 0.0009765625f};   // @gow1 0050e808

bep<engine::RumblePlayer> g_rumble_player;   // @gow1 0053b64c
be<f32> g_rumble_time_left;                  // @gow1 0053b650
be<u32> g_rumble_0053b654;                   // @gow1 0053b654

// @gow1 000510c0
bool camera_shake_active(u8* camera) { return u32(camera_shake(camera).instance) != 0; }

// @gow1 000510dc
void camera_shake_set_scale(u8* camera, f32 scale) { camera_shake(camera).scale = scale; }

// @gow1 000510e4
void camera_shake_start(u8* camera, s32 ref) {
    CameraShakeSlot& s = camera_shake(camera);
    if (u32(s.instance) != 0) return;
    vfs::TemplateInstance* inst = vfs::template_instance(g_0053a6a4.get(), u16(ref), true);
    s.scale = 1.0f;
    s.instance = addr_of(inst);
    s.time = 0.0f;
}

// @gow1 000b5404 @gow1 000b5430
void rumble_free() { mem::free_checked(g_rumble_player.get()); }

// @gow1 000b54a0 @gow1 000b5504
void feedback_tracker_construct(FeedbackTracker* t) {
    t->vibration_id = 0;
    t->shake_id = 0;
    auto* p = static_cast<engine::RumblePlayer*>(mem::alloc(sizeof(engine::RumblePlayer)));
    engine::rumble_player_construct(p, g_006d074c + 8);
    g_rumble_player = p;
    g_rumble_0053b654 = 0;
}

// @gow1 000b57f8
void rumble_start(s32 ref, u32 keep) {
    auto* inst = reinterpret_cast<u8*>(vfs::template_instance(g_0053b658.get(), u16(ref), true));
    if (keep == 0) {
        const s32 sound = smpd_channel(0x514).sound;
        if (sound != 0) snd::plugin_call5(kSmpd, kSmpdStopSound, u32(sound), 0, 0, 0, 0);
    }
    if (u32(g_feedback_config.vibration) == 0) return;
    g_rumble_time_left = *reinterpret_cast<be<f32>*>(inst + 0x9c);
    engine::rumble_player_set_param(g_rumble_player.get(), 100.0f, 0);
    engine::rumble_player_start(g_rumble_player.get(), reinterpret_cast<const engine::RumbleEffect*>(inst + 0x14));
}

// @gow1 000b58d8
void feedback_frame(FeedbackTracker* t) {
    const bool running = f32(g_rumble_time_left) > 0.0f;
    SmpdEffectChannel& vib = smpd_channel(0x514);
    const f32 vib_level = f32(f64(u32(vib.volume))) * f32(g_feedback_config.rumble_volume);
    bool fade = running;
    if (s32(t->vibration_id) == s32(vib.id)) {
        if (s32(vib.sound) != 0) {
            if (!running) {
                snd::plugin_call5(kSmpd, kSmpdStopSound, u32(s32(vib.sound)), 0, 0, 0, 0);
                fade = false;
            } else {
                engine::rumble_player_set_param(g_rumble_player.get(), vib_level, 0);
            }
        }
    } else {
        t->vibration_id = s32(vib.id);
        rumble_start(s32(vib.instance), 1);
        engine::rumble_player_set_param(g_rumble_player.get(), vib_level, 0);
    }
    if (fade) {
        const f32 left = f32(g_rumble_time_left) - f32(g_0052b74c);
        g_rumble_time_left = left;
        if (left <= 0.0f) engine::rumble_player_release(g_rumble_player.get());
    }
    engine::rumble_player_update(g_rumble_player.get());

    u8* camera = ptr<u8>(u32(g_hero_cam));
    if (!camera) return;
    const bool shaking = camera_shake_active(camera);
    SmpdEffectChannel& shake = smpd_channel(0x524);
    const f32 shake_level = f32(f64(u32(shake.volume))) * f32(g_feedback_config.shake_volume);
    if (s32(t->shake_id) == s32(shake.id)) {
        if (s32(shake.sound) == 0) return;
        if (!shaking) {
            snd::plugin_call5(kSmpd, kSmpdStopSound, u32(s32(shake.sound)), 0, 0, 0, 0);
            return;
        }
        camera_shake_set_scale(camera, shake_level);
        return;
    }
    t->shake_id = s32(shake.id);
    camera_shake_start(camera, s32(shake.instance));
    camera_shake_set_scale(camera, shake_level);
}

// @gow1 0035de6c
void feedback_handle_end(engine::ObjHdr* o) {
    auto& tracker = *reinterpret_cast<bep<FeedbackTracker>*>(reinterpret_cast<u8*>(o) + 0x4c);
    if (FeedbackTracker* t = tracker.get()) {
        rumble_free();
        mem::free_checked(t);
    }
    tracker = nullptr;
}

// @gow1 0035e1d4
void feedback_handle_run(engine::ObjHdr* o) {
    feedback_frame(reinterpret_cast<bep<FeedbackTracker>*>(reinterpret_cast<u8*>(o) + 0x4c)->get());
}

// @gow1 0035e38c
void feedback_handle_setup(engine::ObjHdr* o) {
    u8* raw = reinterpret_cast<u8*>(o);
    auto& tracker = *reinterpret_cast<bep<FeedbackTracker>*>(raw + 0x4c);
    if (!tracker) {
        auto* t = static_cast<FeedbackTracker*>(mem::alloc(sizeof(FeedbackTracker)));
        feedback_tracker_construct(t);
        tracker = t;
    }
    *reinterpret_cast<bep<void>*>(raw + 0x30) = reinterpret_cast<void*>(feedback_handle_end);
    if (!(u16(o->state) & 4)) return;
    auto* owner = reinterpret_cast<engine::Obj*>(o)->owner.get();
    if (owner && (u16(owner->state) & 1)) return;
    *reinterpret_cast<bep<void>*>(raw + 0x2c) = reinterpret_cast<void*>(feedback_handle_run);
    if (*reinterpret_cast<be<s16>*>(raw + 0x2a) < 0) return;
    feedback_frame(tracker.get());
}

}
