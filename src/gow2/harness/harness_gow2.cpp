#include "platform/harness/harness.h"

#include <algorithm>
#include <bit>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "engine/game/obj_handles.h"
#include "engine/mem/heap.h"
#include "engine/platform/movie.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/engine/script_vm.h"
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#include "gow1/engine/system21.h"
#pragma clang diagnostic pop
#include "gow1/game/actor.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/script_handlers.h"
#include "gow1/platform/media.h"
#include "gow2/game/follow_cam2.h"
#include "gow2/game/level_system2.h"
#include "gow2/harness/harness_gow2.h"
#include "gow2/harness/snapshot_gow2.h"
#include "gowc/types.h"

extern "C" {
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00576730;
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00577518;

extern gowc::be<gowc::s32> g_00577de8;
extern gowc::be<gowc::u32> g_008223e4;
extern gowc::be<gowc::s32> g_00576758[3];
extern gowc::u8 g_005436a0[0x78];           // +0x50
extern gowc::u8 g_00543448[0x58];           // +0x00
extern gowc::be<gowc::u32> g_00576830;
extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::u32> g_00577e28;
extern gowc::be<gowc::u32> g_00577e8c;
extern gowc::be<gowc::u32> g_00577e1c;
extern gowc::be<gowc::u32> g_00577e54;
extern gowc::be<gowc::u32> g_00577e5c;
extern gowc::be<gowc::u32> g_00577e04;
extern gowc::be<gowc::u32> g_00577d8c;
extern gowc::be<gowc::u32> g_0058b930;
extern gowc::be<gowc::f32> g_00577e0c[3];
extern gowc::be<gowc::f32> g_00577e18;
extern gowc::be<gowc::u32> g_00577e48;

extern gowc::be<gowc::u32> g_007f0c40;
extern gowc::be<gowc::u32> g_007f0c44;
extern gowc::be<gowc::f32> g_007f0c4c;
extern gowc::be<gowc::s32> g_0056b90c;
extern gowc::u8 g_005751e8[0x18];
extern gowc::u8 g_006b9f0c[0x10];
extern gowc::be<gowc::u32> g_0058cd94;
extern gowc::be<gowc::u32> g_005751a8;

extern gowc::be<gowc::f32> g_00575268;
extern gowc::be<gowc::u32> g_00575200[15];
extern gowc::u8 g_005706cc[];
extern gowc::u8 g_0058cabc[];
extern gowc::u8 g_005708f0[0x188c];
extern gowc::u8 g_0057217c[0x3008];

extern gowc::u8 g_00581920[0xa000];
extern gowc::be<gowc::s32> g_0058b920;
extern gowc::be<gowc::s32> g_0054ed04;
}

namespace gowc::engine {
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
}

namespace gowc::game {
void hero_warp_queue2(f32 x, f32 y, f32 z, bool has_facing, f32 fx, f32 fz);
void hero_warp_clear2();
bool is_creature_vt2(u32 vt);
const char* level_script_type_name2(const LevelScriptObj* o);
ScriptEntity* script_entity_of2(u32 instance, ListHead** groups_out);          // 0x20694
void script_timer_add2(u32 obj, u32 e, f32 time);                              // 0x191ec
void hero_stats_fill2(u8* p, u32 full);                                        // 0x8db88
void hero_hud_sync2(u8* p);                                                    // 0x89168
void hero_hud_counts2(u8* p);                                                  // 0x89530
void hero_items_frame2(u32 player);                                            // 0x8d340
void game_prompts_redraw2(u32 g);                                              // 0x31bc0
s32 gbl_level_index2(const char* name, be<u32>* hash_out);                     // 0x443ec
void game_levels_start2(const char* a, const char* b, s32 arg);                // 0x40418
void level_start2(u32 arg, u32 front_end);                                     // 0xb8380
void game_hud_drop2();                                                         // 0xb46dc
void game_flow_level_restart2();                                               // 0xb6308
void game_flow_continue2();                                                    // 0xb87f0
void display_hold2(u32 v);                                                     // 0x267bc4
void death_timer_clear2();                                                     // 0xb65e4
void music_player_set_mix2(f32 fade, void* player, u32 mix);                   // 0xcb810
void fade_colour_set2(f32 r, f32 g, f32 b, f32 a);                             // 0xb3df8
void script_start_reset2(u32 v);                                               // 0x1a04c
void movie_play2(const char* name, s32 mode, u32 wait);                        // 0x1efcc
}

namespace gowc::harness {
namespace {

using namespace gowc;

template <class T>
const T& at_c(const void* base, u32 off) {
    return *reinterpret_cast<const T*>(static_cast<const u8*>(base) + off);
}
template <class T>
T& at_m(void* base, u32 off) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + off);
}

u32 w32(u32 a) { return u32(*ptr<be<u32>>(a)); }

char g_harness_level_name[16];
bool g_harness_level_load_thaw = false;
bool g_harness_level_load_menu = false;

constexpr size_t kMaxGameStrScan = 256;

bool movie_is_playing() { return s32(media::g_movie.stage) != 0; }

bool is_level_loading_state(s32 flow) {
    return flow == 0 || flow == 1 || flow == 4 || flow == 6 || flow == 8 || flow == 9 || flow == 10 ||
           s32(g_0054ed04) >= 0;
}

std::string j_num(double v) {
    if (!std::isfinite(v)) return "null";
    char buf[64];
    std::snprintf(buf, sizeof buf, "%.6g", v);
    return buf;
}

std::string j_int(int64_t v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%lld", static_cast<long long>(v));
    return buf;
}

std::string j_hex(u32 v) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "\"0x%08x\"", v);
    return buf;
}

std::string j_vec3(f32 x, f32 y, f32 z) {
    const double v[3] = {x, y, z};
    return json_array(v, 3);
}

std::string j_cstr(const char* s, size_t max_len = 256) {
    if (!s) return "\"\"";
    size_t n = 0;
    while (n < max_len && s[n] != '\0') ++n;
    return json_quote(std::string(s, n));
}

size_t bounded_strlen(const char* s, size_t cap = kMaxGameStrScan) {
    if (!s) return 0;
    size_t n = 0;
    while (n < cap && s[n] != '\0') ++n;
    return n;
}

bool str_contains_ci(const char* hay, const std::string& needle, size_t max_hay = kMaxGameStrScan) {
    if (needle.empty()) return true;
    if (!hay) return false;
    const size_t hlen = bounded_strlen(hay, max_hay);
    if (needle.size() > hlen) return false;
    for (size_t pos = 0; pos + needle.size() <= hlen; ++pos) {
        size_t i = 0;
        while (i < needle.size() &&
               std::tolower(static_cast<unsigned char>(hay[pos + i])) ==
                   std::tolower(static_cast<unsigned char>(needle[i])))
            ++i;
        if (i == needle.size()) return true;
    }
    return false;
}

bool str_equals_ci(const char* a, const std::string& b, size_t max_a = kMaxGameStrScan) {
    if (!a) return false;
    const size_t alen = bounded_strlen(a, max_a);
    if (alen != b.size()) return false;
    for (size_t i = 0; i < alen; ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
            return false;
    }
    return true;
}

std::string safe_fixed_str(const char* s, size_t cap) {
    if (!s) return "";
    size_t n = 0;
    while (n < cap && s[n] != '\0') ++n;
    return std::string(s, n);
}

f32 gbl_bar_max(u32 table_off, u8 level) {
    u8* glob = ptr<u8>(u32(g_00576790));
    if (!glob) return 0.0f;
    u8* tab_at = glob + table_off;
    const s32 off = s32(u32(at_c<be<u32>>(tab_at, 0)));
    if (off == 0) return 0.0f;
    u8* tab = tab_at + (off >> 12);
    return f32(s16(u16(at_c<be<u16>>(tab, u32(level) * 2))));
}

struct HeroPtrs {
    u8* player = nullptr;
    u8* creature = nullptr;
    u8* node = nullptr;
    bool present() const { return player != nullptr && creature != nullptr && node != nullptr; }
};

HeroPtrs get_hero() {
    HeroPtrs h;
    h.player = ptr<u8>(u32(g_00577968));
    if (!h.player) return h;
    h.creature = ptr<u8>(u32(at_c<be<u32>>(h.player, 4)));
    if (!h.creature) return h;
    h.node = ptr<u8>(u32(at_c<be<u32>>(h.creature, 4)));
    return h;
}

const char* flow_state_name(s32 st) {
    switch (st) {
    case 0: return "boot";
    case 1: return "shell";
    case 2: return "save_check";
    case 3: return "menu";
    case 4: return "new_game";
    case 5: return "load_screen";
    case 6: return "fade_out";
    case 7: return "menu_return";
    case 8: return "hero_wait";
    case 9: return "level_in";
    case 10: return "state10";
    case 11: return "playing";
    case 12: return "paused";
    case 13: return "menu_over_game";
    case 14: return "death";
    case 15: return "results";
    case 16: return "alt_levels";
    case 17: return "save_prompt";
    case 19: return "save_screen";
    case 20: return "save_return";
    default: return "unknown";
    }
}

std::string current_level_name() {
    const game::LevelSystem2& ls = game::level_system2();
    for (int i = 0; i < 2; ++i) {
        const game::LevelSlot2* s = ls.levels[i].get();
        if (!s || s->name[0] == '\0') continue;
        const engine::ObjClass* lv = s->level.get();
        if (lv && (u16(lv->hdr.state) & engine::kObjStateActive)) return safe_fixed_str(s->name, sizeof s->name);
    }
    for (u32 want : {game::kSlot2Started, game::kSlot2Loaded}) {
        for (int i = 0; i < 2; ++i) {
            const game::LevelSlot2* s = ls.levels[i].get();
            if (s && s->name[0] != '\0' && (u32(s->flags) & want)) return safe_fixed_str(s->name, sizeof s->name);
        }
    }
    return "";
}

std::vector<std::string> loaded_level_names() {
    std::vector<std::string> out;
    const game::LevelSystem2& ls = game::level_system2();
    for (int i = 0; i < 2; ++i) {
        const game::LevelSlot2* s = ls.levels[i].get();
        if (s && s->name[0] != '\0' && (u32(s->flags) & (game::kSlot2Loading | game::kSlot2Loaded)))
            out.push_back(safe_fixed_str(s->name, sizeof s->name));
    }
    if (const game::NamedSlot2* z = ls.zone.get();
        z && z->name[0] != '\0' && (u32(z->flags) & (game::kSlot2Loading | game::kSlot2Loaded)))
        out.push_back(safe_fixed_str(z->name, sizeof z->name));
    for (int i = 0; i < 16; ++i) {
        const game::AreaSlot2* a = ls.areas[i].get();
        if (a && a->name[0] != '\0' && (u32(a->flags) & (game::kSlot2Loading | game::kSlot2Loaded)))
            out.push_back(safe_fixed_str(a->name, sizeof a->name));
    }
    return out;
}

