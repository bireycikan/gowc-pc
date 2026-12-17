#include <cstdlib>
#include <utility>
#include <vector>

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"

extern "C" {
extern gowc::be<gowc::s32> g_007eea60;
}

namespace gowc::engine {
void camera_attach2(Obj* o);   // 0x2642d4

void instance_detach2(Instance* in, Instance* child, u32 keep);   // 0x24d574

void model_alloc_world_joints2(Model* m);   // 0x257a44
void c26_obj_bind_channel2(Obj* obj);         // 0x2a3c0c
void model_obj_reset2(Obj* obj);
void anim_player_seek2(Obj* anim, f32 t);   // 0x20f1d0
u32 anim_play_clip2(f32 blend, Obj* anim, u32 clip, be<u32>* out, u32 max, s32 a, s32 b);

namespace {
inline void* next_link(void* link) { return *static_cast<bep<void>*>(link); }
}

// @gow2 0041a770
void node_reparent2(Instance* parent, Node* child) {
    auto* hdr = reinterpret_cast<ObjHdr*>(child);
    auto* cb = reinterpret_cast<u8*>(child);
    ObjClass* c = obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(cb + 2)));
    auto* lvl = static_cast<u8*>(c->vt->slot_50(c, hdr));
    const u32 under = parent ? addr_of(parent) : u32(*reinterpret_cast<be<u32>*>(lvl + 0x28));
    auto wd = [](u8* b, u32 off) -> be<u32>& { return *reinterpret_cast<be<u32>*>(b + off); };
    mem::Pool* pool = mem::g_heaps.pool_12.get();
    auto push = [&]() {
        const s8 top = s8(lvl[0x6c] + 1);
        lvl[0x6c] = u8(top);
        wd(lvl, 0x2c + 4 * u32(s32(top))) = under;
    };
    if (u16(*reinterpret_cast<be<u16>*>(cb + 4)) & 4) {
        u8* list = ptr<u8>(u32(wd(ptr<u8>(u32(wd(cb, 0xb0))), 0xb4)));
        u8* n = nullptr;
        for (u32 a = wd(list, 0); a != addr_of(list); a = wd(ptr<u8>(a), 0)) {
            if (u32(wd(ptr<u8>(a), 8)) == addr_of(child)) {
                n = ptr<u8>(a);
                break;
            }
        }
        const u32 prev = wd(n, 4);
        wd(ptr<u8>(prev), 0) = wd(n, 0);
        const u32 next = wd(n, 0);
        wd(n, 0) = 0u;
        wd(ptr<u8>(next), 4) = prev;
        wd(n, 4) = 0u;
        mem::pool_free(pool, n);
        wd(cb, 0xb0) = 0u;
        push();
    } else {
        push();
        auto* lc = reinterpret_cast<ObjClass*>(lvl);
        lc->vt->can_activate(lc, hdr);
        *reinterpret_cast<be<u16>*>(cb + 4) = u16(u16(*reinterpret_cast<be<u16>*>(cb + 4)) | 4);
        wd(lvl, 0x70) = u32(wd(lvl, 0x70)) + 1;
    }
    u8* top = ptr<u8>(u32(wd(lvl, 0x2c + 4 * u32(s32(s8(lvl[0x6c]))))));
    u8* list = ptr<u8>(u32(wd(top, 0xb4)));
    auto* n = static_cast<u8*>(mem::pool_alloc(pool));
    wd(n, 8) = addr_of(child);
    wd(n, 4) = 0u;
    const u32 tail = wd(list, 4);
    wd(n, 0) = addr_of(list);
    wd(list, 4) = addr_of(n);
    wd(n, 4) = tail;
    wd(ptr<u8>(tail), 0) = addr_of(n);
    wd(cb, 0xb0) = wd(lvl, 0x2c + 4 * u32(s32(s8(lvl[0x6c]))));
    lvl[0x6c] = u8(lvl[0x6c] - 1);
}

void instance_scene_list_make(Instance* in);

// @gow2 0024caa0
void instance_attach2(Instance* in, Instance* child, s32 joint) {
    child->joint = s16(joint);
    node_touch(child);
    instance_add_child(in, child);
    if (!in->scene_list) instance_scene_list_make(in);
    node_reparent2(in, child);
}

