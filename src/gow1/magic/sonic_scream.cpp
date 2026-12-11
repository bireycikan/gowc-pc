#include <cmath>

#include "gowc/game.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/foe/spawn_handler.h"
#include "gow1/foe/combat_ctl.h"
#include "gow1/foe/enemy_ai.h"
#include "gow1/foe/foe.h"
#include "gow1/magic/sonic_scream.h"
#include "gow1/magic/magic.h"
#include "gow1/magic/medusa_head.h"
#include "gow1/core/trig.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/game/c4_handle.h"
#include "gow1/mem/heap.h"
#include "gow1/orb/effect_handle.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/vfs/vfs.h"
#include "gow1/engine/coll_query.h"

extern "C" {
extern gowc::u8 g_005624a4[];
extern gowc::bep<gowc::vfs::TweakTemplate> g_00561ebc;
extern gowc::bep<gowc::vfs::TweakTemplate> g_005624b0, g_005624b4, g_005624b8;
extern gowc::bep<gowc::engine::ObjClass> g_00563984;
}

namespace gowc::magic {

using engine::Vec4;

namespace {

bep<mem::Pool>& unit_pool(u32 i) { return fld<bep<mem::Pool>>(g_005624a4, i * 4); }

void* pool_take(u32 i, u32 size) {
    if (mem::Pool* p = unit_pool(i).get()) return mem::pool_alloc(p);
    unit_pool(i) = vfs::pool_for(size);
    return mem::pool_alloc(unit_pool(i).get());
}

}

// @gow1 000f8588
void scream_tweak_48_init(u8* t) {
    t[0x30] = 0;
    fld<be<u32>>(t, 0x14) = 3;
    t[0x18] = 0;
}

// @gow1 000f841c @gow2 0013d190
Vec4 scream_axis(const u8* tweak, const engine::Mat4* m) {
#if GOWC_GAME == 2
    const u16 f = tweak[0x28];
#else
    const u16 f = fld<be<u16>>(const_cast<u8*>(tweak), 0x28);
#endif
    f32 x, y, z, w;
    x = y = z = w = 0.0f;
    if (f & 2) x = m->m[0], y = m->m[1], z = m->m[2], w = m->m[3];
    else if (f & 1) x = -f32(m->m[0]), y = -f32(m->m[1]), z = -f32(m->m[2]), w = -f32(m->m[3]);
    else if (f & 8) x = m->m[4], y = m->m[5], z = m->m[6], w = m->m[7];
    else if (f & 4) x = -f32(m->m[4]), y = -f32(m->m[5]), z = -f32(m->m[6]), w = -f32(m->m[7]);
    else if (f & 0x20) x = m->m[8], y = m->m[9], z = m->m[10], w = m->m[11];
    else if (f & 0x10) x = -f32(m->m[8]), y = -f32(m->m[9]), z = -f32(m->m[10]), w = -f32(m->m[11]);
    f32 y2;
    if (f & 0x40) {
        y = 0.0f;
        y2 = y;
    } else {
        y2 = y * y;
    }
    const f32 len = std::sqrt(std::fma(z, z, std::fma(x, x, y2)));
    if (len == 0.0f) return Vec4{x, y, z, w};
    const f32 inv = 1.0f / len;
    return Vec4{inv * x, inv * y, inv * z, w};
}

// @gow1 000f861c
void scream_free_48(void* p) { mem::pool_free(unit_pool(2).get(), p); }
// @gow1 000f864c
void scream_free_44(void* p) { mem::pool_free(unit_pool(1).get(), p); }
// @gow1 000f867c
void scream_free_50(void* p) { mem::pool_free(unit_pool(0).get(), p); }

// @gow1 000f86ac
void* scream_alloc_48() { return pool_take(2, 0x48); }
// @gow1 000f8728
void* scream_alloc_44() { return pool_take(1, 0x44); }
// @gow1 000f87a4
void* scream_alloc_50() { return pool_take(0, 0x50); }

namespace {

using engine::C4Obj;
using engine::Instance;
using engine::Mat4;

vfs::TweakTemplate* unit_template(u32 off) {
    switch (off) {
    case 0xc: return g_005624b0.get();
    case 0x10: return g_005624b4.get();
    case 0x14: return g_005624b8.get();
    default: return fld<bep<vfs::TweakTemplate>>(g_005624a4, off).get();
    }
}
u32 cmd_word(C4Obj* o, u32 off) { return fld<be<u32>>(o, off); }

u8* cmd_tweak(C4Obj* o, u32 tmpl) {
    const u8* rec = ptr<u8>(cmd_word(o, 0x64));
    return reinterpret_cast<u8*>(vfs::template_instance(unit_template(tmpl), fld<be<u16>>(const_cast<u8*>(rec), 0xc),
                                                        true));
}

const Mat4* node_matrix(engine::WorldNode* n) {
    if (s16(n->joint) == -1) return &n->local;
    if (u64(n->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(n, engine::g_xform_stamp);
    return &n->world;
}

const Mat4* joint_matrix(engine::Model* m, s32 j) {
    if (u64(m->stamp) != u64(engine::g_xform_stamp)) engine::model_update(m, engine::g_xform_stamp);
    return &m->world_joints.get()[j];
}

void set_identity(Mat4* m) {
    static const f32 id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    for (int i = 0; i < 16; ++i) m->m[i] = id[i];
}

struct ScreamQuery {
    Vec4 origin;           // 0x00
    Vec4 apex;             // 0x10
    Vec4 axis;             // 0x20
    bep<u8> tweak;         // 0x30
    be<f32> cone_cos;      // 0x34
};
GOWC_SIZE(ScreamQuery, 0x38);

}

// @gow1 000f8820
void follow_shock_run(C4Obj* o) {
    void* creature = handle_obj(cmd_word(o, 0x60));
    const u32 h = cmd_word(o, 0x60);
    const f32 t = fld<be<f32>>(o, 0x68);
    const u32 eh = cmd_word(o, 0x6c);
    HandleEntry* e = handle_entry(eh);
    u8* effect = u32(e->handle) == eh ? static_cast<u8*>(e->obj.get()) : nullptr;
    u8* tw = cmd_tweak(o, 0xc);
    if (!creature || !effect) {
        o->delay = -1;
        o->state = u16(u16(o->state) | 3);
        return;
    }
    if (f32(fld<be<f32>>(tw, 0x14)) <= t) {
        auto* conc = reinterpret_cast<u8*>(vfs::template_instance(g_00561ebc.get(), fld<be<u16>>(tw, 0x1c), true));
        Mat4 at;
        set_identity(&at);
        const Mat4* m = node_matrix(fld<bep<Instance>>(effect, 0xc).get());
        at.m[12] = m->m[12], at.m[13] = m->m[13], at.m[14] = m->m[14], at.m[15] = m->m[15];
        engine::ObjClass* c1 = g_006cffd0[1];
        void* level = c1->vt->slot_50(c1, instance_of(creature));
        c1 = g_006cffd0[1];
        auto* level2 = static_cast<u8*>(c1->vt->slot_50(c1, instance_of(creature)));
        foe::concussion_burst(f32(s8(conc[0x2d])), h, static_cast<engine::ObjClass*>(level),
                             fld<bep<engine::ObjClass>>(level2, 0x88).get(), conc, &at);
        o->delay = -1;
        o->state = u16(u16(o->state) | 3);
    }
    fld<be<f32>>(o, 0x68) = t + f32(g_0052b750);
}

// @gow1 000f8bb8
void scr_spawn(C4Obj* o) {
    void* creature = handle_obj(cmd_word(o, 0x60));
    if (creature && cmd_word(o, 0x64) != 0) {
        u8* tw = cmd_tweak(o, 0x10);
        engine::ObjClass* c1 = g_006cffd0[1];
        auto* level = static_cast<u8*>(c1->vt->slot_50(c1, instance_of(creature)));
        game::LevelScriptObj* spawn = foe::spawn_handler_find(reinterpret_cast<const char*>(tw + 0x18), ptr<engine::ObjClass>(fld<be<u32>>(level, 0x88)));
        const Mat4* src;
        if (tw[0x30] != 0) {
            engine::Model* model = instance_of(creature)->model.get();
            const s32 j = engine::model_find_joint(model, engine::name_hash(reinterpret_cast<const char*>(tw + 0x30), 0));
            src = joint_matrix(model, j);
        } else {
            src = node_matrix(instance_of(creature));
        }
        Mat4 m = *src;
        u8* ground = fld<bep<u8>>(creature, 0x19c).get();
        if (u32(fld<be<u32>>(tw, 0x14)) & 1) {
            u8* nav = fld<bep<u8>>(ground, 0x2c).get();
            const u16 tri = foe::site_nearest(0.0f, reinterpret_cast<foe::PatrolSite*>(nav), Vec4{m.m[12], m.m[13], m.m[14], m.m[15]});
            Vec4 g;
            engine::waypoint_point(&g, ptr<u8>(u32(fld<be<u32>>(nav, 0x10))), tri);
            m.m[12] = g.x, m.m[13] = g.y, m.m[14] = g.z, m.m[15] = g.w;
        }
        if (engine::vcall<u8*>(creature, 12)) {
            u8* target = reinterpret_cast<u8*>(foe::combat_target(engine::vcall<foe::CombatCtl*>(creature, 12)));
            f32 dx, dy, dz;
            if ((u32(fld<be<u32>>(tw, 0x14)) & 2) && target) {
                const f32 pz = m.m[14], py = m.m[13], px = m.m[12];
                const Mat4* tm = node_matrix(fld<bep<Instance>>(target, 4).get());
                dz = pz - f32(tm->m[14]);
                dx = px - f32(tm->m[12]);
                dy = py - f32(tm->m[13]);
            } else {
                dz = m.m[10], dy = m.m[9], dx = m.m[8];
            }
            const f32 len = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy * dy)));
            f32 fz = dz, fx = dx, fy = dy;
            if (len != 0.0f) {
                const f32 k = 1.0f / len;
                fz = dz * k;
                fx = dx * k;
                fy = dy * k;
            }
            const f32 zero = 0.0f;
            const f32 fyz = fy * zero, fzz = fz * zero;
            const f32 r0x = fz - fyz;
            const f32 r0y = std::fma(fx, zero, -fzz);
            const f32 r0z = fyz - fx;
            const f32 r0xz = r0x * zero, r0yz = r0y * zero;
            const f32 v[12] = {r0x, r0y, r0z, 0.0f,
                               0.0f, 1.0f, 0.0f, 0.0f,
                               r0yz - r0z, std::fma(r0z, zero, -r0xz), r0x - r0yz, 0.0f};
            for (int i = 0; i < 12; ++i) m.m[i] = v[i];
        }
        alignas(8) u8 params[0x10];
        foe::spawn_handler_params(spawn, reinterpret_cast<be<u16>*>(params));
        if (u32(fld<be<u32>>(tw, 0x14)) & 4) fld<be<u16>>(params, 2) = fld<be<u16>>(ground, 0x7c);
        foe::spawn_handler_spawn(spawn, reinterpret_cast<be<u16>*>(params), &m);
    }
    o->delay = -1;
}

