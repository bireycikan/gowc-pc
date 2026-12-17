#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/orb/effect_handle.h"
#include "gow1/game/level_system.h"
#include "gow1/game/c4_handle.h"
#include "gow1/engine/collision.h"
#include "gow1/vfs/vfs.h"
#include "gow1/mem/heap.h"
#include "gow1/game/player.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/game_object.h"
#include "gow1/game/actor.h"
#include "gow1/engine/world_level.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/anim_swap.h"
#include "gow1/engine/record_types.h"
#include "gow1/render/view.h"
#include "sdk/libc.h"

extern "C" {

extern gowc::be<gowc::u32> g_player_obj;
}

namespace gowc::engine {
u32 anim_player_uses_heap(u8* anim, const u8* level);   // 0x1179c4
}
namespace gowc::render {
void view_add_camera(View* v, engine::Camera* cam, u32 priority);
void view_remove_camera(View* v, engine::Camera* cam);
void level_unloaded_nop(engine::ObjClass* level);
}

namespace gowc::boot {
void legal_screen_end();
}

extern gowc::be<gowc::u32> g_00539c3c, g_00539c40, g_00539c44, g_00539c48, g_00539c4c, g_00539c50, g_00539c54,
    g_00539c58, g_00539c60;
extern gowc::bep<void> g_00563984;
extern char g_00505040[];
extern gowc::be<gowc::u32> g_0053b118;

