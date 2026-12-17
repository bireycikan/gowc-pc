#include "gow1/render/video.h"
#include "gow1/foe/actor_util.h"
#include "gow1/game/game_object.h"
#include "sdk/cxxrt.h"
#include "gow1/core/behavior_types.h"
#include "gow1//game/actor.h"
#include "gow1/game/script_entities.h"
#include "gow1/engine/collision.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/core/trig.h"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "gow1/engine/model.h"
#include "gow1/engine/name_hash.h"
#include "gow1/core/trig.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "gow1/game/fog.h"
#include "engine/game/obj_handles.h"

namespace gowc::engine { void actor_root_destruct(void* a); }
namespace gowc::engine { void actor_root_destroy(void* a); }
namespace gowc::engine { be<f32>* vec4_set_up(be<f32>* v); }
namespace gowc::game { void scr_far_clip_first_run(gowc::engine::C4Obj* o); }   // 0x353f64
extern "C" {
extern gowc::be<gowc::u32> g_player_obj;
extern gowc::be<gowc::f32> g_00539c00;
extern gowc::be<gowc::u32> g_00539c54, g_00539c58, g_00539c60;
extern gowc::be<gowc::f32> g_0052b750;
extern gowc::bep<void> g_0053a6b4;
extern gowc::u8 g_0052bbc0[0x2c];                 // +0x28
}

namespace gowc::game {
extern be<u32> g_wad_info_prefilling;   // 0x561e54
}

namespace gowc::game {
struct CreatureAura;
void trail_pair_reset(void* pair);   // 0xbd5dc
void script_player_jumped();        // 0x1c434
void player_note_placed(u32 player_actor);   // 0x7b75c
void aura_show(CreatureAura* a, s32 i);   // 0xbde48
u8* level_perm_or_innermost();   // 0x36de8
}

namespace gowc::engine {

struct C13Part;
struct C26Obj;
void c26_obj_kill_all(C26Obj* o);                 // 0x1af178
void c13_part_mask(C13Part* o, u32 bits);         // 0x186f4c
void c13_part_set_alpha(C13Part* o, f32 alpha);   // 0x186ed8

struct FrameTreeNode {
    u8 _00[0x4c];
    bep<void> frame;                 // 0x4c
    bep<FrameTreeNode> children[6];  // 0x50
};

// @gow1 001ceab0
FrameTreeNode* frame_tree_find(FrameTreeNode* n, const char* name) {
    if (frame_has(n->frame.get(), name)) return n;
    for (int i = 0; i < 6; ++i) {
        FrameTreeNode* c = n->children[i].get();
        if (!c) break;
        if (FrameTreeNode* r = frame_tree_find(c, name)) return r;
    }
    return nullptr;
}

// @gow1 001b0390 @gow1 001afee4
void c26_def_init(C26Def* d, f32 a, f32 b, u8 kind) {
    objdef_init(d, 0x1a, 0);
    d->b = b;
    d->a = a;
    d->kind = kind;
    d->_50 = 0;
    d->flags = 0x400;
    d->_46 = 0;
    for (auto& w : d->_10) w = 0;
    for (auto& w : d->_28) w = 0;
    d->_45 = 0;
}

// @gow1 001b00e8 @gow1 001b017c
void c26_def_init_empty(C26Def* d) {
    objdef_init(d, 0x1a, 0);
    d->flags = 0x400;
    d->_50 = 0;
    d->_46 = 0;
    d->b = 0.0f;
    for (auto& w : d->_10) w = 0;
    d->kind = 0;
    for (auto& w : d->_28) w = 0;
    d->_45 = 0;
    d->a = 0.0f;
}

// @gow1 001b050c
void c26_obj_mark_fixed(Obj* o) {
    u8* b = reinterpret_cast<u8*>(o);
    auto& flags = *reinterpret_cast<be<u16>*>(b + 0xc2);
    flags = u16(flags) | 0x40;
    auto* head = reinterpret_cast<ObjLink*>(b + 0x74);
    for (ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        u8* child = l ? reinterpret_cast<u8*>(l) - 0x10 : nullptr;
        auto& f = *reinterpret_cast<be<u16>*>(child + 0x1a);
        f = u16(f) | 0x800;
    }
}

// @gow1 0006310c
Node* actor_make_body(Instance* in, Node* src) {
    C26Def def;
    const u8* s = reinterpret_cast<const u8*>(src);
    if (src) {
        c26_def_init(&def, *reinterpret_cast<const be<f32>*>(s + 0xc4), *reinterpret_cast<const be<f32>*>(s + 0xc8),
                     s[0xc0]);
    } else {
        c26_def_init(&def, 8.0f, 30.0f, 1);
    }
    ObjClass* m = g_006cffd0[obj_class(def.id)];
    auto* n = static_cast<Node*>(m->vt->create(m, &def));
    c26_obj_set_flags(n, 0x400);
    if (src) {
        n->joint = s16(src->joint);
        node_touch(n);
        n->local = src->local;
        node_touch(n);
    } else {
        n->joint = kJointOwner;
        node_touch(n);
    }
    instance_add_child(in, n);
    ObjClass* m2 = obj_class_of(n);
    m2->vt->activate(m2, n);
    return n;
}

// @gow1 0034f4d8 @gow1 0034f4f0 @gow1 0034f500 @gow1 0034f508 @gow1 0034f510 @gow1 0034f518
// @gow1 003556ac @gow2-twin 003a0d90 @gow2-twin 003a0dac @gow2-twin 003a0dfc @gow2-twin 003a0e04 @gow2-twin 003a0e0c @gow2-twin 003a0e14 @gow2-twin 003a0e1c @gow2-twin 003a0e24 @gow2-twin 003a0e2c @gow2-twin 003a0e34 @gow1 003556b4 @gow1 003556bc @gow1 003556c4 @gow1 003556d4 @gow1 003556dc
// @gow1 00355790 @gow1 00355798 @gow1 003557a0 @gow1 003557a8 @gow1 003557b8 @gow1 003557c0 @gow1 00355e78 @gow1 00355e80 @gow1 00355e88 @gow1 00355e90 @gow1 00355ea0 @gow1 00355ea8
u32 actor_slot_ret0(Actor*) { return 0; }

// @gow1 0034f4e0 @gow1 0034f4e4 @gow1 0034f4e8 @gow1 0034f4ec
void actor_slot_nop(Actor*) {}

// @gow1 0034f4f8 @gow2-twin 003a0df4
f32 actor_slot_one(Actor*) { return 1.0f; }

// @gow1 0034f550
void actor_set_facing(Actor* a, Vec4 v) {
    f32 x = v.x, y = v.y, z = v.z, w = v.w;
    if (x == 0.0f && y == 0.0f && z == 0.0f && w == 0.0f) {
        x = 0.0f;
        y = 0.0001f;
        z = 0.0f;
        w = 0.0f;
    }
    a->_0e8.x = x;
    a->_0e8.y = y;
    a->_0e8.z = z;
    a->_0e8.w = w;
}

// @gow1 003556e4 @gow2-twin 003a0dec @gow1 003557c8 @gow1 00355eb0 @gow2-twin 003a1098 @gow2-twin 003a1170 @gow2-twin 003a11d4
f32 push_object_slot_zero(PushObject*) { return 0.0f; }
// @gow1 003556ec @gow1 003557d0 @gow1 00355eb8 @gow2-twin 003a10a0 @gow2-twin 003a1178 @gow2-twin 003a11dc
f32 push_object_slot_two(PushObject*) { return 2.0f; }
// @gow1 003556f4 @gow1 003557d8 @gow1 00355ec0 @gow2-twin 003a10a8 @gow2-twin 003a1180 @gow2-twin 003a11e4
f32 push_object_slot_half(PushObject*) { return 0.5f; }
// @gow1 003556fc @gow1 003557e0 @gow1 00355ec8 @gow2-twin 003a1188 @gow2-twin 003a11ec
void push_object_slot_vec_nop(PushObject*, Vec4) {}
// @gow1 00355708
s32 push_object_slot_28(PushObject* o) {
    return s16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(o->tmpl.get()) + 0x16));
}

