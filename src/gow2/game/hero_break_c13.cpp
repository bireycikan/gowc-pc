#include <cmath>

#include "gowc/types.h"
#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577968;
extern gowc::u8 g_00821fc8[0x414];
extern gowc::u8 g_00822544[];
}

namespace gowc::engine {
struct Actor;
void actor_set_xform(Actor* a, const Mat4* m);                       // 0x65558
void message_post2(ObjClass* sys, void* instance, const void* msg);  // 0x2347b4

namespace {
WorldNode* follow_node(Hfsm* h) {
    return ptr<WorldNode>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0x1c)));
}
const Mat4* node_matrix(WorldNode* n) {
    if (s16(n->joint) == kJointNone) return &n->local;
    if (u64(n->stamp) != u64(g_xform_stamp)) node_update_world(n, g_xform_stamp);
    return &n->world;
}
HfsmState* cur_state(Hfsm* h) { return ptr<HfsmState>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0x30))); }
}

// @gow2 003ad8b8
HfsmState* hero_break_follow_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    const u16 type = msg->type;
    auto parent = [&] { return static_cast<HfsmChildState*>(self)->parent.get(); };
    auto broken = [&] { return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(parent()) + 0xc); };
    if (type == 0x40c || type == 0x3f7) {
        HfsmState* cur = cur_state(h);
        cur->vt->exit(cur, self, h, msg);
        return broken();
    }
    if (type == 0x3f1) {
        HfsmState* cur = cur_state(h);
        cur->vt->exit(cur, self, h, msg);
        HfsmMsg ev{};
        ev.type = 0x405;
        ev.a = 0u;
        ev.b = 0u;
        ev.c = 0u;
        ev.d = 0u;
        if (const u32 pl = u32(g_00577968)) {
            const u32 hero = u32(*ptr<be<u32>>(pl + 4));
            message_post2(ptr<ObjClass>(u32(*reinterpret_cast<be<u32>*>(g_00821fc8 + 0x4c))),
                          ptr<void>(u32(*ptr<be<u32>>(hero + 4))), &ev);
        }
        return broken();
    }
    if (type != 0x64) {
        HfsmState* p = parent();
        return p->vt->handle(p, h, msg);
    }
    const u32 pl = u32(g_00577968);
    if (!pl) return nullptr;
    const u32 hero = u32(*ptr<be<u32>>(pl + 4));
    const Mat4* m = node_matrix(follow_node(h));
    WorldNode* n = follow_node(h);
    const f32 m0 = m->m[0], m1 = m->m[1], m2 = m->m[2];
    const f32 t0 = m->m[12], t1 = m->m[13], t2 = m->m[14], t3 = m->m[15];

    const f32 a = (128.0f - f32(g_00822544[0x20])) / 2000.0f;
    const f32 c = (128.0f - f32(g_00822544[0x21])) / 2000.0f;
    f32 ux = a, uy = 1.0f, uz = c;
    f32 len = std::sqrt(std::fmaf(c, c, std::fmaf(a, a, 1.0f)));
    if (len != 0.0f) {
        uy = 1.0f / len;
        ux = a * uy;
        uz = c * uy;
    }
    f32 sz = std::fmaf(uy, m0, -(ux * m1));
    f32 sx = std::fmaf(uz, m1, -(uy * m2));
    f32 sy = std::fmaf(ux, m2, -(uz * m0));
    len = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        sz = sz * k;
        sx = sx * k;
        sy = sy * k;
    }
    f32 fz = std::fmaf(sy, ux, -(sx * uy));
    f32 fx = std::fmaf(sz, uy, -(sy * uz));
    f32 fy = std::fmaf(sx, uz, -(sz * ux));
    len = std::sqrt(std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy)));
    if (len != 0.0f) {
        const f32 k = 1.0f / len;
        fz = fz * k;
        fx = fx * k;
        fy = fy * k;
    }
    be<f32>* l = n->local.m;
    l[0] = fx; l[1] = fy; l[2] = fz; l[3] = 0.0f;
    l[4] = ux; l[5] = uy; l[6] = uz; l[7] = 0.0f;
    l[8] = sx; l[9] = sy; l[10] = sz; l[11] = 0.0f;
    l[12] = t0; l[13] = t1; l[14] = t2; l[15] = t3;
    node_touch(n);
    actor_set_xform(ptr<Actor>(hero), node_matrix(follow_node(h)));
    return nullptr;
}

// @gow2 003ad7d8
HfsmState* hero_break_broken_handle2(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    const u16 type = msg->type;
    HfsmState* parent = static_cast<HfsmChildState*>(self)->parent.get();
    if (type == 0x3f7 || type == 0x7c) {
        HfsmState* cur = cur_state(h);
        cur->vt->exit(cur, self, h, msg);
        return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(static_cast<HfsmChildState*>(self)->parent.get()) + 4);
    }
    return parent->vt->handle(parent, h, msg);
}

// @gow2 003a75e8
void balance_tilt_exit2(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg) {
    auto body = [&] { return ptr<Node>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 4))); };
    if (Node* b = body()) {
        if (u16(b->state) & kObjStateActive) {
            ObjClass* m = obj_class_of(b);
            m->vt->deactivate(m, b);
            b = body();
        }
        instance_remove_child(h->obj.owner.get(), b);
        Node* b2 = body();
        ObjClass* m = obj_class_of(b2);
        m->vt->destroy(m, b2);
    }
    if (self == next) return;
    HfsmState* parent = ptr<HfsmState>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x10)));
    parent->vt->exit(parent, next, h, msg);
}

}