namespace gowc::game {

void groups_frame();
void hero_camera_level_gone(engine::ObjClass* level);   // 0x53f40
void hero_list_level_gone(engine::ObjClass* level);     // 0x3b23c
void player_level_gone(engine::ObjClass* level);        // 0x75374
struct MusicPlayer;
void music_level_gone(MusicPlayer* p, engine::ObjClass* level);   // 0xba838

namespace {
// @gow1 0003714c
void material_fields_find() {
    struct Field {
        be<u32>* at;
        const char* name;
    };
    const Field fields[] = {
        {&g_00539c3c, "bitfield0"}, {&g_00539c40, "bitfield1"},     {&g_00539c44, "bitfield2"},
        {&g_00539c48, "bitfield3"}, {&g_00539c60, "SheetFX"},       {&g_00539c4c, "PartType"},
        {&g_00539c50, "WallHangTimer"}, {&g_00539c54, "Damage"},    {&g_00539c58, "AIDamage"},
    };
    for (const Field& f : fields) *f.at = engine::level_bitfield_offset(g_00563984.get(), f.name);
}

// @gow1 0003540c
void game_handles_frame() {
    groups_frame();
    orb::handles_update();
}

bool area_wanted(const AreaSlot* a) {
    for (const bep<LevelSlot>& ls : g_level_system.levels) {
        const LevelSlot* l = ls.get();
        if (!(u32(l->flags) & kSlotLoading)) continue;
        for (const char* n : l->names_a)
            if (sdk::stricmp(n, a->name) == 0) return true;
    }
    return false;
}

// @gow1 00035d18
void level_slot_loaded(s32 slot) {
    LevelSystem& g = g_level_system;
    u32 taken[4] = {0, 0, 0, 0};
    level_post(kLevelCmdStart, u32(slot), 0, nullptr);
    for (u32 i = 0; i < 4; ++i) {
        const char* name = g.levels[slot]->names_a[i];
        if (name[0] == 0) continue;
        bool have = false;
        for (const bep<AreaSlot>& a : g.areas)
            if ((u32(a->flags) & kSlotLoading) && sdk::stricmp(a->name, name) == 0) have = true;
        if (have) continue;
        s32 into = -1;
        for (s32 j = 0; j < 4 && into < 0; ++j)
            if (!(u32(g.areas[j]->flags) & kSlotLoading) && taken[j] == 0) into = j;
        for (s32 j = 0; j < 4 && into < 0; ++j)
            if (taken[j] == 0 && !area_wanted(g.areas[j].get())) into = j;
        if (into < 0) continue;
        level_post(kLevelCmdLoadArea, u32(into), 0, name);
        level_post(kLevelCmdUnloadArea, u32(into), 0, nullptr);
        taken[into] = 1;
    }
    for (u32 j = 0; j < 4; ++j) {
        const AreaSlot* a = g.areas[j].get();
        if ((u32(a->flags) & kSlotLoading) && !area_wanted(a)) level_post(kLevelCmdUnloadArea, j, 0, nullptr);
    }
}

AreaSlot* area_named(const char* name) {
    for (const bep<AreaSlot>& a : g_level_system.areas)
        if ((u32(a->flags) & kSlotLoading) && sdk::stricmp(name, a->name) == 0) return a.get();
    return nullptr;
}

// @gow1 000359c8
void level_slot_note_areas(s32 slot) {
    LevelSystem& g = g_level_system;
    LevelSlot* l = g.levels[slot].get();
    auto* lv = reinterpret_cast<engine::WorldLevel*>(l->level.get());
    engine::world_level_notes_clear(lv);
    u32 found = 0;
    for (const char* name : l->names_a) {
        if (name[0] == 0) continue;
        if (AreaSlot* a = area_named(name)) {
            ++found;
            engine::world_level_note_current(lv, addr_of(a->level.get()));
        }
    }
    if (found == 0) engine::world_level_note_current(lv, addr_of(g.hero_level.get()));
}

// @gow1 00035790
void level_slot_link_anims(s32 slot) {
    LevelSlot* l = g_level_system.levels[slot].get();
    for (u32 i = 0; i < 4; ++i) {
        const char* name = l->names_a[i];
        if (name[0] == 0) continue;
        AreaSlot* a = area_named(name);
        if (!a) continue;
        char buf[0x40];
        std::snprintf(buf, sizeof buf, "ANM_%s_%s", l->names_b[i], l->name);
        const u32 group = engine::level_find(reinterpret_cast<u8*>(l->level.get()), buf);
        if (!group) continue;
        std::snprintf(buf, sizeof buf, "ANM_%s", l->names_b[i]);
        const u32 record = engine::level_find(reinterpret_cast<u8*>(a->level.get()), buf);
        if (record) engine::anim_group_link(ptr<u8>(record), ptr<u8>(group));
    }
}

// @gow1 000355f4
void level_slot_unlink_anims(s32 slot) {
    LevelSlot* l = g_level_system.levels[slot].get();
    for (u32 i = 0; i < 4; ++i) {
        const char* name = l->names_a[i];
        if (name[0] == 0) continue;
        AreaSlot* a = area_named(name);
        if (!a) continue;
        char buf[0x40];
        std::snprintf(buf, sizeof buf, "ANM_%s_%s", l->names_b[i], l->name);
        const u32 group = engine::level_find(reinterpret_cast<u8*>(l->level.get()), buf);
        if (!group) continue;
        std::snprintf(buf, sizeof buf, "ANM_%s", l->names_b[i]);
        const u32 record = engine::level_find(reinterpret_cast<u8*>(a->level.get()), buf);
        if (!record) continue;
        const u32 index = *ptr<be<u32>>(group + 8);
        const u32 next = *ptr<be<u32>>(group + 0x34);
        auto& head = *ptr<be<u32>>(record + 0x18 + index * 4);
        if (u32(head) != next) head = next;
    }
}

// @gow1 00035438 @gow2-twin 0003f478
void level_slot_wait_done(LevelSlot* slot) {
    if (sdk::stricmp(g_00505040, slot->name) == 0) {
        g_00505040[0] = 0;
        g_0053b118 = 0;
    }
}

// @gow1 0003724c
void level_first_load_done() {
    material_fields_find();
    vfs::change_dir("/");
    c4_handle_spawn(0x500, reinterpret_cast<void*>(game_handles_frame));
}
}

void script_player_drop();

struct MusicPlayer;
MusicPlayer* music_player();

namespace {

using engine::ObjClass;
using engine::ObjHdr;

LevelSystem& L() { return g_level_system; }
ObjClass* world() { return engine::world_class(); }
void world_leave() { world()->vt->slot_44(world()); }
void enter(ObjClass* level) {
    ObjClass* m = engine::obj_class_of(&level->hdr);
    m->vt->slot_40(m, &level->hdr);
}

s32 take() {
    LevelSystem& g = L();
    const s32 i = g.head;
    g.head = i + 1;
    if (s32(g.head) > 0x1f) g.head = 0;
    g.count = s32(g.count) - 1;
    return i;
}
LevelCommand& cmd(s32 i) { return L().queue[i]; }

LevelSlot* level_slot() { return L().levels[s32(L().current)].get(); }
AreaSlot* area_slot() { return L().areas[s32(L().current)].get(); }
ItemSlot* item_slot() { return L().items[s32(L().current)].get(); }

void level_slot_clear() {
    level_slot()->flags = 0;
    level_slot()->name[0] = 0;
    level_slot()->level = nullptr;
    level_slot()->_60 = nullptr;
    for (int k = 0; k < 4; ++k) {
        level_slot()->names_a[k][0] = 0;
        level_slot()->names_b[k][0] = 0;
    }
}

void tell_level_changed() {
    LevelSystem& g = L();
    const s32 arg = level_slot()->arg;
    if (arg != 0 && g.on_level) g.on_level(g.current, arg);
}

void loads_into(mem::Heap* heap, u32 ready) {
    engine::g_types.heap = heap;
    engine::g_types.ready = ready;
}

bool load_cancelled(engine::LevelFile* l) {
    return l->last_level && u32(L().cancel) != 0 && s32(u32(engine::g_types.stop)) <= 0;
}

const s32 kArgKeepLoaded = 4;

struct LeaveCallback {
    bfn<void(u32)> fn;   // 0x00
    be<u32> arg;         // 0x04
};
struct LeaveRing {
    bep<LeaveRing> next, prev;     // 0x00
    bep<LeaveCallback> callback;   // 0x08
};

}

const bep<const char> g_item_level_names[6] = {   // @gow1 0052bed4
    "R_Wpn", "R_Thblt", "R_Rdead", "R_Medhd", "R_Lghtn", "R_Brsrk",
};

// @gow1 0002c9b4
void game_set_savept_level(Game* game, ObjClass* level) {
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(game) + 0x14a4) = addr_of(level);
}