std::string build_level_slots_json() {
    const game::LevelSystem2& ls = game::level_system2();
    std::string slots = "[";
    for (int i = 0; i < 2; ++i) {
        if (i > 0) slots += ',';
        const game::LevelSlot2* s = ls.levels[i].get();
        if (!s) {
            slots += "{\"slot\":";
            slots += j_int(i);
            slots += ",\"name\":\"\",\"flags\":\"0x00000000\",\"loading\":false,\"loaded\":false,\"started\":false,\"active\":false,\"arg\":-1}";
            continue;
        }
        const u32 fl = u32(s->flags);
        const engine::ObjClass* lv = s->level.get();
        const bool active = lv && (u16(lv->hdr.state) & engine::kObjStateActive) != 0;
        slots += "{\"slot\":";
        slots += j_int(i);
        slots += ",\"name\":";
        slots += json_quote(safe_fixed_str(s->name, sizeof s->name));
        slots += ",\"flags\":";
        slots += j_hex(fl);
        slots += ",\"loading\":";
        slots += (fl & game::kSlot2Loading) ? "true" : "false";
        slots += ",\"loaded\":";
        slots += (fl & game::kSlot2Loaded) ? "true" : "false";
        slots += ",\"started\":";
        slots += (fl & game::kSlot2Started) ? "true" : "false";
        slots += ",\"active\":";
        slots += active ? "true" : "false";
        slots += ",\"arg\":";
        slots += j_int(s32(s->arg));
        slots += '}';
    }
    slots += ']';
    return slots;
}

template <class F>
bool walk_live_instances(F visit) {
    engine::ObjClass* c1 = engine::obj_class_by_index(engine::kClassInstance);
    if (!c1) return false;
    const u32 c1a = addr_of(c1);
    const u32 arr = w32(c1a + 0x24);
    const u32 bank_count = w32(c1a + 0x40);
    const u32 idx = w32(c1a + 0x44);
    if (!arr || idx >= bank_count) return false;
    const u32 bank_addr = arr + idx * 12;
    const u32 base = w32(bank_addr);
    const u32 cap = w32(bank_addr + 8);
    const u32 slot = w32(c1a + 0xd4);
    if (!base || slot >= cap) return false;
    const u32 k0 = w32(base + slot * 4);
    if (k0 < 4) return true;
    u32 lvl_guard = 0;
    for (u32 k = w32((k0 - 4) + 0x24); k && lvl_guard < 1024; ++lvl_guard) {
        if (k == 8 || k < 0xc) break;
        const u32 lvl = k - 0xc;
        const u32 root_obj = w32(lvl + 0x28);
        if (root_obj) {
            const u32 root = w32(root_obj + 0xb4);
            if (root && w32(root) != root) {
                struct Frame {
                    u32 head, pos;
                };
                Frame stack[32];
                s32 top = 0;
                stack[0] = {root, w32(root)};
                u32 guard = 0;
                while (top >= 0 && ++guard < 65536) {
                    if (!stack[top].pos) break;
                    const u32 in_addr = w32(stack[top].pos + 8);
                    if (in_addr) {
                        visit(ptr<engine::Instance>(in_addr));
                        const u32 kids = w32(in_addr + 0xb4);
                        if (kids && w32(kids) != kids && top < 31) {
                            stack[++top] = {kids, w32(kids)};
                            continue;
                        }
                    }
                    stack[top].pos = w32(stack[top].pos);
                    while (stack[top].pos == stack[top].head) {
                        if (--top < 0) break;
                        stack[top].pos = w32(stack[top].pos);
                    }
                }
            }
        }
        k = w32(k);
    }
    return true;
}

const char* instance_def_name(const engine::Instance* in) {
    if (!in) return "";
    const u32 def = u32(at_c<be<u32>>(in, 0x1c));
    return def ? ptr<const char>(def + 8) : "";
}

void instance_world_pos(const engine::Instance* in, f32 out[3]) {
    const engine::Mat4* m = &in->local;
    if (s16(in->joint) != -1 && u64(in->stamp) != 0) m = &in->world;
    out[0] = m->m[12];
    out[1] = m->m[13];
    out[2] = m->m[14];
}

template <class F>
u32 walk_script_objs(s32 only_rec, F visit) {
    u32 visited = 0;
    for (u32 k = 0; k < 2; ++k) {
        if (only_rec >= 0 && s32(k) != only_rec) continue;
        u8* r = g_0058cabc + 0x7c * k;
        const u32 n = std::min<u32>(u16(at_c<be<u16>>(r, 0x72)), 8192u);
        const u32 list = u32(at_c<be<u32>>(r, 0x74));
        if (!list || n == 0) continue;
        for (u32 i = 0; i < n; ++i) {
            if (const u32 h = u32(ptr<be<u32>>(list)[i])) {
                ++visited;
                visit(k, ptr<game::LevelScriptObj>(h));
            }
        }
    }
    return visited;
}

game::LevelScriptObj* first_script_obj_in_record(u32 rec) {
    if (rec >= 2) return nullptr;
    u8* r = g_0058cabc + 0x7c * rec;
    const u32 n = std::min<u32>(u16(at_c<be<u16>>(r, 0x72)), 8192u);
    const u32 list = u32(at_c<be<u32>>(r, 0x74));
    if (!list || n == 0) return nullptr;
    for (u32 i = 0; i < n; ++i) {
        if (const u32 h = u32(ptr<be<u32>>(list)[i])) return ptr<game::LevelScriptObj>(h);
    }
    return nullptr;
}

struct GlobalVarView {
    be<u32> value;
    be<u32> initial;
    char name[0x10];
    u8 type;
    u8 has_initial;
    u8 _1a[2];
};
GOWC_SIZE(GlobalVarView, 0x1c);

const char* script_type_name(u32 t) {
    switch (t) {
    case engine::kScriptFloat: return "float";
    case engine::kScriptInt: return "int";
    case engine::kScriptBool: return "bool";
    case engine::kScriptString: return "string";
    default: return "unknown";
    }
}

std::string format_typed_script_val(u32 type, u32 raw, bool allow_global_str) {
    switch (type) {
    case engine::kScriptFloat: return j_num(std::bit_cast<f32>(raw));
    case engine::kScriptInt: return j_int(s32(raw));
    case engine::kScriptBool: return raw != 0 ? "true" : "false";
    case engine::kScriptString:
        if (allow_global_str && raw < 0x10) {
            const char* s = reinterpret_cast<const char*>(g_005708f0 + 0x186c + raw);
            return j_cstr(s, 0x10 - raw);
        }
        return j_hex(raw);
    default: return j_int(s32(raw));
    }
}

void reply_typed_script_val(Reply& out, const char* key, u32 type, u32 raw, bool allow_global_str) {
    switch (type) {
    case engine::kScriptFloat: out.set_num(key, std::bit_cast<f32>(raw)); break;
    case engine::kScriptInt: out.set_int(key, s32(raw)); break;
    case engine::kScriptBool: out.set_bool(key, raw != 0); break;
    case engine::kScriptString:
        if (allow_global_str && raw < 0x10) {
            const char* s = reinterpret_cast<const char*>(g_005708f0 + 0x186c + raw);
            out.set_str(key, safe_fixed_str(s, 0x10 - raw));
        } else {
            out.set_hex(key, raw);
        }
        break;
    default: out.set_int(key, s32(raw)); break;
    }
}