// @gow1 000f9084
s32 scream_report() {
    auto* in = static_cast<Instance*>(engine::g_coll_hit.instance.get());
    u32 h = 0;
    auto* list = static_cast<engine::DList*>(in->_f4.get());
    if (list && list->next.get() != list) {
        for (engine::DList* n = list->next.get(); n != list; n = n->next.get()) {
            if (!(u32(addr_of(n->value.get())) & 0xe0000000)) {
                h = addr_of(n->value.get());
                break;
            }
        }
    }
    void* obj = handle_obj(h);
    if (!obj) return engine::kCollContinue;
    auto* q = reinterpret_cast<ScreamQuery*>(ptr<u8>(u32(engine::g_coll_query._10[4])));
    const Mat4* m = node_matrix(in);
    const f32 x = m->m[12], w = m->m[15], z = m->m[14], y = m->m[13];
    const Vec4 p{x, y, z, w};
    const f32 cos = q->cone_cos;
    if (!cone_test(cos, engine::vcall<f32>(obj, 23) * 16.0f, p, q->apex, q->axis)) return engine::kCollContinue;
    const f32 height = engine::vcall<f32>(obj, 23);
    u8* tw = q->tweak.get();
    const f32 dz = (z + 0.0f) - f32(q->origin.z);
    const f32 dx = (x + 0.0f) - f32(q->origin.x);
    f32 dy = 0.0f, dy2 = 0.0f;
    if (!(fld<be<u16>>(tw, 0x28) & 0x80)) {
        dy = std::fma(height * 0.75f, 16.0f, y) - f32(q->origin.y);
        dy2 = dy * dy;
    }
    const f32 dist = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy2)));
    const f32 near_s = fld<be<f32>>(tw, 0x20), range = fld<be<f32>>(tw, 0x14), far_s = fld<be<f32>>(tw, 0x24);
    if ((u32(fld<be<u32>>(obj, 0x160)) & 0x4000) && engine::vcall<u8*>(obj, 12))
        gowc::foe::combat_hit(gowc::foe::combat_ctl(engine::vcall<u8*>(obj, 12)), 0.0f, -1, -1, -1, Vec4{0.0f, 0.0f, 0.0f, 0.0f}, 2, 0);
    const f32 span = near_s - far_s;
    f32 force = std::fma(dist / (range * -16.0f), span, span);
    force = ((far_s + force) * 16.0f) * f32(g_0052b750);
    const f32 mass = engine::vcall<f32>(obj, 22);
    const f32 k = force / mass;
    const Vec4 push{(dx / dist) * k, (dy / dist) * k, (dz / dist) * k, (((w + 0.0f) - f32(q->origin.w)) / dist) * k};
    engine::vcall<void>(obj, 9, push);
    return engine::kCollContinue;
}