extern const ActorFn k_push_link_vt[];

// @gow1 00355748
void push_link_destruct(PushLink* l) { l->vt = k_push_link_vt; }

// @gow1 00355718
void push_link_delete(PushLink* l) {
    l->vt = k_push_link_vt;
    mem::free_checked(l);
}

void push_free(PushObject* p);   // 0x672bc
extern const ActorFn k_push_object_vt[];

namespace {
void push_object_teardown(PushObject* o) {
    o->vt = k_push_object_vt;
    if (Obj* b = o->body2.get()) {
        instance_remove_child(o->instance.get(), b);
        ObjClass* c = obj_class_of(b);
        if (u16(b->state) & kObjStateActive) c->vt->deactivate(c, b);
        c = obj_class_of(o->body2.get());
        c->vt->destroy(c, o->body2.get());
        o->body2 = nullptr;
    }
    if (GrabHandles* h = o->handles.get()) reinterpret_cast<void (*)(GrabHandles*)>(h->vt.get()[1])(h);
    o->link.vt = k_push_link_vt;
    o->vt = k_phys_actor_vt;
    actor_destruct_body(o);
}
}

u32 push_object_frame(PushObject* o);   // 0x6a984

// @gow1 00067f70 @gow1 000680b8
void push_object_destruct(PushObject* o) { push_object_teardown(o); }

// @gow1 00067e24
void push_object_delete(PushObject* o) {
    push_object_teardown(o);
    push_free(o);
}

GrabHandles* push_object_handles(PushObject* o);
void phys_actor_reset(PhysActor* a);
Vec4* phys_actor_up(Vec4* out, PhysActor* a);
void push_object_reset(PushObject* o, u32);