// @gow1 00035b0c
void level_slot_keep(s32 slot) {
    LevelSlot* s = L().levels[slot].get();
    s->_60 = nullptr;
    engine::world_level_empty(reinterpret_cast<engine::WorldLevel*>(s->level.get()));
}

// @gow1 000351c4
void level_queue_resume() { L().paused = 0; }

// @gow1 00035be0
void level_post(u32 kind, u32 slot, s32 arg, const char* name) {
    LevelSystem& l = L();
    s32 at;
    if (kind - 8 <= 1 || kind == kLevelCmdStart) {
        l.count = s32(l.count) + 1;
        if (s32(l.head) <= 0) l.head = 0x20;
        l.head = s32(l.head) - 1;
        at = l.head;
    } else {
        at = l.tail;
        l.count = s32(l.count) + 1;
        l.tail = at + 1;
        if (at + 1 > 0x1f) l.tail = 0;
    }
    LevelCommand& c = l.queue[at];
    c.kind = u16(kind);
    c.slot = u16(slot);
    c.arg = arg;
    if (name) {
        std::strncpy(c.name, name, 0x17);
        c.name[0x17] = 0;
    } else {
        c.name[0] = 0;
    }
}

// @gow1 000351d4
void level_queue_drop(s32 a, s32 b, s32 c) {
    LevelSystem& l = L();
    const s32 n = l.count;
    s32 pos = l.head;
    s32 removed = 0;
    if (n > 0) {
        s32 tail = l.tail;
        for (s32 i = 0; i < n;) {
            const s32 kind = u16(l.queue[pos].kind);
            if (kind != a && kind != b && kind != c) {
                pos = (pos + 1) % 32;
                ++i;
                continue;
            }
            ++removed;
            const s32 old_tail = tail;
            if (pos != tail) {
                s32 j = pos;
                s32 next;
                do {
                    next = (j + 1) % 32;
                    l.queue[j] = l.queue[next];
                    j = next;
                } while (next != tail);
            }
            tail = tail - 1;
            ++i;
            if (tail < 0) tail = old_tail + 0x1f;
        }
        l.tail = tail;
    }
    l.count = n - removed;
}

// @gow1 00035484
void level_cancel_loads(const char* keep_a, const char* keep_b) {
    level_queue_drop(kLevelCmdLoad, kLevelCmdActivate, 0);
    LevelSystem& l = L();
    LevelSlot* s = l.levels[0].get();
    if (!(u32(s->flags) & kSlotLoading) || (u32(s->flags) & kSlotActive)) {
        s = l.levels[1].get();
        if (!(u32(s->flags) & kSlotLoading)) return;
        if (u32(s->flags) & kSlotActive) return;
    }
    if (keep_a && sdk::stricmp(keep_a, s->name) == 0) return;
    if (keep_b && sdk::stricmp(keep_b, s->name) == 0) return;
    l.cancel = 1;
}

// @gow1 00036cb0
void level_back_to_shell() {
    level_cancel_loads(nullptr, nullptr);
    LevelSystem& l = L();
    if (u32(l.levels[0]->flags) & kSlotActive) level_post(kLevelCmdActivate, 0, 0, nullptr);
    if (u32(l.levels[1]->flags) & kSlotActive) level_post(kLevelCmdActivate, 1, 0, nullptr);
    level_post(kLevelCmdLoadShell, 0, 0, nullptr);
    l.shell_loaded = 0;
}

// @gow1 0003668c
void level_items_forget() {
    const u32 player = u32(g_player_obj);
    if (!player) return;
    for (auto& it : L().items) it->number = 0xffff;
    player_items_frame(ptr<PlayerCtl>(player));
}

// @gow1 0003622c
void level_unload_areas() {
    for (s32 i = 0; i < 4; ++i)
        if (u32(L().areas[i]->flags) & kSlotLoading) level_post(kLevelCmdUnloadArea, u32(i), 0, nullptr);
}

// @gow1 0003617c
void level_checkpoint_restart(const char* name) {
    level_cancel_loads(nullptr, nullptr);
    level_post(kLevelCmd15, 0, 0, name);
}

