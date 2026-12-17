#include "gowc/types.h"
#include "gow1/core/log.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"
#include "gow1/platform/trophy.h"
#include "gow1/render/draw_context.h"
#include "gow1/sound/sound_init.h"
#include "platform/exit_trace.h"
#include "sdk/ps3_api.h"

namespace gowc::ps3std {
[[noreturn]] void exit_final(s32 code);
}

namespace gowc::engine {
extern ModelPass g_model_pass;   // 0x7f3f70
void class8_array_dtor(HeapArray* a);   // 0x3a688c
void* instance_cache_find_named2(const char* name);   // 0x24dc54
Instance* instance_level_find_node2(InstanceLevel* l, ObjClass* parent, u32 node_id);   // 0x253564
}

namespace gowc::render {

// @gow2 002b52c8
void pad_end2() {
    if (const s32 r = cellPadEnd()) core::log_printf("ERROR: cellPadEnd () error %d\n", r);
}

// @gow2 00242370
void render_shutdown() {
    pad_end2();
    platform::trophy_shutdown();
    draw_context_flip_and_wait(g_draw_context.get());
    sound::platform_shutdown();
    platform::exit_trace::note("game shutdown: the system asked the game to exit, _Exit(1)");   // PC: diagnostics
    ps3std::exit_final(1);
}

}

namespace gowc::engine {

namespace {
u8* p8(u32 a) { return ptr<u8>(a); }
be<u32>& w(void* b, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(b) + off); }
}

// @gow2 002858c8
s32 model_pass_reset2() {
    g_model_pass._00 = 0;
    return 0;
}

// @gow2 0028d5dc @gow2 0028d64c
void class8_record_destruct2(u8* r) {
    mem::free(ptr<void>(u32(w(r, 0x6c))));
    class8_array_dtor(reinterpret_cast<HeapArray*>(r + 0x10));
}

// @gow2 0024dd48
s32 instance_cache_has_named2(const char* name) { return instance_cache_find_named2(name) != nullptr ? 1 : 0; }

// @gow2 0025372c
Instance* level_class_find_node2(ObjClass* c, ObjClass* parent, u16 node_id) {
    for (u32 link = w(c, 0x24); link != 0; link = w(p8(link), 0)) {
        auto* il = link == 8 ? nullptr : ptr<InstanceLevel>(link - 0xc);
        if (Instance* in = instance_level_find_node2(il, parent, node_id)) return in;
    }
    return nullptr;
}

// @gow2 0042bd70
void world_level_base_dtor2(ObjClass* c) {
    auto* head = reinterpret_cast<SelfRing*>(reinterpret_cast<u8*>(c) + 0x38);
    for (SelfRing* n = head->next.get(); n != head;) {
        SelfRing* next = n->next.get();
        mem::pool_free(mem::g_heaps.pool_12.get(), n);
        n = next;
    }
    head->next = head;
    head->prev = head;
    c->vt = &g_obj_class_root_vt;
}

// @gow2 0042be68
void world_level_base_destroy_self2(ObjClass* c) {
    world_level_base_dtor2(c);
    mem::free_checked(c);
}

// @gow2 004292f8
bool world_level_base_can_deactivate2(ObjClass*, ObjHdr* o) {
    u8* l = o ? reinterpret_cast<u8*>(o) - 4 : nullptr;
    w(l, 0x30) = u32(w(l, 0x30)) - 1;
    if (u32(w(l, 0x30)) != 0) {
        if (u16(o->state) & kObjStateDestroy) w(l, 0x2c) = u32(w(l, 0x2c)) - 1;
        return false;
    }
    const u32 head = addr_of(l) + 0x38;
    for (u32 n = w(l, 0x38); n != head;) {
        const u32 next = w(p8(n), 0);
        const u32 obj = w(p8(n), 8);
        ObjHdr* h = obj ? ptr<ObjHdr>(obj + 4) : nullptr;
        if (h && (u16(h->state) & kObjStateActive)) {
            ObjClass* m = obj_class_of(h);
            m->vt->deactivate(m, h);
        }
        n = next;
    }
    return true;
}

}

namespace gowc::game {
struct SavedObj;
void saved_obj_dtor2(void* o);   // 0x3a7260

// @gow2 0039ba50
void saved_obj_destroy2(SavedObj* o) {
    saved_obj_dtor2(o);
    mem::free_checked(o);
}
}
