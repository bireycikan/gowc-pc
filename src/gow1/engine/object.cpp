#include "gow1/render/view.h"
#include "gow1/engine/object.h"
#include "gow1/engine/camera.h"
#include "gow1/core/trig.h"

#include "gow1/engine/model.h"
#include "gow1/mem/heap.h"
#include <cmath>
namespace gowc::foe { void anim_player_seek(void* player, f32 t); }   // 0x117c0c

extern "C" {
extern gowc::be<gowc::u32> g_006a2508;
}

namespace gowc::engine {

u8* node_find_channel(Node* n);

// @gow1 001580cc
void instance_set_flags(Instance* in, u32 bits) {
    in->flags = u32(in->flags) | bits;
    for (void* link = in->children[child_slot(kClassInstance)]; link;) {
        Obj* child = obj_from_link(link);
        link = *static_cast<bep<void>*>(link);
        instance_set_flags(static_cast<Instance*>(child), bits);
    }
}

// @gow1 0015814c
void instance_clear_flags(Instance* in, u32 bits) {
    in->flags = u32(in->flags) & ~bits;
    for (void* link = in->children[child_slot(kClassInstance)]; link;) {
        Obj* child = obj_from_link(link);
        link = *static_cast<bep<void>*>(link);
        instance_clear_flags(static_cast<Instance*>(child), bits);
    }
}

// @gow1 0015840c
void instance_destroy_all_children(Instance* owner) {
    instance_destroy_children(owner, child_slot(kClassList23));
    instance_destroy_children(owner, child_slot(kClassScript));
    for (u32 slot = 0; slot < 13; slot++) instance_destroy_children(owner, slot);
}

// @gow1 001581cc
void instance_local_from_def(Instance* in) {
    auto* def = reinterpret_cast<const InstanceDef*>(in->def.get());
    f32 scale = def->scale;
    f32 tx = def->pos.x, ty = def->pos.y, tz = def->pos.z, tw = def->pos.w;
    Mat4 m;
    mat_from_angles(def->angles[0], def->angles[1], def->angles[2], &m);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) m.m[r * 4 + c] = f32(m.m[r * 4 + c]) * scale;
    m.m[12] = tx;
    m.m[13] = ty;
    m.m[14] = tz;
    m.m[15] = tw;
    in->local = m;
    node_touch(in);
}

// @gow1 00117178
void anim_player_update(Obj* anim) {
    if (u32(g_006a2508) != 1) g_006a2508 = 1;
    auto* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head; n = (*reinterpret_cast<bep<u8>*>(n)).get())
        vcall<void>(n ? n - 4 : nullptr, 5);
    auto* listener = reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(anim) + 0x38)->get();
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(anim) + 0x2c) = 0;
    if (listener) vcall<void>(listener, 0, anim);
}

namespace {
template <class F>
void anim_for_each_channel(Obj* anim, F f) {
    auto* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head; n = (*reinterpret_cast<bep<u8>*>(n)).get())
        f(n ? n - 4 : nullptr);
}
}

// @gow1 00117504 @gow2-open 0020ea10
f32 anim_player_length(Obj* anim) {
    f32 longest = 0.0f;
    anim_for_each_channel(anim, [&](u8* ch) {
        const f32 len = class3_channel_length(ch);
        if (longest < len) longest = len;
    });
    return longest;
}

// @gow1 00117d9c
f32 anim_player_time(Obj* anim) {
    f32 latest = 0.0f;
    anim_for_each_channel(anim, [&](u8* ch) {
        const f32 t = class3_channel_time(ch);
        if (!(latest >= t)) latest = t;
    });
    return latest;
}

// @gow1 00117c8c @gow2-open 0020f1d0
void anim_player_seek(Obj* anim, f32 time) {
    anim_for_each_channel(anim, [&](u8* ch) { class3_channel_seek(ch, time); });
}

namespace {
u8* anim_find_clip_set(u8* def, u32& clip) {
    const u32 n = *reinterpret_cast<be<u16>*>(def + 0x12);
    for (u32 i = 0; i < n; i++) {
        u8* set = ptr<u8>(addr_of(def) + u32(*reinterpret_cast<be<u32>*>(def + 0x18 + i * 4)));
        const u32 count = *reinterpret_cast<be<u32>*>(set + 0xc);
        if (clip < count) return set;
        clip -= count;
    }
    return nullptr;
}
u8* anim_set_clip(u8* set, u32 clip) {
    return ptr<u8>(addr_of(set) + u32(*reinterpret_cast<be<u32>*>(set + 0x30 + clip * 4)));
}
}