// @gow1 00036b14
void level_slot_reactivate(s32 slot) {
    if (!(u32(L().levels[slot]->flags) & kSlotLoading)) return;
    level_post(kLevelCmdActivate, u32(slot), 4, nullptr);
}

// @gow1 00036b4c
void level_slot_post_activate(s32 slot, s32 arg) {
    if (!(u32(L().levels[slot]->flags) & kSlotLoading)) return;
    level_post(kLevelCmdActivate, u32(slot), arg, nullptr);
}

// @gow1 00036b8c
void level_load_fresh(const char* a, const char* b, s32 arg) {
    level_cancel_loads(nullptr, nullptr);
    LevelSystem& l = L();
    if (u32(l.levels[0]->flags) & kSlotLoading) level_post(kLevelCmdActivate, 0, 0, nullptr);
    if (u32(l.levels[1]->flags) & kSlotLoading) level_post(kLevelCmdActivate, 1, 0, nullptr);
    if (a) level_post(kLevelCmdLoad, 0, arg, a);
    if (b) level_post(kLevelCmdLoad, 1, arg, b);
}

// @gow1 000361c0
void level_savept_reload() {
    if (u32(L().items[0]->flags) & kSlotLoading) level_post(kLevelCmdUnloadItem, 0, 0, nullptr);
    level_post(kLevelCmdLoadSavePt, 0, 0, nullptr);
    L().savept_loaded = 0;
}

// @gow1 00036d54
void level_hero_load(s32 index) {
    level_queue_drop(kLevelCmdLoadHero, kLevelCmdUnloadHero, 0);
    HeroSlot* h = L().hero.get();
    if (u32(h->flags) & kSlotLoading) {
        if (s32(h->index) == index) return;
        level_post(kLevelCmdUnloadHero, 0, 0, nullptr);
    }
    level_post(kLevelCmdLoadHero, 0, index, nullptr);
}

// @gow1 00036e70
void level_item_load(s32 slot, s32 number) {
    ItemSlot* it = L().items[slot].get();
    if (s16(u16(it->_06)) != -1) return;
    if (u32(it->flags) & 1) level_post(kLevelCmdUnloadItem, u32(slot), 0, nullptr);
    level_post(kLevelCmdLoadItem, u32(slot), number, nullptr);
    L().items[slot]->_06 = u16(number);
}

// @gow1 00035568
s32 level_slot_find(const char* name) {
    for (s32 i = 0; i < 2; ++i) {
        LevelSlot* s = L().levels[i].get();
        if ((u32(s->flags) & kSlotLoading) && sdk::stricmp(name, s->name) == 0) return i;
    }
    return -1;
}

// @gow1 000362a4
s32 level_load_pair(const char* a, const char* b, s32 arg) {
    LevelSystem& l = L();
    be<u32> found[2];
    found[1] = 0;
    found[0] = 0;
    u32 free = 3;
    for (u32 i = 0; i < 2; ++i) {
        LevelSlot* s = l.levels[i].get();
        if (!(u32(s->flags) & kSlotLoading)) continue;
        if (a && sdk::stricmp(a, s->name) == 0) {
            free &= ~(1u << i);
            found[0] = 1;
        }
        if (b && sdk::stricmp(b, s->name) == 0) {
            free &= ~(1u << i);
            found[1] = 1;
        }
    }
    level_cancel_loads(a, b);
    s32 nothing = 1;
    for (u32 k = 0; k < 2; ++k) {
        const char* name = k == 0 ? a : b;
        if (!name || u32(found[k]) != 0) continue;
        const u32 slot = (free - 1) & 1;
        if (u32(l.levels[slot]->flags) & kSlotActive) level_post(kLevelCmdActivate, slot, 0, nullptr);
        free &= ~(1u << slot);
        level_post(kLevelCmdLoad, slot, arg, name);
        nothing = 0;
    }
    return nothing;
}

// @gow1 000364a4
s32 level_load_with_shell(const char* name) { return level_load_pair(name, "R_Shell", 1); }

// @gow1 000365b8
void hud_movie_start() {
    game_level_movie_start(g_game_statics.game.get(), "HUD");
    game_memory_card_buttons_find(g_game_statics.game.get(), "HUD");
}

// @gow1 0003660c
void level_shell_leave() {
    game_shell_movie_stop();
    auto* v = static_cast<render::View*>(engine::find_named("The_Viewport"));
    auto* head = reinterpret_cast<u8*>(&v->cameras);
    u8* first = (*reinterpret_cast<bep<u8>*>(head)).get();
    if (first != head) {
        if (auto* cam = (*reinterpret_cast<bep<engine::Camera>*>(first + 8)).get()) render::view_remove_camera(v, cam);
    }
    level_post(kLevelCmdActivate, 0, 0, nullptr);
    L().shell_loaded = 0;
}