// @gow2 0024c9b8
void instance_scene_list_make(Instance* in) {
    ObjClass* set = class_by_type(1);
    auto* r = static_cast<u8*>(set->vt->slot_50(set, in));
    u8* level = ptr<u8>(u32(*reinterpret_cast<be<u32>*>(r + 0x88)));
    {
        ObjHdr* h = reinterpret_cast<ObjHdr*>(level + 4);
        ObjClass* c = obj_class_of(h);
        c->vt->slot_40(c, h);
    }
    auto* l = static_cast<DList*>(mem::alloc(8));
    l->prev = l;
    l->next = l;
    in->scene_list = l;
    ObjClass* w = world_class();
    w->vt->slot_44(w);
}

// @gow2 0024d7e0
void instance_deactivate_children2(Instance* in) {
    const u32 inst_slot = child_slot(kClassInstance);
    for (u32 slot = 0; slot < 13; slot++) {
        for (void* link = in->children[slot]; link;) {
            Obj* o = obj_from_link(link);
            link = next_link(link);
            if (slot == inst_slot) {
                instance_detach2(in, static_cast<Instance*>(o), 0);
            } else if (u16(o->state) & kObjStateActive) {
                ObjClass* c = obj_class_of(o);
                c->vt->deactivate(c, o);
            }
        }
    }
}

// @gow2 0024e164
void instance_prefill2(SkipMap* cache, const ObjDef* def, s32 count) {
    be<u32> key;
    key = addr_of(def);
    auto* e = static_cast<CacheEntry*>(skipmap_find(cache, &key));
    if (!e) {
        e = static_cast<CacheEntry*>(mem::alloc(sizeof(CacheEntry)));
        e->max = 0;
        e->created = 0;
        e->free_count = 0;
        e->list.prev = &e->list;
        e->list.next = &e->list;
        be<u32> key2;
        key2 = addr_of(def);
        skipmap_insert(cache, &key2, e);
    }
    e->max = s32(e->max) + count;
    for (s32 i = 0; i < count; ++i) {
        ObjClass* c = class_by_type(obj_class(def->id));
        auto* in = static_cast<Instance*>(static_cast<ObjHdr*>(c->vt->create(c, def)));
        instance_scene_list_make(in);
        auto& mark = *reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(in) + 0xf0);
        mark = u16(u16(mark) | 2);
        instance_deactivate_children2(in);
        auto* n = static_cast<DList*>(mem::pool_alloc(mem::g_heaps.pool_12));
        n->value = in;
        n->next = nullptr;
        DList* first = e->list.next;
        n->prev = &e->list;
        e->list.next = n;
        n->next = first;
        first->prev = n;
        e->created = s32(e->created) + 1;
        e->free_count = s32(e->free_count) + 1;
    }
}

// @gow2 0024eb04
void instance_prefill_hash2(u32 hash, s32 count) {
    auto* def = static_cast<const ObjDef*>(find_hashed(hash));
    if (!def) return;
    ObjClass* w = world_class();
    u8* wl = ptr<u8>(w->vt->slot_48(w));
    instance_prefill2(reinterpret_cast<SkipMap*>(wl + 0x1c4), def, count);
}

void instance_reset2(Instance* in, s32 quiet);   // 0x24d17c
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4

