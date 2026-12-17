#include <cstdio>
#include <cstring>

#include "gow1/engine/c4_object.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/model_obj.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow1/mem/heap.h"
#include "gow2/game/c4_handle2.h"
#include "gow2/game/effect_handle2.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::u8 g_0058cd9c[];
extern gowc::be<gowc::u32> g_007eec6c;
extern gowc::be<gowc::u32> g_00576834;
extern gowc::be<gowc::f32> g_0056baf0;
extern gowc::be<gowc::f32> g_0056bafc[];
}

namespace gowc::engine {
ObjClass* c4_obj_parent_level(ObjHdr* o);                            // 0x24eed8
Instance* instance_from_name2(const char* name);                    // 0x24ee58
void instance_def_release2(Instance* in);                           // 0x24ea98
void message_post2(ObjClass* sys, void* instance, const void* msg);  // 0x2347b4
mem::Pool* dyna_pool_find(u8* desc, mem::Heap* heap);               // 0x2abbb8
void* find_named_hash2(u32 hash, u8* level);                        // 0x232f44
}

namespace gowc::game {
u8* spawn_handler_find2(const char* name, u32 level);                                 // 0x1b910
void spawn_handler_params2(u8* h, u8* out);                                           // 0x2ce00
engine::Instance* spawn_handler_spawn2(u8* h, u8* data, const engine::Mat4* place);   // 0x2d630
void hit_volumes_set2(f32 t, void* hv, u8* set, u32 now);                             // 0xec2e0
void actor_sleep_tree2(u8* a);                                                        // 0x65c4c

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }
engine::ObjClass* cls(u32 i) { return engine::obj_class_by_index(i); }
u8* handle_entry(u32 h) {
    if (h & 0xe0000000u) return nullptr;
    u8* e = p8(u32(g_00577518) + 8 + (h & 0x1ff) * 12);
    return u32(w(e, 0)) == h ? e : nullptr;
}
u8* handle_obj(u32 h) {
    u8* e = handle_entry(h);
    return e ? p8(w(e, 8)) : nullptr;
}
bool handle_live(u32 h) {
    u8* e = handle_entry(h);
    return e && u32(w(e, 4)) != 0;
}
u8* rel(u8* at_) {
    const u32 o = w(at_, 0);
    return o ? at_ + o : nullptr;
}
u8* level_of(u32 instance) {
    engine::ObjClass* c = cls(1);
    return static_cast<u8*>(c->vt->slot_50(c, ptr<engine::ObjHdr>(instance)));
}
u32 first_owner(u8* in) {
    const u32 head = w(in, 0xf4);
    if (!head) return 0u;
    const u32 first = w(p8(head), 0);
    return first == head ? 0u : u32(w(p8(first), 8));
}
void obj_end(u8* o) { at<be<u16>>(o, 4) = u16(u32(at<be<u16>>(o, 4)) | 3u); }
void effect_stop(u8* fx) {
    auto* h = reinterpret_cast<orb::FxHandle2*>(fx);
    w(fx, 4) = u32(w(fx, 4)) | orb::kFx2Stop;
    orb::fx_handle_set_rate2(h, 0.0f);
    orb::fx_handle_set_bones2(h, nullptr);
}

// @gow2 000dddec
u8* bone_data_find2(u8* in) {
    char name[0x50];
    std::snprintf(name, sizeof name, "%s_BD", reinterpret_cast<const char*>(p8(w(in, 0x1c)) + 8));
    return p8(engine::level_find(p8(w(level_of(addr_of(in)), 0x88)), name));
}

