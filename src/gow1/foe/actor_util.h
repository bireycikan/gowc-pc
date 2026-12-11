#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/engine/instance.h"

namespace gowc::engine { struct Actor; struct PhysActor; struct HandleTable; }
namespace gowc::game { struct CreatureAura; }

namespace gowc::foe {

template <class F>
void each_child_instance(engine::Instance* root, F f) {
    struct Level {
        engine::DList* head;
        engine::DList* cur;
    } stack[16];
    auto* list = static_cast<engine::DList*>(root->scene_list.get());
    if (!list || list->next.get() == list) return;
    s32 depth = 0;
    stack[0] = {list, list->next.get()};
    while (depth >= 0) {
        auto* in = static_cast<engine::Instance*>(stack[depth].cur->value.get());
        f(in);
        auto* sub = static_cast<engine::DList*>(in->scene_list.get());
        if (sub && sub->next.get() != sub) {
            ++depth;
            stack[depth] = {sub, sub->next.get()};
            continue;
        }
        stack[depth].cur = stack[depth].cur->next.get();
        while (stack[depth].head == stack[depth].cur) {
            if (--depth < 0) break;
            stack[depth].cur = stack[depth].cur->next.get();
        }
    }
}

void actor_ctl_set_400(engine::Actor* a);
void actor_ctl_clear_400(engine::Actor* a);
void actor_ctl_set_1000(engine::Actor* a);
void actor_ctl_clear_1000(engine::Actor* a);

void instance_sleep(engine::Instance* in);
void actor_sleep_tree(engine::Actor* a);
void actor_deactivate_c17_tree(engine::Actor* a);
void actor_activate_c17_tree(engine::Actor* a);
void actor_activate_c39_tree(engine::Actor* a);

void handle_release(engine::HandleTable* t, u32 handle);
void actor_release_handle(engine::Actor* a);

u32 actor_hurt(engine::Actor* a, f32 amount);
engine::Vec4* actor_aim_point(engine::Vec4* out, engine::Actor* a, u32 raised);
void actor_set_stun(engine::Actor* a, f32 t);
void actor_play_sound_named(engine::Actor* a, const char* name);
void actor_stop_sound(engine::Actor* a, u32 hash);
void actor_stop_sound_named(engine::Actor* a, const char* name);
engine::Vec4* vel_drag(f32 drag, f32 step, engine::Vec4* out, engine::Vec4 v);

void actor_place_smooth(f32 lift, engine::Actor* a, engine::Vec4 p, engine::Mat4 X);

f32 snap_min_size(f32 v, f32 limit);
void phys_actor_follow_joint(engine::PhysActor* a);

void aura_set_weapon(game::CreatureAura* aura, s32 id);
void aura_frame(game::CreatureAura* aura);
void blades_rewind(u8* effect);
void blades_look_chaos(u8* effect);
void blades_look_god(u8* effect);
void weapon_slot_spark(u8* slot, u8* owner, s32 id, engine::Vec4 pos, engine::Vec4 dir, engine::ObjClass* set);

}