// @gow2 0024dda4
Instance* instance_cache_get2(SkipMap* cache, const ObjDef* def, u32 relink) {
    be<u32> key;
    key = addr_of(def);
    auto* e = static_cast<CacheEntry*>(skipmap_find(cache, &key));
    if (!e) {
        e = static_cast<CacheEntry*>(mem::alloc(sizeof(CacheEntry)));
        e->max = 0;
        e->created = 0;
        e->free_count = 0;
        e->list.prev = &e->list;
        e->list.next = &e->list;
        e->max = s32(g_007eea60);
        be<u32> key2;
        key2 = addr_of(def);
        skipmap_insert(cache, &key2, e);
    }
    if (s32(e->free_count) < 1) {
        if (s32(e->created) >= s32(e->max)) return nullptr;
        ObjClass* c = class_by_type(obj_class(def->id));
        ObjHdr* o = c->vt->create(c, def);
        ObjClass* oc = obj_class_of(o);
        oc->vt->activate(oc, o);
        e->created = s32(e->created) + 1;
        return static_cast<Instance*>(o);
    }
    DList* n = e->list.next;
    auto* in = static_cast<Instance*>(n->value.get());
    e->free_count = s32(e->free_count) - 1;
    DList* prev = n->prev;
    prev->next = n->next;
    n->next->prev = prev;
    n->next = nullptr;
    n->prev = nullptr;
    mem::pool_free(mem::g_heaps.pool_12, n);
    auto* raw = reinterpret_cast<u8*>(in);
    if (relink) {
        ObjClass* c = class_by_type(1);
        *reinterpret_cast<be<u16>*>(raw + 6) = u16(*reinterpret_cast<be<u32>*>(ptr<u8>(c->vt->slot_48(c)) + 0x20));
    }
    for (u32 slot = 0; slot < 13; ++slot) {
        for (u32 link = *reinterpret_cast<be<u32>*>(raw + 0xb8 + slot * 4); link;
             link = *ptr<be<u32>>(link)) {
            auto* o = ptr<Obj>(link - 0x14);
            if (obj_class(o->id) == 3) anim_player_reset(o, 0, 0);
            if (obj_class(o->id) == 0xf) {
                u8* set = *reinterpret_cast<bep<u8>*>(reinterpret_cast<u8*>(o) + 0xd0);
                const s32 cnt = *reinterpret_cast<be<s32>*>(set + 4);
                for (s32 i = 0; i < cnt; i++) {
                    u8* item = reinterpret_cast<bep<u8>*>(reinterpret_cast<bep<u8>*>(set + 8)->get())[i];
                    void* x = *reinterpret_cast<bep<void>*>(item + 0x4c);
                    if (x && !(anim_player_flags(static_cast<Obj*>(x)) & 1)) {
                        *reinterpret_cast<be<u32>*>(item + 0x30) = u32(*reinterpret_cast<be<u32>*>(item + 0x34));
                        anim_player_restart(static_cast<Obj*>(x));
                    }
                }
            }
            if (relink) {
                ObjClass* c = obj_class_of(o);
                o->slot = u16(*reinterpret_cast<be<u32>*>(ptr<u8>(c->vt->slot_48(c)) + 0x20));
            }
        }
    }
    instance_reset2(in, 0);
    ObjClass* c = obj_class_of(in);
    c->vt->activate(c, in);
    return in;
}

// @gow2 0024ec34
Instance* instance_from_def2(const ObjDef* def) {
    ObjClass* world = world_class();
    for (u8* wl = ptr<u8>(world->vt->slot_48(world)); wl; wl = ptr<u8>(*reinterpret_cast<be<u32>*>(wl + 0x50))) {
        auto* cache = reinterpret_cast<SkipMap*>(wl + 0x1c4);
        be<u32> key;
        key = addr_of(def);
        auto* e = static_cast<CacheEntry*>(skipmap_find(cache, &key));
        if (!e) continue;
        if (s32(e->free_count) < 1 && s32(e->created) >= s32(e->max)) return nullptr;
        const u32 current = world->vt->slot_48(world);
        return instance_cache_get2(cache, def, addr_of(wl) == current ? 1 : 0);
    }
    auto* wl = ptr<u8>(world->vt->slot_48(world));
    return instance_cache_get2(reinterpret_cast<SkipMap*>(wl + 0x1c4), def, 1);
}

// @gow2 0024ee58
Instance* instance_from_name2(const char* name) {
    auto* def = static_cast<const ObjDef*>(find_named(name));
    if (!def) return nullptr;
    ObjClass* world = world_class();
    world->vt->slot_48(world);
    return instance_from_def2(def);
}

// @gow2 0024edd8
Instance* instance_from_hash2(u32 hash) {
    auto* def = static_cast<const ObjDef*>(find_hashed(hash));
    if (!def) return nullptr;
    ObjClass* world = world_class();
    world->vt->slot_48(world);
    return instance_from_def2(def);
}

// @gow2 0024cb80
void instance_deactivate_class2(Instance* in, u32 cls) {
    for (u32 link = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0xb8 + child_slot(cls) * 4); link;) {
        auto* o = ptr<ObjHdr>(link - 0x14);
        link = *ptr<be<u32>>(link);
        if (!(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 4)) & kObjStateActive)) continue;
        ObjClass* c = obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 2)));
        c->vt->deactivate(c, o);
    }
}

// @gow2 0024cc44
void instance_deactivate_anims2(Instance* in) { instance_deactivate_class2(in, 3); }

// @gow2 0024cd00
void instance_activate_class2(Instance* in, u32 cls) {
    for (u32 link = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0xb8 + child_slot(cls) * 4); link;) {
        auto* o = ptr<ObjHdr>(link - 0x14);
        link = *ptr<be<u32>>(link);
        if (u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 4)) & kObjStateActive) continue;
        ObjClass* c = obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 2)));
        c->vt->activate(c, o);
    }
}

