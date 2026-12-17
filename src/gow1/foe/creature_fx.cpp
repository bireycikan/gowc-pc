#include <cmath>
#include "gow1/foe/combat_ctl.h"
#include "gow1/engine/coll_query.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/model.h"
#include "gow1/orb/effect_handle.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/game/c4_handle.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"

extern "C" {
extern gowc::be<gowc::u32> g_00539c60;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b180;
extern gowc::bep<gowc::engine::ObjClass> g_00563984;
}

namespace gowc::game {
struct CreatureStance;
void stance_stop_sound(CreatureStance* s);   // 0xbb41c
}

namespace gowc::engine {
struct C26Obj;
void c26_obj_play(C26Obj* o, u32 sound);     // 0x1af2f0

// @gow1 001aebe0
void c26_obj_set_switch(void* o, u32 i, s32 v) { *reinterpret_cast<be<s32>*>(static_cast<u8*>(o) + 0xa0 + i * 4 + 0xc) = v; }

// @gow1 00047578
ObjClass* actor_ground_set(u8* a) {
    const u32 st = *reinterpret_cast<be<u32>*>(a + 0x160);
    auto field = [&](u32 off) { return ptr<ObjClass>(u32(*reinterpret_cast<be<u32>*>(a + off))); };
    if ((st & 1) || (st & 2)) return field(0x22c);
    if (st & 0x20) return field(0x230);
    if (st & 0x400) {
        u8* o = vcall<u8*>(a, 6);
        if (!o) return nullptr;
        ObjClass* c1 = g_006cffd0[1];
        auto* in = ptr<ObjHdr>(u32(*reinterpret_cast<be<u32>*>(o + 4)));
        u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, in));
        return ptr<ObjClass>(u32(*reinterpret_cast<be<u32>*>(lvl + 0x88)));
    }
    if (st & 0x380) return field(0x234);
    return nullptr;
}

}

namespace gowc::foe {

using engine::ObjClass;
using engine::ObjHdr;

namespace {

template <typename T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
u8* at(void* o, u32 off) { return ptr<u8>(u32(fld<be<u32>>(o, off))); }

void push_set(ObjClass* set) {
    ObjClass* c = engine::obj_class_of(&set->hdr);
    c->vt->slot_40(c, &set->hdr);
}
void pop_set() {
    ObjClass* world = engine::world_class();
    world->vt->slot_44(world);
}

ObjClass* instance_set(u8* cr) {
    ObjClass* c1 = g_006cffd0[1];
    u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, ptr<ObjHdr>(u32(fld<be<u32>>(cr, 4)))));
    return ptr<ObjClass>(u32(fld<be<u32>>(lvl, 0x88)));
}

}

// @gow1 000a76b4
void* creature_find_in_set(u8* entry, ObjClass* set) {
    push_set(set);
    void* found = engine::find_hashed(fld<be<u32>>(entry, 0x34));
    pop_set();
    return found;
}

// @gow1 000a7758
void creature_material_sound(engine::Actor* a, u32 hash, s32 kind) {
    (void)hash;
    u8* cr = reinterpret_cast<u8*>(a);
    if (!(u32(fld<be<u32>>(cr, 0x160)) & 0x20)) return;
    const u32 mat = fld<be<u32>>(cr, 0x224);
    if (!mat) return;
    const s32 ref = *ptr<be<s32>>(mat + u32(g_00539c60));
    auto* entry = reinterpret_cast<u8*>(vfs::template_instance(g_0053b180.get(), u16(ref), true));
    void* fx = creature_find_in_set(entry, ptr<ObjClass>(u32(fld<be<u32>>(cr, 0x230))));
    if (!fx) return;
    u8* body = at(cr, 0x18c);
    engine::c26_obj_set_switch(body, 0, kind);
    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(body), addr_of(fx));
}

// @gow1 000a6e78
void creature_named_sound(engine::Actor* a) {
    u8* cr = reinterpret_cast<u8*>(a);
    if (!(u32(fld<be<u32>>(cr, 0x160)) & 0x400)) return;
    u8* d = engine::vcall<u8*>(a, 6);
    const char* name = reinterpret_cast<const char*>(at(d, 0x2b4) + 0x6c);
    if (name[0] == 0) return;
    void* snd = engine::find_named(name);
    if (!snd) return;
    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(at(cr, 0x18c)), addr_of(snd));
}

