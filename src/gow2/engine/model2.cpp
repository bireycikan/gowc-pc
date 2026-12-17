#include <cstring>

#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/world_level.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::u8 g_006b9acc[];
}

namespace gowc::engine {

// @gow2 00257bec @gow2 00257e08
void model_construct2(Model* m, Instance* owner, const ModelDef* def) {
    for (int i = 0; i < 16; i++) m->root.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    m->owner = owner;
    m->def = def;
    m->joints = def->joints;
    m->num_joints = u16(u32(def->num_joints));
    m->local_joints = static_cast<Mat4*>(
        mem::heap_alloc(mem::heap_current(), (u32(def->num_joints) << 6) & 0x3fffc0, 0x40));
    m->joint_flags = nullptr;
    if (u32(m->def->flags) & 1) {
        m->joint_flags = static_cast<be<u32>*>(
            mem::heap_alloc(mem::heap_current(), (u32(u16(m->num_joints)) << 2) & 0x3fffc, 8));
        for (u32 i = 0; i < u16(m->num_joints); i++) m->joint_flags.get()[i] = 1;
    }
    u32 n = u16(m->num_joints);
    m->root_joint = u16(u32(m->def->root_joint));
    u8* skel = m->def->skel;
    m->skel = skel;
    m->angles = reinterpret_cast<Vec4*>(skel + u32(*reinterpret_cast<be<u32>*>(skel + 0x24)));
    m->scale = reinterpret_cast<Vec4*>(skel + u32(*reinterpret_cast<be<u32>*>(skel + 0x28)));
    m->pos = reinterpret_cast<Vec4*>(skel + u32(*reinterpret_cast<be<u32>*>(skel + 0x20)));
    m->stamp = 0;
    m->_9c = skel + u32(*reinterpret_cast<be<u32>*>(skel + 0x2c));
    if (n > 0x100) n = 0x100;
    const u16 words = u16(((n - 1) >> 5) + 1);
    m->num_visible_words = words;
    for (u32 i = 0; i < words; i++) m->joint_visible[i] = 0xffffffff;
    m->flags = 0;
    m->anim = nullptr;
    m->world_joints = nullptr;
}

// @gow2 00257b0c
void model_alloc_joint_flags2(Model* m) {
    ObjClass* c = obj_class_by_index(kClassInstance);
    u8* level = static_cast<u8*>(c->vt->slot_50(c, reinterpret_cast<ObjHdr*>(m->owner.get())));
    mem::heap_push(*reinterpret_cast<bep<mem::Heap>*>(reinterpret_cast<bep<u8>*>(level + 0x88)->get() + 0x9c));
    const u32 n = u32(m->def->num_joints);
    m->joint_flags = static_cast<be<u32>*>(mem::heap_alloc(mem::heap_current(), (n << 2) & 0xfffffffcu, 8));
    mem::heap_pop();
    for (u32 i = 0; i < u16(m->num_joints); i++) m->joint_flags.get()[i] = 1;
}

u8* anim_first_frame2(u8* res) {
    const u32 n = *reinterpret_cast<be<u16>*>(res + 0x12);
    const be<u32>* offsets = reinterpret_cast<be<u32>*>(res + 0x18);
    u32 frame = 0;
    for (u32 i = 0; i < n; i++) {
        u8* seg = res + u32(offsets[i]);
        const u32 frames = *reinterpret_cast<be<u32>*>(seg + 0xc);
        if (frames > frame) {
            if (u32(*reinterpret_cast<be<u32>*>(seg + 8)) & 0x20000) return nullptr;
            return seg + u32(reinterpret_cast<be<u32>*>(seg + 0x34)[frame]);
        }
        frame -= frames;
    }
    return nullptr;
}

void class3_channel_free_track2(u8* ch, u8* track);   // 0x210798

// @gow2 0040f0c0
void class3_pose_channel_hold2(u8* ch, u32 on) {
    auto& own_eval = *reinterpret_cast<be<u32>*>(ch + 0x78);
    if (!on) {
        if (u32(own_eval) == 0) return;
        own_eval = 0;
        u8* track = *reinterpret_cast<bep<u8>*>(ch + 0x74);
        vcall<void>(track, 0);
        class3_channel_free_track2(ch, *reinterpret_cast<bep<u8>*>(ch + 0x74));
        return;
    }
    if (u32(own_eval) != 0) return;
    auto* track = vcall<u8*>(ch, 4, u32(0));
    *reinterpret_cast<bep<u8>*>(ch + 0x74) = track;
    u8* data = anim_first_frame2(*reinterpret_cast<bep<u8>*>(ch + 0xc));
    own_eval = addr_of(class3_track_bind_frame(track, data, 0));
}

// @gow2 00257504
void model_bind_anim2(Model* m, Obj* anim) {
    m->anim = anim;
    const u32 head = addr_of(anim) + 0x20;
    u32 link = *ptr<be<u32>>(head);
    if (link == head) {
        m->flags = u16(u16(m->flags) | 1);
        return;
    }
    bool drives_pose = false;
    do {
        u8* ch = link ? ptr<u8>(link - 4) : nullptr;
        const u32 kind = *reinterpret_cast<be<u32>*>(ch + 0x2c);
        if (kind == 6) {
            if (m->joint_flags) {
                **reinterpret_cast<bep<be<u32>>*>(ch + 0x60) = addr_of(m->joint_flags.get());
                **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = u32(u16(m->num_joints));
                u8* data = anim_first_frame2(*reinterpret_cast<bep<u8>*>(ch + 0xc));
                void* track = class3_channel_open_track(ch, data, 2);
                vcall<void>(track, 3);
                const u32 a = *reinterpret_cast<be<u32>*>(ch + 0x18);
                u8* t = a ? ptr<u8>(a - 4) : nullptr;
                const u32 b = *reinterpret_cast<be<u32>*>(t + 0xc);
                void* clock = b ? ptr<u8>(b - 4) : nullptr;
                vcall<void>(clock, 2, -0.166667f, 0.0f);
            }
        } else if (kind == 0x10 || kind == 0) {
            drives_pose = true;
            vcall<void>(ch, 13, m);
        }
        link = *ptr<be<u32>>(link);
    } while (link != head);
    const u16 f = m->flags;
    m->flags = u16(f | 1);
    if (drives_pose) m->flags = u16(f | 3);
}

namespace {
u8* anim_find_clip_set2(u8* def, u32& clip) {
    const u32 n = *reinterpret_cast<be<u16>*>(def + 0x12);
    for (u32 i = 0; i < n; i++) {
        u8* set = ptr<u8>(addr_of(def) + u32(*reinterpret_cast<be<u32>*>(def + 0x18 + i * 4)));
        const u32 count = *reinterpret_cast<be<u32>*>(set + 0xc);
        if (clip < count) return set;
        clip -= count;
    }
    return nullptr;
}
u8* anim_set_clip2(u8* set, u32 clip) {
    return ptr<u8>(addr_of(set) + u32(*reinterpret_cast<be<u32>*>(set + 0x34 + clip * 4)));
}
}

// @gow2 0020f384
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32, s32 a, s32 b) {
    u8* def = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(anim) + 0x1c);
    u8* set_arg = nullptr;
    u8* data = nullptr;
    if (u8* set = anim_find_clip_set2(def, clip)) {
        const u32 flags = *reinterpret_cast<be<u32>*>(set + 8);
        if (!(flags & 0x20000)) {
            if (flags & 0x20) set_arg = set;
            data = anim_set_clip2(set, clip);
        }
    }

    u32 count = 0;
    auto* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head;) {
        u8* ch = n ? n - 4 : nullptr;
        const u32 r = vcall<u32>(ch, 11, set_arg, data, a, b, 0u, blend);
        if (r && out) {
            count++;
            *out++ = r;
        }
        n = (*reinterpret_cast<bep<u8>*>(n)).get();
    }

    if (!data) return count;
    const s32 next = s16(*reinterpret_cast<be<u16>*>(data + 0x1c));
    if (next < 0) return count;
    u8* next_data = nullptr;
    u32 idx = u32(next);
    u8* def2 = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(anim) + 0x1c);
    if (u8* set = anim_find_clip_set2(def2, idx)) {
        if (!(u32(*reinterpret_cast<be<u32>*>(set + 8)) & 0x20000)) next_data = anim_set_clip2(set, idx);
    }
    for (u8* n = (*reinterpret_cast<bep<u8>*>(head)).get(); n != head; n = (*reinterpret_cast<bep<u8>*>(n)).get()) {
        u8* ch = n ? n - 4 : nullptr;
        u8* thead = ch + 0x18;
        u32 tl = *reinterpret_cast<be<u32>*>(thead);
        u8* t = tl ? ptr<u8>(tl - 4) : nullptr;
        while ((t ? t + 4 : nullptr) != thead) {
            if (u32(*reinterpret_cast<be<u32>*>(t + 0x14)) & 8) {
                u8* ehead = t + 0xc;
                u32 el = *reinterpret_cast<be<u32>*>(ehead);
                u8* e = el ? ptr<u8>(el - 4) : nullptr;
                while ((e ? e + 4 : nullptr) != ehead) {
                    if (u32(*reinterpret_cast<be<u32>*>(e + 0x3c)) == addr_of(next_data)) return count;
                    el = *reinterpret_cast<be<u32>*>(e + 4);
                    e = el ? ptr<u8>(el - 4) : nullptr;
                }
            }
            tl = *reinterpret_cast<be<u32>*>(t + 4);
            t = tl ? ptr<u8>(tl - 4) : nullptr;
        }
    }
    anim_play_clip2(blend, anim, u32(next), nullptr, 0, 1, b);
    return count;
}

