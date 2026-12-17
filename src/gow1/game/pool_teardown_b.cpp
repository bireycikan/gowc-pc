#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"

extern "C" gowc::bep<gowc::vfs::TweakTemplate> g_00561e58;

namespace gowc::vfs {
void template_make_instance(TweakTemplate* t);
}
namespace gowc::engine {
extern mem::Pool* g_break_piece_pool;
}
namespace gowc::game {
extern bep<mem::Pool> g_aura_pool;

// @gow1 0004ee1c
void break_piece_pool_destroy() {
    mem::pool_destroy(engine::g_break_piece_pool);
    engine::g_break_piece_pool = nullptr;
}

// @gow1 000bdd18
void aura_pool_destroy() {
    mem::pool_destroy(g_aura_pool.get());
    g_aura_pool = nullptr;
}

// @gow1 000de3dc
void wadinfo_group_make(const u8* def) {
    vfs::TweakTemplate* t = g_00561e58.get();
    t->ref_num = u16(*reinterpret_cast<const be<u16>*>(def + 0x12));
    vfs::template_make_instance(t);
}

}
