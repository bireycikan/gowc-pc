#include "gow2/game/effect_handle2.h"
#include "engine/orb/frame_from_up.h"

#include "engine/game/obj_handles.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/mem/heap.h"
#include "gow1/render/view.h"
#include "gow2/engine/dyna_desc.h"
#include "gow1/engine/frame_registry.h"

extern "C" {
extern gowc::bep<void> g_00577518;
extern gowc::u8 g_005786b0[];
}

namespace gowc::engine {
Instance* instance_from_hash2(u32 hash);                                                   // 0x24edd8
Instance* instance_from_def2(const ObjDef* def);                                           // 0x24ec34
void instance_def_release2(Instance* in);                                                  // 0x24ea98
void instance_attach2(Instance* in, Instance* child, s32 joint);                          // 0x24caa0
void instance_set_time_group2(Instance* in, s16 group);                                   // 0x24c484
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);   // 0x20f384
void anim_player_seek2(void* anim, f32 time);                                              // 0x20e36c
void instance_joint_matrix(Instance* in, s32 joint, Mat4* out);                           // 0x24d900
}
namespace gowc::game {
void handle_release2(u32 t, u32 handle);                    // 0x7240c
orb::HandleSet* handle_set_for(void* level);                // 0xc3404
}

namespace gowc::orb {

namespace {
using engine::Instance;
using engine::Mat4;

be<u32>& w(void* base, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(base) + off); }
be<f32>& f(void* base, u32 off) { return *reinterpret_cast<be<f32>*>(static_cast<u8*>(base) + off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u32 handle_table() { return addr_of(g_00577518.get()); }
u8* handle_entry(u32 h) { return p8(handle_table() + 8 + (h & 0x1ff) * 12); }

u32 child_link(Instance* in, u32 cls) { return w(in, 0xb8 + engine::child_slot(cls) * 4); }

template <class F>
void for_each_emitter(Instance* in, F fn) {
    for (u32 link = child_link(in, 25); link;) {
        u8* e = p8(link - 0x1c);
        link = w(p8(link), 0);
        if (((u32(w(e, 8)) >> 16) & 0xfff) <= 10) fn(e);
    }
}

void base_release(GameHandle* h) {
    const u32 hd = h->handle;
    u8* ent = handle_entry(hd);
    if (u32(w(ent, 0)) == hd && u32(w(ent, 8)) != 0) game::handle_release2(handle_table(), hd);
}

void fx_dtor_part(FxHandle2* h);

// @gow2 003a5ec0
s32 base_kind2(GameHandle*) { return -1; }
// @gow2 003a5ec8 @gow2 003a5ecc
void nop2(GameHandle*) {}

// @gow2 003a5f80
void base_dtor2(GameHandle* h);
// @gow2 003a5ed8
void base_destroy2(GameHandle* h);

// @gow2 003a664c
s32 fx_kind2(GameHandle*) { return 2; }
void fx_dtor2(GameHandle* g);
void fx_destroy2(GameHandle* g);
void fx_update2(GameHandle* g);
void fx_clip_done2(FxHandle2* h, u8* eval);
void fx_listener_clip_done2(void* listener, u8* eval);

struct FxHandleVt2 : GameHandleVt {
    void (*clip_done)(FxHandle2* self, u8* eval);   // 0x14
};
const GameHandleVt k_game_handle_vt2 = {base_dtor2, base_destroy2, base_kind2, nop2, nop2};
const FxHandleVt2 k_fx_handle_vt2 = {{fx_dtor2, fx_destroy2, fx_kind2, fx_update2, nop2}, fx_clip_done2};
void (*const k_fx_listener_vt2[1])(void*, u8*) = {fx_listener_clip_done2};

void base_dtor2(GameHandle* h) {
    h->vt = &k_game_handle_vt2;
    base_release(h);
}

void base_destroy2(GameHandle* h) {
    h->vt = &k_game_handle_vt2;
    base_release(h);
    mem::free_checked(h);
}

void fx_dtor_part(FxHandle2* h) {
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    if (h->instance) {
        fx_handle_set_rate2(h, 1.0f);
        game::handle_release2(handle_table(), h->handle);
        engine::instance_def_release2(h->instance.get());
    }
    h->vt = &k_game_handle_vt2;
    base_release(h);
}

// @gow2 000c6ff4 @gow2 000c70ec
void fx_dtor2(GameHandle* g) { fx_dtor_part(static_cast<FxHandle2*>(g)); }

// @gow2 000c71e4
void fx_destroy2(GameHandle* g) {
    fx_dtor_part(static_cast<FxHandle2*>(g));
    fx_handle_free2(g);
}

// @gow2 000c6e20
void fx_update2(GameHandle* g) {
    auto* h = static_cast<FxHandle2*>(g);
    Instance* in = h->instance.get();
    if (!in) return;
    if (u32(w(in, 0x18)) == 0 && (u32(h->flags) & kFx2Attached)) h->flags = u32(h->flags) | kFx2Stop;
    if (!(u32(h->flags) & kFx2Stop)) return;
    if (child_link(in, 25)) {
        bool done = true;
        for_each_emitter(in, [&](u8* e) {
            u8* sys = p8(w(e, 0xa0));
            w(e, 0xac) = 0u;
            if (u32(w(p8(w(sys, 0x1c)), 0x54)) & 0x8000) return;
            if (s32(u32(w(sys, 0x160))) > 0) done = false;
        });
        if (!done) return;
    }
    h->flags = u32(h->flags) | kFx2Dead;
}

// @gow2 000c6554
void fx_clip_done2(FxHandle2* h, u8* eval) {
    const u16 left = h->clips_left;
    if (left == 0) return;
    h->clips_left = u16(left - 1);
    if (u16(left - 1) != 0) return;
    w(eval, 0x44) = 0u;
    if (void* cb = h->on_end.get()) reinterpret_cast<void (*)(FxHandle2*)>(cb)(h);
    if (u32(h->flags) & kFx2Looped) return;
    w(h->instance.get(), 0xf8) = 0u;
    h->flags = u32(h->flags) | kFx2Stop;
}

// @gow2 003a6654
void fx_listener_clip_done2(void* listener, u8* eval) {
    fx_clip_done2(reinterpret_cast<FxHandle2*>(static_cast<u8*>(listener) - 0xc), eval);
}

// @gow2 000c66e8
void fx_start2(FxHandle2* h) {
    h->clips_left = 0;
    const u32 link = child_link(h->instance.get(), 3);
    if (!link || link == 0x14) return;
    auto* anim = ptr<engine::Obj>(link - 0x14);
    be<u32> clips[64];
    const u32 n = engine::anim_play_clip2(-1.0f, anim, 0, clips, 0x40, 1, 0);
    h->clips_left = u16(n);
    if (u16(n) != 0) {
        for (s32 i = 0; u16(h->clips_left) > i; ++i) w(p8(clips[i]), 0x44) = addr_of(&h->listener);
    }
    engine::anim_player_seek2(anim, 0.0f);
}

void set_local(Instance* in, const Mat4& m) {
    in->local = m;
    engine::node_touch(in);
}

}

// @gow2 000c683c
FxHandle2* fx_handle_alloc2(u8* level) {
    mem::Pool* pool = engine::dyna_pool_find(g_005786b0, ptr<mem::Heap>(u32(w(level, 0x9c))));
    return pool ? static_cast<FxHandle2*>(mem::pool_alloc(pool)) : nullptr;
}

// @gow2 000c67dc
void fx_handle_free2(void* h) {
    if (mem::Pool* pool = engine::dyna_pool_find(g_005786b0, mem::heap_of(addr_of(h)))) mem::pool_free(pool, h);
}

namespace {
u8* link_obj(u32 link) { return link == 0x14 ? nullptr : p8(link - 0x1c); }
u32 obj_kind(u8* e) { return (u32(w(e, 8)) >> 16) & 0xfff; }
}

// @gow2 000c6904
u32 fx_handle_target2(FxHandle2* h) {
    Instance* in = h->instance.get();
    if (!in) return 0;
    for (u32 link = child_link(in, 25); link; link = w(p8(link), 0)) {
        u8* e = p8(link - 0x1c);
        if (obj_kind(e) == 10 && w(e, 0xc4) != 0u) return w(e, 0xc4);
    }
    return 0;
}

// @gow2 000c6988
u8* fx_handle_emitter2(FxHandle2* h, s32 i) {
    Instance* in = h->instance.get();
    if (!in) return nullptr;
    s32 n = 0;
    for (u32 link = child_link(in, 25); link; link = w(p8(link), 0)) {
        u8* e = link_obj(link);
        if (obj_kind(e) <= 10) {
            const bool hit = n == i;
            ++n;
            if (hit) return e;
        }
    }
    return nullptr;
}

// @gow2 000c6a10
void fx_handle_set_velocity2(FxHandle2* h, engine::Vec4 v) {
    Instance* in = h->instance.get();
    if (!in) return;
    for (u32 link = child_link(in, 25); link; link = w(p8(link), 0)) {
        u8* e = link_obj(link);
        if (obj_kind(e) > 10) continue;
        f(e, 0x88) = v.x;
        f(e, 0x8c) = v.y;
        f(e, 0x90) = v.z;
        f(e, 0x94) = v.w;
    }
}

// @gow2 000c7328
void fx_handle_reset_translates2(FxHandle2* h, engine::Vec4 pos) {
    Instance* in = h->instance.get();
    if (!in) return;
    for (u32 link = child_link(in, 25); link; link = w(p8(link), 0)) {
        u8* e = link_obj(link);
        if (obj_kind(e) != 12) continue;
        auto* n = reinterpret_cast<engine::Node*>(e + 8);
        n->joint = -1;
        engine::node_touch(n);
        be<f32>* m = n->local.m;
        static const f32 id[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        for (u32 i = 0; i < 12; ++i) m[i] = id[i];
        m[12] = pos.x, m[13] = pos.y, m[14] = pos.z, m[15] = pos.w;
        engine::node_touch(n);
    }
}

// @gow2 000c65ec
void fx_handle_set_rate2(FxHandle2* h, f32 rate) {
    Instance* in = h->instance.get();
    if (!in) return;
    for_each_emitter(in, [&](u8* e) { f(e, 0xac) = rate; });
}

// @gow2 000c34d0
void fx_handle_register2(GameHandle* h) {
    engine::ObjClass* world = engine::world_class();
    handle_set_add(game::handle_set_for(ptr<void>(world->vt->slot_48(world))), h);
}

// @gow2 000c74b8
void fx_handle_begin2(FxHandle2* h, Instance* in, u32 flags, Mat4 m, Instance* parent, s32 joint) {
    h->flags = flags;
    h->on_end = nullptr;
    h->instance = in;
    if (in) {
        engine::instance_set_time_group2(in, 1);
        fx_start2(h);
        for_each_emitter(h->instance.get(), [](u8* e) {
            u8* sys = p8(w(e, 0xa0));
            static const f32 id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
            for (u32 i = 0; i < 16; ++i) f(sys, 0x70 + i * 4) = id[i];
        });
        set_local(h->instance.get(), m);
        if (parent) {
            if (joint > -1) {
                Mat4 jm, inv, out;
                engine::instance_joint_matrix(parent, joint, &jm);
                render::mat4_inverse_affine(&inv, &jm);
                render::mat4_mul(&out, &m, &inv);
                set_local(h->instance.get(), out);
            }
            engine::instance_attach2(parent, h->instance.get(), joint);
        }
    } else {
        h->flags = flags | kFx2Dead;
    }
    fx_handle_register2(h);
}

// @gow2 000c9a54 @gow2 000c9b8c
void fx_handle_construct2(FxHandle2* h, Instance* in, u32 flags) {
    h->vt = &k_game_handle_vt2;
    h->flags = 0;
    be<u32> hd;
    engine::obj_handle_create(&hd, ptr<engine::HandleTable>(handle_table()), nullptr, h, 5);
    h->handle = hd;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    static const f32 id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    Mat4 m;
    for (u32 i = 0; i < 16; ++i) m.m[i] = id[i];
    fx_handle_begin2(h, in, flags, m, nullptr, -1);
}

// @gow2 000c9174 @gow2 000c9450
void fx_handle_construct_up2(FxHandle2* h, Instance* in, u32 flags, engine::Vec4 pos, engine::Vec4 up, Instance* parent,
                             s32 joint) {
    h->vt = &k_game_handle_vt2;
    h->flags = 0;
    be<u32> hd;
    engine::obj_handle_create(&hd, ptr<engine::HandleTable>(handle_table()), nullptr, h, 5);
    h->handle = hd;
    h->vt = &k_fx_handle_vt2;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    fx_handle_begin2(h, in, flags, frame_from_up(pos, up), parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c7898
void fx_handle_begin_def2(FxHandle2* h, const engine::ObjDef* def, u32 flags, Mat4 m, Instance* parent, s32 joint) {
    h->flags = flags;
    h->on_end = nullptr;
    Instance* in = def ? engine::instance_from_def2(def) : nullptr;
    h->instance = in;
    fx_handle_begin2(h, in, flags, m, parent, joint);
}

// @gow2 000c8f04 @gow2 000c903c
void fx_handle_construct_def2(FxHandle2* h, const engine::ObjDef* def, u32 flags) {
    h->vt = &k_game_handle_vt2;
    h->flags = 0;
    be<u32> hd;
    engine::obj_handle_create(&hd, ptr<engine::HandleTable>(handle_table()), nullptr, h, 5);
    h->handle = hd;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    Mat4 m;
    for (u32 i = 0; i < 16; ++i) m.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    fx_handle_begin_def2(h, def, flags, m, nullptr, -1);
}

// @gow2 000c8bdc @gow2 000c8d70
void fx_handle_construct_def_at2(FxHandle2* h, const engine::ObjDef* def, u32 flags, Mat4 m, Instance* parent,
                                 s32 joint) {
    h->vt = &k_game_handle_vt2;
    h->flags = 0;
    be<u32> hd;
    engine::obj_handle_create(&hd, ptr<engine::HandleTable>(handle_table()), nullptr, h, 5);
    h->handle = hd;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    fx_handle_begin_def2(h, def, flags, m, parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c6888
void fx_handle_set_bones2(FxHandle2* h, void* bd) {
    Instance* in = h->instance.get();
    if (!in) return;
    for (u32 link = child_link(in, 25); link; link = w(p8(link), 0)) {
        u8* o = p8(link - 0x1c);
        if (((u32(w(o, 8)) >> 16) & 0xfff) == 0xa) w(o, 0xc4) = addr_of(bd);
    }
}

// @gow2 000c79d4
void fx_handle_begin_named2(FxHandle2* h, const char* name, u32 flags, Mat4 m, Instance* parent, s32 joint) {
    fx_handle_begin_def2(h, static_cast<const engine::ObjDef*>(engine::find_named(name)), flags, m, parent, joint);
}

namespace {
void fx_handle_open2(FxHandle2* h) {
    h->vt = &k_game_handle_vt2;
    h->flags = 0;
    be<u32> hd;
    engine::obj_handle_create(&hd, ptr<engine::HandleTable>(handle_table()), nullptr, h, 5);
    h->handle = hd;
}
}

// @gow2 000c8900 @gow2 000c8624
void fx_handle_construct_def_up2(FxHandle2* h, const engine::ObjDef* def, u32 flags, engine::Vec4 pos, engine::Vec4 up,
                                 Instance* parent, s32 joint) {
    fx_handle_open2(h);
    h->vt = &k_fx_handle_vt2;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    fx_handle_begin_def2(h, def, flags, frame_from_up(pos, up), parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c8348 @gow2 000c806c
void fx_handle_construct_named_up2(FxHandle2* h, const char* name, u32 flags, engine::Vec4 pos, engine::Vec4 up,
                                   Instance* parent, s32 joint) {
    fx_handle_open2(h);
    h->vt = &k_fx_handle_vt2;
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    fx_handle_begin_named2(h, name, flags, frame_from_up(pos, up), parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c98c0 @gow2 000c972c
void fx_handle_construct_at2(FxHandle2* h, Instance* in, u32 flags, Mat4 m, Instance* parent, s32 joint) {
    fx_handle_open2(h);
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    fx_handle_begin2(h, in, flags, m, parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c7c68 @gow2 000c7ad4
void fx_handle_construct_named_at2(FxHandle2* h, const char* name, u32 flags, Mat4 m, Instance* parent, s32 joint) {
    fx_handle_open2(h);
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    fx_handle_begin_named2(h, name, flags, m, parent, joint);
    if (parent) h->flags = u32(h->flags) | kFx2Attached;
}

// @gow2 000c7f34 @gow2 000c7dfc
void fx_handle_construct_named2(FxHandle2* h, const char* name, u32 flags) {
    fx_handle_open2(h);
    h->listener = reinterpret_cast<const void*>(k_fx_listener_vt2);
    h->vt = &k_fx_handle_vt2;
    Mat4 m;
    for (u32 i = 0; i < 16; ++i) m.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    fx_handle_begin_named2(h, name, flags, m, nullptr, -1);
}

}