void cmd_game_state(const Args&, Reply& out) {
    const game::LevelSystem2& ls = game::level_system2();
    const HeroPtrs h = get_hero();

    out.set_str("game", "gow2");
    out.set_str("level", current_level_name());
    if (const game::NamedSlot2* z = ls.zone.get();
        z && z->name[0] != '\0' && (u32(z->flags) & (game::kSlot2Loading | game::kSlot2Loaded)))
        out.set_str("zone", safe_fixed_str(z->name, sizeof z->name));
    else
        out.set_str("zone", "");
    out.set_raw("loaded_levels", json_array(loaded_level_names()));
    out.set_raw("levels", build_level_slots_json());
    out.set_int("level_queue_count", s32(ls.count));
    out.set_int("level_command", u32(ls.command));

    const s32 flow = s32(g_00577de8);
    const bool game_paused = u32(g_008223e4) != 0;
    const bool controls_locked = s32(g_00576758[0]) != 0;
    const bool hero_ctl_locked = (u32(at_c<be<u32>>(g_005775b8, 0xa0)) & 8u) != 0;
    out.set_int("flow_state", flow);
    out.set_str("flow_state_name", flow_state_name(flow));
    out.set_bool("game_paused", game_paused);
    out.set_bool("controls_locked", controls_locked);
    out.set_bool("hero_ctl_locked", hero_ctl_locked);

    const s32 mstage = s32(media::g_movie.stage);
    const bool mskippable =
        mstage == 11 ? (media::g_movie.skippable != 0 || bool(g_var_movie_skip)) : (mstage != 0 && media::g_movie.skippable != 0);
    out.set_bool("movie_playing", mstage != 0);
    out.set_int("movie_stage", mstage);
    out.set_str("movie_name", mstage != 0 ? safe_fixed_str(media::g_movie.name, sizeof media::g_movie.name) : "");
    out.set_bool("movie_skippable", mskippable);

    const char* menu_name = "";
    switch (flow) {
    case 3:  menu_name = "title"; break;
    case 5:  menu_name = "load"; break;
    case 12: menu_name = "pause"; break;
    case 13: menu_name = "power_up"; break;
    case 14: if (game_paused) menu_name = "death"; break;
    case 15: menu_name = "results"; break;
    case 17:
    case 19: menu_name = "save"; break;
    default: break;
    }
    const bool menu_open = menu_name[0] != '\0';
    const u8* game_obj = ptr<u8>(u32(g_005761f4));
    const bool iface_ready = game_obj && s32(at_c<be<s32>>(game_obj, 0x1fe8)) == 2 &&
                             s32(at_c<be<s32>>(game_obj, 0x304)) == -1;
    const bool info_popup =
        game_obj && ((flow == 13 && u32(at_c<be<u32>>(game_obj, 0x22c)) != 0) ||
                     (flow == 11 && (u32(at_c<be<u32>>(game_obj, 0x1fa4)) != 0 ||
                                     u32(at_c<be<u32>>(game_obj, 0x1fa0)) != 0)));
    out.set_bool("menu_open", menu_open);
    out.set_str("menu_name", menu_name);
    out.set_bool("info_popup", info_popup);

    const bool checkpoint_loading = s32(g_0054ed04) >= 0;
    out.set_num("script_time", f32(g_00575268));
    out.set_int("checkpoint_id", s32(g_0058b920));
    out.set_bool("has_checkpoint", u32(at_c<be<u32>>(g_00581920, 0)) == 0xcafebad4u);
    out.set_bool("checkpoint_loading", checkpoint_loading);

    const f32 engine_left = f32(g_007f0c4c);
    double engine_cover = 0.0;
    if (u32(g_007f0c40) == 0 && u32(g_007f0c44) == 1u) {
        engine_cover = std::clamp(1.0 - s32(g_0056b90c) / 128.0, 0.0, 1.0);
    }
    double script_cover = 0.0;
    const u32 fade_mode = u32(at_c<be<u32>>(g_005751e8, 0x14));
    if (fade_mode != 0) {
        const s32 frame = s32(at_c<be<s32>>(g_005751e8, 0x0c));
        const s32 frames = s32(at_c<be<s32>>(g_005751e8, 0x10));
        double a = frames <= 0 ? 1.0 : std::clamp(double(frame) / frames, 0.0, 1.0);
        if (fade_mode != 1u) a = 1.0 - a;
        script_cover = a;
    }
    double flow_cover = 0.0;
    const f32 flow_a = f32(g_00577e18);
    if (flow == 6) {
        flow_cover = std::clamp(1.0 - double(flow_a), 0.0, 1.0);
    } else if (flow == 4 || flow == 8 || flow == 9) {
        flow_cover = 1.0;
    } else if (flow == 11) {
        if (!u32(g_00577e48) && flow_a > 0.0f) flow_cover = std::clamp(double(flow_a), 0.0, 1.0);
    } else if (flow_a > 0.0f) {
        flow_cover = std::clamp(double(flow_a), 0.0, 1.0);
    }
    double fill_cover = 0.0;
    const f32 fill_a = f32(at_c<be<f32>>(g_006b9f0c, 0xc));
    if (fill_a > 0.0f) fill_cover = std::clamp(double(fill_a), 0.0, 1.0);
    const double cover = std::max({engine_cover, script_cover, flow_cover, fill_cover});
    out.set_num("screen_cover", cover);
    out.set_num("fade_engine", engine_cover);
    out.set_num("fade_engine_left", engine_left);
    out.set_num("fade_script", script_cover);
    out.set_num("fade_flow", flow_cover);

    u8* cam_state = ptr<u8>(u32(g_follow_vols2.state));
    bool camera_blending = false;
    if (cam_state) {
        const u16 cam_mode_state = u16(at_c<be<u16>>(cam_state, 2));
        const f32 cut_blend = f32(at_c<be<f32>>(cam_state, 0xb0));
        const u32 first_b = u32(at_c<be<u32>>(cam_state, 0xa0));
        const u32 last_b = u32(at_c<be<u32>>(cam_state, 0xa8));
        if (cam_mode_state > 1u || cut_blend > 0.0f ||
            (first_b != 0 && last_b != 0 && w32(first_b + 8) != w32(last_b + 8))) {
            camera_blending = true;
        }
    }
    if (const u32 cam_obj = u32(g_0058cd94); cam_obj != 0 && w32(cam_obj + 0xa8) != 0) {
        camera_blending = true;
    }
    out.set_bool("camera_blending", camera_blending);

    engine::Camera* cam = cam_state ? ptr<engine::Camera>(u32(at_c<be<u32>>(cam_state, 8))) : nullptr;
    if (cam) {
        out.set_bool("camera_present", true);
        out.set_raw("camera_pos", j_vec3(cam->local.m[12], cam->local.m[13], cam->local.m[14]));
        out.set_raw("camera_focus",
                    j_vec3(at_c<be<f32>>(cam_state, 0x10), at_c<be<f32>>(cam_state, 0x14), at_c<be<f32>>(cam_state, 0x18)));
        out.set_num("camera_fov", f32(cam->fov));
        out.set_num("camera_fov_base", f32(at_c<be<f32>>(cam_state, 0x40)));
    } else {
        out.set_bool("camera_present", false);
        out.set_raw("camera_pos", j_vec3(0.0f, 0.0f, 0.0f));
        out.set_raw("camera_focus", j_vec3(0.0f, 0.0f, 0.0f));
        out.set_num("camera_fov", 0.0);
    }

    const bool present = h.present();
    const bool hero_alive = present && f32(at_c<be<f32>>(h.creature, 0x170)) > 0.0f;
    const bool ready = flow == 11 && present && mstage == 0 && u32(ls.command) == 0 && s32(ls.count) == 0 &&
                       !checkpoint_loading && iface_ready && engine_left <= 0.0f && cover < 0.02;
    const bool playable =
        ready && hero_alive && !controls_locked && !hero_ctl_locked && !info_popup && !camera_blending;
    out.set_bool("ready", ready);
    out.set_bool("playable", playable);
    out.set_bool("hero_present", present);
    if (present) {
        const u8* c = h.creature;
        out.set_raw("hero_pos", j_vec3(at_c<be<f32>>(c, 0x80), at_c<be<f32>>(c, 0x84), at_c<be<f32>>(c, 0x88)));
        out.set_raw("hero_vel", j_vec3(at_c<be<f32>>(c, 0xe0), at_c<be<f32>>(c, 0xe4), at_c<be<f32>>(c, 0xe8)));
        out.set_raw("hero_facing", j_vec3(-f32(at_c<be<f32>>(c, 0x70)), -f32(at_c<be<f32>>(c, 0x74)), -f32(at_c<be<f32>>(c, 0x78))));
        out.set_num("hero_health", f32(at_c<be<f32>>(c, 0x170)));
        out.set_num("hero_health_max", f32(at_c<be<f32>>(c, 0x174)));
        out.set_hex("hero_state", u32(at_c<be<u32>>(c, 0x168)));
        out.set_hex("hero_flags", u32(at_c<be<u32>>(c, 0x16c)));
        const u8* an = ptr<u8>(u32(at_c<be<u32>>(c, 0x3b0)));
        out.set_hex("hero_move", an ? u32(u16(at_c<be<u16>>(an, 0xd0))) : 0u);
    } else {
        out.set_raw("hero_pos", j_vec3(0.0f, 0.0f, 0.0f));
        out.set_raw("hero_vel", j_vec3(0.0f, 0.0f, 0.0f));
        out.set_raw("hero_facing", j_vec3(0.0f, 0.0f, 0.0f));
        out.set_num("hero_health", 0.0);
        out.set_num("hero_health_max", 0.0);
    }

    out.set_num("hero_magic", f32(at_c<be<f32>>(g_005775b8, 0x60)));
    out.set_num("hero_magic_max", gbl_bar_max(4, g_005775b8[0x87]));
    out.set_int("red_orbs", s32(at_c<be<s32>>(g_005775b8, 0x70)));
    out.set_num("hero_rage", f32(at_c<be<f32>>(g_005775b8, 0x68)));
    out.set_num("hero_bar3", f32(at_c<be<f32>>(g_005775b8, 0x64)));
    out.set_hex("hero_items", u32(at_c<be<u32>>(g_005775b8, 0x54)));
    out.set_hex("hero_state_flags", u32(at_c<be<u32>>(g_005775b8, 0xa0)));
    out.set_int("hero_weapon", g_005775b8[0x94]);
    out.set_int("hero_selected_magic", g_005775b8[0x93]);
    out.set_int("gorgon_eyes", g_005775b8[0x96]);
    out.set_int("phoenix_feathers", g_005775b8[0x97]);

    char lvl_json[256];
    std::snprintf(lvl_json, sizeof lvl_json,
                  "{\"health\":%u,\"magic\":%u,\"bar3\":%u,\"blades\":%u,"
                  "\"poseidon\":%u,\"cronos\":%u,\"typhon\":%u,\"atlas\":%u,"
                  "\"medusa\":%u,\"spear\":%u,\"hammer\":%u,\"olympus\":%u}",
                  u32(g_005775b8[0x86]), u32(g_005775b8[0x87]), u32(g_005775b8[0x88]), u32(g_005775b8[0x89]),
                  u32(g_005775b8[0x8d]), u32(g_005775b8[0x8c]), u32(g_005775b8[0x8e]), u32(g_005775b8[0x8b]),
                  u32(g_005775b8[0x91]), u32(g_005775b8[0x8f]), u32(g_005775b8[0x90]), u32(g_005775b8[0x92]));
    out.set_raw("hero_levels", lvl_json);
}

void cmd_hero_warp(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    if (is_level_loading_state(s32(g_00577de8))) {
        out.fail("cannot warp hero while a level is loading");
        return;
    }
    if (!in.has("x") || !in.has("y") || !in.has("z")) {
        out.fail("hero_warp requires x, y, z");
        return;
    }
    const HeroPtrs h = get_hero();
    if (!h.present()) {
        out.fail("no hero");
        return;
    }
    const double x = in.f64("x", NAN);
    const double y = in.f64("y", NAN);
    const double z = in.f64("z", NAN);
    if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
        out.fail("x, y, z must be finite numbers");
        return;
    }
    const bool has_facing = in.has("fx") || in.has("fz");
    const double fx = in.has("fx") ? in.f64("fx", NAN) : 0.0;
    const double fz = in.has("fz") ? in.f64("fz", NAN) : 0.0;
    if (has_facing && (!std::isfinite(fx) || !std::isfinite(fz))) {
        out.fail("fx, fz must be finite numbers");
        return;
    }

    game::hero_warp_queue2(f32(x), f32(y), f32(z), has_facing, f32(fx), f32(fz));
    const double pos[3] = {x, y, z};
    out.set_raw("hero_pos", json_array(pos, 3));
    if (has_facing) {
        const double fvec[3] = {fx, 0.0, fz};
        out.set_raw("hero_facing", json_array(fvec, 3));
    }
    out.set_bool("queued", true);
}