const ActorFn k_actor_root_vt[] = {   // @gow1 004d1af8 @gow2-twin 005117f0
    reinterpret_cast<void (*)()>(gowc::engine::actor_root_destruct), reinterpret_cast<void (*)()>(gowc::engine::actor_root_destroy), reinterpret_cast<void (*)()>(gowc::game::scr_far_clip_first_run), reinterpret_cast<ActorFn>(game::scr_fog_first_run),
    reinterpret_cast<ActorFn>(game::scr_layered_fog_first_run),
};
const ActorFn k_actor_vt[] = {   // @gow1 004d1a70
    reinterpret_cast<ActorFn>(actor_destruct), reinterpret_cast<ActorFn>(actor_delete), gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(actor_reset), reinterpret_cast<ActorFn>(::gowc::engine::vec4_set_up), reinterpret_cast<ActorFn>(actor_place), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_nop),
    reinterpret_cast<ActorFn>(foe::actor_hurt), reinterpret_cast<ActorFn>(actor_set_facing), gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called,
    gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_ret0), gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called,
    gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(actor_slot_one), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(foe::actor_aim_point), reinterpret_cast<ActorFn>(actor_slot_ret0),
};
const ActorFn k_phys_actor_vt[] = {   // @gow1 004d1498
    reinterpret_cast<ActorFn>(phys_actor_destruct), reinterpret_cast<ActorFn>(phys_actor_delete), gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(phys_actor_reset), reinterpret_cast<ActorFn>(phys_actor_up), reinterpret_cast<ActorFn>(phys_actor_place), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_nop),
    reinterpret_cast<ActorFn>(foe::actor_hurt), reinterpret_cast<ActorFn>(actor_set_facing), gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called,
    gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_ret0), gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called, gowc::sdk::pure_virtual_called,
    gowc::sdk::pure_virtual_called, reinterpret_cast<ActorFn>(actor_slot_one), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(foe::actor_aim_point), reinterpret_cast<ActorFn>(actor_slot_ret0),
};
const ActorFn k_push_object_vt[] = {   // @gow1 004d1be0
    reinterpret_cast<ActorFn>(push_object_destruct), reinterpret_cast<ActorFn>(push_object_delete), reinterpret_cast<ActorFn>(push_object_frame), reinterpret_cast<ActorFn>(push_object_reset), reinterpret_cast<ActorFn>(phys_actor_up), reinterpret_cast<ActorFn>(phys_actor_place), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_nop),
    reinterpret_cast<ActorFn>(foe::actor_hurt), reinterpret_cast<ActorFn>(actor_set_facing), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(push_object_handles), reinterpret_cast<ActorFn>(actor_slot_ret0),
    reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_nop), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(push_object_slot_vec_nop), reinterpret_cast<ActorFn>(push_object_slot_zero), reinterpret_cast<ActorFn>(push_object_slot_two),
    reinterpret_cast<ActorFn>(push_object_slot_half), reinterpret_cast<ActorFn>(actor_slot_one), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(actor_slot_ret0), reinterpret_cast<ActorFn>(push_object_slot_28), reinterpret_cast<ActorFn>(foe::actor_aim_point), reinterpret_cast<ActorFn>(actor_slot_ret0),
};
const ActorFn k_push_link_vt[] = {   // @gow1 004d1c68
    reinterpret_cast<ActorFn>(push_link_destruct), reinterpret_cast<ActorFn>(push_link_delete),
};

// @gow1 000633d8
void actor_bind_instance(Actor* a, Instance* in) {
    a->instance = in;
    ObjClass* c = g_006cffd0[1];
    auto* level = static_cast<u8*>(c->vt->slot_50(c, in));
    const char* name = reinterpret_cast<const char*>(in->def.get()) + 0xc;
    a->frame = frame_tree_find(*reinterpret_cast<bep<FrameTreeNode>*>(level + 0x88), name);
    if (void* link = in->children[child_slot(26)].get()) {
        a->body = obj_from_link(link);
    } else {
        a->body = actor_make_body(in, nullptr);
    }
    be<u32> handle;
    obj_handle_create(&handle, static_cast<HandleTable*>(g_0053a6b4.get()), in, a, 0);
}

static void vec4_zero(Vec4& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; v.w = 0.0f; }

// @gow1 000635e8 @gow1 00063500
void actor_construct(Actor* a, Obj* owner) {
    a->vt = k_actor_root_vt;
    a->instance = owner->owner;
    a->vt = k_actor_vt;
    owner->owner->flags = 2;
    a->state = 0;
    vec4_zero(a->_0e8);
    vec4_zero(a->vel);
    a->_158 = 1.0f;
    a->_17c = -1;
    a->_154 = 1.0f;
    a->_150 = 0.0f;
    a->link = nullptr;
    a->link2 = nullptr;
    a->_180 = 0;
    a->body = nullptr;
    a->body2 = nullptr;
    actor_bind_instance(a, a->instance);
    a->_188 = 0.0f;
    a->_1a8 = -1.0f;
    a->circle = nullptr;
    a->listener = nullptr;
    a->_15c = -1.0f;
    a->_168 = 0.0f;
    a->_184 = 0.0f;
}

void actor_show_circle(Actor* a, u32 on);
void actor_untie(Actor* a);