// @gow1 000f94c0
void scr_follow_player(C4Obj* o) {
    void* creature = handle_obj(cmd_word(o, 0x60));
    const u32 rec = cmd_word(o, 0x64);
    u8* tw = cmd_tweak(o, 0xc);
    if (rec && creature && engine::vcall<u8*>(creature, 12)) {
        void* who = creature;
        bool go = true;
        if (u32(fld<be<u32>>(tw, 0x18)) & 1) {
            who = handle_obj(fld<be<u32>>(engine::vcall<u8*>(creature, 12), 0x80));
            go = who != nullptr;
        }
        if (go && tw[0x1e] != 0) {
            Instance* wi = instance_of(who);
            const Mat4* m;
            if (tw[0x36] != 0) {
                engine::Model* model = wi->model.get();
                const s32 j = engine::model_find_joint(model, engine::name_hash(reinterpret_cast<const char*>(tw + 0x36), 0));
                m = joint_matrix(model, j);
            } else {
                m = node_matrix(wi);
            }
            const f32 y = m->m[13];
            const Vec4 from{m->m[12], y, m->m[14], m->m[15]};
            const Vec4 to{m->m[12], y - 160.0f, m->m[14], m->m[15]};
            engine::CollQuery& q = engine::g_coll_query;
            q._00 = 0xff94e00c;
            q._10[5] = 0;
            q.mask = 0xd330040;
            q.flags = 2;
            q._10[1] = addr_of(wi);
            q.report = nullptr;
            q._10[0] = 0, q._10[2] = 0, q._10[3] = 0, q._10[4] = 0;
            if (gowc::engine::level_hit_segment(g_00563984.get(), from, to) != 0) {
                const engine::CollHit& hit = engine::g_coll_hit;
                const Vec4 at{hit.point.x, hit.point.y, hit.point.z, hit.point.w};
                if (tw[0x1e] != 0 && addr_of(instance_of(creature)) != addr_of(hit.instance.get())) {
                    orb::AnimEffectHandle* fx = orb::anim_effect_handle_alloc();
                    orb::anim_effect_construct_named_up(fx, reinterpret_cast<const char*>(tw + 0x1e), at,
                                                        Vec4{0.0f, 1.0f, 0.0f, 0.0f}, nullptr, -1);
                    game::C4HandleDef def;
                    game::c4_handle_def_init(&def, 0x1000, 0, 0, 0, reinterpret_cast<void*>(follow_shock_run), nullptr,
                                             nullptr, 0, 0);
                    engine::ObjClass* c4 = g_006cffd0[4];
                    auto* f = static_cast<C4Obj*>(c4->vt->create(c4, reinterpret_cast<const engine::ObjDef*>(&def)));
                    if (def.buf) mem::free_checked(def.buf.get());
                    engine::ObjClass* fc = engine::obj_class_of(f);
                    fc->vt->activate(fc, f);
                    fld<be<u32>>(f, 0x60) = cmd_word(o, 0x60);
                    fld<be<u32>>(f, 0x68) = 0;
                    fld<be<u32>>(f, 0x64) = cmd_word(o, 0x64);
                    fld<be<u32>>(f, 0x6c) = u32(fx->handle);
                }
            }
        }
    }
    o->delay = -1;
}