// @gow1 00117e28
u32 anim_play_clip(Obj* anim, u32 clip, bep<Obj>* out, u32, s32 a, s32 b) {
    u8* def = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(anim) + 0x1c);
    u8* set_arg = nullptr;
    u8* data = nullptr;
    if (u8* set = anim_find_clip_set(def, clip)) {
        const u32 flags = *reinterpret_cast<be<u32>*>(set + 8);
        if (!(flags & 0x20000)) {
            if (flags & 0x20) set_arg = set;
            data = anim_set_clip(set, clip);
        }
    }

    u32 count = 0;
    auto* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head;) {
        u8* ch = n ? n - 4 : nullptr;
        const u32 r = vcall<u32>(ch, 11, set_arg, data, a, b, 0u);
        if (r && out) {
            count++;
            *reinterpret_cast<be<u32>*>(out++) = r;
        }
        n = (*reinterpret_cast<bep<u8>*>(n)).get();
    }

    const s32 next = *reinterpret_cast<be<s32>*>(data + 0x20);
    if (next <= -1) return count;
    u8* next_data = nullptr;
    u32 idx = u32(next);
    u8* def2 = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(anim) + 0x1c);
    if (u8* set = anim_find_clip_set(def2, idx)) {
        if (!(u32(*reinterpret_cast<be<u32>*>(set + 8)) & 0x20000)) next_data = anim_set_clip(set, idx);
    }
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head; n = (*reinterpret_cast<bep<u8>*>(n)).get()) {
        u8* ch = n ? n - 4 : nullptr;
        u8* thead = ch + 0x18;
        u32 tl = *reinterpret_cast<be<u32>*>(thead);
        u8* t = tl ? reinterpret_cast<u8*>(uintptr_t(tl - 4)) : nullptr;
        while ((t ? t + 4 : nullptr) != thead) {
            if (u32(*reinterpret_cast<be<u32>*>(t + 0x14)) & 8) {
                u8* ehead = t + 0xc;
                u32 el = *reinterpret_cast<be<u32>*>(ehead);
                u8* e = el ? reinterpret_cast<u8*>(uintptr_t(el - 4)) : nullptr;
                while ((e ? e + 4 : nullptr) != ehead) {
                    if (u32(*reinterpret_cast<be<u32>*>(e + 0x3c)) == addr_of(next_data)) return count;
                    el = *reinterpret_cast<be<u32>*>(e + 4);
                    e = el ? reinterpret_cast<u8*>(uintptr_t(el - 4)) : nullptr;
                }
            }
            tl = *reinterpret_cast<be<u32>*>(t + 4);
            t = tl ? reinterpret_cast<u8*>(uintptr_t(tl - 4)) : nullptr;
        }
    }
    anim_play_clip(anim, u32(next), nullptr, 0, 1, b);
    return count;
}

// @gow1 00158534
void instance_reset(Instance* in, u32 quiet) {
    auto* def = reinterpret_cast<const InstanceDef*>(in->def.get());
    in->callback_arg = 0;
    in->children[13] = nullptr;
    in->callback = nullptr;
    if (obj_type(def->id) == 2) instance_local_from_def(in);
    Model* model = in->model;
    in->_f8 = -1;
    if (model && model->joint_flags && s32(u16(model->num_joints)) > 0) {
        for (u32 i = 0; i < u16(model->num_joints); i++) model->joint_flags.get()[i] = 1;
    }

    Obj* anim = nullptr;
    void* anim_link = in->children[child_slot(kClassAnim)];
    if (anim_link && (anim = obj_from_link(anim_link)) != nullptr) {
        if (model) {
            anim_player_reset(anim, 0, 0);
            reinterpret_cast<be<f32>*>(anim)[0x3c / 4] = 1.0f;
            model_bind_anim(model, anim);
        }
        for (int slot = 0; slot < 13; slot++) {
            void* link = in->children[slot];
            while (link) {
                Obj* o = obj_from_link(link);
                switch (obj_class(o->id)) {
                case 0x0f: model_obj_reset(o); break;
                case 0x09: camera_attach(reinterpret_cast<Camera*>(o)); break;
                case 0x1a: c26_obj_bind_channel(o); break;
                case 0x1e:
                    vcall<void>(reinterpret_cast<u8*>(o) - 8, 4);
                    break;
                default: break;
                }
                link = *static_cast<bep<void>*>(link);
            }
        }
    }

    if (model) {
        if (!(u16(model->flags) & 2)) model_reset_pose(model);
        if (anim) {
            u32 clip = u16(def->start_clip);
            u32 clips = reinterpret_cast<const be<u32>*>(anim->def.get())[0x14 / 4];
            if (clips <= clip) clip = 0;
            f32 t = def->start_time;
            if (t == 0.0f) {
                anim_play_clip(anim, clip, nullptr, 0, 1, 0);
            } else {
                bep<Obj> started[0x80];
                u32 n = anim_play_clip(anim, clip, started, 0x80, 1, 0);
                for (u32 i = 0; i < n; i++) {
                    auto* s = reinterpret_cast<be<u32>*>(started[i].get());
                    if (s) s[0x40 / 4] = u32(s[0x3c / 4]);
                }
                foe::anim_player_seek(anim, t);
            }
        }
    }

    for (void* link = in->children[child_slot(kClassScript)]; link; link = *static_cast<bep<void>*>(link)) {
        Obj* o = obj_from_link(link);
        auto& reset = reinterpret_cast<bfn<void(Obj*)>*>(o)[0x3c / 4];
        if (reset) reset(o);
    }

    if (quiet == 0) {
        struct {
            be<u16> type;
            u8 _pad[2];
            be<u32> a, b, c, d;
        } msg;
        msg.type = 0x7c;
        msg.d = 0;
        msg.a = 0;
        msg.b = 0;
        msg.c = 0;
        message_post(g_006cffd0[0x15], in, &msg);
    }
}

}