// @gow1 000bb494
void stance_event_sound(u8* s, u8* ev, const char* name, s32 n) {
    u8* cr = at(s, 0x88);
    ObjClass* set = engine::actor_ground_set(cr);
    if (!set) set = instance_set(cr);
    if (set) push_set(set);
    void* sound = name ? engine::find_named(name) : engine::find_hashed(fld<be<u32>>(ev, 0xc));
    if (set) pop_set();
    if (!sound) return;
    u8* body = at(cr, 0x18c);
    if (engine::sound_loops(static_cast<const engine::ObjDef*>(sound))) {
        if (u32 cur = fld<be<u32>>(s, 0x90)) {
            if (addr_of(sound) == cur) return;
            game::stance_stop_sound(reinterpret_cast<game::CreatureStance*>(s));
        }
        fld<be<u32>>(s, 0x90) = addr_of(sound);
        if (s8(fld<u8>(ev, 0x1c)) != 0) {
            body = at(cr, 0x190);
            if (body) fld<be<u32>>(s, 0x94) = addr_of(ev);
        } else {
            fld<be<u32>>(s, 0x94) = 0;
        }
    }
    if (n != -1) engine::c26_obj_set_switch(body, 0, n);
    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(body), addr_of(sound));
}

// @gow1 000bb6b8
void stance_event_script(u8* s, u8* ev) {
    void* script = engine::find_hashed(fld<be<u32>>(ev, 0xc));
    if (!script) return;
    game::C4HandleDef def;
    game::c4_handle_def_init(&def, 0x1000, 0, 0, 0, script, nullptr, nullptr, 0, 0);
    ObjClass* c4 = g_006cffd0[4];
    ObjHdr* h = c4->vt->create(c4, reinterpret_cast<const engine::ObjDef*>(&def));
    if (def.buf) mem::free_checked(def.buf.get());
    u8* cr = at(s, 0x88);
    fld<be<u32>>(s, 0x8c) = addr_of(h);
    u32 first = 0;
    auto* head = ptr<engine::ObjLink>(u32(fld<be<u32>>(at(cr, 4), 0xf4)));
    if (head) {
        for (engine::ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
            const u32 v = fld<be<u32>>(l, 8);
            if (!(v & 0xe0000000u)) {
                first = v;
                break;
            }
        }
    }
    fld<be<u32>>(h, 0x60) = first;
    fld<be<u32>>(at(s, 0x8c), 0x64) = addr_of(ev) + 0xc;
    fld<be<s32>>(at(s, 0x8c), 0x68) = s16(fld<be<s16>>(ev, 0x18));
    auto* ho = ptr<ObjHdr>(u32(fld<be<u32>>(s, 0x8c)));
    ObjClass* hc = engine::obj_class_of(ho);
    hc->vt->activate(hc, ho);
}

namespace {

engine::Vec4 vec(f32 x, f32 y, f32 z, f32 w) {
    engine::Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

const engine::Mat4& joint_world(engine::Model* m, s32 j) {
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    return m->world_joints.get()[j];
}

}

// @gow1 000a7a28
void creature_joint_fx(engine::Actor* a, s32 j, s32 kind) {
    u8* cr = reinterpret_cast<u8*>(a);
    u8* entry = nullptr;
    ObjClass* set = nullptr;
    if (s32(u32(fld<be<u32>>(cr, 0x160))) >= 0) {
        if (ObjClass* ground = ptr<ObjClass>(u32(fld<be<u32>>(cr, 0x22c)))) {
            set = ground;
            const s32 ref = *ptr<be<s32>>(u32(fld<be<u32>>(cr, 0x220)) + u32(g_00539c60));
            entry = reinterpret_cast<u8*>(vfs::template_instance(g_0053b180.get(), u16(ref), true));
        }
    } else {
        auto* inst = ptr<engine::Instance>(u32(fld<be<u32>>(cr, 4)));
        const engine::Mat4& jm = joint_world(inst->model.get(), j);
        const f32 x = jm.m[12], y = jm.m[13], z = jm.m[14], w = jm.m[15];
        engine::CollQuery& q = engine::g_coll_query;
        q._10[5] = 0;
        q._00 = 0x80000000;
        q.flags = 2;
        q.mask = 0;
        q.report = nullptr;
        q._10[0] = 0;
        q._10[1] = addr_of(inst);
        for (int i = 2; i < 5; ++i) q._10[i] = 0;
        if (engine::level_hit_segment(g_00563984.get(), vec(x + 0.0f, y + 6.0f, z + 0.0f, w + 0.0f),
                                      vec(x, y - 6.0f, z, w)) == 0)
            return;
        set = ptr<ObjClass>(u32(engine::g_coll_hit.group));
        const s32 ref = *ptr<be<s32>>(u32(engine::g_coll_hit.material) + u32(g_00539c60));
        entry = reinterpret_cast<u8*>(vfs::template_instance(g_0053b180.get(), u16(ref), true));
        if (!entry) return;
        if (fld<be<u32>>(entry, 0x30)) {
            push_set(set);
            if (void* fx = engine::find_hashed(fld<be<u32>>(entry, 0x30))) {
                const u32 flags = fld<be<u32>>(entry, 0x18);
                engine::Instance* parent = inst;
                s32 joint = j;
                if (!(flags & 8)) {
                    parent = nullptr;
                    joint = -1;
                }
                engine::Vec4 up = vec(0.0f, 1.0f, 0.0f, 0.0f);
                if (flags & 4) up = vec(inst->local.m[8], inst->local.m[9], inst->local.m[10], inst->local.m[11]);
                orb::AnimEffectHandle* h = orb::anim_effect_handle_alloc();
                orb::anim_effect_construct_def_up(h, fx, vec(x, y, z, w), up, parent, joint);
            }
            pop_set();
        }
    }
    void* sound = creature_find_in_set(entry, set);
    if (!sound) return;
    if (kind == -1) {
        const f32 run = f32(fld<be<f32>>(cr, 0x150)) * 16.0f;
        kind = 2;
        if (run > 0.0f) {
            const f32 vx = fld<be<f32>>(cr, 0xd8), vy = fld<be<f32>>(cr, 0xdc), vz = fld<be<f32>>(cr, 0xe0);
            const f32 r = std::sqrt(std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy))) / run;
            if (r < 1.0f / 3.0f)
                kind = 0;
            else if (r < 2.0f / 3.0f)
                kind = 1;
        }
    }
    u8* body = at(cr, 0x18c);
    engine::c26_obj_set_switch(body, 0, kind);
    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(body), addr_of(sound));
}