namespace {
void actor_teardown(Actor* a) {
    a->vt = k_actor_vt;
    actor_show_circle(a, 0);
    if (u32(a->state) & 0x4000) actor_untie(a);
    if (u32(a->state) & 0x8000) actor_untie(a->link2.get());
    foe::actor_release_handle(a);
    a->vt = k_actor_root_vt;
}
}

// @gow1 000615f4
void actor_destruct(Actor* a) { actor_teardown(a); }

// @gow1 000616ac
void actor_destruct_body(Actor* a) { actor_teardown(a); }

// @gow1 00061524
void actor_delete(Actor* a) {
    actor_teardown(a);
    mem::free(a);
}

// @gow1 0034f520
void phys_actor_destruct(PhysActor* a) {
    a->vt = k_phys_actor_vt;
    actor_destruct_body(a);
}

// @gow1 0034f5b4
void phys_actor_delete(PhysActor* a) {
    a->vt = k_phys_actor_vt;
    actor_destruct_body(a);
    mem::free(a);
}

// @gow1 00047138 @gow1 000477f4
void phys_actor_construct(PhysActor* a, Obj* owner) {
    actor_construct(a, owner);
    a->vt = k_phys_actor_vt;
    a->_240 = 0;
    a->_244 = 0;
    a->_224 = 0;
    a->_230 = 0;
    vec4_zero(a->_20c);
    a->_220 = 0;
    a->_22c = 0;
    vec4_zero(a->_1fc);
    a->_23c = -1;
    a->_238 = 0;
    a->_21c = u32(*reinterpret_cast<const be<u32>*>(g_0052bbc0 + 0x28));
    a->_234 = 0;
    a->_228 = 0;
    for (int i = 0; i < 16; ++i) a->xform.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    vec4_zero(a->_1ec);
}

// @gow1 00068bb8 @gow1 00068c78
void push_object_construct(PushObject* o, Obj* owner, vfs::TemplateInstance* t, s32 b) {
    phys_actor_construct(o, owner);
    o->vt = k_push_object_vt;
    o->link.vt = k_push_link_vt;
    o->link._04 = 0;
    o->always_on = (u32(game::g_script_entity_lists._f8) != 0 || u32(game::g_wad_info_prefilling) != 0) ? 1 : 0;
    o->handles = nullptr;
    push_object_init(o, t, b);
}

bep<mem::Pool> g_grab_handle_pool;   // @gow1 00560a44

// @gow1 000d8cbc
void grab_handle_pool_create() {
    if (g_grab_handle_pool) return;
    u8* level = game::level_perm_or_innermost();
    g_grab_handle_pool = mem::pool_create(*reinterpret_cast<bep<mem::Heap>*>(level + 0x74), 0x40, 4, 4, 0x10);
}

// @gow1 000d8c80
void grab_handle_pool_destroy() {
    mem::pool_destroy(g_grab_handle_pool.get());
    g_grab_handle_pool = nullptr;
}

// @gow1 000d8d5c
void* grab_handles_alloc(u32) {
    if (!g_grab_handle_pool) grab_handle_pool_create();
    return mem::pool_alloc(g_grab_handle_pool.get());
}

// @gow1 000d8d2c
void grab_handles_free(void* p) { mem::pool_free(g_grab_handle_pool.get(), p); }

extern const ActorFn k_grab_handles_vt[2];

// @gow1 00355784
void grab_handles_destruct(GrabHandles* h) { h->vt = k_grab_handles_vt; }

// @gow1 00355754
void grab_handles_delete(GrabHandles* h) {
    h->vt = k_grab_handles_vt;
    grab_handles_free(h);
}

const ActorFn k_grab_handles_vt[2] = {   // @gow1 004d1c78
    reinterpret_cast<ActorFn>(grab_handles_destruct), reinterpret_cast<ActorFn>(grab_handles_delete),
};

// @gow1 000d8b54
void grab_handles_find(GrabHandles* h, Model* model) {
    h->count = 0;
    for (s32 i = 0;; ++i) {
        char name[32];
        std::snprintf(name, sizeof name, "handle%1d", s32(u32(h->count)) + 1);
        const s32 joint = model_find_joint(model, name_hash(name, 0));
        if (joint == -1 && i > 0) break;
        const u32 n = h->count;
        h->count = n + 1;
        h->joints[n] = joint;
        if (i == 7) break;
    }
    if (u32(h->count) == 1 && s32(h->joints[0]) == -1) h->count = 0;
    h->_28 = 1.0f;
    h->_34 = 0.0f;
    h->_2c = 2.0f;
    h->_30 = 0.3f;
}

namespace {
Obj* first_child(Instance* in, u32 cls) {
    void* link = in->children[child_slot(cls)].get();
    return link ? obj_from_link(link) : nullptr;
}
}

// @gow1 0005fda4 @gow2-open 0006264c
void instance_set_alpha(Instance* in, f32 alpha) {
    for (void* link = in->children[child_slot(15)].get(); link; link = obj_from_link(link)->sibling.get())
        c13_part_set_alpha(reinterpret_cast<C13Part*>(obj_from_link(link)), alpha);
}

