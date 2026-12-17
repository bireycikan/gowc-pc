#include "gow1/engine/c13_part.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/game/script_entities.h"

extern "C" {
extern gowc::be<gowc::f32> g_0052b750;
}

namespace gowc::game {
struct LevelScriptObj;
void instance_set_save_mode(engine::Instance* in, s32 mode);   // 0x18808
}

namespace gowc::foe {

using engine::Instance;
using engine::Obj;
using engine::ObjClass;
using engine::ObjHdr;
using game::ListHead;

namespace {

constexpr u32 kStoppedClasses[] = {0x1c, 0xf, 0x1e, 0x27, 0x1a, 0x17, 4};
constexpr u32 kScaleClasses[] = {0x1c, 0xf, 0x27};
constexpr u32 kClassScrEntities = 4;
constexpr u32 kClassSound = 0x1a;
constexpr u32 kClassSwitch = 17;

Obj* first_child(Instance* in, u32 cls) {
    void* link = in->children[engine::child_slot(cls)].get();
    return link ? engine::obj_from_link(link) : nullptr;
}
Obj* next_child(Obj* o) {
    Obj* l = o->sibling.get();
    return l ? engine::obj_from_link(l) : nullptr;
}
ObjClass* class_of(Obj* o) { return g_006cffd0[u32(o->id) & 0xffff].get(); }
bool active(const Obj* o) { return u16(o->state) & engine::kObjStateActive; }
void deactivate(Obj* o) {
    ObjClass* c = class_of(o);
    c->vt->deactivate(c, o);
}
void activate(Obj* o) {
    ObjClass* c = class_of(o);
    c->vt->activate(c, o);
}

}

// @gow1 0001e304
void instance_state_restore(game::VisitedRecord* r, Instance* in) {
    ListHead& list = r->lists[1];
    const u16 node_id = reinterpret_cast<const engine::InstanceDef*>(in->def.get())->node_id;
    game::SavedInstance* s = nullptr;
    for (ListHead* n = list.next.get();; n = n->next.get()) {
        if (n == &list) return;
        s = reinterpret_cast<game::SavedInstance*>(n ? reinterpret_cast<u8*>(n) - 4 : nullptr);
        if (u16(s->node_id) == node_id) break;
    }

    const u32 stopped = u16(s->stopped);
    if (stopped) {
        for (u32 i = 0; i < 7; ++i) {
            if (!((stopped >> i) & 1)) continue;
            const u32 cls = kStoppedClasses[i];
            for (Obj* o = first_child(in, cls); o; o = next_child(o)) {
                if (cls == kClassScrEntities &&
                    u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(o) + 0x30)) ==
                        bfn<void(engine::C4Obj*)>::to_addr(game::scr_entities_release))
                    continue;
                if (active(o)) deactivate(o);
            }
        }
        if (stopped & 0x700) {
            for (Obj* o = first_child(in, kClassSwitch); o; o = next_child(o)) {
                if (!active(o)) continue;
                void* m = ptr<void>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<u8*>(o) + 0x48)));
                const s32 st = engine::vcall<s32>(m, 2);
                u32 bit = 0;
                if (st == 0) bit = 0x100;
                else if (st == 1) bit = 0x200;
                else if (st == 2) bit = 0x400;
                else if (st == 3) bit = 0x800;
                if (stopped & bit) deactivate(o);
            }
        }
    }

    const u32 joints = s->joints;
    if (joints != 0xffffffffu) {
        engine::Model* model = in->model.get();
        if (be<u32>* flags = model->joint_flags.get()) {
            u32 n = model->num_joints;
            if (n > 0x20) n = 0x20;
            for (u32 j = 0; j < n; ++j) flags[j] = ((joints >> j) & 1) ? 1u : 0u;
            engine::g_xform_stamp = u64(engine::g_xform_stamp) + 1;
            in->model->stamp = 0;
        }
    }

    if (s->scale != 0xff) {
        for (u32 cls : kScaleClasses)
            for (Obj* o = first_child(in, cls); o; o = next_child(o))
                engine::c13_part_set_alpha(reinterpret_cast<engine::C13Part*>(o), f32(s->scale) / 255.0f);
    }

    if (Obj* anim = first_child(in, engine::kClassAnim)) {
        if (s->anim_paused) {
            if (!active(anim)) activate(anim);
        } else if (active(anim)) {
            deactivate(anim);
        }
        if (s16(s->clip) >= 0) {
            bep<Obj> started[0x80];
            const u32 n = engine::anim_play_clip(anim, u32(s32(s16(s->clip))), started, 0x80, 1, 0);
            for (u32 i = 0; i < n; ++i)
                if (Obj* o = started[i].get()) engine::vcall<void>(o, 7);
        }
        const f32 rate = s->anim_rate;
        *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(anim) + 0x3c) = rate;
        engine::anim_player_seek(anim, f32(s->anim_time) - rate * f32(g_0052b750));
        engine::anim_player_clear_eval_flags(anim, 7);
        engine::anim_player_set_eval_flags(anim, s->anim_flags);
        engine::anim_player_update(anim);
    }

    if (Obj* first = first_child(in, kClassSound)) {
        u32 count = 1;
        for (Obj* o = next_child(first); o && count < 13; o = next_child(o)) ++count;
        u8 modes[13];
        u32 v = s->sounds;
        for (s32 i = s32(count) - 1; i >= 0; --i) {
            modes[i] = u8(v % 5);
            v /= 5;
        }
        s->sounds = v;
        u32 i = 0;
        for (Obj* o = first; o && i < 13; o = next_child(o), ++i)
            engine::c26_obj_set_mode(reinterpret_cast<engine::C26Obj*>(o), modes[i]);
    }

    game::instance_set_save_mode(in, 1);
    game::unlink(&s->link);
    s->vt->destroy(s);
}

}