void cmd_hero_set(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    if (is_level_loading_state(s32(g_00577de8))) {
        out.fail("cannot modify hero while a level is loading");
        return;
    }
    const HeroPtrs h = get_hero();
    if (!h.present()) {
        out.fail("no hero");
        return;
    }
    const bool has_hp = in.has("health");
    const bool has_mp = in.has("magic");
    const bool has_orbs = in.has("red_orbs");
    const bool has_rage = in.has("rage");
    const bool has_items = in.has("items_or");
    const bool has_fill = in.has("fill_all") && in.boolean("fill_all");
    if (!has_hp && !has_mp && !has_orbs && !has_rage && !has_items && !has_fill) {
        out.fail("specify at least one of: health, magic, red_orbs, rage, items_or, fill_all");
        return;
    }

    if (has_fill && (!u32(g_005761f4) || !u32(g_00576790))) {
        out.fail("game globals not ready for fill_all");
        return;
    }
    const double hp_in = has_hp ? in.f64("health", NAN) : 0.0;
    if (has_hp && !std::isfinite(hp_in)) {
        out.fail("health must be finite");
        return;
    }
    const double mp_in = has_mp ? in.f64("magic", NAN) : 0.0;
    if (has_mp && !std::isfinite(mp_in)) {
        out.fail("magic must be finite");
        return;
    }
    const double rage_in = has_rage ? in.f64("rage", NAN) : 0.0;
    if (has_rage && !std::isfinite(rage_in)) {
        out.fail("rage must be finite");
        return;
    }
    const int64_t orbs_in = has_orbs ? in.i64("red_orbs") : 0;
    const u32 items_mask = has_items ? u32(in.i64("items_or")) : 0u;

    if (has_fill) {
        game::hero_stats_fill2(h.player, 1u);
    }
    if (has_hp) {
        engine::actor_set_164(reinterpret_cast<engine::Actor*>(h.creature), f32(hp_in));
    }
    if (has_mp) {
        f32 m = f32(mp_in);
        const f32 cap = gbl_bar_max(4, g_005775b8[0x87]);
        if (m < 0.0f) m = 0.0f;
        if (cap > 0.0f && m > cap) m = cap;
        at_m<be<f32>>(g_005775b8, 0x60) = m;
    }
    if (has_orbs) {
        int64_t orbs = orbs_in;
        if (orbs < 0) orbs = 0;
        if (orbs > 999999) orbs = 999999;
        at_m<be<s32>>(g_005775b8, 0x70) = s32(orbs);
        if (const u32 g = u32(g_005761f4)) {
            if (s32(u32(*ptr<be<u32>>(g + 0x234))) != s32(orbs)) {
                *ptr<be<u32>>(g + 0x234) = u32(s32(orbs));
                *ptr<be<u32>>(g + 0x318) = 2u;
                game::game_prompts_redraw2(g);
            }
        }
        at_m<be<u32>>(g_005775b8, 0xa0) = u32(at_c<be<u32>>(g_005775b8, 0xa0)) | 0x20u;
    }
    if (has_rage) {
        f32 r = f32(rage_in);
        if (r < 0.0f) r = 0.0f;
        if (r > 100.0f) r = 100.0f;
        at_m<be<f32>>(g_005775b8, 0x68) = r;
    }
    if (has_items) {
        const u32 now = u32(at_c<be<u32>>(g_005775b8, 0x54)) | items_mask;
        at_m<be<u32>>(g_005775b8, 0x54) = now;
        if (now & 0x40u) {
            at_m<be<u32>>(h.creature, 0x36c) = u32(at_c<be<u32>>(h.creature, 0x36c)) | 0x40000u;
        }
        if (u32(g_005761f4)) game::hero_hud_sync2(h.player);
    }

    out.set_num("hero_health", f32(at_c<be<f32>>(h.creature, 0x170)));
    out.set_num("hero_health_max", f32(at_c<be<f32>>(h.creature, 0x174)));
    out.set_num("hero_magic", f32(at_c<be<f32>>(g_005775b8, 0x60)));
    out.set_num("hero_magic_max", gbl_bar_max(4, g_005775b8[0x87]));
    out.set_int("red_orbs", s32(at_c<be<s32>>(g_005775b8, 0x70)));
    out.set_num("hero_rage", f32(at_c<be<f32>>(g_005775b8, 0x68)));
    out.set_hex("hero_items", u32(at_c<be<u32>>(g_005775b8, 0x54)));
}

void cmd_hero_upgrade(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    const s32 flow = s32(g_00577de8);
    if (is_level_loading_state(flow)) {
        out.fail("cannot upgrade hero while a level is loading");
        return;
    }
    if (flow != 0xb && flow != 0xc && flow != 0xd) {
        out.fail("hero_upgrade requires playing, paused, or power_up state (flow_state 11/12/13), currently " +
                 std::to_string(flow));
        return;
    }
    const HeroPtrs h = get_hero();
    if (!h.present()) {
        out.fail("no hero");
        return;
    }
    if (!u32(g_005761f4) || !u32(g_00576790)) {
        out.fail("game globals not initialized");
        return;
    }
    const game::LevelSystem2& ls = game::level_system2();
    if (!ls.levels[0] || !ls.items[0]) {
        out.fail("level system not initialized");
        return;
    }

    struct SlotSpec2 {
        const char* key;
        const char* alias;
        u32 level_off;
        u32 count_index;
        int64_t min_lv;
        int64_t max_lv;
    };
    static const SlotSpec2 kSpecs[] = {
        {"blades",   nullptr,     0x89, 0, 0, 5},
        {"atlas",    "earth",     0x8b, 1, 0, 2},
        {"cronos",   "electric",  0x8c, 2, 0, 2},
        {"poseidon", "lightning", 0x8d, 3, 2, 2},
        {"typhon",   "wind",      0x8e, 4, 0, 2},
        {"spear",    "bone",      0x8f, 5, 0, 2},
        {"hammer",   nullptr,     0x90, 6, 0, 2},
        {"medusa",   "euryale",   0x91, 7, 0, 2},
        {"olympus",  nullptr,     0x92, 8, 0, 2},
    };
    constexpr size_t kNumSpecs = sizeof(kSpecs) / sizeof(kSpecs[0]);

    bool present[kNumSpecs] = {};
    u8 target[kNumSpecs] = {};
    bool any = false;
    bool clamped = false;
    for (size_t i = 0; i < kNumSpecs; ++i) {
        const bool has_k = in.has(kSpecs[i].key);
        const bool has_a = kSpecs[i].alias && in.has(kSpecs[i].alias);
        if (has_k && has_a) {
            out.fail(std::string("specify only one of ") + kSpecs[i].key + " or " + kSpecs[i].alias);
            return;
        }
        if (!has_k && !has_a) continue;
        const char* used = has_k ? kSpecs[i].key : kSpecs[i].alias;
        const int64_t raw = in.i64(used, INT64_MIN);
        if (raw == INT64_MIN) {
            out.fail(std::string(used) + " must be an integer");
            return;
        }
        int64_t v = raw;
        if (v < kSpecs[i].min_lv) {
            v = kSpecs[i].min_lv;
            clamped = true;
        } else if (v > kSpecs[i].max_lv) {
            v = kSpecs[i].max_lv;
            clamped = true;
        }
        present[i] = true;
        target[i] = static_cast<u8>(v);
        any = true;
    }
    if (!any) {
        out.fail("hero_upgrade requires at least one of blades, poseidon/lightning, cronos/electric, typhon/wind, "
                 "atlas/earth, medusa/euryale, spear/bone, hammer, olympus");
        return;
    }

    for (size_t i = 0; i < kNumSpecs; ++i) {
        if (!present[i]) continue;
        g_005775b8[kSpecs[i].level_off] = target[i];
        at_m<be<u16>>(g_005775b8, 0x74u + kSpecs[i].count_index * 2u) = 0u;
    }
    game::hero_hud_counts2(h.player);
    at_m<be<u32>>(g_005775b8, 0xa0) = u32(at_c<be<u32>>(g_005775b8, 0xa0)) | 0x20u;
    if (flow == 0xb) {
        game::hero_items_frame2(u32(g_00577968));
    }

    out.set_int("blades_level", u32(g_005775b8[0x89]));
    char lvl_json[256];
    std::snprintf(lvl_json, sizeof lvl_json,
                  "{\"health\":%u,\"magic\":%u,\"bar3\":%u,\"blades\":%u,"
                  "\"poseidon\":%u,\"cronos\":%u,\"typhon\":%u,\"atlas\":%u,"
                  "\"medusa\":%u,\"spear\":%u,\"hammer\":%u,\"olympus\":%u}",
                  u32(g_005775b8[0x86]), u32(g_005775b8[0x87]), u32(g_005775b8[0x88]), u32(g_005775b8[0x89]),
                  u32(g_005775b8[0x8d]), u32(g_005775b8[0x8c]), u32(g_005775b8[0x8e]), u32(g_005775b8[0x8b]),
                  u32(g_005775b8[0x91]), u32(g_005775b8[0x8f]), u32(g_005775b8[0x90]), u32(g_005775b8[0x92]));
    out.set_raw("hero_levels", lvl_json);
    out.set_bool("clamped", clamped);
}

void cmd_instances(const Args& in, Reply& out) {
    const std::string filter = in.str("filter");
    const bool exact = in.boolean("exact", false);
    const bool has_near = in.has("near_hero");
    const double near_r = has_near ? in.f64("near_hero", NAN) : 0.0;
    if (has_near && (!std::isfinite(near_r) || near_r < 0.0)) {
        out.fail("near_hero must be a finite non-negative radius");
        return;
    }
    int64_t limit = in.i64("limit", 100);
    if (limit < 1) limit = 1;
    if (limit > 500) limit = 500;

    const HeroPtrs h = get_hero();
    const bool have_hero = h.present();
    if (has_near && !have_hero) {
        out.fail("no hero for near_hero filter");
        return;
    }
    const f32 hx = have_hero ? f32(at_c<be<f32>>(h.creature, 0x80)) : 0.0f;
    const f32 hy = have_hero ? f32(at_c<be<f32>>(h.creature, 0x84)) : 0.0f;
    const f32 hz = have_hero ? f32(at_c<be<f32>>(h.creature, 0x88)) : 0.0f;

    struct Row {
        engine::Instance* inst;
        const char* name;
        f32 pos[3];
        double dist;
    };
    std::vector<Row> rows;
    rows.reserve(size_t(limit));
    int64_t total = 0;
    const double near_r2 = near_r * near_r;
    const bool ok = walk_live_instances([&](engine::Instance* inst) {
        const char* nm = instance_def_name(inst);
        if (!filter.empty()) {
            if (exact ? !str_equals_ci(nm, filter) : !str_contains_ci(nm, filter)) return;
        }
        f32 pos[3];
        instance_world_pos(inst, pos);
        double dist = 0.0;
        if (have_hero) {
            const double dx = pos[0] - hx, dy = pos[1] - hy, dz = pos[2] - hz;
            const double d2 = dx * dx + dy * dy + dz * dz;
            if (has_near && d2 > near_r2) return;
            dist = std::sqrt(d2);
        }
        ++total;
        if (has_near || static_cast<int64_t>(rows.size()) < limit) {
            rows.push_back({inst, nm, {pos[0], pos[1], pos[2]}, dist});
        }
    });
    if (!ok) {
        out.fail("instance class not initialized");
        return;
    }
    if (has_near) {
        std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.dist < b.dist; });
        if (static_cast<int64_t>(rows.size()) > limit) rows.resize(size_t(limit));
    }

    std::string arr = "[";
    for (size_t i = 0; i < rows.size(); ++i) {
        const Row& r = rows[i];
        const engine::Instance* inst = r.inst;
        if (i > 0) arr += ',';
        arr += "{\"addr\":";
        arr += j_hex(addr_of(inst));
        arr += ",\"name\":";
        arr += j_cstr(r.name, 128);
        arr += ",\"pos\":";
        arr += j_vec3(r.pos[0], r.pos[1], r.pos[2]);
        arr += ",\"local\":";
        arr += j_vec3(inst->local.m[12], inst->local.m[13], inst->local.m[14]);
        arr += ",\"state\":";
        arr += j_hex(u16(inst->state));
        arr += ",\"flags\":";
        arr += j_hex(u32(at_c<be<u32>>(inst, 0xec)));
        arr += ",\"active\":";
        arr += (u16(inst->state) & engine::kObjStateActive) ? "true" : "false";
        if (have_hero) {
            arr += ",\"dist\":";
            arr += j_num(r.dist);
        }
        arr += '}';
    }
    arr += ']';
    out.set_int("total", total);
    out.set_int("shown", static_cast<int64_t>(rows.size()));
    out.set_raw("instances", arr);
}