// @gow1 0005fe1c
void instance_wake_parts(Instance* in) {
    in->_f8 = -1;
    instance_activate_class(in, 0x27);
    instance_activate_class(in, 0x11);
    bool breakable = false;
    for (void* link = in->children[child_slot(23)].get(); link; link = obj_from_link(link)->sibling.get()) {
        const u8* def = reinterpret_cast<bep<u8>*>(static_cast<u8*>(link) - 0x18 + 0x20)->get();
        if (!def) continue;
        const s8 type = s8(def[8]);
        if (type == s8(behavior::find("Breakable"))) {
            breakable = true;
            break;
        }
    }
    if (!breakable) instance_activate_class(in, 3);
    for (void* link = in->children[child_slot(30)].get(); link; link = obj_from_link(link)->sibling.get()) {
        u8* o = static_cast<u8*>(link) - 0x1c;
        if (((u32(*reinterpret_cast<be<u32>*>(o + 8)) >> 16) & 0xfff) <= 10) *reinterpret_cast<be<f32>*>(o + 0xb4) = 1.0f;
    }
}

// @gow1 000607b8
void actor_set_alpha(Actor* a, f32 alpha) {
    instance_set_alpha(a->instance, alpha);
    struct Level {
        DList* head;
        DList* cur;
    } stack[16];
    auto* root = static_cast<DList*>(a->instance->scene_list.get());
    if (!root || root->next.get() == root) return;
    s32 depth = 0;
    stack[0] = {root, root->next.get()};
    while (depth >= 0) {
        auto* in = static_cast<Instance*>(stack[depth].cur->value.get());
        instance_set_alpha(in, alpha);
        auto* sub = static_cast<DList*>(in->scene_list.get());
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

// @gow1 00060970
void actor_bind_model(Actor* a) {
    Obj* part = first_child(a->instance, 15);
    a->model = part;
    auto* p = reinterpret_cast<u8*>(part);
    auto* w0 = reinterpret_cast<be<u64>*>(p + 0xc0);
    auto* w1 = reinterpret_cast<be<u64>*>(p + 0xc8);
    const u64 b1 = u64(*w1) & ~0x2000000000000000ull;
    *w0 = u64(*w0) | 0x2000000000000000ull;
    *w1 = b1;
    c13_part_mask(reinterpret_cast<C13Part*>(a->model.get()), 0x40);
    actor_set_alpha(a, 1.0f);
    a->_15c = -1.0f;
    a->c39 = first_child(a->instance, 39);
}

// @gow1 000667c8
void actor_set_state(Actor* a, u32 s) { a->state = (u32(a->state) & 0xfffff800u) | s; }

namespace {
template <class R, class... A>
R actor_vcall(Actor* a, u32 slot, A... args) {
    return reinterpret_cast<R (*)(Actor*, A...)>(a->vt.get()[slot])(a, args...);
}
}

// @gow1 0005faac
void actor_untie(Actor* a) {
    if (Actor* other = a->link) {
        other->_180 = 0;
        other->state = u32(other->state) & ~0x8000u;
        other->_17c = -1;
        other->link2 = nullptr;
        if (s32(u32(a->state)) < 0) {
            const u8* o = reinterpret_cast<const u8*>(other);
            u32 what = 0;
            switch (u32(a->_180) & 0xff) {
            case 1:
            case 2:
            case 4:
            case 8: what = *reinterpret_cast<const be<u32>*>(o + 0x26c); break;
            case 0x10: what = *reinterpret_cast<const be<u32>*>(o + 0x1bc); break;
            case 0x20:
            case 0x40: what = *reinterpret_cast<const be<u32>*>(o + 0x1b8); break;
            default: break;
            }
            game::script_event_post(0x419, what, 0, 0, a->instance);
            game::prompt_set(2, -1);
        }
    }
    a->state = u32(a->state) & ~0x4000u;
    a->_180 = 0;
    a->link = nullptr;
}

// @gow1 0006112c
void actor_show_circle(Actor* a, u32 on) {
    if (!on) {
        if (!a->circle) return;
        engine::instance_def_release(a->circle.get());
        a->circle = nullptr;
        actor_vcall<void>(a, 19, 0u);
        return;
    }
    if (a->circle) return;
    Vec4 at;
    void* listener = a->listener;
    reinterpret_cast<void (*)(Vec4*, void*)>((*static_cast<bep<void* const>*>(listener)).get()[6])(&at, listener);
    const f32 x = at.x, y = at.y, z = at.z, r = at.w;
    const f32 lift = actor_vcall<f32>(a, 23);
    Node* n = instance_from_name("goMiniGameCircle");
    a->circle = n;
    if (n) {
        const f32 zero = r * 0.0f;
        be<f32>* m = n->local.m;
        m[0] = r;    m[1] = zero; m[2] = zero; m[3] = 0.0f;
        m[4] = zero; m[5] = r;    m[6] = zero; m[7] = 0.0f;
        m[8] = zero; m[9] = zero; m[10] = r;   m[11] = 0.0f;
        m[12] = x * 16.0f;
        m[13] = (y + lift) * 16.0f;
        m[14] = z * 16.0f;
        m[15] = 1.0f;
        node_touch(n);
        instance_attach(a->instance, a->circle, -3);
    }
    a->_1a8 = f32(g_00539c00);
    actor_vcall<void>(a, 19, 1u);
}

// @gow1 00061764
void actor_reset(Actor* a) {
    if (s32(u32(a->state)) < 0) {
        if (a->body) engine::c26_obj_kill_all(reinterpret_cast<engine::C26Obj*>(a->body.get()));
        if (a->body2) engine::c26_obj_kill_all(reinterpret_cast<engine::C26Obj*>(a->body2.get()));
    }
    actor_show_circle(a, 0);
    Instance* in = a->instance;
    in->local = *reinterpret_cast<const Mat4*>(a->basis);
    node_touch(in);
    actor_set_xform(a, reinterpret_cast<const Mat4*>(a->basis));
    a->_108 = a->basis[3];
    a->_15c = -1.0f;
    vec4_zero(a->_0e8);
    vec4_zero(a->vel);
    vec4_zero(a->_0f8);
    actor_untie(a);
    if (Actor* l = a->link2) actor_untie(l);
    actor_set_164(a, a->_168);
    a->_170 = 0.0f;
    a->state = u32(a->state) & ~0x0c000000u;
}

// @gow1 0004742c
Vec4* turn_flat(f32 t, Vec4* out, Vec4 from, Vec4 to, f32* turned) {
    const f32 pi = std::bit_cast<f32>(0x40490fd8u), two_pi = std::bit_cast<f32>(0x40c90fd8u);
    const f32 a_to = math::atan2_xy(to.z, to.x);
    const f32 a_from = math::atan2_xy(from.z, from.x);
    f32 d = a_to - a_from;
    if (d > pi)
        d = (a_to - two_pi) - a_from;
    else if (!(d >= -pi))
        d = (a_to + two_pi) - a_from;
    f32 r = std::fmaf(d, t, a_from);
    if (r > pi)
        r -= two_pi;
    else if (!(r >= -pi))
        r += two_pi;
    const f32 c = math::sin_cos(r, 1);
    const f32 s = math::sin_cos(r, 0);
    if (turned) *turned = d;
    out->x = c;
    out->z = s;
    out->w = 0.0f;
    out->y = 0.0f;
    return out;
}

// @gow1 0005f900
u32 actor_targetable(void* a) {
    if (!vcall<u8*>(a, 12)) return 0;
    return u32(*reinterpret_cast<be<u32>*>(vcall<u8*>(a, 12) + 0x1ac)) & 0x200;
}

// @gow1 00047908
Vec4* phys_actor_up(Vec4* out, PhysActor* a) {
    const u32 st = a->state;
    if (st & 3) {
        *out = a->_1fc;
    } else if (!(st & 0x30)) {
        *out = Vec4{0.0f, 1.0f, 0.0f, 0.0f};
    } else {
        *out = a->_20c;
    }
    return out;
}

// @gow1 000472fc
void phys_actor_reset(PhysActor* a) {
    actor_reset(a);
    a->_224 = 0;
    a->_230 = 0;
    vec4_zero(a->_20c);
    a->_220 = 0;
    a->_22c = 0;
    vec4_zero(a->_1fc);
    a->_238 = 0;
    a->_23c = 0;
    a->_21c = u32(*reinterpret_cast<const be<u32>*>(g_0052bbc0 + 0x28));
    a->_234 = 0;
    a->_228 = 0;
}

// @gow1 00060f10
void actor_place(Actor* a, const Mat4* m) {
    actor_set_xform(a, m);
    actor_untie(a);
    if (Actor* l = a->link2) actor_untie(l);
    const f32 lift = a->point.y;
    a->_108.x = lift * f32(a->xf.m[4]) + f32(m->m[12]);
    a->_108.y = lift * f32(a->xf.m[5]) + f32(m->m[13]);
    a->_108.z = lift * f32(a->xf.m[6]) + f32(m->m[14]);
    a->_108.w = lift * f32(a->xf.m[7]) + f32(m->m[15]);
    Instance* in = a->instance;
    in->local = *m;
    node_touch(in);
    if (vcall<u32>(a, 13) != 0) game::trail_pair_reset(vcall<void*>(a, 13));
    if (s32(u32(a->state)) < 0) {
        game::script_player_jumped();
        game::player_note_placed(*ptr<be<u32>>(u32(g_player_obj) + 8));
    }
}

// @gow1 00047394
void phys_actor_place(PhysActor* a, const Mat4* m) {
    actor_place(a, m);
    a->_224 = 0;
    a->_230 = 0;
    vec4_zero(a->_20c);
    a->_220 = 0;
    a->_22c = 0;
    vec4_zero(a->_1fc);
    a->_238 = 0;
    a->_23c = 0;
    a->_21c = u32(*reinterpret_cast<const be<u32>*>(g_0052bbc0 + 0x28));
    a->_234 = 0;
    a->_228 = 0;
}

// @gow1 00066788
void phys_actor_stop(PhysActor* a) {
    vec4_zero(a->_1fc);
    a->_220 = 0;
    a->_22c = 0;
    a->state = (u32(a->state) & 0xfffff800u) | 8;
    a->_23c = 0;
    a->_238 = 0;
}

// @gow1 000668d8 @gow2-twin 00079000
void push_object_stop(PushObject*) {}

// @gow1 00067458
void push_object_set_progress(PushObject* o, f32 t) {
    auto flags = [o]() -> be<u32>& { return *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(o->instance.get()) + 0xec); };
    switch (u16(o->kind)) {
    case 0:
    case 8:
        flags() = u32(flags()) | 0x80000c00u;
        break;
    case 1:
    case 2:
    case 4:
        flags() = u32(flags()) & ~0x1000u;
        o->_282 = u8(o->_282 | 8);
        break;
    case 3: {
        o->_282 = u8(o->_282 | 8);
        const f32 now = anim_player_time(o->anim.get());
        const f32 len = o->clip_length;
        f32 to = len * t;
        if (to <= 0.0f) to = 0.0f;
        if (!(to < len)) to = len;
        o->_260 = to;
        if (to <= now) o->_282 = u8(o->_282 & ~4);
        else o->_282 = u8(o->_282 | 4);
        break;
    }
    case 5:
    case 6:
        o->_250 = -4.0f;
        break;
    case 7:
        flags() = u32(flags()) | 0x80100000u;
        break;
    default:
        break;
    }
}

// @gow1 000675f8
void push_object_load_template(PushObject* o) {
    const u8* t = reinterpret_cast<const u8*>(o->tmpl.get());
    const f32 w = f32(*reinterpret_cast<const be<f32>*>(t + 0x18)) * 16.0f;
    const f32 h = f32(*reinterpret_cast<const be<f32>*>(t + 0x1c)) * 16.0f;
    const f32 w2 = w + w;
    o->size.x = w2;
    o->size.y = h;
    o->size.z = w2;
    o->size.w = 0.0f;
    o->point.x = 0.0f;
    o->point.w = 0.0f;
    o->point.y = 6.4f;
    o->point.z = 0.0f;
    o->_138 = f32(o->size.y) - 6.4f;
    t = reinterpret_cast<const u8*>(o->tmpl.get());
    GrabHandles* gh = o->handles;
    o->link._04 = *reinterpret_cast<const be<u32>*>(t + 0x50);
    o->kind = *reinterpret_cast<const be<u16>*>(t + 0x14);
    const f32 a = *reinterpret_cast<const be<f32>*>(t + 0x40);
    const f32 b = *reinterpret_cast<const be<f32>*>(t + 0x44);
    const f32 c = math::sin_cos(f32(*reinterpret_cast<const be<f32>*>(t + 0x48)) / 180.0f * 3.141592f, 1);
    gh->_34 = *reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(o->tmpl.get()) + 0x4c);
    gh->_28 = a;
    gh->_2c = b;
    gh->_30 = c;
}