// @gow1 00035374
u32 level_savept_loaded() { return L().savept_loaded; }

// @gow1 00035350
bool level_savept_loading() { return u32(L().command) - kLevelCmdLoadSavePt < 2; }

// @gow1 00035330
void level_area_drop_hook() { level_queue_drop(kLevelCmdLoadArea, kLevelCmdUnloadArea, kLevelCmdStart); }

// @gow1 00037870
void level_slot_drop_loading() {
    LevelSystem& g = L();
    s32 i;
    if ((u32(g.levels[0]->flags) & kSlotLoading) && !(u32(g.levels[0]->flags) & kSlotActive)) {
        i = 0;
    } else if ((u32(g.levels[1]->flags) & kSlotLoading) && !(u32(g.levels[1]->flags) & kSlotActive)) {
        i = 1;
    } else {
        i = 2;
    }
    auto& sp = *reinterpret_cast<bep<LevelSlot>*>(reinterpret_cast<u8*>(g.levels) + i * 4);
    level_unload(sp->level.get());
    sp->flags = 0;
    sp->name[0] = 0;
    sp->level = nullptr;
    sp->_60 = nullptr;
    for (int k = 0; k < 4; ++k) {
        sp->names_a[k][0] = 0;
        sp->names_b[k][0] = 0;
    }
}