// @gow2 0024cb80
void instance_deactivate_class(Instance* in, u32 cls) {
    for (u32 link = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0xb8 + child_slot(cls) * 4); link;) {
        auto* o = ptr<ObjHdr>(link - 0x14);
        link = *ptr<be<u32>>(link);
        if (!(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 4)) & kObjStateActive)) continue;
        ObjClass* c = obj_class_by_index(u16(*reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(o) + 2)));
        c->vt->deactivate(c, o);
    }
}

// @gow2 0024c484
void instance_set_time_group2(Instance* in, s16 group) {
    auto* raw = reinterpret_cast<u8*>(in);
    *reinterpret_cast<be<u16>*>(raw + 0xf2) = u16(group);
    if (const u32 link = *reinterpret_cast<be<u32>*>(raw + 0xb8 + child_slot(15) * 4)) {
        u8* o = ptr<u8>(link - 0x14);
        u8* set = *reinterpret_cast<bep<u8>*>(o + 0xd0);
        const s32 cnt = *reinterpret_cast<be<s32>*>(set + 4);
        for (s32 i = 0; i < cnt; i++) {
            u8* item = reinterpret_cast<bep<u8>*>(reinterpret_cast<bep<u8>*>(set + 8)->get())[i];
            if (u8* player = *reinterpret_cast<bep<u8>*>(item + 0x4c))
                *reinterpret_cast<be<u16>*>(player + 0x2a) = u16(group);
        }
    }
    for (u32 link = *reinterpret_cast<be<u32>*>(raw + 0xb8 + child_slot(17) * 4); link; link = *ptr<be<u32>>(link)) {
        u8* o = ptr<u8>(link - 0x14);
        if (((u32(*reinterpret_cast<be<u32>*>(o)) >> 16) & 0xfff) != 1) continue;
        u8* sys = *reinterpret_cast<bep<u8>*>(o + 0x20);
        *reinterpret_cast<be<u16>*>(sys + 0x18a) = u16(group);
    }
}

void model_construct2(Model* m, Instance* owner, const ModelDef* def);   // 0x257bec
void model_bind_anim2(Model* m, Obj* anim);                              // 0x257504

// @gow2 0024c6e8 @gow2 0024c580
std::vector<std::pair<u32, u32>>& instance_log2();   // PC: test aid
void instance_construct2(Instance* in, const ObjDef* def, ObjClass* mgr) {
    world_node_init_identity(in, def);
    in->scene_list = nullptr;
    in->_b0 = 0;
    for (int i = 0; i < 13; i++) in->children[i] = nullptr;
    auto& flags = *reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(in) + 0xf0);
    flags = 0;
    in->model = nullptr;
    mem::Pool* pool = *reinterpret_cast<bep<mem::Pool>*>(reinterpret_cast<u8*>(mgr) + 0x90);
    const ModelDef* mdef = reinterpret_cast<const ModelDef*>(def);
    if (obj_type(def->id) != 1) {
        flags = u16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(def) + 0x22));
        mdef = reinterpret_cast<const ModelDef*>(
            (*reinterpret_cast<const bep<const u8>*>(reinterpret_cast<const u8*>(def) + 0x6c)).get());
    }
    if (mdef && (u32(mdef->flags) & 2)) {
        auto* m = static_cast<Model*>(mem::pool_alloc(pool));
        model_construct2(m, in, mdef);
        in->model = m;
    }
    flags = u16(u16(flags) | 0x10);
    in->callback_arg = 0;
    in->children[13] = nullptr;
    in->_f4 = nullptr;
    in->callback = nullptr;
    // PC: GOWC_WARP's "find": every instance made, with its definition, so the find can match the definition's name
    if (std::getenv("GOWC_WARP")) {
        auto& log = instance_log2();
        if (log.size() < 65536) log.push_back({addr_of(in), u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(in) + 0x1c))});
    }
}

std::vector<std::pair<u32, u32>>& instance_log2() {
    static std::vector<std::pair<u32, u32>> log;
    return log;
}

// @gow2 00252654
ObjHdr* instance_obj_alloc2(ObjClass* c, const ObjDef* def) {
    auto* in = static_cast<Instance*>(mem::pool_alloc(*reinterpret_cast<bep<mem::Pool>*>(reinterpret_cast<u8*>(c) + 0x8c)));
    instance_construct2(in, def, c);
    return in;
}

