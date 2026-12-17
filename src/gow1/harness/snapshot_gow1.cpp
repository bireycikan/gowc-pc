#include "gow1/harness/snapshot_gow1.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "engine/platform/movie.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/game/game_object.h"
#include "gow1/game/level_system.h"
#include "gow1/game/player.h"
#include "gow1/game/script_entities.h"
#include "gow1/harness/harness_gow1.h"
#include "gow1/render/screen_fade.h"
#include "gow1/rope/creature.h"
#include "gowc/types.h"
#include "platform/harness/harness.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::be<gowc::u32> g_hero_cam;
extern gowc::u8 g_0053b060[0x118];
extern gowc::u8 g_0069e5f4[0x60];
}

namespace gowc::game {
struct MusicPlayer;
MusicPlayer* music_player();
void music_player_set_mix(f32 fade, MusicPlayer* p, u32 mix);
s32 game_save_to(u8* image, u32 size);
void game_flow_start_bonus();
void game_flow_continue();
void death_timer_clear();
void script_movie_cancel();
}

namespace gowc::harness {
namespace {

constexpr u32 kGow1SaveSize = 0x14000u;
constexpr u32 kGow1SaveMagic = 0xcafebad1u;
constexpr u32 kGow1ChecksumWords = 0x4fffu;
constexpr u32 kGow1ChecksumOffset = 0x13ffcu;

alignas(16) u8 g_snapshot_stage[kGow1SaveSize];

template <class T>
const T& at_c(const void* base, u32 off) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + off);
}
template <class T>
T& at(void* base, u32 off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

std::string bounded_str(const char* s, size_t cap) {
    if (!s) return {};
    size_t n = 0;
    while (n < cap && s[n] != '\0') ++n;
    return std::string(s, n);
}

bool movie_active() { return s32(media::g_movie.stage) != 0; }

s32 current_flow_state() { return s32(at_c<be<s32>>(g_0053b060, 0x20)); }

u32 compute_save_checksum(const u8* buf) {
    const auto* w = reinterpret_cast<const be<u32>*>(buf);
    u32 sum = 0;
    for (u32 i = 0; i < kGow1ChecksumWords; ++i) sum += u32(w[i]);
    return sum;
}

bool verify_save_checksum(const u8* buf) {
    const u32 stored = u32(at_c<be<u32>>(buf, kGow1ChecksumOffset));
    return stored == 0u || stored == compute_save_checksum(buf);
}

struct SavedHeaderInfo {
    s32 hero_costume = 0;
    std::string slots[2];
    u8 flags[2] = {0, 0};
    std::string primary_level;
};

SavedHeaderInfo parse_saved_header(const u8* buf) {
    SavedHeaderInfo info;
    info.hero_costume = s32(at_c<be<s32>>(buf, 4));
    info.slots[0] = bounded_str(reinterpret_cast<const char*>(buf + 8), 10);
    info.flags[0] = buf[18];
    info.slots[1] = bounded_str(reinterpret_cast<const char*>(buf + 19), 10);
    info.flags[1] = buf[29];
    if (!info.slots[0].empty() && info.flags[0] != 0) info.primary_level = info.slots[0];
    else if (!info.slots[1].empty() && info.flags[1] != 0) info.primary_level = info.slots[1];
    else if (!info.slots[0].empty()) info.primary_level = info.slots[0];
    else info.primary_level = info.slots[1];
    return info;
}

std::string current_level_name() {
    const game::LevelSystem& ls = game::g_level_system;
    std::string active_shell;
    std::string fallback_active;
    std::string fallback_loaded;
    for (int i = 0; i < 2; ++i) {
        const game::LevelSlot* s = ls.levels[i].get();
        if (!s) continue;
        const u32 fl = u32(s->flags);
        if (!(fl & game::kSlotLoading)) continue;
        const std::string nm = bounded_str(s->name, sizeof(s->name));
        if (nm.empty()) continue;
        const bool wact = s->level && (u16(s->level->hdr.state) & engine::kObjStateActive) != 0;
        if (wact) {
            if (sdk::stricmp(nm.c_str(), "R_Shell") != 0) return nm;
            if (active_shell.empty()) active_shell = nm;
        } else if ((fl & game::kSlotActive) && fallback_active.empty()) {
            fallback_active = nm;
        } else if ((fl & game::kSlotLoaded) && fallback_loaded.empty()) {
            fallback_loaded = nm;
        }
    }
    if (!active_shell.empty()) return active_shell;
    if (!fallback_active.empty()) return fallback_active;
    return fallback_loaded;
}

void cmd_snapshot_save(const Args& in, Reply& out) {
    const std::string path = in.str("path");
    if (path.empty()) {
        out.fail("snapshot_save requires path");
        return;
    }
    if (movie_active()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    if (current_flow_state() != 11) {
        out.fail("snapshot_save requires playing state (flow_state 11), currently " +
                 std::to_string(current_flow_state()));
        return;
    }
    auto* ctl = ptr<game::PlayerCtl>(u32(g_player_obj));
    rope::Creature* cr = ctl ? ctl->creature.get() : nullptr;
    engine::Instance* inst = cr ? cr->instance.get() : nullptr;
    if (!ctl || !cr || !inst) {
        out.fail("no hero present");
        return;
    }
    if (!game::g_game_statics.game) {
        out.fail("game object not initialized");
        return;
    }
    if (!game::music_player()) {
        out.fail("music player not initialized");
        return;
    }
    if (!game::g_level_system.levels[0] || !game::g_level_system.levels[1]) {
        out.fail("level system not initialized");
        return;
    }
    u8* cam = ptr<u8>(u32(g_hero_cam));
    const u32 cam_def = cam ? u32(at_c<be<u32>>(cam, 0x50)) : 0u;
    if (!cam || cam_def == 0u || !g_006cffd0[engine::kClassInstance] ||
        u32(at_c<be<u32>>(ptr<u8>(cam_def), 0x18)) == 0u) {
        out.fail("hero camera not ready for snapshot save");
        return;
    }

    const engine::Mat4 m = inst->local;
    std::memcpy(reinterpret_cast<u8*>(cr) + 8, &m, sizeof(m));

    std::memset(g_snapshot_stage, 0, sizeof(g_snapshot_stage));
    const s32 bytes = game::game_save_to(g_snapshot_stage, kGow1SaveSize - 4u);
    if (bytes <= 0) {
        out.fail("snapshot_save failed (save buffer full or stream error)");
        return;
    }
    at<be<u32>>(g_snapshot_stage, kGow1ChecksumOffset) = compute_save_checksum(g_snapshot_stage);

    std::FILE* fp = std::fopen(path.c_str(), "wb");
    if (!fp) {
        out.fail("snapshot_save could not open output file: " + path);
        return;
    }
    const size_t written = std::fwrite(g_snapshot_stage, 1, sizeof(g_snapshot_stage), fp);
    const int closed = std::fclose(fp);
    if (written != sizeof(g_snapshot_stage) || closed != 0) {
        out.fail("snapshot_save failed writing output file: " + path);
        return;
    }

    const SavedHeaderInfo hdr = parse_saved_header(g_snapshot_stage);
    std::vector<std::string> slots = {hdr.slots[0], hdr.slots[1]};
    out.set_str("path", path);
    out.set_int("bytes", bytes);
    out.set_int("file_bytes", kGow1SaveSize);
    out.set_str("level", hdr.primary_level.empty() ? current_level_name() : hdr.primary_level);
    out.set_raw("slots", json_array(slots));
    out.set_int("hero_costume", hdr.hero_costume);
}

void cmd_snapshot_load(const Args& in, Reply& out) {
    const std::string path = in.str("path");
    if (path.empty()) {
        out.fail("snapshot_load requires path");
        return;
    }
    if (movie_active()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    const s32 flow = current_flow_state();
    if (flow != 3 && flow != 11 && flow != 12 && flow != 14) {
        out.fail("snapshot_load requires menu, playing, pause, or death state (3/11/12/14), currently " +
                 std::to_string(flow));
        return;
    }
    if (!game::g_game_statics.game || !game::music_player() ||
        !game::g_level_system.levels[0] || !game::g_level_system.levels[1]) {
        out.fail("game systems not initialized");
        return;
    }
    if (s32(game::g_level_system.count) > 24) {
        out.fail("level queue is full (count " + std::to_string(s32(game::g_level_system.count)) + ")");
        return;
    }

    std::FILE* fp = std::fopen(path.c_str(), "rb");
    if (!fp) {
        out.fail("snapshot_load could not open file: " + path);
        return;
    }
    const size_t got = std::fread(g_snapshot_stage, 1, sizeof(g_snapshot_stage), fp);
    const int extra = std::fgetc(fp);
    std::fclose(fp);
    if (got != sizeof(g_snapshot_stage) || extra != EOF) {
        out.fail("snapshot file must be exactly " + std::to_string(kGow1SaveSize) + " bytes (got " +
                 std::to_string(got) + ")");
        return;
    }
    const u32 magic = u32(at_c<be<u32>>(g_snapshot_stage, 0));
    if (magic != kGow1SaveMagic) {
        out.fail("invalid GOW1 snapshot magic (expected 0xcafebad1)");
        return;
    }
    if (!verify_save_checksum(g_snapshot_stage)) {
        out.fail("GOW1 snapshot checksum mismatch");
        return;
    }
    const SavedHeaderInfo hdr = parse_saved_header(g_snapshot_stage);
    if (hdr.primary_level.empty()) {
        out.fail("GOW1 snapshot contains no level slot names");
        return;
    }

    std::memcpy(game::g_save_data_buffer, g_snapshot_stage, sizeof(g_snapshot_stage));
    gow1_clear_pending_motion();
    gow1_level_load_clear();

    const char* mode = "playing_load";
    if (flow == 3) {
        if (hdr.hero_costume >= 0 && hdr.hero_costume <= 15) {
            at<be<u32>>(game::g_game_statics.game.get(), 0x1c4) = u32(hdr.hero_costume);
        }
        at<be<u32>>(g_0053b060, 0xcc) = 0u;
        at<be<u32>>(g_0053b060, 0xc4) = 1u;
        game::game_flow_start_bonus();
        mode = "menu_load";
    } else {
        if (flow == 12) {
            at<be<u32>>(game::g_game_statics.game.get(), 0x1bc) = u32(at_c<be<u32>>(g_0053b060, 0x28));
        } else if (flow == 14) {
            game::death_timer_clear();
            auto& fade_keys = *reinterpret_cast<render::FadeKeys*>(g_0069e5f4);
            fade_keys.total = 0.0f;
            render::FadeOutput& fo = render::fade_output();
            fo.time = -1.0f;
            fo.state = 0u;
            fo.request = 0;
            fo.dirty = 1u;
            if (auto* mp = game::music_player()) game::music_player_set_mix(1.0f, mp, 0);
        }
        game::script_movie_cancel();
        game::game_flow_continue();
        at<be<u32>>(g_0053b060, 0xc4) = 1u;
    }

    std::vector<std::string> slots = {hdr.slots[0], hdr.slots[1]};
    out.set_bool("loading", true);
    out.set_str("mode", mode);
    out.set_int("from_flow_state", flow);
    out.set_str("level", hdr.primary_level);
    out.set_raw("slots", json_array(slots));
    out.set_int("hero_costume", hdr.hero_costume);
}

}

void register_snapshot_commands() {
    add_command("snapshot_save", Where::kGameThread, cmd_snapshot_save,
                "save a full GOW1 save-image snapshot (0x14000 bytes, DATA*.BIN format) to {path}");
    add_command("snapshot_load", Where::kGameThread, cmd_snapshot_load,
                "load a GOW1 save-image snapshot from {path} via the loaded-save restore path (menu or playing)");
}

}
