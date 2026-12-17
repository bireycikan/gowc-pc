#include <cmath>

#include "gow1/engine/object.h"
#include "gow1/game/hfsm.h"

extern "C" {
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_006d0754[];
}

namespace gowc::engine {

struct Actor;
void actor_set_xform(Actor* a, const Mat4* m);   // 0x60db4

namespace {

WorldNode* follow_node(Hfsm* h) {
    return ptr<WorldNode>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0x1c)));
}

const Mat4* node_matrix(WorldNode* n) {
    if (s16(n->joint) == kJointNone) return &n->local;
    if (u64(n->stamp) != u64(g_xform_stamp)) node_update_world(n, g_xform_stamp);
    return &n->world;
}

u32 hero_creature() { return u32(*ptr<be<u32>>(u32(g_player_obj) + 4)); }

}

// @gow1 00366c20
HfsmState* hero_break_follow_handle(HfsmState* self, Hfsm* h, HfsmMsg* msg) {
    const u16 type = msg->type;
    HfsmState* parent = static_cast<HfsmChildState*>(self)->parent.get();
    auto broken = [&] { return reinterpret_cast<HfsmState*>(reinterpret_cast<u8*>(parent) + 0xc); };
    if (type == 0x40c || type == 0x3f7) {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        parent = static_cast<HfsmChildState*>(self)->parent.get();
        return broken();
    }
    if (type == 0x3f1) {
        HfsmState* cur = h->state.get();
        cur->vt->exit(cur, self, h, msg);
        InstanceEvent ev{};
        ev.type = 0x405;
        message_post(g_006cffd0[0x15].get(), ptr<void>(u32(*ptr<be<u32>>(hero_creature() + 4))), &ev);
        parent = static_cast<HfsmChildState*>(self)->parent.get();
        return broken();
    }
    if (type != 100) return parent->vt->handle(parent, h, msg);

    const u32 hero = hero_creature();
    const Mat4* m = node_matrix(follow_node(h));
    WorldNode* n = follow_node(h);
    const f32 m0 = m->m[0], m1 = m->m[1], m2 = m->m[2];
    const f32 t0 = m->m[12], t1 = m->m[13], t2 = m->m[14], t3 = m->m[15];

    const f32 a = (128.0f - f32(g_006d0754[0x20])) / 2000.0f;
    const f32 c = (128.0f - f32(g_006d0754[0x21])) / 2000.0f;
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

}