// @gow2 001017d4
u8* grow_alloc2(u8* level) {
    mem::Pool* p = engine::dyna_pool_find(g_0058cd9c, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return p ? static_cast<u8*>(mem::pool_alloc(p)) : nullptr;
}

// @gow2 00101774
void grow_free2(u8* s) {
    if (mem::Pool* p = engine::dyna_pool_find(g_0058cd9c, mem::heap_of(addr_of(s)))) mem::pool_free(p, s);
}

void grow_drop2(u8* s, bool stop_fx) {
    if (stop_fx)
        if (u8* fx = handle_obj(w(s, 0xc))) effect_stop(fx);
    w(s, 0xc) = 0u;
    if (const u32 in = w(s, 8)) {
        u8* lvl = reinterpret_cast<u8*>(engine::c4_obj_parent_level(ptr<engine::ObjHdr>(u32(g_007eec6c))));
        if (!(u32(at<be<u16>>(lvl, 8)) & 2)) {
            auto* hdr = ptr<engine::ObjHdr>(in);
            if (!(u32(hdr->state) & 4)) {
                engine::ObjClass* c = engine::obj_class_of(hdr);
                c->vt->activate(c, hdr);
            }
            engine::instance_def_release2(ptr<engine::Instance>(in));
        }
        w(s, 8) = 0u;
    }
    grow_free2(s);
}

// @gow2 00101620
void grow_prepare2(u8* s, u32 level) {
    u8* sh = spawn_handler_find2(reinterpret_cast<const char*>(rel(p8(w(s, 4)) + 0x2c)), level);
    if (!sh) return;
    u8 data[0x1c];
    spawn_handler_params2(sh, data);
    u8* d = static_cast<u8*>(engine::find_named_hash2(at<be<u32>>(data, 0), nullptr));
    u8* d1 = d ? rel(d) : nullptr;
    const char* name = d1 ? reinterpret_cast<const char*>(rel(d1)) : nullptr;
    engine::Instance* in = engine::instance_from_name2(name);
    w(s, 8) = addr_of(in);
    if (!in) return;
    auto* hdr = reinterpret_cast<engine::ObjHdr*>(in);
    engine::ObjClass* c = engine::obj_class_of(hdr);
    c->vt->deactivate(c, hdr);
}

// @gow2 00101c78
void grow_tick2(u8* s, u8* c) {
    f(s, 0) = f32(f(s, 0)) - f32(g_0056bafc[0]) * f32(g_0056baf0);
    u8* d = p8(w(s, 4));
    const f32 t = f(s, 0);
    if (!(t < f32(f(d, 0x20))) || !u32(w(d, 0x30))) return;
    if (u8* fx = handle_obj(w(s, 0xc))) {
        f32 rate = 1.0f;
        if (!(t < 0.0f)) {
            const f32 lo = f(d, 0x1c);
            rate = (1.0f - t / f32(f(d, 0x20))) * (1.0f - lo) + lo;
        }
        orb::fx_handle_set_rate2(reinterpret_cast<orb::FxHandle2*>(fx), rate);
        return;
    }
    const u32 in = w(c, 4);
    {
        u8* rec = p8(w(level_of(in), 0x88));
        auto* rh = reinterpret_cast<engine::ObjHdr*>(rec + 4);
        engine::ObjClass* rc = engine::obj_class_of(rh);
        rc->vt->slot_40(rc, rh);
        auto* lh = reinterpret_cast<engine::ObjHdr*>(level_of(in) + 4);
        engine::ObjClass* lc = engine::obj_class_of(lh);
        lc->vt->slot_40(lc, lh);
    }
    auto* def = static_cast<const engine::ObjDef*>(engine::find_hashed(w(d, 0x30)));
    engine::Mat4 m{};
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1.0f;
    engine::ObjClass* c22 = cls(22);
    orb::FxHandle2* h = orb::fx_handle_alloc2(p8(c22->vt->slot_48(c22)));
    if (h) orb::fx_handle_construct_def_at2(h, def, 1, m, ptr<engine::Instance>(in), -3);
    cls(1)->vt->slot_44(cls(1));
    c22->vt->slot_44(c22);
    if (!h || s32(u32(h->flags)) < 0) return;
    if (u8* bd = bone_data_find2(p8(in))) orb::fx_handle_set_bones2(h, bd);
    h->flags = u32(h->flags) & ~0x10000000u;
    w(s, 0xc) = u32(h->handle);
}

void grow_spawned_frame2(u8* o);

// @gow2 00102498
void grow_move_frame2(u8* o) {
    u8* s = p8(w(o, 0x50));
    u8* c = handle_obj(w(o, 0x64));
    if (!handle_live(w(o, 0x68))) {
        if (s) grow_drop2(s, true);
        w(o, 0x50) = 0u;
        obj_end(o);
        return;
    }
    if (!c) return;
    u8* d = p8(w(s, 4));
    f32 scale;
    bool spawn;
    u8* mv = p8(w(p8(w(c, 0x1c0)), 0xb0));
    if (!mv) {
        scale = f32(f(d, 0x24)) + 1.0f;
        spawn = true;
    } else {
        u8* ap = p8(w(mv, 4));
        f32 len = 0.0f;
        if (const u32 clip = w(ap, 0x3c)) len = f(p8(clip), 0x14);
        const f32 p = f32(f(ap, 0xc)) / len;
        if (p <= 0.0f) {
            scale = f32(f(d, 0x24)) * 0.0f + 1.0f;
            spawn = false;
        } else if (p < 1.0f) {
            scale = p * f32(f(d, 0x24)) + 1.0f;
            spawn = !(p <= 0.95f);
        } else {
            scale = f32(f(d, 0x24)) + 1.0f;
            spawn = true;
        }
    }
    u8* in = p8(w(c, 4));
    engine::Mat4 m;
    std::memcpy(&m, in + 0x20, sizeof m);
    if (spawn) {
        const u32 lvl = w(level_of(addr_of(in)), 0x88);
        u8* sh = spawn_handler_find2(reinterpret_cast<const char*>(rel(d + 0x2c)), lvl);
        if (!sh) {
            obj_end(o);
        } else {
            u8 data[0x1c];
            spawn_handler_params2(sh, data);
            at<be<u16>>(data, 4) = at<be<u16>>(p8(w(c, 0x1b0)), 0x30);
            if (u8* fx = handle_obj(w(s, 0xc))) effect_stop(fx);
            actor_sleep_tree2(c);
            if (s) grow_drop2(s, false);
            w(o, 0x50) = 0u;
            engine::Mat4 place;
            engine::mat4_orthonormalize(&place, &m);
            engine::Instance* g = spawn_handler_spawn2(sh, data, &place);
            if (!g) {
                obj_end(o);
            } else {
                w(o, 0x68) = first_owner(reinterpret_cast<u8*>(g));
                at<bfn<void(u8*)>>(o, 0x3c) = grow_spawned_frame2;
            }
        }
    }
    for (u32 r = 0; r < 3; ++r)
        for (u32 k = 0; k < 4; ++k) f(in, 0x20 + r * 16 + k * 4) = f32(m.m[r * 4 + k]) * scale;
    for (u32 k = 0; k < 4; ++k) f(in, 0x50 + k * 4) = f32(m.m[12 + k]);
    engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
    at<be<u64>>(in, 0x68) = s16(at<be<s16>>(in, 0x60)) == -1 ? u64(engine::g_xform_stamp) : 0u;
}

// @gow2 00101820
void grow_spawned_frame2(u8* o) {
    if (handle_live(w(o, 0x68))) return;
    if (u8* c = handle_obj(w(o, 0x64))) {
        engine::InstanceEvent ev{};
        ev.type = 0x405;
        engine::message_post2(cls(19), p8(w(c, 4)), &ev);
    }
    obj_end(o);
}

// @gow2 00102048
void grow_wait_frame2(u8* o) {
    u8* c = handle_obj(w(o, 0x64));
    u8* s = p8(w(o, 0x50));
    if (!handle_live(w(o, 0x68))) {
        if (s) grow_drop2(s, true);
        w(o, 0x50) = 0u;
        obj_end(o);
        return;
    }
    if (!c) return;
    if (engine::vcall<u32>(c, 28)) return;
    if (!u32(w(s, 8))) {
        if (!u32(g_00576834)) grow_prepare2(s, w(level_of(w(c, 4)), 0x88));
        return;
    }
    grow_tick2(s, c);
    if (!(f32(f(s, 0)) < 0.0f)) return;
    hit_volumes_set2(-1.0f, p8(w(c, 0x1c0)), rel(p8(w(s, 4)) + 0x28), 1);
    at<bfn<void(u8*)>>(o, 0x3c) = grow_move_frame2;
}

// @gow2 001023a4
void grow_release2(u8* o) {
    if (u8* s = p8(w(o, 0x50))) {
        grow_drop2(s, false);
        w(o, 0x50) = 0u;
    }
}
}

// @gow2 00101a04
void scr_grow_timer2(engine::C4Obj* co) {
    u8* o = reinterpret_cast<u8*>(co);
    u8* c = handle_obj(w(o, 0x64));
    u8* d = p8(w(o, 0x6c));
    engine::ObjClass* c22 = cls(22);
    u8* s = grow_alloc2(p8(c22->vt->slot_48(c22)));
    if (!s) {
        at<be<s16>>(o, 0x2a) = -1;
        return;
    }
    w(s, 4) = addr_of(d);
    w(s, 8) = 0u;
    const f32 base = f(d, 0x14);
    f(s, 0) = engine::rng_next(&engine::g_rng) * f32(f(p8(w(s, 4)), 0x18)) + base;
    w(s, 0xc) = 0u;
    auto* h = reinterpret_cast<u8*>(c4_handle_spawn2(0x1000, reinterpret_cast<void*>(grow_wait_frame2)));
    w(h, 0x50) = addr_of(s);
    at<bfn<void(u8*)>>(h, 0x48) = grow_release2;
    w(h, 0x64) = u32(w(o, 0x64));
    at<be<s16>>(o, 0x2a) = -1;
    w(h, 0x68) = c ? first_owner(p8(w(c, 4))) : 0u;
}

}