void cmd_creatures(const Args& in, Reply& out) {
    auto* table = ptr<engine::HandleTable>(u32(g_00577518));
    if (!table) {
        out.fail("handle table not initialized");
        return;
    }
    const std::string filter = in.str("filter");
    const bool all_actors = in.boolean("all_actors", false);
    const bool include_dead = in.boolean("include_dead", false);
    int64_t limit = in.i64("limit", 100);
    if (limit < 1) limit = 1;
    if (limit > 512) limit = 512;

    std::string arr = "[";
    int64_t total = 0;
    int64_t shown = 0;

    for (u32 i = 0; i < 0x200; ++i) {
        const engine::HandleEntry& e = table->entries[i];
        const u32 h = u32(e.handle);
        if ((h & 0xe0000000u) != 0) continue;
        if ((h & 0x1ffu) != i || (h & 0x1ffffe00u) == 0) continue;
        u8* a = static_cast<u8*>(e.obj.get());
        engine::Instance* inst = e.instance.get();
        if (!a || !inst) continue;

        const bool is_cr = game::is_creature_vt2(u32(at_c<be<u32>>(a, 0)));
        if (!all_actors && !is_cr) continue;

        const f32 hp = at_c<be<f32>>(a, 0x170);
        const f32 hp_max = at_c<be<f32>>(a, 0x174);
        if (!all_actors && !include_dead && !(hp > 0.0f)) continue;

        const char* nm = instance_def_name(inst);
        if (!str_contains_ci(nm, filter)) continue;

        ++total;
        if (shown >= limit) continue;
        if (shown++ > 0) arr += ',';

        const u32 flags = at_c<be<u32>>(a, 0x16c);
        const u32 st = at_c<be<u32>>(a, 0x168);
        u32 mv = 0;
        if (is_cr) {
            if (const u8* an = ptr<u8>(u32(at_c<be<u32>>(a, 0x3b0)))) mv = u16(at_c<be<u16>>(an, 0xd0));
        }

        arr += "{\"addr\":";
        arr += j_hex(addr_of(a));
        arr += ",\"instance\":";
        arr += j_hex(addr_of(inst));
        arr += ",\"handle\":";
        arr += j_hex(h);
        arr += ",\"name\":";
        arr += j_cstr(nm, 128);
        arr += ",\"pos\":";
        arr += j_vec3(at_c<be<f32>>(a, 0x80), at_c<be<f32>>(a, 0x84), at_c<be<f32>>(a, 0x88));
        arr += ",\"health\":";
        arr += j_num(hp);
        arr += ",\"health_max\":";
        arr += j_num(hp_max);
        arr += ",\"is_player\":";
        arr += (flags & 0x200000u) ? "true" : "false";
        arr += ",\"is_creature\":";
        arr += is_cr ? "true" : "false";
        arr += ",\"state\":";
        arr += j_hex(st);
        arr += ",\"flags\":";
        arr += j_hex(flags);
        arr += ",\"move\":";
        arr += j_hex(mv);
        arr += '}';
    }
    arr += ']';
    out.set_int("total", total);
    out.set_int("count", shown);
    out.set_raw("creatures", arr);
}

void cmd_scripts(const Args& in, Reply& out) {
    const std::string filter = in.str("filter");
    const s32 only_rec = in.has("record") ? s32(in.i64("record", -1)) : -1;
    if (only_rec < -1 || only_rec > 1) {
        out.fail("record must be 0 or 1");
        return;
    }
    int64_t limit = in.i64("limit", 100);
    if (limit < 1) limit = 1;
    if (limit > 500) limit = 500;

    std::string arr = "[";
    int64_t total = 0;
    int64_t shown = 0;
    const u32 scanned = walk_script_objs(only_rec, [&](u32 rec_idx, game::LevelScriptObj* o) {
        const char* nm = o->name.get();
        if (!str_contains_ci(nm, filter)) return;
        ++total;
        if (shown >= limit) return;
        if (shown++ > 0) arr += ',';

        std::vector<std::string> links;
        const s32 rec_no = s16(o->record);
        if (rec_no == 0 || rec_no == 1) {
            u8* rec = g_0058cabc + 0x7c * rec_no;
            const u32 hs_addr = u32(at_c<be<u32>>(rec, 0x74));
            const u32 cnt = u16(at_c<be<u16>>(rec, 0x72));
            const be<u16>* larr = o->links.get();
            if (hs_addr && larr) {
                const be<u32>* hs = ptr<be<u32>>(hs_addr);
                const s32 lc = s32(u16(o->link_count));
                for (s32 i = 0; i < lc && i < 64; ++i) {
                    const u32 id = u16(larr[i]);
                    const u32 h = id < cnt ? u32(hs[id]) : 0u;
                    const char* ln = h ? ptr<game::LevelScriptObj>(h)->name.get() : nullptr;
                    links.push_back(ln ? safe_fixed_str(ln, 128) : "?");
                }
            }
        }

        const char* inst_nm = "";
        if (const engine::Instance* inst = o->instance.get()) inst_nm = instance_def_name(inst);

        arr += "{\"addr\":";
        arr += j_hex(addr_of(o));
        arr += ",\"record\":";
        arr += j_int(rec_idx);
        arr += ",\"name\":";
        arr += j_cstr(nm, 128);
        arr += ",\"type\":";
        arr += json_quote(game::level_script_type_name2(o));
        arr += ",\"enabled\":";
        arr += j_int(u32(o->enabled.value));
        arr += ",\"enabled_dynamic\":";
        arr += s32(o->enabled.code) != -1 ? "true" : "false";
        arr += ",\"pick\":";
        arr += j_int(u16(o->rec_4c));
        arr += ",\"pos\":";
        arr += j_vec3(o->xform[12], o->xform[13], o->xform[14]);
        arr += ",\"fired_at\":";
        arr += j_num(f32(o->fired_at));
        arr += ",\"instance_name\":";
        arr += j_cstr(inst_nm, 128);
        arr += ",\"links\":";
        arr += json_array(links);
        arr += '}';
    });
    if (scanned == 0) {
        out.fail("no level scripts loaded");
        return;
    }
    arr += ']';
    out.set_int("total", total);
    out.set_raw("scripts", arr);
}

void cmd_script_fire(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    const s32 flow = s32(g_00577de8);
    if (flow != 0xb) {
        out.fail("script_fire requires flow_state playing (11), currently " + std::to_string(flow));
        return;
    }
    const std::string name = in.str("name");
    if (name.empty()) {
        out.fail("script_fire requires name");
        return;
    }
    const double delay = in.f64("delay", 0.0);
    if (!std::isfinite(delay) || delay < 0.0) {
        out.fail("delay must be a finite non-negative number");
        return;
    }
    if (!u32(g_00575200[14])) {
        out.fail("script timer pool not initialized");
        return;
    }
    const auto* timers = reinterpret_cast<const game::ListHead*>(g_005706cc);
    if (!timers->next || !timers->prev) {
        out.fail("script timer list not initialized");
        return;
    }
    const bool use_hero = in.boolean("use_hero", false);
    u32 entity_addr = 0u;
    if (use_hero) {
        const HeroPtrs h = get_hero();
        if (!h.present()) {
            out.fail("use_hero requested but no hero is present");
            return;
        }
        game::ScriptEntity* he = game::script_entity_of2(addr_of(h.node), nullptr);
        if (!he) {
            out.fail("use_hero requested but hero has no script entity");
            return;
        }
        entity_addr = addr_of(he);
    }

    const f32 at_time = f32(g_00575268) + f32(delay);
    std::vector<std::string> fired_names;
    std::string fired_arr = "[";
    walk_script_objs(-1, [&](u32 rec_idx, game::LevelScriptObj* o) {
        const char* nm = o->name.get();
        if (!str_equals_ci(nm, name)) return;
        game::script_timer_add2(addr_of(o), entity_addr, at_time);
        const std::string sname = safe_fixed_str(nm, 128);
        if (!fired_names.empty()) fired_arr += ',';
        fired_arr += "{\"name\":";
        fired_arr += json_quote(sname);
        fired_arr += ",\"addr\":";
        fired_arr += j_hex(addr_of(o));
        fired_arr += ",\"record\":";
        fired_arr += j_int(rec_idx);
        fired_arr += ",\"pick\":";
        fired_arr += j_int(u16(o->rec_4c));
        fired_arr += '}';
        fired_names.push_back(sname);
    });
    if (fired_names.empty()) {
        out.fail("script object not found: " + name);
        return;
    }
    fired_arr += ']';
    out.set_int("fired", static_cast<int64_t>(fired_names.size()));
    out.set_raw("names", json_array(fired_names));
    out.set_raw("scripts", fired_arr);
    out.set_bool("use_hero", use_hero);
    out.set_num("at_time", at_time);
}