u32* class3_sized_info2(void* obj);                       // 0x20e258
void model_obj_own_data(u8* o, u32 k);                    // 0x283604
void* class3_channel_open_track(u8* ch, u8* data, u32 mode);

namespace {
be<u32>& mw(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
u8* mp(u8* p, u32 off) { return ptr<u8>(u32(mw(p, off))); }
be<u32>& marr(u8* ch, u32 off, u32 i) { return ptr<be<u32>>(u32(mw(ch, off)))[i]; }
mem::Pool* msized_pool(const u32* info, u32 bytes) {
    const auto* w = reinterpret_cast<const be<u32>*>(info);
    return ptr<mem::Pool>(u32(ptr<be<u32>>(u32(w[5]))[bytes / u32(w[0])]));
}
u16 mh(const u8* p, u32 off) { return *reinterpret_cast<const be<u16>*>(p + off); }
}

// @gow2 00229ae8
// @lib gow2 0036ade0 memcpy
void class3_mesh_channel_bind2(u8* ch, u8* mo) {
    if (mw(ch, 0x6c)) {
        for (u32 i = 0; i < u32(mw(ch, 0x24)); ++i) {
            const u32 n = (u32(marr(ch, 0x64, i)) & 0x7fffffff) * 2;
            std::memcpy(ptr<u8>(u32(marr(ch, 0x70, i))), ptr<u8>(u32(marr(ch, 0x6c, i))), n);
            std::memcpy(ptr<u8>(u32(marr(ch, 0x74, i))), ptr<u8>(u32(marr(ch, 0x6c, i))), n);
        }
        return;
    }
    mw(ch, 0x108) = addr_of(mo);
    const u32 k = u32(mw(mo, 0xe4)) - 1;
    model_obj_own_data(mo, k);
    const u32* info = class3_sized_info2(mp(ch, 0x14));
    mw(ch, 0x128) = addr_of(info);
    const u32 n = mw(ch, 0x24);
    u8* arr = static_cast<u8*>(mem::pool_alloc(msized_pool(info, n * 16 - n * 4)));
    *reinterpret_cast<be<f32>*>(ch + 0x104) = 0.0f;
    mw(ch, 0x6c) = addr_of(arr);
    mw(ch, 0x74) = addr_of(arr + n * 8);
    mw(ch, 0x70) = addr_of(arr + n * 4);
    if (n == 0) return;

    for (u32 i = 0; i < u32(mw(ch, 0x24)); ++i) {
        bool done = false;
        u8* res = mp(ch, 0xc);
        for (u32 s = 0; s < mh(res, 0x12); ++s) {
            u8* set = ptr<u8>(addr_of(res) + u32(mw(res, 0x18 + s * 4)));
            for (u32 c = 0; c < u32(mw(set, 0xc)); ++c) {
                u8* clip = ptr<u8>(addr_of(set) + u32(mw(set, 0x34 + c * 4)));
                mw(ch, 0x120) = u32(mw(clip, 0x6c));
                u8* e = clip + 0x60 + (u32(mw(ch, 0x20)) + i) * 0x10;
                if (mh(e, 2) == 0 || done) continue;
                u8* p = clip + u32(mw(e, 8));
                u8* body = p + (u32(p[3]) << 16) + (((u32(mh(p, 8)) & 0xc000) << 2) | mh(p, 0xa));
                const u8* hdr = (p[2] & 2) ? body : g_006b9acc;
                const u32 b = hdr[1];
                const auto* keys = reinterpret_cast<const be<s16>*>(body + mh(hdr, 2));
                const s32 k0 = s16(keys[0]), k1 = s16(keys[b]), k2 = s16(keys[b * 2]), k3 = s16(keys[b * 3]);
                *reinterpret_cast<be<s32>*>(ch + 0x12c + i * 4) = s16(keys[b * 4]);
                u8* blk = ptr<u8>(u32(ptr<be<u32>>(u32(mw(mo, 0xe8)))[k]));
                u8* sub = blk + u32(mw(blk, 0x18 + u32(k0) * 4));
                u8* pf = sub + u32(mw(sub, 4 + u32(k1) * 4));
                const f32 start = *reinterpret_cast<be<f32>*>(pf);
                const f32 cur = *reinterpret_cast<be<f32>*>(ch + 0x104);
                *reinterpret_cast<be<f32>*>(ch + 0x104) = cur <= start ? cur : start;
                u8* q = pf + u32(mw(pf, 8 + u32(k2) * 4));
                u8* ent = q + 0x20 + u32(k3) * 16;
                marr(ch, 0x6c, i) = u32(mw(ent, 4));
                const u32 count = u32(mw(ent, 0)) & 0x0fffffff;
                marr(ch, 0x64, i) = count * 8;
                const u32 bytes = count * 16;
                marr(ch, 0x70, i) = addr_of(mem::pool_alloc(msized_pool(info, count * 32)));
                marr(ch, 0x74, i) = u32(marr(ch, 0x70, i)) + bytes;
                std::memcpy(ptr<u8>(u32(marr(ch, 0x70, i))), ptr<u8>(u32(marr(ch, 0x6c, i))), bytes);
                std::memcpy(ptr<u8>(u32(marr(ch, 0x74, i))), ptr<u8>(u32(marr(ch, 0x6c, i))), bytes);
                const u32 half = u32(mw(q, 0xc)) >> 1;
                const u32 a = marr(ch, 0x70, i), a2 = marr(ch, 0x74, i);
                for (u32 j = 0; j < half; ++j) {
                    for (u32 m = 0; m < q[0x18]; ++m) {
                        const u32 stride = mw(q, 4);
                        mw(q, 0x20 + (u32(k3) + (j * q[0x18] + m) * stride) * 16 + 4) = a;
                        mw(q, 0x20 + (u32(k3) + ((j + half) * q[0x18] + m) * stride) * 16 + 4) = a2;
                    }
                }
                done = true;
            }
        }
    }
    u8* flags = mp(ch, 0x78);
    for (u32 i = 0; i < u32(mw(ch, 0x24)); ++i, flags += 0x7c) {
        const u32 cnt = (u32(marr(ch, 0x64, i)) >> 4) + 1;
        for (u32 j = 0; j < cnt; ++j) reinterpret_cast<be<u16>*>(flags)[j] = 0;
    }
}

// @gow2 00228968
void class3_mesh_follow_channel2(u8* ch, u8* mesh_ch) {
    mw(ch, 0x6c) = addr_of(mesh_ch);
    **reinterpret_cast<bep<be<u32>>*>(ch + 0x60) = addr_of(mesh_ch + 0x80);
    **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = 1;
    u8* data = anim_first_frame2(mp(ch, 0xc));
    auto* t = static_cast<u8*>(class3_channel_open_track(ch, data, 2));
    vcall<void>(t, 3);
}

// @gow2 002836bc
void model_obj_reset2(Obj* obj) {
    auto* o = reinterpret_cast<u8*>(obj);
    u8* model = mp(mp(o, 0x18), 0xfc);
    u8* head = mp(model, 0x8c) + 0x20;
    u8* follower = nullptr;
    for (u32 l = mw(head, 0); l != addr_of(head); l = *ptr<be<u32>>(l)) {
        u8* ch = l ? ptr<u8>(l - 4) : nullptr;
        const u32 kind = mw(ch, 0x2c);
        if (kind == 12) {
            class3_mesh_channel_bind2(ch, o);
            if (follower) class3_mesh_follow_channel2(follower, ch);
        } else if (kind == 13) {
            follower = ch;
        }
    }
}

// @gow2 00257a44
void model_alloc_world_joints2(Model* m) {
    if (m->world_joints) return;
    ObjClass* c = obj_class_by_index(kClassInstance);
    u8* x = static_cast<u8*>(c->vt->slot_50(c, m->owner.get()));
    mem::heap_push(*reinterpret_cast<bep<mem::Heap>*>(reinterpret_cast<bep<u8>*>(x + 0x88)->get() + 0x9c));
    const u32 n = u16(m->num_joints);
    m->world_joints = static_cast<Mat4*>(mem::heap_alloc(mem::heap_current(), (n << 6) & 0x3fffc0u, 0x10));
    mem::heap_pop();
}

}
