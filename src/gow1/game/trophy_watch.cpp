#include <cstring>

#include "gow1/engine/object.h"
#include "gow1/system/trophy.h"
#include "sdk/libc/libc.h"

extern "C" gowc::u8 g_0053aaa4[0x294];

namespace gowc::game {

struct TrophyWatch {
    be<s32> roller_a;            // 0x00
    be<s32> roller_b;            // 0x04
    be<s32> necklace_cam;        // 0x08
    bep<void> last_instance;     // 0x0c
    be<u32> last_type;           // 0x10
    bep<const char> last_name;   // 0x14
    be<f32> oracle_start;        // 0x18
    u8 oracle_on;                // 0x1c
    u8 _1d[3];
};
GOWC_SIZE(TrophyWatch, 0x20);
TrophyWatch g_trophy_watch;      // @gow1 00562640

namespace {
constexpr u32 kMsgTouch = 0x408;
constexpr u32 kMsgReset = 0x7c;
}

// @gow1 000fe370
void trophy_watch_reset() {
    TrophyWatch& w = g_trophy_watch;
    w.necklace_cam = 0;
    w.roller_a = 0;
    w.roller_b = 0;
}

// @gow1 000fe350
void trophy_hook_place(void*, const char*) {}
// @gow1 000fe358
void trophy_hook_flash(s32, f32) {}
// @gow1 000fe35c
void trophy_hook_a2820(s32) {}
// @gow1 000fe360
void trophy_hook_flash3(s32, f32, s32) {}

// @gow1 000fe388
void trophy_foe_done(const char* name) {
    if (!name) return;
    if (sdk::strnicmp(name, "goSAT", 5) == 0) {
        platform::trophy_unlock(7);
        return;
    }
    if (sdk::strnicmp(name, "goNya", 5) == 0) platform::trophy_unlock(0x10);
}

// @gow1 000fe430
void trophy_game_end(s32 how, s32, s32 play_time) {
    if (how == 1) {
        platform::trophy_unlock(0x21);
        return;
    }
    if (how == 2) return;
    platform::trophy_unlock(0x1f);
    if (play_time <= 17999) platform::trophy_unlock(0x22);
}

// @gow1 000fe4a4
void trophy_movie(const char* name) {
    if (sdk::strnicmp(name, "p01Mp01", 7) == 0) {
        platform::trophy_unlock(0xe);
        return;
    }
    if (sdk::strnicmp(name, "Bonus16", 7) == 0) platform::trophy_unlock(0x1d);
}

// @gow1 000fe52c
void trophy_camera(const char* volume) {
    if (!volume) return;
    if (sdk::strnicmp(volume, "camFancyBox", 10) == 0) platform::trophy_unlock(0x1b);
    TrophyWatch& w = g_trophy_watch;
    if (sdk::stricmp(volume, "NecklaceCam") == 0) {
        w.necklace_cam = 1;
        return;
    }
    if (s32(w.necklace_cam) == 1 && sdk::stricmp(volume, "ResetCam") == 0) {
        w.necklace_cam = 2;
        platform::trophy_unlock(0xb);
        return;
    }
    w.necklace_cam = 2;
}

// @gow1 000fe830
void trophy_checkpoint(const char* handler, const char* level) {
    if (std::strcmp("lever-VisCheck", handler) == 0 && sdk::stricmp("pand02c", level) == 0) platform::trophy_unlock(0xf);
}

// @gow1 000fe8a8
void trophy_watch_message(void* instance, const void* msg) {
    if (!instance || !msg) return;
    TrophyWatch& w = g_trophy_watch;
    const u32 type = *static_cast<const be<u16>*>(msg);
    if (instance == w.last_instance.get() && type == u32(w.last_type)) return;
    w.last_instance = instance;
    w.last_type = type;
    auto* in = static_cast<engine::Obj*>(instance);
    const char* name = reinterpret_cast<const char*>(in->def.get()) + 0xc;
    w.last_name = name;
    bool landed = false;
    bool blood = false;
    if (type != kMsgTouch) {
        if (type != kMsgReset) return;
        landed = sdk::stricmp(name, "gorockland") == 0 || sdk::stricmp(name, "gorundust") == 0;
        blood = sdk::stricmp(name, "gosklblood") == 0;
    }

    const s32 a = w.roller_a;
    if (a == 1) {
        if (type == kMsgTouch) {
            if (sdk::stricmp(name, "godeathroller04") == 0) w.roller_a = 2;
        } else if (type == kMsgReset) {
            if (blood) w.roller_a = 4;
            else if (landed) w.roller_a = 0;
        }
    } else if (a < 2) {
        if (a == 0 && type == kMsgTouch && sdk::stricmp(name, "godeathroller01") == 0) w.roller_a = 1;
    } else if (a == 2) {
        if (type == kMsgTouch) {
            if (sdk::stricmp(name, "godeathroller04") != 0) w.roller_a = 1;
        } else if (type == kMsgReset) {
            if (blood) {
                w.roller_a = 4;
            } else if (landed) {
                w.roller_a = 3;
                platform::trophy_unlock(0x20);
            }
        }
    } else if (a == 4) {
        if (type == kMsgReset && landed) w.roller_a = 0;
    }

    const s32 b = w.roller_b;
    const u32 last = w.last_type;
    if (b == 1) {
        if (last == kMsgTouch) {
            if (sdk::stricmp(w.last_name.get(), "godeathroller010") == 0) w.roller_b = 2;
        } else if (last == kMsgReset) {
            if (blood) w.roller_b = 4;
            else if (landed) w.roller_b = 0;
        }
    } else if (b < 2) {
        if (b == 0 && last == kMsgTouch && sdk::stricmp(w.last_name.get(), "godeathroller07") == 0) w.roller_b = 1;
    } else if (b == 2) {
        if (last == kMsgTouch) {
            if (sdk::stricmp(w.last_name.get(), "godeathroller010") != 0) w.roller_b = 1;
        } else if (last == kMsgReset) {
            if (blood) {
                w.roller_b = 4;
            } else if (landed) {
                w.roller_b = 3;
                platform::trophy_unlock(0x20);
            }
        }
    } else if (b == 4) {
        if (last == kMsgReset && landed) w.roller_b = 0;
    }
}


// @gow1 000fec44
void trophy_watch_trigger(const char* object, const char* trigger) {
    using sdk::stricmp;
    using sdk::strnicmp;
    if (!trigger || !object) return;
    auto on = [&](const char* t, u32 n) { return strnicmp(trigger, t, n) == 0; };
    auto is = [&](const char* o, u32 n) { return strnicmp(object, o, n) == 0; };
    const bool door = on("SNDGrpDMCDoorLoop-LoopOff", 0x18);
    if (door && is("goMin", 5)) {
        platform::trophy_unlock(6);
        return;
    }
    if (on("DMCCamOffGroup-VisIdleOn", 0x17)) {
        if (is("goCEP1", 6)) platform::trophy_unlock(8);
        else if (stricmp(object, "gocea") == 0) platform::trophy_unlock(8);
        return;
    }
    if (on("MusicGrpDes3C1-SoundControllerStop", 0x21) && is("goSIR", 5)) {
        platform::trophy_unlock(9);
        return;
    }
    if (door && is("goCNM", 5)) {
        platform::trophy_unlock(10);
        return;
    }
    if (on("FinalMpegStuff-VisMinoDeao", 0x19) && is("goHERO", 6)) {
        platform::trophy_unlock(0x18);
        return;
    }
    if (on("deadWifeyTF-main-wifeySuccess", 0x1c) && is("goHERO", 6)) {
        platform::trophy_unlock(0x1a);
        return;
    }
    if (on("Semo10movie-playMovie", 0x14) && is("goBA2", 5)) {
        platform::trophy_unlock(0x19);
        return;
    }
    if (on("XFCcaptainCSM-main-r2", 0x15) && is("gohero", 6)) {
        platform::trophy_unlock(0x17);
        return;
    }
    if (on("bedShake-main-mini1win853", 0x15) && is("goaoxpt", 6)) {
        platform::trophy_unlock(0xc);
        return;
    }
    if (on("loadHDES01G-vol1-loadForWarp", 0x1b) && is("gohero", 5)) {
        platform::trophy_unlock(0x11);
        return;
    }
    if (on("neptune-AnimThrow", 0x10) && is("gohero", 5)) {
        platform::trophy_unlock(0xe);
        return;
    }
    TrophyWatch& w = g_trophy_watch;
    const f32 play_time = *reinterpret_cast<const be<f32>*>(g_0053aaa4 + 0x4c);
    if (on("TIMERoracl-startTimer", 0x15) && is("gohero", 5)) {
        w.oracle_on = 0;
        w.oracle_start = play_time;
        return;
    }
    if (on("oraclPuzzle-saveOraclTrig-saveOrcle", 0x13) && is("gohero", 5)) {
        w.oracle_on = 1;
        return;
    }
    if (on("TIMERoracl-stopTimer", 0x13) && is("gohero", 5)) {
        if (w.oracle_on != 0 && play_time - f32(w.oracle_start) < 60.0f) platform::trophy_unlock(0xd);
        w.oracle_on = 0;
    }
}

}
