#include <cmath>

#include "gow1/engine/frame_registry.h"
#include "gow1/libm/libm.h"
#include "gow1/engine/object.h"
#include "gow1/engine/sound_voice.h"

namespace gowc::engine {

void* c24_named_find_or_make(const char* name);
void sound_voice_start(SoundVoice* v, const ObjDef* sound);

// @gow1 00149dac
void trail_set_vec_150(u8* trail, Vec4 v) {
    auto* d = reinterpret_cast<be<f32>*>(trail + 0x150);
    d[0] = f32(v.x);
    d[3] = f32(v.w);
    d[1] = f32(v.y);
    d[2] = f32(v.z);
}

// @gow1 001429ec
u32 light_target_kind_code(const u8* t) {
    switch (s16(*reinterpret_cast<const be<s16>*>(t + 0x34))) {
    case 1: return 0x58;
    case 2: return 0x52;
    case 0: return 0x54;
    default: return 0;
    }
}

// @gow1 001b3684
void sound_voice_start_named(SoundVoice* v, const char* name) {
    sound_voice_start(v, static_cast<const ObjDef*>(c24_named_find_or_make(name)));
}

}

namespace gowc::render {

}

#include "gow1/engine/stopwatch.h"

namespace gowc::engine {

}

namespace gowc::render {

}

namespace gowc::render {

}

namespace gowc::engine {

namespace {
ObjHdr* record_obj(const u8* rec) { return ptr<ObjHdr>(u32(*reinterpret_cast<const be<u32>*>(rec + 0x58)) + 4); }
}

// @gow1 001cd4c0
void record_obj_activate(const u8* rec) {
    ObjHdr* h = record_obj(rec);
    if (u16(h->state) & kObjStateActive) return;
    ObjClass* c = obj_class_of(h);
    c->vt->activate(c, h);
}

// @gow1 001cdd90
void record_obj_deactivate(const u8* rec) {
    ObjHdr* h = record_obj(rec);
    if (!(u16(h->state) & kObjStateActive)) return;
    ObjClass* c = obj_class_of(h);
    c->vt->deactivate(c, h);
}

// @gow1 001cdd04
void record_obj_kill(const u8* rec) {
    ObjHdr* h = record_obj(rec);
    h->state = u16(u16(h->state) | 3);
    if (u16(h->state) & kObjStateActive) return;
    ObjClass* c = obj_class_of(h);
    c->vt->destroy(c, h);
}

}

#include "gow1/engine/heap_array.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

void class8_array_dtor(HeapArray* a);

// @gow1 00196c94 @gow2-twin 0028d5dc @gow2-twin 0028d64c @gow1 00196d04
void class8_record_destruct(u8* r) {
    mem::free(ptr<void>(u32(*reinterpret_cast<const be<u32>*>(r + 0x6c))));
    class8_array_dtor(reinterpret_cast<HeapArray*>(r + 0x10));
}

}

#include <cstring>

#include "gow1/vfs/vfs.h"
#include "gow1/vfs/variables.h"

extern "C" gowc::u8 g_006d2120[0x14];
extern "C" gowc::be<gowc::f32> g_00563a64[4];


namespace gowc::engine {

// @gow1 0014c404
void effect_interpolator_vars() {
    const char* dir = "/Effects/Interpolators";
    vfs::cursor_find(vfs::g_vfs.cursor.get(), dir);
    vfs::add_f32(dir, "Emitter Rotate", &g_00563a64[0]);
    vfs::add_f32(dir, "Emitter Translate", &g_00563a64[1]);
    vfs::add_f32(dir, "Trail Rotate", &g_00563a64[2]);
    vfs::add_f32(dir, "Trail Translate", &g_00563a64[3]);
}

}

namespace gowc::render {

}

namespace gowc::engine {

}

namespace gowc::render {

}

namespace gowc::engine {

}

namespace gowc::engine {

}
