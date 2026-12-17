#include <cstring>
#include <initializer_list>

#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_0058ddd8[8];
extern gowc::be<gowc::f32> g_0056baec;
}

namespace gowc::engine {
void c26_def_init_empty2(void* d);   // 0x2a45d0
}

namespace gowc::snd {
void sound_buses_set(s32 mask, f32 level, s32 v);   // 0x2a336c
}
namespace gowc::engine {
u32 hashed_sound_find2(u32 hash);                 // 0x2a935c
void c26_obj_play2(void* emitter, u32 sound);     // 0x2a3f68
}
namespace gowc::fx {
void spring_nop();   // 0x521468
}

namespace gowc::game {

f32 ease_hermite2(f32 t, f32 a, f32 b);   // 0x25b6d0

namespace {

be<u32>& w32(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
be<s32>& s32at(u8* p, u32 off) { return *reinterpret_cast<be<s32>*>(p + off); }
be<f32>& f32at(u8* p, u32 off) { return *reinterpret_cast<be<f32>*>(p + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

engine::ObjClass* class_of_hdr(u32 o) {
    return engine::obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(p8(o) + 2)));
}

void obj_deactivate(u32 o) {
    engine::ObjClass* c = class_of_hdr(o);
    c->vt->deactivate(c, ptr<engine::ObjHdr>(o));
}

void obj_activate(u32 o) {
    engine::ObjClass* c = class_of_hdr(o);
    c->vt->activate(c, ptr<engine::ObjHdr>(o));
}

// @gow2 0013f22c @gow2 0013f310
void sound_group_construct2(u8* g, u8* handle) {
    w32(g_0058ddd8, 4) = addr_of(g);
    w32(g, 0x118) = addr_of(handle);
    w32(g, 0x108) = 0u;
    w32(g, 0x104) = 0u;
    u8 def[0x58];
    engine::c26_def_init_empty2(def);
    auto& flags = *reinterpret_cast<be<u16>*>(def + 0x46);
    flags = u16(flags) | 0x200;
    engine::ObjClass* m = engine::obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(def + 2)));
    w32(g, 0x10c) = addr_of(m->vt->create(m, reinterpret_cast<engine::ObjDef*>(def)));
    obj_deactivate(w32(g, 0x118));
}

// @gow2 0013f4ec
void sound_group_frame2(u8* g) {
    const f32 t = f32(f32at(g, 0x100)) + f32(g_0056baec);
    f32at(g, 0x100) = t;
    const u32 st = w32(g, 0x108);
    f32 k = 1.0f;
    u8* def = p8(w32(g, 0x104));
    if (st == 1) {
        if (t > f32(f32at(def, 0x1c))) {
            w32(g, 0x108) = 2u;
        } else {
            k = ease_hermite2(t / f32(f32at(def, 0x1c)), f32at(def, 0x20), f32at(def, 0x24));
        }
    } else if (st == 3) {
        if (t > f32(f32at(def, 0x28))) {
            w32(g, 0x108) = 0u;
            snd::sound_buses_set(-1, 1.0f, 0);
            w32(g, 0x110) = 0x400u;
            for (u32 j = 0; j < 16; ++j) {
                f32at(g, j * 8) = 1.0f;
                w32(g, j * 8 + 4) = 0u;
            }
            obj_deactivate(w32(g, 0x10c));
            obj_deactivate(w32(g, 0x118));
            w32(g_0058ddd8, 0) = 0u;
            return;
        }
        k = 1.0f - ease_hermite2(t / f32(f32at(def, 0x28)), f32at(def, 0x2c), f32at(def, 0x30));
    } else if (st == 0) {
        return;
    }
    def = p8(w32(g, 0x104));
    const u32 head = w32(def, 0x18);
    const s32 n = s32(head & 0xfff);
    for (s32 i = 0; i < n; ++i) {
        u8* list = p8(w32(g, 0x104)) + 0x18;
        const u32 word = w32(list, 0);
        u8* base = word ? list + (s32(word) >> 12) : nullptr;
        u8* e = base + i * 0xc;
        const u16 mask = *reinterpret_cast<be<u16>*>(e);
        const f32 level = f32at(e, 4);
        const s32 value = s16(*reinterpret_cast<be<s16>*>(e + 8));
        for (u32 j = 0; j < 16; ++j) {
            if (!((mask >> j) & 1)) continue;
            u8* slot = g + j * 8;
            const f32 l0 = f32at(slot, 0);
            const s32 v0 = s32at(slot, 4);
            f32at(slot, 0x80) = k * (level - l0) + l0;
            s32at(slot, 0x84) = v0 + s32(k * f32(value - v0));
        }
    }
    const s32 mb = s32at(g, 0x110);
    const s32 mix = mb + s32(k * f32(0x400 - mb));
    s32at(g, 0x114) = mix;
    w32(p8(w32(g, 0x10c)), 0x98) = u32(mix);   // 0x2a3674
    for (u32 j = 0; j < 16; ++j)
        snd::sound_buses_set(s32(1u << j), f32at(g, 0x80 + j * 8), s32at(g, 0x84 + j * 8));
}

// @gow2 003b6c00
void sound_group_handle_release2(u8* o) {
    if (const u32 g = w32(o, 0x50)) mem::free_checked(p8(g));
    w32(o, 0x50) = 0u;
}

// @gow2 003b6c48
void sound_group_handle_tick2(u8* o) { sound_group_frame2(p8(w32(o, 0x50))); }

}

