#include "gow1/mem/heap.h"
#include "gow1/particle/particle_writer.h"

namespace gowc::particle {

// @gow2 0028e1f8
ParticleBlock* part_block_alloc(engine::ObjClass* mgr) {
    auto* pool = (*reinterpret_cast<bep<mem::Pool>*>(reinterpret_cast<u8*>(mgr) + 0x54)).get();
    return static_cast<ParticleBlock*>(mem::pool_alloc_counted(pool, true, 0xa000));
}

}