void cmd_script_vars(const Args& in, Reply& out) {
    const std::string scope = in.str("scope", "global");
    if (scope != "global" && scope != "level" && scope != "all") {
        out.fail("scope must be \"global\", \"level\", or \"all\"");
        return;
    }
    const std::string filter = in.str("filter");
    const s32 only_rec = in.has("record") ? s32(in.i64("record", -1)) : -1;
    if (only_rec < -1 || only_rec > 1) {
        out.fail("record must be 0 or 1");
        return;
    }
    int64_t limit = in.i64("limit", 150);
    if (limit < 1) limit = 1;
    if (limit > 500) limit = 500;

    std::string arr = "[";
    int64_t total = 0;
    int64_t shown = 0;

    if (scope == "global" || scope == "all") {
        const s32 gcnt = s32(at_c<be<s32>>(g_005708f0, 0x1880));
        const u32 n = (gcnt > 0 && gcnt <= 0x96) ? u32(gcnt) : 0u;
        const auto* entries = reinterpret_cast<const GlobalVarView*>(g_005708f0 + 0x804);
        for (u32 i = 0; i < n; ++i) {
            const GlobalVarView& g = entries[i];
            if (g.name[0] == '\0') continue;
            const std::string nm = safe_fixed_str(g.name, sizeof g.name);
            if (!str_contains_ci(nm.c_str(), filter)) continue;
            ++total;
            if (shown >= limit) continue;
            if (shown++ > 0) arr += ',';
            const u32 raw = u32(g.value);
            arr += "{\"scope\":\"global\",\"slot\":";
            arr += j_int(i);
            arr += ",\"name\":";
            arr += json_quote(nm);
            arr += ",\"type\":";
            arr += json_quote(script_type_name(g.type));
            arr += ",\"value\":";
            arr += format_typed_script_val(g.type, raw, true);
            arr += ",\"raw\":";
            arr += j_hex(raw);
            arr += '}';
        }
    }

    if (scope == "level" || scope == "all") {
        for (u32 rec = 0; rec < 2; ++rec) {
            if (only_rec >= 0 && s32(rec) != only_rec) continue;
            const u8* r = g_0058cabc + 0x7c * rec;
            if (!u32(at_c<be<u32>>(r, 0x78))) continue;
            const s32 first = s32(at_c<be<s32>>(r, 0x18));
            const s32 cnt = s32(at_c<be<s32>>(r, 0x1c));
            if (first < 0 || cnt <= 0 || first + cnt > 0x600) continue;
            for (s32 i = 0; i < cnt; ++i) {
                ++total;
                if (shown >= limit) continue;
                if (shown++ > 0) arr += ',';
                const u32 off = 8u * u32(first + i);
                const u32 raw = u32(at_c<be<u32>>(g_0057217c, 4 + off));
                const u32 meta = u32(at_c<be<u32>>(g_0057217c, 8 + off));
                const u32 type = meta & 3u;
                arr += "{\"scope\":\"level\",\"record\":";
                arr += j_int(rec);
                arr += ",\"index\":";
                arr += j_int(i);
                arr += ",\"type\":";
                arr += json_quote(script_type_name(type));
                arr += ",\"value\":";
                arr += format_typed_script_val(type, raw, false);
                arr += ",\"raw\":";
                arr += j_hex(raw);
                arr += '}';
            }
        }
    }

    arr += ']';
    out.set_int("total", total);
    out.set_raw("vars", arr);
}

GlobalVarView* find_global_var_by_name(const std::string& name, u32* slot_out) {
    const s32 gcnt = s32(at_c<be<s32>>(g_005708f0, 0x1880));
    const u32 n = (gcnt > 0 && gcnt <= 0x96) ? u32(gcnt) : 0u;
    auto* entries = reinterpret_cast<GlobalVarView*>(g_005708f0 + 0x804);
    for (u32 i = 0; i < n; ++i) {
        if (entries[i].name[0] == '\0') continue;
        const std::string nm = safe_fixed_str(entries[i].name, sizeof entries[i].name);
        if (str_equals_ci(nm.c_str(), name)) {
            if (slot_out) *slot_out = i;
            return &entries[i];
        }
    }
    return nullptr;
}

bool pick_script_record(const Args& in, u32& rec_out, game::LevelScriptObj*& run_out) {
    if (in.has("record")) {
        const int64_t r = in.i64("record", -1);
        if (r != 0 && r != 1) return false;
        rec_out = u32(r);
        run_out = first_script_obj_in_record(rec_out);
        return run_out != nullptr;
    }
    for (u32 r : {1u, 0u}) {
        if (game::LevelScriptObj* o = first_script_obj_in_record(r)) {
            rec_out = r;
            run_out = o;
            return true;
        }
    }
    return false;
}

bool is_internal3_float_index(u32 idx) {
    return idx == 0x21u || idx == 0x22u || idx == 0x23u || idx == 0x24u || idx == 0x69u || idx == 0x6au;
}

bool validate_table_index(u32 table, u32 idx, u32 rec, std::string& err, u32* type_out) {
    if (table == 0) {
        err = "Entity table (0) has no readable or writable variables";
        return false;
    }
    if (table == 1) {
        if (!u32(g_00576790) || !u32(g_005761f4) || !u32(g_00576730)) {
            err = "game globals not initialized for Internal3 table (1)";
            return false;
        }
        if (const u32 pl = u32(g_00577968); pl && !w32(pl + 4)) {
            err = "hero creature not ready for Internal3 table (1)";
            return false;
        }
        if (idx > 0xffff) {
            err = "Internal3 table (1) index out of range";
            return false;
        }
        if (type_out) *type_out = is_internal3_float_index(idx) ? engine::kScriptFloat : engine::kScriptInt;
        return true;
    }
    if (table == 2) {
        const u8* r = g_0058cabc + 0x7c * rec;
        const s32 base = s32(at_c<be<s32>>(r, 0x10));
        const s32 cnt = s32(at_c<be<s32>>(r, 0x14));
        if (base < 0 || s32(idx) >= cnt || base + s32(idx) >= 0x400) {
            err = "GlobalData index out of range for record";
            return false;
        }
        const s16 slot = s16(at_c<be<s16>>(g_005708f0, 4 + 2 * u32(base + s32(idx))));
        if (slot < 0 || slot >= 0x96) {
            err = "GlobalData index is undeclared in this record";
            return false;
        }
        if (type_out) *type_out = reinterpret_cast<const GlobalVarView*>(g_005708f0 + 0x804)[slot].type;
        return true;
    }
    if (table == 3) {
        const u8* r = g_0058cabc + 0x7c * rec;
        const s32 first = s32(at_c<be<s32>>(r, 0x18));
        const s32 cnt = s32(at_c<be<s32>>(r, 0x1c));
        if (first < 0 || s32(idx) >= cnt || first + s32(idx) >= 0x600) {
            err = "LevelData index out of range for record";
            return false;
        }
        if (type_out) {
            const u32 meta = u32(at_c<be<u32>>(g_0057217c, 8 + 8 * u32(first + s32(idx))));
            *type_out = meta & 3u;
        }
        return true;
    }
    err = "table must be 1 (Internal3), 2 (GlobalData), or 3 (LevelData)";
    return false;
}

void cmd_script_var_get(const Args& in, Reply& out) {
    if (in.has("name")) {
        const std::string name = in.str("name");
        u32 slot = 0;
        GlobalVarView* g = find_global_var_by_name(name, &slot);
        if (!g) {
            out.fail("global script variable not found: " + name);
            return;
        }
        const u32 raw = u32(g->value);
        out.set_str("scope", "global");
        out.set_int("slot", slot);
        out.set_str("name", safe_fixed_str(g->name, sizeof g->name));
        out.set_str("type", script_type_name(g->type));
        reply_typed_script_val(out, "value", g->type, raw, true);
        out.set_hex("raw", raw);
        return;
    }
    if (!in.has("table") || !in.has("index")) {
        out.fail("script_var_get requires either name, or table and index");
        return;
    }
    const int64_t ti = in.i64("table", -1);
    const int64_t ii = in.i64("index", -1);
    if (ti == 0) {
        out.fail("Entity table (0) has no readable variables (entity_vars_read always returns 0)");
        return;
    }
    if (ti < 1 || ti > 3 || ii < 0 || ii > 0xffff) {
        out.fail("table must be 1..3 and index 0..65535");
        return;
    }
    engine::ScriptVarTable* tb = engine::g_script_tables.tables[u32(ti)].get();
    if (!tb || !tb->vt) {
        out.fail("script variable table not registered yet");
        return;
    }
    u32 rec = 0;
    game::LevelScriptObj* run = nullptr;
    if (ti == 2 || ti == 3) {
        if (!pick_script_record(in, rec, run)) {
            out.fail("no script record loaded");
            return;
        }
    }
    std::string err;
    u32 type = engine::kScriptInt;
    if (!validate_table_index(u32(ti), u32(ii), rec, err, &type)) {
        out.fail(err);
        return;
    }
    const bep<game::ScriptObj> was = game::script_eval_obj();
    if (run) game::script_eval_obj() = reinterpret_cast<game::ScriptObj*>(run);
    be<u32> val = 0u;
    tb->vt->read(tb, u16(ii), &val);
    game::script_eval_obj() = was;

    out.set_int("table", ti);
    out.set_int("index", ii);
    if (ti == 2 || ti == 3) out.set_int("record", rec);
    out.set_str("type", script_type_name(type));
    const u32 raw = u32(val);
    if (ti == 2 && type == engine::kScriptString) {
        out.set_str("value", raw ? safe_fixed_str(ptr<const char>(raw), 0x10) : "");
    } else {
        reply_typed_script_val(out, "value", type, raw, false);
    }
    out.set_hex("raw", raw);
}