// @gow1 000f9940
void scr_sonic_scream(C4Obj* o) {
    void* creature = handle_obj(cmd_word(o, 0x60));
    if (!creature) return;
    Instance* ci = instance_of(creature);
    engine::Model* model = ci->model.get();
    u8* tw = cmd_tweak(o, 0x14);
    ScreamQuery sq;
    s32 j = -1;
    f32 len;
    const Mat4* axis_m;
    if (tw[0x2a] != 0) {
        j = engine::model_find_joint(model, engine::name_hash(reinterpret_cast<const char*>(tw + 0x2a), 0));
        len = (f32(fld<be<f32>>(tw, 0x18)) * f32(fld<be<f32>>(tw, 0x14))) * f32(fld<be<f32>>(tw, 0x1c));
    } else {
        len = (f32(fld<be<f32>>(tw, 0x14)) * f32(fld<be<f32>>(tw, 0x18))) * f32(fld<be<f32>>(tw, 0x1c));
    }
    f32 cx, cy, cz;
    if (j != -1) {
        const Mat4* jm = joint_matrix(model, j);
        cx = jm->m[12], cy = jm->m[13], cz = jm->m[14];
        sq.origin = Vec4{jm->m[12], jm->m[13], jm->m[14], jm->m[15]};
        sq.tweak = tw;
        axis_m = joint_matrix(model, j);
    } else {
        const Mat4* m = node_matrix(ci);
        const f32 x = m->m[12], w = m->m[15], z = m->m[14], y = m->m[13];
        const f32 h = engine::vcall<f32>(creature, 23);
        sq.tweak = tw;
        cz = z + 0.0f;
        cx = x + 0.0f;
        cy = std::fma(h * 0.75f, 16.0f, y);
        sq.origin = Vec4{cx, cy, cz, w + 0.0f};
        axis_m = node_matrix(ci);
    }
    const Vec4 axis = scream_axis(tw, axis_m);
    const f32 back = len * 16.0f;
    sq.axis = axis;
    sq.apex = Vec4{f32(sq.origin.x) - back * f32(axis.x), f32(sq.origin.y) - back * f32(axis.y),
                   f32(sq.origin.z) - back * f32(axis.z), f32(sq.origin.w) - back * f32(axis.w)};
    sq.cone_cos = math::sin_cos(math::atan_poly(1.0f / (f32(fld<be<f32>>(tw, 0x18)) * f32(fld<be<f32>>(tw, 0x14)))), 1);
    engine::CollQuery& q = engine::g_coll_query;
    q._00 = 0x80000;
    q._10[5] = 0;
    q.flags = 2;
    q.report = scream_report;
    q._10[1] = addr_of(ci);
    q._10[4] = addr_of(&sq);
    q.mask = 0;
    q._10[0] = 0, q._10[2] = 0, q._10[3] = 0;
    const f32 range = fld<be<f32>>(tw, 0x14);
    gowc::engine::level_touch_bounds(g_00563984.get(), Vec4{cx, cy, cz, range * 16.0f}, range * 8.0f);
}

}