// @gow1 000676e8
void push_object_reset(PushObject* o, u32) {
    phys_actor_reset(o);
    push_object_load_template(o);
    phys_actor_stop(o);
    const f32 step = g_0052b750;
    const Vec4 zero{};
    const f32 k = actor_vcall<f32>(o, 25);
    Vec4 p;
    actor_point(&p, o, zero, step * (std::fma(k, 0.25f, 0.75f) * f32(o->_158)));
}

namespace {
f32 length3(f32 x, f32 y, f32 z) { return std::sqrt(std::fma(z, z, std::fma(x, x, y * y))); }
void normalize3(be<f32>* v) {
    const f32 x = v[0], y = v[1], z = v[2];
    const f32 len = length3(x, y, z);
    if (len == 0.0f) return;
    const f32 inv = 1.0f / len;
    v[0] = x * inv;
    v[1] = y * inv;
    v[2] = z * inv;
}
void obj_ensure_active(Obj* o) {
    if (u16(o->state) & kObjStateActive) return;
    ObjClass* m = obj_class_of(o);
    m->vt->activate(m, o);
}
}

// @gow1 0006837c
void push_object_init(PushObject* o, vfs::TemplateInstance* t, s32 arg) {
    Instance* in = o->instance;
    in->_f8 = -1;
    actor_bind_model(o);
    o->tmpl = t;
    Model* model = in->model;
    o->anim = model->anim;
    const u16 kind = *reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(t) + 0x14);
    Mat4 m = in->local;
    o->kind = kind;
    auto& iflags = *reinterpret_cast<be<u32>*>(&in->children[13]);
    switch (kind) {
    case 0:
    case 8: iflags = u32(iflags) | 0x80000c00u; break;
    case 1:
    case 2:
    case 3:
    case 4: iflags = u32(iflags) | 0x80001000u; break;
    case 5: iflags = u32(iflags) | 0x80010000u; break;
    case 6: iflags = u32(iflags) | 0x80020000u; break;
    case 7: iflags = u32(iflags) | 0x80100000u; break;
    default: break;
    }
    if (Obj* c = o->c39) *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(c) + 0x130) = 4.0f;

    const f32 up_len = length3(m.m[4], m.m[5], m.m[6]);
    if (!(std::fabs(up_len - 1.0f) <= 0.001f)) {
        normalize3(&m.m[0]);
        normalize3(&m.m[4]);
        normalize3(&m.m[8]);
        o->_154 = up_len;
    }
    for (int r = 0; r < 4; ++r) {
        o->basis[r].x = m.m[r * 4 + 0];
        o->basis[r].y = m.m[r * 4 + 1];
        o->basis[r].z = m.m[r * 4 + 2];
        o->basis[r].w = m.m[r * 4 + 3];
    }

    if (!o->handles) {
        auto* h = static_cast<GrabHandles*>(grab_handles_alloc(0x38));
        h->vt = k_grab_handles_vt;
        o->handles = h;
    }
    grab_handles_find(o->handles, model);
    reinterpret_cast<void (*)(Actor*, u32)>(o->vt.get()[3])(o, 0);

    if (Obj* anim = o->anim) {
        if (u16(o->kind) != 0) anim_play_clip(anim, 0, nullptr, 0, 1, 0);
        o->clip_length = anim_player_length(o->anim);
    } else {
        o->clip_length = 1.0f;
    }
    o->_258 = 0;
    o->arg = arg;
    o->_270 = 0;
    o->_280 = 0x500;
    o->_264 = 0;
    if (!o->body2) o->body2 = actor_make_body(in, static_cast<Node*>(o->body.get()));
    c26_obj_set_follow(o->body, 3);
    c26_obj_set_follow(o->body2, 3);

    auto anim_time = [&]() -> be<f32>& { return *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(o->anim.get()) + 0x3c); };
    switch (u16(o->kind)) {
    case 1:
    case 2:
        actor_set_state(o, 1);
        o->_250 = 0.0f;
        obj_ensure_active(o->anim);
        anim_player_clear_eval_flags(o->anim, 7);
        anim_player_set_eval_flags(o->anim, 2);
        anim_player_seek(o->anim, 0.0f);
        anim_time() = 0.0f;
        break;
    case 3:
    case 4:
        actor_set_state(o, 1);
        o->_250 = 0.0f;
        obj_ensure_active(o->anim);
        o->_260 = 0.0f;
        anim_player_seek(o->anim, 0.0f);
        anim_time() = 0.0f;
        break;
    case 5: {
        actor_set_state(o, 1);
        o->_250 = 0.0f;
        obj_ensure_active(o->anim);
        anim_player_clear_eval_flags(o->anim, 7);
        anim_player_set_eval_flags(o->anim, 2);
        auto* h = reinterpret_cast<GrabHandles* (*)(Actor*)>(o->vt.get()[14])(o);
        h->_34 = 0.5f;
        h->_28 = 1.0f;
        h->_2c = 2.0f;
        h->_30 = 0.3f;
        break;
    }
    case 6:
        actor_set_state(o, 1);
        o->_250 = 0.0f;
        obj_ensure_active(o->anim);
        anim_player_clear_eval_flags(o->anim, 7);
        anim_player_set_eval_flags(o->anim, 2);
        break;
    default: break;
    }
    o->_244 = 0x4000000;
    o->_282 = 1;
}