void cmd_script_var_set(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    if (is_level_loading_state(s32(g_00577de8))) {
        out.fail("cannot modify script variables while a level is loading");
        return;
    }
    if (!in.has("value")) {
        out.fail("script_var_set requires value");
        return;
    }
    if (in.has("name")) {
        const std::string name = in.str("name");
        u32 slot = 0;
        GlobalVarView* g = find_global_var_by_name(name, &slot);
        if (!g) {
            out.fail("global script variable not found: " + name);
            return;
        }
        if (g->type == engine::kScriptFloat) {
            const double d = in.f64("value", NAN);
            if (!std::isfinite(d)) {
                out.fail("value must be finite");
                return;
            }
            g->value = std::bit_cast<u32>(f32(d));
        } else if (g->type == engine::kScriptBool) {
            g->value = in.boolean("value") ? 1u : 0u;
        } else if (g->type == engine::kScriptString) {
            const u32 off = u32(g->value);
            if (off >= 0x10) {
                out.fail("global string slot out of bounds");
                return;
            }
            const std::string s = in.str("value");
            char* dst = reinterpret_cast<char*>(g_005708f0 + 0x186c + off);
            const size_t cap = 0x10 - off;
            std::strncpy(dst, s.c_str(), cap - 1);
            dst[cap - 1] = '\0';
        } else {
            g->value = u32(s32(in.i64("value")));
        }
        const u32 raw = u32(g->value);
        out.set_str("scope", "global");
        out.set_int("slot", slot);
        out.set_str("name", safe_fixed_str(g->name, sizeof g->name));
        out.set_str("type", script_type_name(g->type));
        reply_typed_script_val(out, "value", g->type, raw, true);
        out.set_hex("raw", raw);
        return;
    }
    if (!in.has("table") || !in.has("index")) {
        out.fail("script_var_set requires either name, or table and index");
        return;
    }
    const int64_t ti = in.i64("table", -1);
    const int64_t ii = in.i64("index", -1);
    if (ti == 0) {
        out.fail("Entity table (0) is read-only");
        return;
    }
    if (ti < 1 || ti > 3 || ii < 0 || ii > 0xffff) {
        out.fail("table must be 1..3 and index 0..65535");
        return;
    }
    engine::ScriptVarTable* tb = engine::g_script_tables.tables[u32(ti)].get();
    if (!tb || !tb->vt) {
        out.fail("script variable table not registered yet");
        return;
    }
    u32 rec = 0;
    game::LevelScriptObj* run = nullptr;
    if (ti == 2 || ti == 3) {
        if (!pick_script_record(in, rec, run)) {
            out.fail("no script record loaded");
            return;
        }
    }
    std::string err;
    u32 type = engine::kScriptInt;
    if (!validate_table_index(u32(ti), u32(ii), rec, err, &type)) {
        out.fail(err);
        return;
    }
    if (ti == 2 && type == engine::kScriptString) {
        out.fail("use name (not table/index) to set GlobalData string variables");
        return;
    }
    if (ti == 3 && type == engine::kScriptString) {
        out.fail("cannot write to string-typed LevelData slot (holds a 32-bit string pointer)");
        return;
    }
    u32 raw_in = 0;
    const bool as_float = in.boolean("as_float", type == engine::kScriptFloat);
    if (as_float) {
        const double d = in.f64("value", NAN);
        if (!std::isfinite(d)) {
            out.fail("value must be finite");
            return;
        }
        raw_in = std::bit_cast<u32>(f32(d));
    } else if ((ti == 2 || ti == 3) && type == engine::kScriptBool) {
        raw_in = in.boolean("value") ? 1u : 0u;
    } else {
        raw_in = u32(s32(in.i64("value")));
    }

    const bep<game::ScriptObj> was = game::script_eval_obj();
    if (run) game::script_eval_obj() = reinterpret_cast<game::ScriptObj*>(run);
    tb->vt->write(tb, u16(ii), raw_in);
    be<u32> val = 0u;
    tb->vt->read(tb, u16(ii), &val);
    game::script_eval_obj() = was;

    out.set_int("table", ti);
    out.set_int("index", ii);
    if (ti == 2 || ti == 3) out.set_int("record", rec);
    const u32 out_type = (ti == 1 && as_float) ? u32(engine::kScriptFloat) : type;
    out.set_str("type", script_type_name(out_type));
    const u32 raw = u32(val);
    reply_typed_script_val(out, "value", out_type, raw, false);
    out.set_hex("raw", raw);
}

void cmd_levels(const Args&, Reply& out) {
    const game::LevelSystem2& ls = game::level_system2();
    out.set_str("current", current_level_name());
    out.set_str("start_level", safe_fixed_str(reinterpret_cast<const char*>(g_005436a0 + 0x50), 16));
    out.set_str("wait_level", safe_fixed_str(reinterpret_cast<const char*>(g_00543448), 0x18));
    out.set_int("queue_count", s32(ls.count));
    out.set_int("running_command", u32(ls.command));
    out.set_raw("slots", build_level_slots_json());

    if (const game::NamedSlot2* z = ls.zone.get()) {
        const u32 fl = u32(z->flags);
        std::string zj = "{\"name\":";
        zj += json_quote(safe_fixed_str(z->name, sizeof z->name));
        zj += ",\"flags\":";
        zj += j_hex(fl);
        zj += ",\"loading\":";
        zj += (fl & game::kSlot2Loading) ? "true" : "false";
        zj += ",\"loaded\":";
        zj += (fl & game::kSlot2Loaded) ? "true" : "false";
        zj += ",\"started\":";
        zj += (fl & game::kSlot2Started) ? "true" : "false";
        zj += '}';
        out.set_raw("zone", zj);
    } else {
        out.set_raw("zone", "null");
    }

    std::string areas = "[";
    bool first_area = true;
    for (int i = 0; i < 16; ++i) {
        const game::AreaSlot2* a = ls.areas[i].get();
        if (!a) continue;
        const u32 fl = u32(a->flags);
        if (a->name[0] == '\0' && fl == 0) continue;
        if (!first_area) areas += ',';
        first_area = false;
        areas += "{\"slot\":";
        areas += j_int(i);
        areas += ",\"name\":";
        areas += json_quote(safe_fixed_str(a->name, sizeof a->name));
        areas += ",\"flags\":";
        areas += j_hex(fl);
        areas += ",\"loading\":";
        areas += (fl & game::kSlot2Loading) ? "true" : "false";
        areas += ",\"loaded\":";
        areas += (fl & game::kSlot2Loaded) ? "true" : "false";
        areas += '}';
    }
    areas += ']';
    out.set_raw("areas", areas);

    if (const game::HeroSlot* hs = ls.hero.get()) {
        const u32 fl = u32(hs->flags);
        std::string hj = "{\"index\":";
        hj += j_int(s32(hs->index));
        hj += ",\"flags\":";
        hj += j_hex(fl);
        hj += ",\"loading\":";
        hj += (fl & game::kSlot2Loading) ? "true" : "false";
        hj += ",\"loaded\":";
        hj += (fl & game::kSlot2Loaded) ? "true" : "false";
        hj += '}';
        out.set_raw("hero_slot", hj);
    } else {
        out.set_raw("hero_slot", "null");
    }
}

constexpr const char* kKnownLevelWads[] = {
    "atlas210", "atlas220", "atlas230", "atlas235", "atlas240", "atlas247", "atlas250",
    "bog05",    "bog10",    "bog20",    "bog210",   "bog215",   "bog220",   "bog225",   "bog245",   "bog250",
    "bog30",    "bog35",    "bog40",    "bog45",    "bog70",    "bog75",    "bog80",    "bog85",    "bog87",    "bog90",
    "cmbt11",   "cmbt12",   "cmbt13",   "cmbt21",   "cmbt22",   "cmbt23",   "cmbt31",   "cmbt32",   "cmbt33",
    "cmbt41",   "cmbt42",   "cmbt43",   "cmbt51",   "cmbt52",   "cmbt53",   "cmbt61",   "cmbt62",   "cmbt63",
    "cmbt71",   "cmbt72",   "cmbt73",
    "free11",   "free12",   "free13",
    "isle06",   "isle08",   "isle10",   "isle12",   "isle13",   "isle14",   "isle15",   "isle16",
    "isle20",   "isle30",   "isle40",   "isle42",   "isle44",   "isle45",   "isle46",   "isle47",
    "pal05",    "pal10",    "pal15",    "pal17",    "pal20",    "pal25",    "pal30",    "pal35",    "pal40",
    "pal43",    "pal45",    "pal50",    "pal55",    "pal60",    "pal70",    "pal80",    "pal85",    "pal90",
    "pal95",    "pal97",
    "pega10",   "pega30",   "pega35",   "pega40",   "pega42",   "pega45",   "pega47",   "pega50",   "pega52",
    "pega60",   "pega70",   "pega79",
    "rhod10",   "rhod15",   "rhod16",   "rhod20",   "rhod23",   "rhod24",   "rhod25",   "rhod27",   "rhod30",
    "rhod40",   "rhod45",   "rhod50",   "rhod55",
    "spir10",   "spir15",   "spir20",   "spir22",   "spir30",   "spir35",   "spir37",   "spir38",   "spir40",
    "spir50",
    "zeus10",
};

bool is_known_level_wad(const std::string& name) {
    for (const char* w : kKnownLevelWads) {
        if (str_equals_ci(w, name)) return true;
    }
    return false;
}

void cmd_level_load(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    const std::string name = in.str("name");
    if (name.empty() || name.size() >= 16) {
        out.fail("level_load requires name (1..15 characters)");
        return;
    }
    for (char ch : name) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            out.fail("level name may only contain letters, digits, and '_'");
            return;
        }
    }
    if (name.size() >= 2 && (name[0] == 'r' || name[0] == 'R') && name[1] == '_') {
        out.fail("cannot load resource/system WAD (R_*): " + name);
        return;
    }
    if (!u32(g_005761f4) || !u32(g_00576790)) {
        out.fail("game not booted yet");
        return;
    }
    if (!is_known_level_wad(name)) {
        out.fail("unknown level WAD: " + name);
        return;
    }
    const bool in_gbl = game::gbl_level_index2(name.c_str(), nullptr) >= 0;
    const bool force = in.boolean("force", false);
    if (!in_gbl && !force) {
        out.fail("unknown level in GBL_Global table: " + name + " (pass force:true to bypass)");
        return;
    }

    const s32 flow = s32(g_00577de8);
    if (flow == 3) {
        std::strncpy(g_harness_level_name, name.c_str(), sizeof g_harness_level_name - 1);
        g_harness_level_name[sizeof g_harness_level_name - 1] = '\0';
        game::hero_warp_clear2();
        g_00577e1c = 0u;
        g_00576830 = 0u;
        g_00576834 = 0u;
        g_harness_level_load_thaw = true;
        g_harness_level_load_menu = true;
        g_00577e28 = addr_of(g_harness_level_name);
    } else if (flow == 0xb) {
        if (!get_hero().present()) {
            out.fail("no hero");
            return;
        }
        if (s32(g_0054ed04) >= 0) {
            out.fail("checkpoint reload in progress");
            return;
        }
        const game::LevelSystem2& ls = game::level_system2();
        if (!ls.levels[0] || !ls.levels[1] || !ls.zone) {
            out.fail("level system slots not initialized");
            return;
        }
        if (u32(ls.command) != 0) {
            out.fail("level queue is busy (running command " + std::to_string(u32(ls.command)) + ")");
            return;
        }
        if (s32(ls.count) < 0 || s32(ls.count) > 28) {
            out.fail("level queue has insufficient room (" + std::to_string(s32(ls.count)) + "/32)");
            return;
        }
        game::hero_warp_clear2();
        g_harness_level_load_thaw = true;
        g_harness_level_load_menu = false;
        char* start = reinterpret_cast<char*>(g_005436a0 + 0x50);
        std::strncpy(start, name.c_str(), 15);
        start[15] = '\0';
        game::game_hud_drop2();
        game::game_flow_level_restart2();
        game::script_start_reset2(0u);
        g_00577e8c = 1u;
        g_00577e1c = 0u;
        g_00577e54 = 0u;
        g_00577e5c = 0u;
        g_00577e28 = 0u;
        g_00577e0c[0] = 0.0f;
        g_00577e0c[1] = 0.0f;
        g_00577e0c[2] = 0.0f;
        g_00577e18 = 1.0f;
        game::fade_colour_set2(0.0f, 0.0f, 0.0f, 1.0f);
        game::game_levels_start2(start, nullptr, 0);
        game::level_start2(1u, 1u);
    } else {
        out.fail("cannot load level in flow_state " + std::to_string(flow) + " (must be in menu (3) or playing (11))");
        return;
    }

    out.set_str("level", name);
    out.set_int("from_flow_state", flow);
    out.set_bool("in_gbl_table", in_gbl);
}

