#include "sdk/libc.h"
#include "gow1/game/game_object.h"
#include "gow1/foe/actor_util.h"
#include "gow1/game/player.h"
#include "gow1/orb/health_orb.h"
#include <cmath>
#include "gow1/core/trig.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/object.h"
#include "gow1/engine/util_rng.h"
#include "gow1/game/actor.h"
#include "gow1/mem/heap.h"
#include "gow1/particle/emitter.h"
#include "gow1/particle/particle_writer.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "gow1/vfs/vfs.h"
#include "gow1/game/player_aim_b.h"

extern "C" {
extern gowc::bep<void> g_0053a6b4;
extern gowc::bep<gowc::vfs::TweakTemplate> g_0053b634;
extern gowc::bep<gowc::engine::SkipMap> g_0053b61c;
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::be<gowc::f32> g_0052b74c;
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::u8 g_0053aaa4[];
}

namespace gowc::engine {
struct HandleTable;
be<u32>* obj_handle_create(be<u32>* out, HandleTable* t, Instance* in, void* obj, u32 kind);   // 0x66600
struct C26Obj;
void c26_obj_play(C26Obj* o, u32 sound);        // 0x1af2f0
}

namespace gowc::game {
struct PlayerStatsTweaks;
extern PlayerStatsTweaks g_player_stats_tweaks;
extern bep<mem::Pool> g_arrow_pools[3];
u8* level_perm_or_innermost();                    // 0x36de8
}