// @gow1 00037e48 @gow1-inline 00038598 @gow1-inline 00038d1c
void level_queue_frame() {
    LevelSystem& g = L();
    const s32 head = g.head;
    if (u32(g.paused) != 0) return;
    if (u32(g.command) == 0) {
        if (s32(g.count) == 0) return;
        g.command = u32(g.queue[head].kind);
        static const bool lvllog = std::getenv("GOWC_LVLLOG") != nullptr;
        if (lvllog) {
            const LevelCommand& c = g.queue[head];
            s32 blocks = 0;
            const u32 fr = g.levels_heap.get() ? mem::heap_free_bytes(g.levels_heap.get(), &blocks) : 0;
            std::fprintf(stderr, "lvlq kind %u slot %u arg %d name '%.24s' slots '%s'/%x '%s'/%x levels_free %u (%d blocks)\n",
                         u32(c.kind), u32(c.slot), s32(c.arg), c.name, g.levels[0]->name, u32(g.levels[0]->flags),
                         g.levels[1]->name, u32(g.levels[1]->flags), fr, blocks);
        }
    }
    engine::LevelFile* loader = g.loader.get();
    switch (u32(g.command)) {
    case kLevelCmdActivate: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        const s32 arg = cmd(i).arg;
        level_slot()->arg = arg;
        if (u32(level_slot()->flags) & kSlotLoading) {
            level_slot_leave(g.current);
            level_deactivate(level_slot()->level.get());
            if (arg != kArgKeepLoaded) level_slot_unlink_anims(g.current);
            g.command = kLevelCmdUnloadStep;
            return;
        }
        level_slot()->flags = 0;
        level_slot()->name[0] = 0;
        level_slot()->level = nullptr;
        level_slot()->_60 = nullptr;
        for (int k = 0; k < 4; ++k) {
            level_slot()->names_a[k][0] = 0;
            level_slot()->names_b[k][0] = 0;
        }
        tell_level_changed();
        g.command = 0;
        return;
    }
    case kLevelCmdUnloadStep: {
        ObjClass* level = level_slot()->level.get();
        script_level_release(level);
        render::level_unloaded_nop(level);
        orb::handles_release_level(level);
        hero_camera_level_gone(level);
        hero_list_level_gone(level);
        player_level_gone(level);
        music_level_gone(music_player(), level);
        if (s32(level_slot()->arg) == kArgKeepLoaded) {
            level_slot_keep(g.current);
            g.command = 0;
            return;
        }
        level_unload(level);
        level_slot_clear();
        tell_level_changed();
        g.command = 0;
        return;
    }
    case kLevelCmdLoad: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        const s32 arg = cmd(i).arg;
        level_slot()->flags = u32(level_slot()->flags) | kSlotLoading;
        level_slot()->arg = arg;
        level_slot()->_60 = nullptr;
        for (int k = 0; k < 4; ++k) {
            level_slot()->names_a[k][0] = 0;
            level_slot()->names_b[k][0] = 0;
        }
        loads_into(g.levels_heap.get(), s32(g.current) != 0 ? 1 : 0);
        enter(g.hero_level.get());
        std::strncpy(level_slot()->name, cmd(i).name, 10);
        const bool started = engine::level_file_start(loader, cmd(i).name, 0x10);
        if (started) {
            g.command = kLevelCmdLoadPump;
            return;
        }
        if (g.on_level) g.on_level(g.current, -1);
        level_slot()->flags = 0;
        level_slot()->level = nullptr;
        world_leave();
        world_leave();
        g.command = 0;
        return;
    }
    case kLevelCmdLoadPump: {
        ObjClass* level = loader->last_level.get();
        if (level && load_cancelled(loader)) {
            g.cancel = 0;
            engine::level_file_abort(loader);
            level_unload(level);
            level_slot_clear();
            world_leave();
            g.command = 0;
            return;
        }
        if (engine::level_file_pump(loader)) return;
        level_slot()->flags = u32(level_slot()->flags) | kSlotLoaded;
        level_slot()->level = loader->last_level.get();
        world_leave();
        world_leave();
        if (u32(g.first_load) != 0) {
            level_first_load_done();
            g.first_load = 0;
        }
        level_slot_loaded(g.current);
        g.command = 0;
        return;
    }
    case kLevelCmdUnloadHero: {
        take();
        HeroSlot* h = g.hero.get();
        if (u32(h->flags) & kSlotLoading) {
            script_player_drop();
            ObjClass* level = g.hero->level.get();
            render::level_unloaded_nop(level);
            orb::handles_release_level(level);
            level_unload(level);
            h = g.hero.get();
        }
        h->flags = 0;
        g.hero->index = -1;
        g.hero->level = nullptr;
        g.command = 0;
        g.hero_level = nullptr;
        return;
    }
    case kLevelCmdLoadHero: {
        const s32 i = take();
        const s32 n = cmd(i).arg;
        char name[0x20];
        std::snprintf(name, sizeof(name), "R_Hero%d", n);
        g.hero->flags = u32(g.hero->flags) | kSlotLoading;
        g.hero->index = n;
        loads_into(g.hero_heap.get(), 0);
        enter(g.perm.get());
        engine::g_level_stacks.outer = addr_of(g.perm.get());
        engine::level_file_start(loader, name, 0x10);
        g.command = kLevelCmdLoadHeroPump;
        return;
    }
    case kLevelCmdLoadHeroPump: {
        if (engine::level_file_pump(loader)) return;
        g.hero->flags = u32(g.hero->flags) | kSlotLoaded;
        g.hero->level = g.loader->last_level.get();
        level_activate(g.hero->level.get());
        level_materials_ready();
        engine::g_level_stacks.outer = 0;
        g.hero_level = g.hero->level.get();
        engine::instance_cache_prefill_named("goHero", 1);
        world_leave();
        world_leave();
        hero_spawn();
        g.command = 0;
        return;
    }
    case kLevelCmdUnloadArea: {
        g.current = s32(u16(cmd(head).slot));
        if (u32(g.cancel) == 0 && (u32(area_slot()->flags) & kSlotLoading)) {
            ObjClass* lv = area_slot()->level.get();
            auto* ring = reinterpret_cast<LeaveRing*>(reinterpret_cast<u8*>(lv) + 0x7c);
            for (LeaveRing* n = ring->next.get(); n != ring; n = n->next.get()) n->callback->fn(n->callback->arg);
            for (LeaveRing* n = ring->next.get(); n != ring;) {
                LeaveRing* next = n->next.get();
                mem::pool_free(mem::g_heaps.pool_12.get(), n);
                n = next;
            }
            ring->prev = ring;
            ring->next = ring;
            if (u32(g_player_obj) != 0) {
                auto* actor = ptr<engine::Actor>(*ptr<be<u32>>(u32(g_player_obj) + 4));
                using Slot2c = u8* (*)(engine::Actor*);
                u8* o = reinterpret_cast<Slot2c>(actor->vt.get()[11])(actor);
                if (engine::anim_player_uses_heap(ptr<u8>(u32(*reinterpret_cast<be<u32>*>(o + 0xa4))), reinterpret_cast<const u8*>(lv)) != 0) return;
            }
        }
        take();
        if (u32(g.cancel) != 0) {
            g.cancel = 0;
            level_area_drop_hook();
            level_slot_drop_loading();
            g.command = 0;
            return;
        }
        if (u32(area_slot()->flags) & kSlotLoading) {
            ObjClass* level = area_slot()->level.get();
            render::level_unloaded_nop(level);
            orb::handles_release_level(level);
            level_unload(level);
        }
        area_slot()->flags = 0;
        area_slot()->name[0] = 0;
        area_slot()->level = nullptr;
        g.command = 0;
        return;
    }
    case kLevelCmdLoadArea: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        if (u32(g.cancel) != 0) {
            g.cancel = 0;
            level_area_drop_hook();
            level_slot_drop_loading();
            g.command = 0;
            return;
        }
        area_slot()->flags = u32(area_slot()->flags) | kSlotLoading;
        loads_into(g.slots_heap.get(), 0);
        enter(g.hero_level.get());
        std::strncpy(area_slot()->name, cmd(i).name, 10);
        engine::level_file_start(loader, cmd(i).name, 0x10);
        g.command = kLevelCmdLoadAreaPump;
        return;
    }
    case kLevelCmdLoadAreaPump: {
        ObjClass* level = loader->last_level.get();
        if (level && load_cancelled(loader)) {
            g.cancel = 0;
            engine::level_file_abort(loader);
            level_unload(level);
            area_slot()->flags = 0;
            area_slot()->name[0] = 0;
            area_slot()->level = nullptr;
            world_leave();
            level_area_drop_hook();
            level_slot_drop_loading();
            g.command = 0;
            return;
        }
        if (engine::level_file_pump(loader)) return;
        area_slot()->flags = u32(area_slot()->flags) | kSlotLoaded;
        area_slot()->level = g.loader->last_level.get();
        level_activate(area_slot()->level.get());
        world_leave();
        world_leave();
        g.command = 0;
        return;
    }
    case kLevelCmdUnloadItem: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        ObjClass* level = item_slot()->level.get();
        render::level_unloaded_nop(level);
        orb::handles_release_level(level);
        level_unload(level);
        item_slot()->flags = 0;
        item_slot()->level = nullptr;
        game_set_savept_level(g_game_statics.game.get(), nullptr);
        g.command = 0;
        g.savept_loaded = 0;
        return;
    }
    case kLevelCmdLoadItem: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        const s32 n = cmd(i).arg;
        char name[0x20];
        if (s32(g.current) == 0)
            std::snprintf(name, sizeof(name), "%s%d_%d", g_item_level_names[0].get(), s32(g.hero->index), n);
        else
            std::snprintf(name, sizeof(name), "%s%d", g_item_level_names[s32(g.current)].get(), n);
        item_slot()->flags = u32(item_slot()->flags) | kSlotLoading;
        item_slot()->number = u16(n);
        loads_into(g.upgrade_heap.get(), 0);
        world_leave();
        engine::g_level_stacks.outer = addr_of(g.perm.get());
        engine::level_file_start(loader, name, 0x10);
        enter(g.perm.get());
        g.command = kLevelCmdLoadItemPump;
        return;
    }
    case kLevelCmdLoadItemPump: {
        world_leave();
        if (engine::level_file_pump(loader)) {
            enter(g.perm.get());
            return;
        }
        item_slot()->flags = u32(item_slot()->flags) | kSlotLoaded;
        item_slot()->level = g.loader->last_level.get();
        item_slot()->_06 = 0xffff;
        level_activate(item_slot()->level.get());
        level_materials_ready();
        engine::g_level_stacks.outer = 0;
        world_leave();
        enter(g.perm.get());
        g.command = 0;
        return;
    }
    case kLevelCmdStart: {
        const s32 i = take();
        g.current = s32(u16(cmd(i).slot));
        if (u32(g.cancel) != 0) {
            g.cancel = 0;
            level_slot_drop_loading();
            g.command = 0;
            return;
        }
        level_slot_note_areas(g.current);
        level_slot_link_anims(g.current);
        level_slot()->flags = u32(level_slot()->flags) | kSlotActive;
        level_slot_wait_done(level_slot());
        if (g.on_level) g.on_level(g.current, level_slot()->arg);
        g.command = 0;
        return;
    }
    case kLevelCmd15: {
        const s32 i = take();
        (void)i;
        checkpoint_load(cmd(head).name, 0);
        level_post(kLevelCmd16, 0, 0, cmd(head).name);
        g.command = 0;
        return;
    }
    case kLevelCmd16:
        take();
        checkpoint_load(cmd(head).name, 1);
        g.command = 0;
        return;
    case kLevelCmdLoadShell: {
        take();
        g.current = 0;
        level_slot()->flags = u32(level_slot()->flags) | kSlotLoading;
        level_slot()->arg = 0;
        level_slot()->_60 = nullptr;
        loads_into(g.levels_heap.get(), 0);
        std::strncpy(level_slot()->name, "R_Shell", 10);
        if (engine::level_file_start(loader, "R_Shell", 0x10000010)) {
            g.command = kLevelCmdLoadShellPump;
            return;
        }
        level_slot()->flags = 0;
        level_slot()->level = nullptr;
        world_leave();
        g.command = 0;
        return;
    }
    case kLevelCmdLoadShellPump: {
        if (engine::level_file_pump(loader)) return;
        boot::legal_screen_end();
        level_slot()->flags = u32(level_slot()->flags) | kSlotLoaded;
        level_slot()->flags = u32(level_slot()->flags) | kSlotActive;
        level_slot()->level = g.loader->last_level.get();
        level_slot_activate(g.current);
        ObjClass* c1 = g_006cffd0[1].get();
        engine::LevelSet* set = engine::lset(c1);
        ObjClass* base = engine::sub_at(set, set->base_slot);
        if (engine::ObjLink* l = base->active.get()) {
            s32 total = 0;
            for (; l; l = l->next.get()) {
                ObjClass* m = engine::sub_of_hdr(engine::obj_from_active_link(l));
                total += s32(*reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(m) + 0x70));
            }
            for (s32 i = 0; i < total; ++i) {
                engine::Instance* in = engine::instance_set_nth(g_006cffd0[1].get(), u32(i));
                if (!in) continue;
                const u32 slot9 = engine::child_slot(9);
                if (!in->children[slot9]) continue;
                ObjClass* c = g_006cffd0[1].get();
                auto* lv = static_cast<u8*>(c->vt->slot_50(c, in));
                if (u32(*reinterpret_cast<be<u32>*>(lv + 0x88)) != addr_of(level_slot()->level.get())) continue;
                void* child = in->children[slot9].get();
                auto* cam = reinterpret_cast<engine::Camera*>(child ? engine::obj_from_link(child) : nullptr);
                auto* view = static_cast<render::View*>(engine::find_named("The_Viewport"));
                render::view_add_camera(view, cam, 0x201);
                view->_3a8 = 1;
                engine::instance_deactivate_anims(in);
                break;
            }
        }
        g.shell_loaded = 1;
        world_leave();
        g.command = 0;
        return;
    }
    case kLevelCmdLoadSavePt: {
        take();
        g.current = 0;
        g.items[0]->flags = u32(g.items[0]->flags) | kSlotLoading;
        item_slot()->number = 0xffff;
        loads_into(g.upgrade_heap.get(), 0);
        engine::level_file_start(loader, "R_SavePt", 0x10000010);
        g.command = kLevelCmdLoadSavePtPump;
        return;
    }
    case kLevelCmdLoadSavePtPump: {
        if (engine::level_file_pump(loader)) return;
        item_slot()->flags = u32(item_slot()->flags) | kSlotLoaded;
        item_slot()->level = g.loader->last_level.get();
        item_slot()->_06 = 0xffff;
        ObjClass* level = item_slot()->level.get();
        ObjHdr* h = level ? &level->hdr : nullptr;
        ObjClass* m = engine::obj_class_of(h);
        m->vt->activate(m, h);
        level_materials_ready();
        game_set_savept_level(g_game_statics.game.get(), item_slot()->level.get());
        g.savept_loaded = 1;
        world_leave();
        g.command = 0;
        return;
    }
    default:
        return;
    }
}