// @gow1 003556cc
GrabHandles* push_object_handles(PushObject* o) { return o->handles; }

namespace {
void wake_child_tree(u8* list) {
    for (u32 n = *reinterpret_cast<be<u32>*>(list); n != addr_of(list); n = *ptr<be<u32>>(n)) {
        auto* child = ptr<Instance>(u32(*ptr<be<u32>>(n + 8)));
        instance_wake_parts(child);
        u8* sub = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(child) + 0xb4)));
        if (sub && u32(*reinterpret_cast<be<u32>*>(sub)) != addr_of(sub)) wake_child_tree(sub);
    }
}
}

// @gow1 00061be0
void actor_wake(PhysActor* a) {
    auto* in = a->instance.get();
    instance_wake_parts(in);
    u8* list = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0xb4)));
    if (list && u32(*reinterpret_cast<be<u32>*>(list)) != addr_of(list)) wake_child_tree(list);
    if (vcall<void*>(a, 13)) {
        game::aura_show(static_cast<game::CreatureAura*>(vcall<void*>(a, 13)), 0);
        game::aura_show(static_cast<game::CreatureAura*>(vcall<void*>(a, 13)), 1);
    }
}

// @gow1 00046c2c
void actor_hit_material(Actor* a, CollHit* hit) {
    const u32 mat = hit->material;
    if (mat == 0) return;
    const u32 off = s32(u32(a->state)) < 0 ? u32(g_00539c54) : u32(g_00539c58);
    const s32 damage = *ptr<be<s32>>(mat + off);
    if (damage == 0) return;
    const s32 fx = *ptr<be<s32>>(mat + u32(g_00539c60));
    actor_vcall<void>(a, 21, hit, hit->normal, fx, 0u, f32(damage));
}

}