// @gow2 0024d0a0
void instance_local_from_def2(Instance* in) {
    const auto* d = reinterpret_cast<const be<f32>*>(reinterpret_cast<const u8*>(in->def.get()) + 0x24);
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) in->local.m[r * 4 + c] = f32(d[r * 3 + c]);
        in->local.m[r * 4 + 3] = r == 3 ? 1.0f : 0.0f;
    }
    node_touch(in);
}

// @gow2 0024d17c
void instance_reset2(Instance* in, s32 quiet) {
    const u8* def = reinterpret_cast<const u8*>(in->def.get());
    *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(in) + 0x108) = 1.0f;
    *reinterpret_cast<be<u16>*>(reinterpret_cast<u8*>(in) + 0xf2) = 0;
    in->children[13] = nullptr;
    in->callback = nullptr;
    in->callback_arg = 0;
    if (obj_type(u32(*reinterpret_cast<const be<u32>*>(def))) != 1) instance_local_from_def2(in);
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
            *reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(anim) + 0x2c) = 1.0f;
            model_bind_anim2(model, anim);
        }
        for (int slot = 0; slot < 13; slot++) {
            for (void* link = in->children[slot]; link; link = *static_cast<bep<void>*>(link)) {
                Obj* o = obj_from_link(link);
                switch (u16(obj_class(o->id))) {
                case 0x0f: model_obj_reset2(o); break;
                case 0x09: camera_attach2(o); break;
                case 0x15: c26_obj_bind_channel2(o); break;
                case 0x19:
                    vcall<void>(reinterpret_cast<u8*>(o) - 8, 4);
                    break;
                default: break;
                }
            }
        }
    }

    if (model) {
        if (!(u16(model->flags) & 2)) model_reset_pose(model);
        if (anim) {
            u32 clip = u16(*reinterpret_cast<const be<u16>*>(def + 0x64));
            const u32 clips = reinterpret_cast<const be<u32>*>(anim->def.get())[0x14 / 4];
            if (clips <= clip) clip = 0;
            const f32 t = *reinterpret_cast<const be<f32>*>(def + 0x60);
            if (t == 0.0f) {
                anim_play_clip2(-1.0f, anim, clip, nullptr, 0, 1, 0);
            } else {
                be<u32> started[0x80];
                const u32 n = anim_play_clip2(-1.0f, anim, clip, started, 0x80, 1, 0);
                for (u32 i = 0; i < n; i++) {
                    if (auto* st = ptr<be<u32>>(u32(started[i]))) st[0x40 / 4] = u32(st[0x3c / 4]);
                }
                anim_player_seek2(anim, t);
            }
        }
    }

    for (void* link = in->children[child_slot(kClassScript)]; link; link = *static_cast<bep<void>*>(link)) {
        Obj* o = obj_from_link(link);
        auto& reset = *reinterpret_cast<bfn<void(Obj*)>*>(reinterpret_cast<u8*>(o) + 0x40);
        if (reset) reset(o);
    }

    if (quiet == 0) {
        struct {
            be<u16> type;
            u8 _pad[2];
            be<u32> a, b, c, d;
        } msg;
        msg.type = 0x7c;
        msg.a = 0;
        msg.b = 0;
        msg.c = 0;
        msg.d = 0;
        message_post2(class_by_type(0x13), in, &msg);
    }
}

namespace {
u8* building_stack() { return reinterpret_cast<u8*>(class_by_type(kClassInstance)) + 0xd8; }
void building_push(Instance* in) {
    u8* st = building_stack();
    const s8 top = s8(st[0x40] + 1);
    st[0x40] = u8(top);
    reinterpret_cast<be<u32>*>(st)[top] = addr_of(in);
}
void building_pop() {
    u8* st = building_stack();
    st[0x40] = u8(st[0x40] - 1);
}
Obj* create_child(Instance* in, const ObjDef* cd) {
    ObjClass* m = class_by_type(u16(obj_class(u32(cd->id))));
    auto* child = static_cast<Obj*>(m->vt->create(m, cd));
    (void)in;
    return child;
}
const ObjDef* next_group(const ObjDef* g) {
    if (obj_type(g->id) == 1) return nullptr;
    return (*reinterpret_cast<const bep<const ObjDef>*>(reinterpret_cast<const u8*>(g) + 0x6c)).get();
}
struct ChildRing2 {
    bep<ChildRing2> next, prev;
    bep<const ObjDef> def;
};
ChildRing2* child_ring(const ObjDef* g) {
    return (*reinterpret_cast<const bep<ChildRing2>*>(reinterpret_cast<const u8*>(g) + 4)).get();
}
}