// @gow2 003b6c54
void sound_group_handle_run2(u8* o) {
    if (!w32(o, 0x50)) {
        void* g = mem::alloc(0x11c);
        sound_group_construct2(static_cast<u8*>(g), o);
        w32(o, 0x50) = addr_of(g);
    }
    w32(o, 0x48) = u32(reinterpret_cast<uintptr_t>(&sound_group_handle_release2));
    if (!(u16(*reinterpret_cast<be<u16>*>(o + 4)) & 4)) return;
    if (const u32 in = w32(o, 0x18))
        if (u16(*reinterpret_cast<be<u16>*>(p8(in) + 4)) & 1) return;
    w32(o, 0x3c) = u32(reinterpret_cast<uintptr_t>(&sound_group_handle_tick2));
    if (s16(*reinterpret_cast<be<s16>*>(o + 0x2a)) < 0) return;
    sound_group_frame2(p8(w32(o, 0x50)));
}

// @gow2 0013f3f4
void sound_group_stop2() {
    w32(g_0058ddd8, 0) = 0u;
    u8* g = p8(w32(g_0058ddd8, 4));
    w32(g, 0x108) = 0u;
    for (u32 off : {0x118u, 0x10cu}) {
        const u32 o = w32(g, off);
        if (u16(*reinterpret_cast<be<u16>*>(p8(o) + 4)) & 4) obj_deactivate(o);
    }
    snd::sound_buses_set(-1, 1.0f, 0);
}

namespace {

// @gow2 0013f028
bool sound_group_start2(u8* g, u8* o) {
    const u32 def = w32(o, 0x6c);
    w32(g, 0x104) = def;
    if (!def) return false;
    w32(g, 0x100) = 0u;
    if (w32(g_0058ddd8, 0) != 0) {
        for (u32 j = 0; j < 16; ++j) {
            f32at(g, j * 8) = f32(f32at(g, 0x80 + j * 8));
            w32(g, j * 8 + 4) = u32(w32(g, 0x84 + j * 8));
        }
        w32(g, 0x110) = u32(w32(g, 0x114));
    } else {
        w32(g, 0x110) = 0x400u;
        for (u32 j = 0; j < 16; ++j) {
            w32(g, 0x84 + j * 8) = 0u;
            f32at(g, j * 8) = 1.0f;
            f32at(g, 0x80 + j * 8) = 1.0f;
            w32(g, j * 8 + 4) = 0u;
        }
        obj_activate(w32(g, 0x10c));
        obj_activate(w32(g, 0x118));
        if (const u32 hash = w32(p8(w32(g, 0x104)), 0x14))
            if (const u32 snd = engine::hashed_sound_find2(hash)) engine::c26_obj_play2(p8(w32(g, 0x10c)), snd);
    }
    w32(g, 0x108) = 1u;
    w32(g_0058ddd8, 0) = addr_of(o);
    return true;
}

// @gow2 0013ee9c
void sound_group_end2(u8* g, u8* o) {
    if (w32(g_0058ddd8, 0) != addr_of(o)) return;
    w32(g, 0x110) = 0u;
    w32(g, 0x108) = 3u;
    w32(g, 0x100) = 0u;
    for (u32 j = 0; j < 16; ++j) {
        w32(g, j * 8 + 4) = 0u;
        f32at(g, j * 8) = 1.0f;
    }
}

// @gow2 0013eefc
void sound_group_mod_release2(u8* o) { sound_group_end2(p8(w32(g_0058ddd8, 4)), o); }

}

// @gow2 0013f1bc
void sound_group_mod_run2(u8* o) {
    if (sound_group_start2(p8(w32(g_0058ddd8, 4)), o)) {
        w32(o, 0x3c) = u32(reinterpret_cast<uintptr_t>(&fx::spring_nop));
        w32(o, 0x48) = u32(reinterpret_cast<uintptr_t>(&sound_group_mod_release2));
        return;
    }
    *reinterpret_cast<be<s16>*>(o + 0x2a) = -1;
}

}
