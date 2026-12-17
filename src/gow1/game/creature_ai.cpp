#include "gow1/engine/anim_swap.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/render/shared_count.h"
#include "gow1/vfs/tweak_template.h"
#include "gow1/vfs/variables.h"
#include "gow1/vfs/vfs.h"

#include <cstdio>
#include <cstring>
namespace gowc::foe {
void creature_ai_table_destruct(u8* t);   // 0x120fc
void creature_ai_table_delete(u8* t);     // 0x12000
}

namespace gowc::game {
struct CreatureAi;
struct TemplateList;
extern TemplateList g_decision_tree_templates;
}

extern "C" {
extern gowc::bep<gowc::mem::Pool> g_006d086c;
}

namespace gowc::engine {
struct FrameTreeNode;
FrameTreeNode* frame_tree_find(FrameTreeNode* n, const char* name);   // 0x1ceab0
}

namespace gowc::game {

struct CreatureAiState {
    bep<CreatureAi> owner;       // 0x00
    be<u32> anim;                // 0x04
    engine::ObjLink list;        // 0x08
    be<s32> index;               // 0x10
    be<s32> count;               // 0x14
    be<u16> instance;            // 0x18
    u8 _1a[2];
};
GOWC_SIZE(CreatureAiState, 0x1c);

struct AiInstance {
    engine::ObjLink link;   // 0x00
    be<u16> instance;       // 0x08
    be<u16> act;            // 0x0a
    be<u32> _0c;            // 0x0c
    be<u32> _10;
    be<u16> _14;            // 0x14
    be<s16> _16;            // 0x16
    be<u16> _18;            // 0x18
    u8 _1a;
    u8 _1b;                 // 0x1b
    u8 _1c[4];
};
GOWC_SIZE(AiInstance, 0x20);

struct CreatureAi {
    bep<const void> vt;               // 0x00
    be<u32> anims;                    // 0x04
    bep<CreatureAiState> states[4];   // 0x08
    bep<mem::Pool> pool;              // 0x18
    bep<const char> names;            // 0x1c
    be<s32> n;                        // 0x20
    be<s32> kinds;                    // 0x24
    char name[0x18];                  // 0x28
};
GOWC_SIZE(CreatureAi, 0x40);

namespace {
using VFn = void (*)();
const VFn k_creature_ai_vt[] = {reinterpret_cast<VFn>(foe::creature_ai_table_destruct), reinterpret_cast<VFn>(foe::creature_ai_table_delete)};   // @gow1 004d0e70
void ai_deleter_destroy(render::SharedCount* c) {
    if (c) c->vt->destroy_self(c);
}
struct AiDeleter {
    bfn<void(render::SharedCount*)> fn;   // @gow1 004dab90
    bep<CreatureAi> table;
};
}

bep<mem::Pool> g_creature_ai_pool;   // @gow1 00535148 @gow2-twin 00575204
bep<mem::Pool> g_ai_instance_pool;   // @gow1 00535144

namespace {
extern const vfs::InstanceDirVt k_ai_instance_dir_vt;

// @gow1 0034d40c
void ai_instance_dir_destruct(vfs::Object* o) {
    static_cast<vfs::InstanceDir*>(o)->vt = &k_ai_instance_dir_vt;
    vfs::instance_dir_destruct(o);
}

// @gow1 0034d6f4
void ai_instance_dir_destroy(vfs::Object* o) {
    static_cast<vfs::InstanceDir*>(o)->vt = &k_ai_instance_dir_vt;
    vfs::instance_dir_destroy(o);
}

// @gow1 0034d05c
void ai_instance_dir_load(vfs::InstanceDir*) {}

const vfs::InstanceDirVt k_ai_instance_dir_vt = {
    {ai_instance_dir_destruct, ai_instance_dir_destroy, vfs::object_set_name, vfs::object_set_hash, vfs::instance_dir_remove_at,
     vfs::instance_dir_remove, vfs::instance_dir_open, vfs::instance_dir_child, vfs::instance_dir_count,
     vfs::instance_dir_erase_at, vfs::dir_erase_quiet},
    ai_instance_dir_load};   // @gow1 004d0e80
}

// @gow1 00012704
void creature_ai_state_resolve(CreatureAiState* s, u8* anims) {
    if (u8* group = engine::anim_record_find_group(anims, s->anim)) {
        s->index = s32(*reinterpret_cast<be<s32>*>(group + 4));
        s->count = s32(*reinterpret_cast<be<s32>*>(group + 0xc));
        return;
    }
    const s32 i = engine::anim_record_find_anim(anims, s->anim, 0);
    s->index = i;
    s->count = i != -1 ? 1 : 0;
}

// @gow1 00011d54
s32 creature_ai_state_index(CreatureAi* t, CreatureAiState* s, s32* kind) {
    for (s32 k = 0; k < s32(t->kinds); k++) {
        CreatureAiState* a = t->states[k].get();
        if (a <= s && s < a + s32(t->n)) {
            *kind = k;
            return s32(s - a);
        }
    }
    *kind = 0;
    return 0;
}

// @gow1 00011df0
AiInstance* creature_ai_find_instance(CreatureAiState* s, u16 instance, u16 act) {
    engine::ObjLink* head = &s->list;
    for (engine::ObjLink* l = head->next.get(); l != head; l = l->next.get()) {
        auto* n = reinterpret_cast<AiInstance*>(l);
        if (u16(n->instance) == instance && u16(n->act) == act) return n;
    }
    return nullptr;
}

// @gow1 00013330
// @lib gow1 00324880 sprintf
void creature_ai_create_instance(CreatureAiState* s, vfs::TemplateDir* d, u32) {
    if ((u32(d->flags) & 0x78000000) != 0x28000000) return;
    if (creature_ai_find_instance(s, s->instance, u16(u32(d->_30)))) return;
    const u32 act = d->_30;
    if (!g_ai_instance_pool) g_ai_instance_pool = vfs::pool_for(sizeof(AiInstance));
    auto* n = static_cast<AiInstance*>(mem::pool_alloc(g_ai_instance_pool.get()));
    const u16 number = s->instance;
    n->link.next = nullptr;
    n->link.prev = nullptr;
    n->instance = number;
    n->act = u16(act);
    n->_1b = 0;
    n->_14 = 0;
    n->_16 = -1;
    n->_18 = 0;
    n->_0c = 0;
    char name[0x28];
    std::snprintf(name, sizeof name, "%03d", u32(number));
    vfs::instance_dir_create(d, name, reinterpret_cast<vfs::TweakTemplate*>(&g_decision_tree_templates),
                             reinterpret_cast<vfs::TemplateInstance*>(n), &k_ai_instance_dir_vt);
    engine::ObjLink* head = &s->list;
    n->link.next = head;
    engine::ObjLink* last = head->prev.get();
    head->prev = &n->link;
    n->link.prev = last;
    last->next = &n->link;
}

// @gow1 000128fc
// @lib gow1 00324880 sprintf
void creature_ai_state_changed(vfs::Var* v) {
    auto* s = static_cast<CreatureAiState*>(ptr<void>(u32(v->_10)));
    CreatureAi* t = s->owner;
    creature_ai_state_resolve(s, ptr<u8>(u32(t->anims)));
    s32 kind = 0;
    const s32 idx = creature_ai_state_index(t, s, &kind);
    char path[0x88];
    if (kind == 0) std::snprintf(path, sizeof path, "/Animation/%s/Navigation", t->name);
    else std::snprintf(path, sizeof path, "/Animation/%s/Navigation/Bank%2d", t->name, kind);
    auto* nav = static_cast<vfs::Dir*>(vfs::find(path));
    u32 i = 0;
    do {
        char name[0x20];
        std::snprintf(name, sizeof name, "%s_ACT%d", t->names.get() + idx * 0x24, s32(i));
        vfs::TemplateDir* d = vfs::template_dir_new(nav, name);
        vfs::dir_add(nav, d);

        if (!g_006d086c) g_006d086c = vfs::pool_for(sizeof(vfs::Var));
        auto* var = static_cast<vfs::Var*>(mem::pool_alloc(g_006d086c.get()));
        vfs::object_construct(var, "Instance", vfs::kTypeVar);
        var->vt = reinterpret_cast<const vfs::ObjectVt*>(&vfs::g_u16_vt);
        var->kind = 0;
        var->_10 = 0;
        var->value = &s->instance;
        var->kind = (u32(var->kind) & 0x0fffffff) | 0x48000000;
        vfs::dir_add(d, var);
        d->ref_num = var;
        d->_30 = i;
        ++i;

        auto* a = static_cast<vfs::Action*>(mem::pool_alloc(vfs::pool_for(sizeof(vfs::Action))));
        vfs::object_construct(a, "Create Instance", 1);
        a->vt = &vfs::k_action_base_vt;
        a->vt = &vfs::k_action_vt;
        a->_18 = addr_of(d);
        a->fn = reinterpret_cast<void (*)(void*)>(creature_ai_create_instance);
        a->target = s;
        a->_1c = 0;
        vfs::dir_add(d, a);
        d->action = a;
    } while (i < u32(s32(s->count) > 0 ? s32(s->count) : 1));
}

// @gow1 000122ec
// @lib gow1 00324880 sprintf
void creature_ai_load(CreatureAi* t) {
    char dir[0x100];
    std::snprintf(dir, sizeof dir, "/Animation/%s", t->name);
    if (vfs::find(dir)) return;
    vfs::make_group(dir);
    char nav[0x100];
    std::snprintf(nav, sizeof nav, "/Animation/%s/Navigation", t->name);
    vfs::make_dir(nav);
    for (s32 k = 1; k < s32(t->kinds); k++) {
        char bank[0x108];
        std::snprintf(bank, sizeof bank, "/Animation/%s/Navigation/Bank%2d", t->name, k);
        vfs::make_dir(bank);
    }
    for (s32 k = 0; k < s32(t->kinds); k++) {
        if (k > 0) std::snprintf(nav, sizeof nav, "/Animation/%s/Navigation/Bank%2d", t->name, k);
        CreatureAiState* a = t->states[k].get();
        for (s32 i = 0; i < s32(t->n); i++) {
            vfs::StringVar* v = vfs::add_string_flagged(nav, t->names.get() + i * 0x24,
                                                        reinterpret_cast<char*>(&a[i].anim), 0x18);
            vfs::set_handler(v, creature_ai_state_changed);
            v->_10 = addr_of(&a[i]);
            a[i].owner = t;
        }
    }
    vfs::end_group(dir);
    engine::anim_record_tween_vars(ptr<u8>(u32(t->anims)), dir);
    char twk[0x20];
    std::snprintf(twk, sizeof twk, "%s.twk", t->name);
    vfs::load_tweaks(twk, dir, 0);
}

// @gow1 00012c58
void creature_ai_resolve_all(CreatureAi* t) {
    for (s32 k = 0; k < s32(t->kinds); k++) {
        CreatureAiState* a = t->states[k].get();
        for (s32 i = 0; i < s32(t->n); i++) {
            if (s32(a[i].count) == 0) creature_ai_state_resolve(&a[i], ptr<u8>(u32(t->anims)));
        }
    }
}

// @gow1 00011eec
CreatureAi* creature_ai_alloc() {
    if (!g_creature_ai_pool) g_creature_ai_pool = vfs::pool_for(0x40);
    return static_cast<CreatureAi*>(mem::pool_alloc(g_creature_ai_pool.get()));
}

// @gow1 00012d20 @gow1 00013110
void creature_ai_construct(CreatureAi* t, const char* name, u32 anims, s32 n, s32 kinds, const char* stand) {
    t->vt = k_creature_ai_vt;
    t->anims = anims;
    t->names = stand;
    t->n = n;
    t->pool = nullptr;
    t->kinds = kinds;
    for (auto& s : t->states) s = nullptr;
    for (s32 k = 0; k < kinds; k++) {
        t->pool = vfs::pool_for(u32(n * 0x1c) & ~3u);
        auto* a = static_cast<CreatureAiState*>(mem::pool_alloc(t->pool.get()));
        t->states[k] = a;
        for (s32 i = 0; i < s32(t->n); i++) {
            CreatureAiState& s = a[i];
            s.list.next = &s.list;
            s.list.prev = &s.list;
            s.instance = 0;
            s.owner = nullptr;
        }
    }
    std::strcpy(t->name, name);
    for (s32 k = 0; k < s32(t->kinds); k++) {
        CreatureAiState* a = t->states[k].get();
        for (s32 i = 0; i < s32(t->n); i++) {
            a[i].count = 0;
            a[i].anim = 0;
        }
    }
    creature_ai_load(t);
    creature_ai_resolve_all(t);
}

// @gow1 001bd954
engine::FrameTreeNode* frame_tree_find_current(const char* name) {
    engine::ObjClass* world = g_006cffd0[27].get();
    return engine::frame_tree_find(ptr<engine::FrameTreeNode>(world->vt->slot_48(world)), name);
}

// @gow1 00012ed8
// @lib gow1 00324880 sprintf
CreatureAi* creature_ai_get(const char* name, u32 anims, s32 n, s32 kinds, const char* stand) {
    char key[0x28];
    std::snprintf(key, sizeof key, "%s_AI", name);
    if (void* f = engine::find_named(key)) return static_cast<CreatureAi*>(f);
    auto* node = reinterpret_cast<u8*>(frame_tree_find_current(name));
    auto* level = reinterpret_cast<engine::ObjHdr*>(node + 4);
    engine::ObjClass* lc = engine::obj_class_of(level);
    lc->vt->slot_40(lc, level);
    CreatureAi* t = creature_ai_alloc();
    creature_ai_construct(t, name, anims, n, kinds, stand);
    engine::ObjClass* world = g_006cffd0[27].get();
    auto* cur = ptr<u8>(world->vt->slot_48(world));
    engine::frame_register(ptr<void>(u32(*reinterpret_cast<be<u32>*>(cur + 0x4c))), key, addr_of(t));
    auto* del = static_cast<AiDeleter*>(mem::alloc(sizeof(AiDeleter)));
    del->table = t;
    del->fn = ai_deleter_destroy;
    auto* head = reinterpret_cast<engine::DList*>(node + 0x7c);
    auto* e = static_cast<engine::DList*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    e->value = del;
    e->next = head;
    engine::DList* last = head->prev.get();
    head->prev = e;
    e->prev = last;
    last->next = e;
    world->vt->slot_44(world);
    return t;
}

}
