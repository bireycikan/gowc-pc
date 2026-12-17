#include "gow1/engine/frame_registry.h"
#include "gow1/mem/heap.h"
#include "gow2/engine/script_types.h"

extern "C" {
void scr_mirror_run2(gowc::engine::C4Obj* o);
}

namespace gowc::game {
void scr_mirror_first_run2(engine::C4Obj* o);   // 0x418d54
void scr_mirror_release2(engine::C4Obj* o);     // 0x418c74
void scr_cloth_first_run2(engine::C4Obj* o);   // 0x2e3c20
void frame_register_current(const char* name, void* value);   // 0x2500cc
}

namespace gowc::engine {

bep<mem::Pool> g_script_type_pool;   // @gow2 007eea64

// @gow2 00250410
void script_type_pool_init() {
    if (g_script_type_pool) return;
    g_script_type_pool = mem::pool_create(mem::heap_current(), 0x1c, 0x20, 0x20, 4);
}

// @gow2 0024fef8
void script_type_free(void* d) { mem::pool_free(g_script_type_pool.get(), d); }

// @gow2 002503d4
void script_type_pool_destroy() {
    mem::pool_destroy(g_script_type_pool.get());
    g_script_type_pool = nullptr;
}

// @gow2 00250480
ScriptTypeDesc* script_type_alloc() {
    if (!g_script_type_pool) script_type_pool_init();
    return static_cast<ScriptTypeDesc*>(mem::pool_alloc(g_script_type_pool.get()));
}

// @gow2 002504f0
void script_type_register_run(const char* name, C4Fn* run) {
    ScriptTypeDesc* d = script_type_alloc();
    d->run = run;
    d->release = nullptr;
    d->_00 = nullptr;
    d->first = nullptr;
    d->_08 = 0;
    d->_10 = 0;
    d->_14 = 0;
    game::frame_register_current(name, d);
}

// @gow2 00235f28
void scr_mirror_register() {
    ScriptTypeDesc* d = script_type_alloc();
    d->_14 = 0;
    d->_00 = nullptr;
    d->_08 = 0;
    d->_10 = 0;
    d->first = game::scr_mirror_first_run2;
    d->run = scr_mirror_run2;
    d->release = game::scr_mirror_release2;
    game::frame_register_current("SCR_Mirror", d);
}

// @gow2 002d22ac
void script_types_register() {
    scr_mirror_register();
    script_type_register_run("SCR_cloth", game::scr_cloth_first_run2);
}

}