void cmd_post_message(const Args& in, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    const s32 flow = s32(g_00577de8);
    if (flow != 0xb) {
        out.fail("post_message requires flow_state playing (11), currently " + std::to_string(flow));
        return;
    }
    if (!in.has("type")) {
        out.fail("post_message requires type");
        return;
    }
    const int64_t type = in.i64("type", -1);
    if (type < 0 || type > 0xffff) {
        out.fail("type must be 0..0xffff");
        return;
    }
    const bool by_addr = in.has("addr");
    const std::string name = in.str("name");
    if (!by_addr && name.empty()) {
        out.fail("post_message requires name or addr");
        return;
    }
    engine::ObjClass* post = engine::obj_class_by_index(0x13);
    if (!post) {
        out.fail("post office (class 19) not initialized");
        return;
    }
    auto* s21 = reinterpret_cast<engine::System21*>(post);
    if (u32(s21->paused) != 0) {
        out.fail("post office is paused");
        return;
    }
    constexpr u32 kMaxPostQueueFill = 480;
    constexpr int64_t kMaxPostTargets = 64;
    if (u16(s21->queued) >= kMaxPostQueueFill) {
        out.fail("post office message queue nearly full (" + std::to_string(u16(s21->queued)) + "/512)");
        return;
    }
    const u32 target_addr = by_addr ? u32(in.i64("addr", 0)) : 0u;
    const u32 a = u32(s32(in.i64("a", 0)));
    const u32 b = u32(s32(in.i64("b", 0)));

    struct {
        be<u16> type;
        u8 _02[2];
        be<u32> a, b, from, from_record;
    } msg{};
    msg.type = u16(type);
    msg.a = a;
    msg.b = b;

    int64_t matched = 0;
    int64_t posted = 0;
    bool capped = false;
    const bool ok = walk_live_instances([&](engine::Instance* inst) {
        if (by_addr) {
            if (addr_of(inst) != target_addr) return;
        } else {
            if (!str_equals_ci(instance_def_name(inst), name)) return;
        }
        ++matched;
        if (posted >= kMaxPostTargets || u16(s21->queued) >= kMaxPostQueueFill) {
            capped = true;
            return;
        }
        engine::message_post2(post, inst, &msg);
        ++posted;
    });
    if (!ok) {
        out.fail("instance class not initialized");
        return;
    }
    if (matched == 0) {
        out.fail(by_addr ? "instance address not found in live instance tree" : ("instance not found: " + name));
        return;
    }
    out.set_int("posted", posted);
    out.set_int("matched", matched);
    out.set_bool("capped", capped);
    out.set_hex("type", u32(type));
}

void cmd_checkpoint_reload(const Args&, Reply& out) {
    if (movie_is_playing()) {
        out.fail("cannot run while a movie is playing");
        return;
    }
    if (!u32(g_005761f4)) {
        out.fail("game not booted yet");
        return;
    }
    if (s32(g_0054ed04) >= 0) {
        out.fail("checkpoint reload already in progress");
        return;
    }
    const s32 flow = s32(g_00577de8);
    if (flow != 0xb && flow != 0xc && flow != 0xe) {
        out.fail("checkpoint_reload requires flow_state playing (11), paused (12), or death (14)");
        return;
    }
    if (u32(at_c<be<u32>>(g_00581920, 0)) != 0xcafebad4u) {
        out.fail("no checkpoint stored in save buffer");
        return;
    }
    const game::LevelSystem2& ls = game::level_system2();
    if (s32(ls.count) < 0 || s32(ls.count) >= 32) {
        out.fail("level queue is full (" + std::to_string(s32(ls.count)) + "/32)");
        return;
    }

    game::hero_warp_clear2();

    if (flow == 0xc) {
        *ptr<be<u32>>(u32(g_005761f4) + 0x21c) = u32(g_00577e04);
        if (u32(g_00576830) != 0) g_00577d8c = 0u;
        game::display_hold2(0u);
    } else if (flow == 0xe) {
        game::death_timer_clear2();
        if (u32(g_0058b930)) game::music_player_set_mix2(1.0f, ptr<void>(u32(g_0058b930)), 0);
    }

    game::game_flow_continue2();
    out.set_bool("restarting", true);
    out.set_int("checkpoint_id", s32(g_0058b920));
    out.set_int("from_flow_state", flow);
}

constexpr const char* kKnownMovies[] = {
    "atlashand",         "atlastitanwar",     "bkarenafight",       "bkdragintro",       "bladeoffer",
    "bog20templeslide",  "bonuscredits",      "colossuseye",        "colossushand",      "deathathena",
    "deathcolossus",     "deathicarus",       "deathkraken",        "deathkratos",       "deathlastspartan",
    "dock1eyeexplode",   "dock2eyeexplode",   "endmovie",           "gaiapeptalk",       "introatropos",
    "introhud",          "introicarus",       "introlahkesis",      "intropegasus",      "introperseus",
    "introprometheus",   "introtheseus",      "islehorsepull",      "islekickdoor",      "islelahkesisstatue",
    "itemearthquake",    "itemlightning",     "itemtitanrage",      "mirrordestroy",     "mirrorprotect",
    "pegarevealisle",    "phoenixflight",     "rhodesreturn",       "separatephoenix",   "summonlavageyser",
    "translator1death",  "translator2death",  "zeusintoeagle",
};

const char* find_known_movie(const std::string& name) {
    for (const char* m : kKnownMovies) {
        if (str_equals_ci(m, name)) return m;
    }
    return nullptr;
}

void cmd_movie_play(const Args& in, Reply& out) {
    if (movie_is_playing() || g_005706cc[0x2e] != 0 || u32(g_005751a8) != 0) {
        out.fail("a movie is already playing or queued");
        return;
    }
    const std::string name = in.str("name");
    if (name.empty()) {
        out.fail("movie_play requires name (e.g. colossuseye, introhud, atlastitanwar, endmovie)");
        return;
    }
    const char* known = find_known_movie(name);
    if (!known) {
        out.fail("unknown movie: " + name);
        return;
    }
    const s32 flow = s32(g_00577de8);
    if (flow != 3 && flow != 11) {
        out.fail("movie_play requires main menu (3) or playing (11), currently " + std::to_string(flow) + " (" +
                 flow_state_name(flow) + ")");
        return;
    }
    const game::LevelSystem2& ls = game::level_system2();
    if (str_equals_ci("introhud", name) && s32(ls.count) != 0) {
        out.fail("cannot start introhud while level queue is non-empty");
        return;
    }
    mem::Heap* heap = ls.levels_heap.get();
    if (!heap || s32(mem::heap_largest_free(heap, 8)) <= 0x34b44f) {
        out.fail("not enough free memory in the Levels heap to stream a movie here");
        return;
    }
    const bool skippable = in.boolean("skippable", true);
    game::movie_play2(known, 0, skippable ? 1u : 0u);
    out.set_str("movie", known);
    out.set_bool("skippable", skippable);
}

}

bool gow2_consume_level_load_thaw() {
    const bool was = g_harness_level_load_thaw;
    g_harness_level_load_thaw = false;
    return was;
}

bool gow2_consume_menu_level_load() {
    const bool was = g_harness_level_load_menu;
    g_harness_level_load_menu = false;
    return was;
}

void gow2_clear_level_load_flags() {
    g_harness_level_load_thaw = false;
    g_harness_level_load_menu = false;
}

static bool gow2_loading() {
    const s32 flow = s32(g_00577de8);
    if (flow != 3 && flow >= 0 && flow < 11) return true;
    if (u32(game::level_system2().command) != 0) return true;
    return s32(g_0054ed04) >= 0;
}

void register_game_commands() {
    set_loading_probe(gow2_loading);
    add_command("game_state", kGameThread, cmd_game_state,
                "GOW2 state: level, levels, flow, camera, checkpoint, movie, and hero stats/position");
    add_command("hero_warp", kGameThread, cmd_hero_warp,
                "warp the hero to {x, y, z} (optional facing {fx, fz}) on the next player frame");
    add_command("hero_set", kGameThread, cmd_hero_set,
                "set hero stats: any of {health, magic, red_orbs, rage, items_or, fill_all}");
    add_command("hero_upgrade", kGameThread, cmd_hero_upgrade,
                "set 0-based upgrade levels: {blades(0..5), poseidon(2), cronos, typhon, atlas, medusa, spear, "
                "hammer, olympus (0..2)}");
    add_command("instances", kGameThread, cmd_instances,
                "list live instances: optional {filter, exact, near_hero, limit}");
    add_command("creatures", kGameThread, cmd_creatures,
                "list live creatures from the handle table: optional {filter, all_actors, include_dead, limit}");
    add_command("scripts", kGameThread, cmd_scripts,
                "list level script objects: optional {filter, record, limit}");
    add_command("script_fire", kGameThread, cmd_script_fire,
                "queue a level script object by exact {name} (optional {delay, use_hero})");
    add_command("script_vars", kGameThread, cmd_script_vars,
                "list script variables: optional {scope: global|level|all, filter, record, limit}");
    add_command("script_var_get", kGameThread, cmd_script_var_get,
                "read a script variable by {name} (GlobalData) or {table (1..3), index, record?}");
    add_command("script_var_set", kGameThread, cmd_script_var_set,
                "write a script variable by {name, value} or {table (1..3), index, value, as_float?, record?}");
    add_command("levels", kGameThread, cmd_levels,
                "inspect GOW2 level slots, zone, areas, hero slot and load queue");
    add_command("level_load", kGameThread, cmd_level_load,
                "request loading level {name} (optional {force}) from menu or play");
    add_command("post_message", kGameThread, cmd_post_message,
                "post an HFSM message {type, a?, b?} to live instance(s) by {name} or {addr}");
    add_command("checkpoint_reload", kGameThread, cmd_checkpoint_reload,
                "restart from the last stored checkpoint (game_flow_continue2)");
    add_command("movie_play", kGameThread, cmd_movie_play,
                "play the full-motion movie {name} (e.g. colossuseye, introhud, atlastitanwar, endmovie; skippable=true) "
                "from menu or play");
    register_snapshot_commands();
}

}
