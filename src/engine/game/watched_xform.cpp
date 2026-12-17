#include "engine/game/watched_xform.h"

#if GOWC_GAME == 2
#include "engine/mem/heap.h"
namespace gowc::engine { mem::Pool* dyna_pool_find(u8* desc, mem::Heap* heap); }   // 0x2abbb8
namespace gowc::game { void watched_xform_destroy2(WatchedXform* w); }
#endif

namespace gowc::game {

namespace {
using VFn = void (*)();
#if GOWC_GAME == 1
}
extern const void* const g_watched_xform_vt;   // 0x4d2ae0
namespace {
const void* watched_xform_vt() { return g_watched_xform_vt; }
#else
const VFn k_watched_xform_vt2[] = {reinterpret_cast<VFn>(watched_xform_dtor),
                                   reinterpret_cast<VFn>(watched_xform_destroy2)};
const void* watched_xform_vt() { return k_watched_xform_vt2; }
#endif
}

CombatFileStatics g_combat_files;   // @gow1 00560a48 @gow2 0058bb3c

// @gow1 000d8dd4 @gow2 000f1398
void watched_xform_register(WatchedXform* w) { g_combat_files.xforms[g_combat_files.xform_count++] = w; }

// @gow1 000d8df4 @gow2 000f13b8
void watched_xform_unregister(WatchedXform* w) {
    const u32 n = g_combat_files.xform_count;
    bool found = false;
    for (u32 i = 0; i < n; i++) {
        if (found) g_combat_files.xforms[i - 1] = g_combat_files.xforms[i].get();
        else if (g_combat_files.xforms[i].get() == w) found = true;
    }
    if (found) g_combat_files.xform_count = u8(n - 1);
}

// @gow1 000d90d4 @gow2 000f1604 @gow2 000f1614 @gow1 000d90e4
void watched_xform_dtor(WatchedXform* w) {
    *reinterpret_cast<bep<const void>*>(w) = watched_xform_vt();
    watched_xform_unregister(w);
}

#if GOWC_GAME == 2
// @gow2 000f15cc
void watched_xform_destroy2(WatchedXform* w) {
    *reinterpret_cast<bep<const void>*>(w) = watched_xform_vt();
    watched_xform_unregister(w);
    if (mem::Pool* p = engine::dyna_pool_find(g_combat_files.disk_desc, mem::heap_of(addr_of(w)))) mem::pool_free(p, w);
}

// @gow2 000f1568
void validity_disk_free_own2(void* rec) {
    if (mem::Pool* p = engine::dyna_pool_find(g_combat_files.disk_desc, mem::heap_of(addr_of(rec)))) mem::pool_free(p, rec);
}

// @gow2 000f175c
void validity_disk_free_level2(void* rec, const u8* level) {
    mem::Heap* heap = ptr<mem::Heap>(u32(*reinterpret_cast<const be<u32>*>(level + 0x9c)));
    if (mem::Pool* p = engine::dyna_pool_find(g_combat_files.disk_desc, heap)) mem::pool_free(p, rec);
}
#endif

// @gow1 000d97b8 @gow1 000d9170 @gow2 000f18b4 @gow2 000f1ac0
void watched_xform_construct(WatchedXform* w) {
    w->vt = watched_xform_vt();
    for (u32 i = 0; i < 16; i++) w->m.m[i] = (i % 5) == 0 ? 1.0f : 0.0f;
    w->_44 = 0;
    w->flags = 0;
    w->_4c = 0;
    w->_50 = 0;
    for (auto& v : w->cells) v = 0;
    for (auto& v : w->hidden) v = 0;
    w->flags = u32(w->flags) | 0x10000000;
    watched_xform_register(w);
}

}