// @gow1 000a7e34 @gow2-open 000ba9a8
void creature_joint_fx_hash(engine::Actor* a, u32 hash, s32 kind) {
    auto* inst = ptr<engine::Instance>(u32(fld<be<u32>>(a, 4)));
    creature_joint_fx(a, engine::model_find_joint(inst->model.get(), hash), kind);
}

// @gow1 000a7244
void creature_ride_fx(engine::Actor* a, u32 hash) {
    u8* cr = reinterpret_cast<u8*>(a);
    if (!(u32(fld<be<u32>>(cr, 0x160)) & 0x400)) return;
    const char* sound_name = reinterpret_cast<const char*>(at(engine::vcall<u8*>(cr, 6), 0x2b4) + 0x54);
    const char* fx_name = reinterpret_cast<const char*>(at(engine::vcall<u8*>(cr, 6), 0x2b4) + 0x84);
    if (!sound_name[0] && (!hash || !fx_name[0])) return;
    ObjClass* set = engine::actor_ground_set(cr);
    if (set) push_set(set);
    if (sound_name[0]) {
        if (void* sound = engine::find_named(sound_name))
            engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(at(cr, 0x18c)), addr_of(sound));
    }
    if (fx_name[0] && hash) {
        orb::AnimEffectHandle* h = orb::anim_effect_handle_alloc();
        orb::anim_effect_construct_named_identity(h, fx_name);
        if (s32(u32(h->flags)) >= 0) {
            engine::Model* m = ptr<engine::Instance>(u32(fld<be<u32>>(cr, 4)))->model.get();
            const s32 j = engine::model_find_joint(m, hash);
            engine::Instance* fx = h->instance.get();
            fx->local = joint_world(m, j);
            engine::node_touch(fx);
        }
    }
    if (set) pop_set();
}

// @gow1 000a781c
void creature_land_fx(u8* entry, engine::Actor* a, ObjClass* set, engine::Vec4 pos, engine::Vec4 up) {
    u8* cr = reinterpret_cast<u8*>(a);
    if (void* sound = creature_find_in_set(entry, set)) {
        u8* body = at(cr, 0x18c);
        engine::c26_obj_set_switch(body, 0, 3);
        engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(body), addr_of(sound));
    }
    if (!fld<be<u32>>(entry, 0x28)) return;
    push_set(set);
    if (void* fx = engine::find_hashed(fld<be<u32>>(entry, 0x28))) {
        orb::AnimEffectHandle* h = orb::anim_effect_handle_alloc();
        orb::anim_effect_construct_def_up(h, fx, pos, up, nullptr, 0);
    }
    pop_set();
}

// @gow1 000a75b8
void* creature_mfx_sound(u8* entry, ObjClass* set, void* body) {
    void* sound = nullptr;
    if (!fld<be<u32>>(entry, 0x38)) return sound;
    push_set(set);
    sound = engine::find_hashed(fld<be<u32>>(entry, 0x38));
    pop_set();
    if (sound) engine::c26_obj_play(static_cast<engine::C26Obj*>(body), addr_of(sound));
    return sound;
}

// @gow1 000a7e84
u32* creature_mfx_effect(u32* out, u8* entry, engine::Vec4 pos, engine::Vec4 up, ObjClass* set,
                         engine::Instance* parent, s32 joint) {
    if (fld<be<u32>>(entry, 0x2c)) {
        push_set(set);
        void* fx = engine::find_hashed(fld<be<u32>>(entry, 0x2c));
        mfx_camera_shake(entry);
        if (!fx) {
            pop_set();
        } else {
            orb::EffectHandle* h = orb::effect_handle_alloc();
            orb::effect_construct_def_up(h, fx, pos, up, parent, joint);
            pop_set();
            if (h && s32(u32(h->flags)) >= 0 && h->instance) {
                *out = h->handle;
                return out;
            }
        }
    }
    *out = 0;
    return out;
}

}