namespace gowc::orb {

using engine::Instance;
using engine::Mat4;
using engine::Vec4;

bep<mem::Pool> g_orb_handle_pool;   // @gow1 0053b62c
be<s32> g_orb_count;                // @gow1 0053b630

namespace {

template <class T>
T& fld(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

engine::Actor* player_actor() { return ptr<engine::Actor>(*ptr<be<u32>>(u32(g_player_obj) + 4)); }

const be<f32>* player_pos() { return &player_actor()->instance->local.m[12]; }

void orb_vt_dtor(GameHandle* h) { orb_handle_dtor(static_cast<OrbHandle*>(h)); }
void orb_vt_destroy(GameHandle* h) { orb_handle_destroy(static_cast<OrbHandle*>(h)); }
// @gow1 0035c980 @gow2-twin 003a1bf8 @gow2-twin 003a6644 @gow2-twin 003b6884 @gow2-twin 003b688c
s32 orb_vt_kind(GameHandle*) { return 1; }
void orb_vt_update(GameHandle* h) { orb_update(static_cast<OrbHandle*>(h)); }
void orb_vt_stop(GameHandle* h) { orb_stop(static_cast<OrbHandle*>(h)); }

template <class F>
void for_each_particle_emitter(Instance* in, F f) {
    for (void* link = in->children[engine::child_slot(30)].get(); link; link = static_cast<bep<void>*>(link)->get()) {
        auto* e = addr_of(link) == 0x14 ? nullptr
                                       : reinterpret_cast<particle::Emitter*>(static_cast<u8*>(link) - 0x1c);
        if (engine::obj_type(u32(e->node.id)) <= 10) f(e);
    }
}

void push_level(engine::ObjClass* level) {
    engine::ObjClass* c = engine::obj_class_of(&level->hdr);
    c->vt->slot_40(c, &level->hdr);
}

Vec4 joint_pos(engine::Model* md, s32 joint) {
    Mat4 m;
    if (u64(md->stamp) == u64(engine::g_xform_stamp)) m = md->world_joints.get()[joint];
    else engine::model_joint_world(&m, md, joint);
    return Vec4{m.m[12], m.m[13], m.m[14], m.m[15]};
}

}

const GameHandleVt g_orb_handle_vt = {   // @gow1 004d2530
    orb_vt_dtor, orb_vt_destroy, orb_vt_kind, orb_vt_update, orb_vt_stop,
};

// @gow1 000af5ac
void translate_init(vfs::TemplateInstance* inst, const char*) {
    auto* t = static_cast<TranslateTemplate*>(inst);
    for (s32 i = 0; i < 10; ++i) t->templates[i] = -1;
}

// @gow1 000af5d4
s16 translate_template(TranslateTemplate* t, s32 i) { return t->templates[i]; }

// @gow1 000af5f0 @gow1 000aa0a0
void translate_stamp(vfs::TemplateInstance* inst) {
    static_cast<TranslateTemplate*>(inst)->stamp = u32(s32(render::g_video.frame));
}

// @gow1 000b5394
void force_feedback_stamp(vfs::TemplateInstance* inst) {
    fld<be<u32>>(inst, 0xa0) = u32(s32(render::g_video.frame));
}

// @gow1 000afb6c
void* translate_alloc() {
    bep<mem::Pool>& pool = game::g_arrow_pools[0];
    if (!pool) pool = vfs::pool_for(0x2c);
    return mem::pool_alloc(pool.get());
}

// @gow1 000af9e4
void orb_free(void* p) { mem::pool_free(game::g_arrow_pools[2].get(), p); }
// @gow1 000afa14
void orb_emitter_free(void* p) { mem::pool_free(game::g_arrow_pools[1].get(), p); }
// @gow1 000afa44
void translate_free(void* p) { mem::pool_free(game::g_arrow_pools[0].get(), p); }

// @gow1 000af678
void orb_add_points(OrbTemplate* t, be<f32>* health, be<f32>* magic, be<f32>* weapon) {
    const s32 costume = *ptr<be<s32>>(gowc::addr_of(gowc::game::g_game_statics.game.get()) + 0x1c4);
    const u8* c = reinterpret_cast<const u8*>(&game::g_player_stats_tweaks) + 0x204 + costume * 0x20;
    const s16 type = t->type;
    auto mult = [c](u32 off) { return f32(*reinterpret_cast<const be<f32>*>(c + off)); };
    if (type == kOrbMagic) *magic = std::fma(f32(t->points), mult(0x10), f32(*magic));
    else if (type == kOrbWeapon) *weapon = std::fma(f32(t->points), mult(0x14), f32(*weapon));
    else if (type == kOrbHealth) *health = std::fma(f32(t->points), mult(0xc), f32(*health));
}

// @gow1 000afe6c
void orbs_pending_points(be<f32>* health, be<f32>* magic, be<f32>* weapon) {
    const be<f32>* pp = player_pos();
    const f32 px = pp[0], pz = pp[2], py = pp[1];
    *weapon = 0.0f;
    *magic = 0.0f;
    *health = 0.0f;
    engine::SkipNode* head = g_0053b61c->head.get();
    if (!head) return;
    for (engine::SkipNode* n = head->next[0].get(); n; n = n->next[0].get()) {
        engine::DList* list = static_cast<HandleSet*>(n->value.get())->lists[1].get();
        for (engine::DList* l = list->next.get(); l != list; l = l->next.get()) {
            auto* o = static_cast<OrbHandle*>(l->value.get());
            bool counts = (u32(o->flags) & kOrbAttracted) != 0;
            if (!counts) {
                const f32 dy = f32(o->pos.y) - py, dx = f32(o->pos.x) - px, dz = f32(o->pos.z) - pz;
                const f32 d = std::sqrt(std::fma(dz, dz, std::fma(dx, dx, dy * dy)));
                counts = f32(o->tmpl->attract_radius) * 16.0f > d;
            }
            if (counts) orb_add_points(o->tmpl.get(), health, magic, weapon);
        }
    }
}

// @gow1 000afbe8
s32 orb_roll_count(f32 prob, s32 min, s32 max) {
    const f32 r = engine::rng_next(&engine::g_rng);
    if (!(r >= prob)) return s32(engine::rng_below(&engine::g_rng, u32(max - min + 1))) + min;
    return 0;
}

// @gow1 000afc6c
s32 orb_pick_weighted(s16* weights, s32 n) {
    if (n < 1) {
        engine::rng_below(&engine::g_rng, 0);
        return n - 1;
    }
    s32 total = 0;
    for (s32 i = 0; i < n; ++i) total += weights[i];
    s32 r = s32(engine::rng_below(&engine::g_rng, u32(total)));
    for (s32 i = 0; i < n; ++i) {
        if (weights[i] > r) return i;
        r -= weights[i];
    }
    return n - 1;
}

// @gow1 000af960
void orb_handle_free(void* p) { mem::pool_free(g_orb_handle_pool.get(), p); }

// @gow1 000af990 @gow1 000b2224
void orb_handle_dtor(OrbHandle* h) {
    h->vt = &g_orb_handle_vt;
    g_orb_count = s32(g_orb_count) - 1;
    h->vt = &g_game_handle_vt;
    foe::handle_release(reinterpret_cast<engine::HandleTable*>(g_0053a6b4.get()), h->handle);
}

// @gow1 000b21c0
void orb_handle_destroy(OrbHandle* h) {
    orb_handle_dtor(h);
    orb_handle_free(h);
}

// @gow1 000afd50
void orb_handle_pool_destroy() {
    mem::pool_destroy(g_orb_handle_pool.get());
    g_orb_handle_pool = nullptr;
}

// @gow1 000afd8c
void orb_handle_pool_create() {
    if (g_orb_handle_pool) return;
    u8* level = game::level_perm_or_innermost();
    g_orb_handle_pool = mem::pool_create(ptr<mem::Heap>(u32(*reinterpret_cast<be<u32>*>(level + 0x74))), 0x80, 0x20, 0x10, 0x10);
}

// @gow1 000afdfc
void* orb_handle_alloc() {
    if (!g_orb_handle_pool) orb_handle_pool_create();
    return mem::pool_alloc(g_orb_handle_pool.get());
}

// @gow1 000b0004 @gow1 000b0260
void orb_construct(OrbHandle* h, OrbTemplate* t, Vec4 pos, Vec4 dest) {
    h->vt = &g_game_handle_vt;
    h->flags = 0;
    be<u32> handle;
    engine::obj_handle_create(&handle, static_cast<engine::HandleTable*>(g_0053a6b4.get()), nullptr, h, 3);
    h->handle = handle;
    h->vt = &g_orb_handle_vt;
    h->tmpl = t;
    g_orb_count = s32(g_orb_count) + 1;
    Instance* in = engine::instance_from_name(h->tmpl->go_name);
    h->instance = in;
    if (!in) {
        h->flags = u32(h->flags) | kHandleDead;
        return;
    }
    h->alpha = 1.0f;
    h->emit_carry[0] = 0.0f;
    h->emit_carry[1] = 0.0f;
    h->emit_carry[2] = 0.0f;
    h->start = pos;
    h->pos = pos;
    h->shown = pos;
    h->dest = dest;
    const f32 r0 = engine::rng_next(&engine::g_rng) * 3.14159202575684f;
    h->phase = r0 + r0;
    const f32 spawn = h->tmpl->spawn_time;
    const f32 r1 = engine::rng_next(&engine::g_rng);
    h->flight_t = 0.0f;
    h->flight_time = spawn * (r1 + 0.5f);
    const f32 life = h->tmpl->life_span;
    const f32 r2 = engine::rng_next(&engine::g_rng);
    h->age = 0.0f;
    h->flags = kOrbFlying;
    h->life = life * (r2 + 0.5f);
    engine::instance_def_release(h->instance.get());
}

// @gow1 000b04bc
void orb_emitter_spawn(OrbEmitterTemplate* em, Instance* from, Vec4 at, Vec4 to, u32 no_weapon) {
    f32 ax = at.x, ay = at.y, az = at.z, aw = at.w;
    f32 bx = to.x, by = to.y, bz = to.z, bw = to.w;
    if (from && from->model) {
        engine::Model* md = from->model.get();
        if (em->emitter_joint[0]) {
            const s32 j = engine::model_find_joint(md, engine::name_hash(em->emitter_joint, 0));
            if (j >= 0) {
                const Vec4 p = joint_pos(md, j);
                ax = p.x, ay = p.y, az = p.z, aw = p.w;
            }
        }
        if (em->target_joint[0]) {
            const s32 j = engine::model_find_joint(md, engine::name_hash(em->target_joint, 0));
            if (j >= 0) {
                const Vec4 p = joint_pos(md, j);
                bx = p.x, by = p.y, bz = p.z, bw = p.w;
            }
        }
    }
    engine::ObjClass* c1 = g_006cffd0[1].get();
    u8* lvl = static_cast<u8*>(c1->vt->slot_50(c1, reinterpret_cast<engine::ObjHdr*>(from)));
    auto* level = ptr<engine::ObjClass>(u32(fld<be<u32>>(lvl, 0x88)));
    engine::ObjClass* world = engine::world_class();
    bool pushed = false;
    if (world->vt->slot_48(world) != addr_of(level)) {
        pushed = true;
        push_level(level);
    }
    const OrbChance* ch;
    if (!(f32(player_actor()->_164) >= f32(s32(em->health_threshold)))) ch = em->low_health;
    else if (f32(*reinterpret_cast<be<f32>*>(g_0053aaa4 + 0x5c)) < f32(s32(em->magic_threshold))) ch = em->low_magic;
    else ch = em->normal;
    s16 counts[3];
    for (u32 i = 0; i < 3; ++i) counts[i] = s16(orb_roll_count(ch[i].prob, s16(ch[i].min), s16(ch[i].max)));
    OrbTemplate* tmpl[3];
    for (u32 i = 0; i < 3; ++i)
        tmpl[i] = static_cast<OrbTemplate*>(vfs::template_instance(g_0053b634.get(), u16(s32(em->templates[i])), true));
    const u8 has_magic = g_0053aaa4[0x77];
    for (u32 i = 0; i < 3; ++i) {
        const s16 type = tmpl[i]->type;
        if (type == kOrbMagic) {
            if (!has_magic) counts[i] = 0;
        } else if (type == kOrbWeapon && no_weapon) {
            counts[i] = 0;
        }
    }
    const s32 n = counts[0] + counts[1] + counts[2];
    f32 angle = 0.0f, step = 0.0f;
    if (n > 1) step = 6.28318405151367f / f32(n);
    for (s32 i = 0; i < n; ++i) {
        if (i) angle = angle + step;
        const f32 c = math::sin_cos(angle, 1);
        const f32 s = math::sin_cos(angle, 0);
        const f32 target_r = em->target_radius;
        const f32 r1 = engine::rng_next(&engine::g_rng);
        const f32 emit_r = em->emitter_radius;
        const f32 r2 = engine::rng_next(&engine::g_rng);
        const f32 emit_h = em->emitter_radius;
        const f32 r3 = engine::rng_next(&engine::g_rng);
        const s32 k = orb_pick_weighted(counts, 3);
        counts[k] = s16(counts[k] - 1);
        if (s32(g_orb_count) > 29) continue;
        f32 jit = emit_h * 16.0f * (r3 - 0.5f);
        jit = jit + jit;
        const f32 er = emit_r * 16.0f * r2;
        const f32 tr = target_r * 16.0f * r1;
        const f32 sz = s * 0.0f, cz = c * 0.0f;
        const Vec4 pos{std::fma(s, er, ax), ay + jit, std::fma(c, er, az), aw + 0.0f};
        const f32 up = (sz + cz) * tr;
        const Vec4 dest{std::fma(s + cz, tr, bx), by + up, std::fma(c + sz, tr, bz), bw + up};
        auto* h = static_cast<OrbHandle*>(orb_handle_alloc());
        orb_construct(h, tmpl[k], pos, dest);
        handle_register(h);
    }
    if (pushed) {
        world = engine::world_class();
        world->vt->slot_44(world);
    }
}

// @gow1 000b0d04
void orb_trail(OrbHandle* h, Vec4 to, Vec4 from) {
    const f32 tx = to.x, ty = to.y, tz = to.z;
    const f32 fx = from.x, fy = from.y, fz = from.z;
    u32 carry = 0x60;
    for_each_particle_emitter(h->instance.get(), [&](particle::Emitter* e) {
        be<f32>& acc = fld<be<f32>>(h, carry + 8);
        carry += 4;
        const f32 want = std::fma(f32(e->params->rate) * f32(h->alpha), f32(g_0052b750), f32(acc));
        const s32 n = s32(want);
        const f32 nf = f32(n);
        acc = want - nf;
        if (n <= 0) return;
        const f32 sx = (tx - fx) / nf, sz = (tz - fz) / nf, sy = (ty - fy) / nf;
        f32 px = fx + sx, pz = fz + sz, py = fy + sy;
        constexpr f32 kRand = 9.31322574615479e-10f;
        particle::ParticleWriter w;
        particle::writer_begin(&w, e->system.get(), n);
        s32 left = w.count;
        while (left != 0) {
            const f32 turn = f32(sdk::rand()) * kRand * fld<be<f32>>(e->params.get(), 0x38);
            f32 u = f32(sdk::rand()) * kRand;
            u = u + u;
            const f32 polar = ::gowc::math::acos_poly(u - 1.0f);
            const f32 rad = render::cube_root(f32(sdk::rand()) * kRand);
            const f32 cp = math::sin_cos(polar, 1);
            const f32 sp = math::sin_cos(polar, 0);
            const f32 rc = rad * math::sin_cos(turn, 1);
            const f32 rs = rad * math::sin_cos(turn, 0);
            const u8* fmt = w.format.get();
            *particle::writer_field(w, fmt[0], 0xfc) = f32(w.birth) + 0.0f;
            be<f32>* p = particle::writer_field(w, fmt[1], 0xf0);
            p[2] = std::fma(sp, rs, pz);
            p[0] = std::fma(sp, rc, px);
            p[1] = std::fma(rad, cp, py);
            be<f32>* v = particle::writer_field(w, fmt[2], 0xf0);
            v[2] = 0.0f;
            v[0] = 0.0f;
            v[1] = 0.0f;
            left = particle::writer_advance(w);
            px = px + sx;
            py = py + sy;
            pz = pz + sz;
        }
    });
}

// @gow1 000b1150
void orb_update(OrbHandle* h) {
    if (!h->instance) return;
    if (!game::game_var0() || f32(h->alpha) < 1.0f) h->age = f32(h->age) + f32(g_0052b750);
    const bool expired = f32(h->age) > f32(h->life);
    h->flight_t = f32(h->flight_t) + f32(g_0052b750);
    if (expired) h->flags = u32(h->flags) | kOrbDone;
    const f32 rem = f32(h->flight_time) - f32(h->flight_t);
    if (rem > f32(g_0052b74c)) {
        const f32 py = h->pos.y;
        const f32 g16 = f32(h->tmpl->gravity) * 16.0f;
        const f32 dt = g_0052b750;
        h->pos.w = 1.0f;
        const f32 frac = rem / f32(h->flight_time);
        const f32 vy = std::fma(rem * g16, 0.5f, (f32(h->dest.y) - py) / rem);
        const f32 x = f32(h->dest.x) - (f32(h->dest.x) - f32(h->start.x)) * frac;
        const f32 z = f32(h->dest.z) - (f32(h->dest.z) - f32(h->start.z)) * frac;
        const f32 y = std::fma(vy, dt, f32(h->pos.y));
        h->pos.x = x;
        h->pos.z = z;
        h->pos.y = y;
    }
    constexpr f32 kTwoPi = 6.28318405151367f;
    f32 ph = f32(g_0052b750) * f32(h->tmpl->osc_freq) * 3.14159202575684f;
    ph = (ph + ph) + f32(h->phase);
    h->phase = ph;
    if (ph > kTwoPi) h->phase = ph - kTwoPi;
    const f32 yoff = h->tmpl->osc_y_offset;
    const f32 s = math::sin_cos(h->phase, 0);
    const f32 bob = std::fma(std::fma(s, f32(h->tmpl->osc_ampl), yoff), 16.0f, f32(h->pos.y));
    const Vec4 shown{h->pos.x, bob, h->pos.z, h->pos.w};
    orb_trail(h, shown, h->shown);
    h->shown = shown;
    engine::Actor* pl = player_actor();
    bool dead = true;
    if (f32(pl->_164) > 0.0f) {
        dead = false;
        if (engine::vcall<u8*>(pl, 12)) {
            u8* ctl = engine::vcall<u8*>(pl, 12);
            if (fld<be<u32>>(ctl, 0x4c) && f32(fld<be<f32>>(ptr<void>(u32(fld<be<u32>>(ctl, 0x48))), 0x164)) <= 0.0f)
                dead = true;
        }
    }
    u32 fl = h->flags;
    if ((fl & kOrbFlying) && f32(h->flight_time) - f32(h->flight_t) < f32(g_0052b74c)) {
        fl = (fl & ~kOrbFlying) | kOrbWaiting;
        h->flags = fl;
    }
    if (fl & kOrbWaiting) {
        if (!dead) {
            const be<f32>* pp = &pl->instance->local.m[12];
            const f32 dy = f32(pp[1]) - f32(h->pos.y), dx = f32(pp[0]) - f32(h->pos.x), dz = f32(pp[2]) - f32(h->pos.z);
            const f32 r = f32(h->tmpl->attract_radius) * 16.0f;
            if (!(std::fma(dz, dz, std::fma(dx, dx, dy * dy)) >= r * r)) {
                h->flags = (u32(h->flags) & ~kOrbWaiting) | kOrbAttracted;
                h->flight_time = h->tmpl->attract_time;
                h->flight_t = 0.0f;
                h->start = h->dest;
                h->pos = h->dest;
                engine::Actor* a = player_actor();
                const be<f32>* ap = &a->instance->local.m[12];
                h->dest = Vec4{ap[0], ap[1], ap[2], ap[3]};
                if (void* snd = engine::find_named(h->tmpl->pickup_sound))
                    engine::c26_obj_play(reinterpret_cast<engine::C26Obj*>(a->body.get()), addr_of(snd));
            }
        }
        f32 a = f32(h->life) - f32(h->age);
        if (!(a > 0.0f)) a = 0.0f;
        else if (!(a < 1.0f)) a = 1.0f;
        h->alpha = a;
        fl = h->flags;
    }
    if (dead) {
        fl = (fl & ~(kOrbWaiting | kOrbAttracted)) | kOrbDone;
        h->flags = fl;
    }
    if (fl & kOrbAttracted) {
        const be<f32>* pp = player_pos();
        h->dest = Vec4{f32(pp[0]) + 0.0f, f32(pp[1]) + 16.0f, f32(pp[2]) + 0.0f, f32(pp[3]) + 0.0f};
        if (!(f32(h->flight_time) - f32(h->flight_t) >= f32(g_0052b74c))) {
            if (!(u32(h->flags) & kOrbDone)) {
                be<f32> hp, mp, wp;
                hp = 0.0f, mp = 0.0f, wp = 0.0f;
                orb_add_points(h->tmpl.get(), &hp, &mp, &wp);
                game::player_gain(reinterpret_cast<game::PlayerCtl*>(ptr<void>(u32(g_player_obj))), hp, mp, wp);
            }
            h->flags = u32(h->flags) | kOrbDone;
        }
        fl = h->flags;
    }
    if (fl & kOrbDone) {
        h->alpha = 0.0f;
        h->flags = u32(h->flags) | kHandleDead;
    }
}

// @gow1 000af790
void orb_stop(OrbHandle* h) {
    for_each_particle_emitter(h->instance.get(), [](particle::Emitter* e) {
        engine::C13Part* sys = e->system.get();
        if (s32(*reinterpret_cast<be<s32>*>(reinterpret_cast<u8*>(sys) + 0x160)) > 0) engine::c13_part_release(sys);
    });
}

}