// @gow2 00253e5c
bool instance_obj_construct2(ObjClass* c, ObjHdr* o, const ObjDef* def) {
    auto* in = static_cast<Instance*>(o);
    o->slot = u16(s32(c->_20));
    building_push(in);
    if (!def) {
        instance_reset2(in, 1);
        building_pop();
        return false;
    }
    bool model_needed = false;
    for (const ObjDef* g = def; g; g = next_group(g)) {
        ChildRing2* head = child_ring(g);
        if (!head) continue;
        for (ChildRing2* n = head->next; n != head; n = n->next) {
            const ObjDef* cd = n->def;
            const u16 cls = u16(obj_class(u32(cd->id)));
            switch (cls) {
            case 4: case 7: case 0x14: break;
            case 1: {
                model_needed = true;
                Obj* child = create_child(in, cd);
                instance_attach2(in, reinterpret_cast<Instance*>(child),
                            s32(u16(*reinterpret_cast<const be<u16>*>(reinterpret_cast<const u8*>(cd) + 0x6a))));
                break;
            }
            case 9: case 0x10: case 0x11: case 0x15: case 0x19: case 0x20:
                model_needed = true;
                instance_add_child(in, create_child(in, cd));
                break;
            default:
                instance_add_child(in, create_child(in, cd));
                break;
            }
        }
    }
    instance_reset2(in, 1);
    if (model_needed) model_alloc_world_joints2(in->model);
    for (const ObjDef* g = def; g; g = next_group(g)) {
        ChildRing2* head = child_ring(g);
        if (!head) continue;
        for (ChildRing2* n = head->next; n != head; n = n->next) {
            const ObjDef* cd = n->def;
            const u16 cls = u16(obj_class(u32(cd->id)));
            if (cls == 4 || cls == 0x14) instance_add_child(in, create_child(in, cd));
        }
    }
    building_pop();
    return false;
}

// @gow2 0024dc54
void* instance_cache_find_named2(const char* name) {
    auto* def = static_cast<const ObjDef*>(find_named(name));
    if (!def) return nullptr;
    ObjClass* world = world_class();
    for (u32 wl = world->vt->slot_48(world); wl; wl = *ptr<be<u32>>(wl + 0x50)) {
        be<u32> key;
        key = addr_of(def);
        if (void* e = skipmap_find(ptr<SkipMap>(wl + 0x1c4), &key)) return e;
    }
    return nullptr;
}

// @gow2 0024dd14
s32 instance_cache_free_named2(const char* name) {
    const auto* e = static_cast<const CacheEntry*>(instance_cache_find_named2(name));
    return e ? s32(e->free_count) : 0;
}

// @gow2 0024eb9c
void instance_cache_prefill_named2(const char* name, s32 count) {
    auto* def = static_cast<const ObjDef*>(find_named(name));
    if (!def) return;
    ObjClass* world = world_class();
    const u32 wl = world->vt->slot_48(world);
    instance_prefill2(ptr<SkipMap>(wl + 0x1c4), def, count);
}

}

namespace gowc::engine {

// @gow2 0024c0fc
void instance_set_flags2(Instance* in, u32 bits) {
    auto* raw = reinterpret_cast<u8*>(in);
    auto& fl = *reinterpret_cast<be<u16>*>(raw + 0xf0);
    fl = u16(u16(fl) | bits);
    for (u32 link = *reinterpret_cast<be<u32>*>(raw + 0xb8 + child_slot(kClassInstance) * 4); link;) {
        const u32 next = *ptr<be<u32>>(link);
        instance_set_flags2(ptr<Instance>(link - 0x14), bits);
        link = next;
    }
}

// @gow2 0024c17c
void instance_clear_flags2(Instance* in, u32 bits) {
    auto* raw = reinterpret_cast<u8*>(in);
    auto& fl = *reinterpret_cast<be<u16>*>(raw + 0xf0);
    fl = u16(u16(fl) & ~bits);
    for (u32 link = *reinterpret_cast<be<u32>*>(raw + 0xb8 + child_slot(kClassInstance) * 4); link;) {
        const u32 next = *ptr<be<u32>>(link);
        instance_clear_flags2(ptr<Instance>(link - 0x14), bits);
        link = next;
    }
}

}
