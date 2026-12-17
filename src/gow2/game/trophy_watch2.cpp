#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::u8 g_0058e340[0x10];
extern gowc::be<gowc::s32> g_00576768;
extern gowc::u8 g_005775b8[0x48];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_0057664c[2];
}

namespace gowc::platform { void trophy_unlock(s32 id); }   // 0x148340

namespace gowc::game {

namespace {
be<u64>& story_flags() { return *reinterpret_cast<be<u64>*>(g_005775b8 + 0x40); }
}

// @gow2 00089e88
u32 story_flag_test2(void*, u32 bit) { return u32((u64(story_flags()) >> bit) & 1); }

// @gow2 00089e9c
void story_flag_set2(void*, u32 bit) { story_flags() = u64(story_flags()) | (u64(1) << bit); }

// @gow2 00148a3c
void trophy_prompt2(s32 id, f32) {
    switch (id) {
    case 0x7a: platform::trophy_unlock(0x17); return;
    case 0x86: platform::trophy_unlock(0x16); return;
    case 0xb8: platform::trophy_unlock(6); return;
    case 0xd4: platform::trophy_unlock(4); return;
    case 0x103: platform::trophy_unlock(5); return;
    case 0x106: platform::trophy_unlock(2); return;
    default: return;
    }
}

// @gow2 00148954
const char* world_level_name2() {
    engine::ObjClass* w = engine::world_class();
    if (u8* wl = ptr<u8>(w->vt->slot_48(w))) return ptr<const char>(*reinterpret_cast<be<u32>*>(wl + 0x34) + 0x38);
    return "";
}

// @gow2 00148d48
void trophy_watch_trigger2(const char* object, const char* trigger) {
    using sdk::stricmp;
    using sdk::strnicmp;
    if (!trigger || !object) return;
    auto on = [&](const char* t, u32 n) { return strnicmp(trigger, t, n) == 0; };
    auto is = [&](const char* o, u32 n) { return strnicmp(object, o, n) == 0; };
    if (on("SNDEvtTrapped", 0xc) && is("gopegasus", 8)) return platform::trophy_unlock(8);
    if (on("HadesCover-CDon", 0xf) && is("gohero", 5)) return platform::trophy_unlock(9);
    if (on("Atlas220CamsRockBattleeXit", 0x19) && is("gorock01", 8)) return platform::trophy_unlock(0xa);
    if (on("cdHullDoorBlockerDuringFight-VisOff", 0x24) && is("gohero", 5)) return platform::trophy_unlock(0xb);
    if (on("IcewallExit-anim-IceMeltAnimator", 0x1f) && is("gohero", 5)) return platform::trophy_unlock(0xc);
    if (on("bridgePillarSplitEnd-AnimatorFwd", 0x14) && is("gohero", 5)) return platform::trophy_unlock(0xf);
    if (on("StairWellGrp-DestructionSensor1", 0x1e) && is("gonewmeddoorbreak01", 0x12))
        return platform::trophy_unlock(0x1c);
    auto& start = *reinterpret_cast<be<s32>*>(g_0058e340);
    if (stricmp(trigger, "Part1StartZone-entityZone-EntrySensor1") == 0) {
        start = s32(g_00576768);
        return;
    }
    if (stricmp(trigger, "SavePointBaa") == 0 && s32(g_00576768) - s32(start) <= 0x257) platform::trophy_unlock(0x21);
}

// @gow2 00149244
void trophy_check_passive_targets2(void* o) {
    if (!o) return;
    if (!story_flag_test2(o, 0x3d)) return;
    if (!story_flag_test2(o, 0x3c)) return;
    if (!story_flag_test2(o, 0x3e)) return;
    platform::trophy_unlock(0x22);
}

// @gow2 00149414
// @lib gow2 00373250 strnicmp
void trophy_watch_message2(void* instance, const void* msg) {
    if (!instance || !msg) return;
    auto& last_instance = *reinterpret_cast<be<u32>*>(g_0058e340 + 4);
    auto& last_type = *reinterpret_cast<be<u32>*>(g_0058e340 + 8);
    auto& last_name = *reinterpret_cast<be<u32>*>(g_0058e340 + 0xc);
    const u32 type = *static_cast<const be<u16>*>(msg);
    if (addr_of(instance) == u32(last_instance) && type == u32(last_type)) return;
    last_instance = addr_of(instance);
    last_type = type;
    u8* def = ptr<u8>(*reinterpret_cast<be<u32>*>(static_cast<u8*>(instance) + 0x1c));
    last_name = addr_of(def) + 8;
    world_level_name2();
    if (u32(last_type) != 0x3fb) return;
    if (sdk::strnicmp(ptr<const char>(u32(last_name)), "gopassivetarget", 0xf) != 0) return;
    if (*reinterpret_cast<be<u16>*>(def + 0x20) != 0xf4) return;
    void* o = ptr<void>(u32(g_00577968));
    if (!o) return;
    story_flag_set2(o, 0x3e);
    trophy_check_passive_targets2(o);
}

// @gow2 0014934c
// @lib gow2 00373190 stricmp
void trophy_camera2(const char* volume) {
    auto live = [](u32 rec) { return rec != 0 && (u32(*ptr<be<u32>>(rec + 0x24)) & 2) != 0; };
    u32 lvl = 0;
    if (live(g_0057664c[0])) lvl = g_0057664c[0];
    else if (live(g_0057664c[1])) lvl = g_0057664c[1];
    if (sdk::stricmp(volume, "CCDMCDown") != 0 || !lvl) return;
    if (sdk::stricmp(ptr<const char>(lvl), "spir40") == 0) platform::trophy_unlock(0x18);
}

// @gow2 00148b0c
// @lib gow2 00373250 strnicmp
void trophy_checkpoint2(const char* handler, const char* level) {
    if (sdk::strnicmp("Rm01Checkpoint-EntrySensor1", handler, 0x1b) == 0 && sdk::strnicmp("bog220", level, 6) == 0) {
        platform::trophy_unlock(0xf);
        return;
    }
    if (sdk::strnicmp("TTDownWobble-templeWinCheckpoint", handler, 0x1e) == 0 && sdk::strnicmp("bog20", level, 5) == 0) {
        platform::trophy_unlock(0xe);
        return;
    }
    if (sdk::strnicmp("Pal05CCSillyDMC-CCoff", handler, 0x14) == 0 && sdk::strnicmp("pal05", level, 5) == 0)
        platform::trophy_unlock(0xb);
}

}