// @gow1 000366fc
s32 level_command_pending(s32 slot, char* name, u8* flag) {
    LevelSystem& ls = g_level_system;
    s32 found = 0;
    s32 at = ls.head;
    for (s32 n = 0; n < s32(ls.count); ++n) {
        const LevelCommand& c = ls.queue[at];
        if (u16(c.kind) == kLevelCmdLoad) {
            if (s32(u16(c.slot)) == slot) {
                std::strcpy(name, c.name);
                *flag = s32(c.arg) != 1;
                found = 1;
            }
        } else if (u16(c.kind) == kLevelCmdActivate && s32(u16(c.slot)) == slot) {
            found = 1;
            std::memset(name, 0, 10);
            *flag = 0;
        }
        at = (at + 1) % 32;
    }
    return found;
}

void game_flow_level_wait();   // 0xa573c

// @gow1 00036f30
void level_wait_for(const char* level) {
    char names[2][10];
    u8 flags[2];
    level_slots_snapshot(names, flags);
    s32 i = 0;
    while (sdk::stricmp(level, names[i]) != 0) {
        if (i == 1) return;
        ++i;
    }
    const LevelSlot* slot = g_level_system.levels[i].get();
    const u32 f = u32(slot->flags);
    if ((f & kSlotLoading) && slot && sdk::stricmp(level, slot->name) == 0 && (f & kSlotActive)) return;
    game_flow_level_wait();
    std::strcpy(g_00505040, level);
}

// @gow1 00036890
void level_slots_snapshot(char (*names)[10], u8* flags) {
    for (s32 i = 0; i < 2; ++i) {
        char* name = names[i];
        u8* flag = &flags[i];
        std::memset(name, 0, 10);
        *flag = 0;
        if (level_command_pending(i, name, flag) != 0) continue;
        const LevelSlot* s = g_level_system.levels[i].get();
        if (!(u32(s->flags) & kSlotLoading)) continue;
        std::strcpy(name, s->name);
        if (u32(s->flags) & kSlotActive) {
            if (const engine::ObjClass* l = s->level.get())
                *flag = u8((u16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(l) + 8)) >> 2) & 1);
        } else {
            *flag = s32(s->arg) != 1;
        }
    }
}

}
