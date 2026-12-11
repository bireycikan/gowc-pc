#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct DList {
    bep<DList> next;   // 0x00
    bep<DList> prev;   // 0x04
    bep<void> value;   // 0x08
};
GOWC_SIZE(DList, 0xc);

struct SkipNode {
    bep<void> value;           // 0x00
    be<u32> key;               // 0x04
    be<u32> level;             // 0x08
    bep<SkipNode> next[1];     // 0x0c
};
struct SkipMap {
    be<u32> level;             // 0x00
    be<u32> max_level;         // 0x04
    be<u32> made;              // 0x08
    bep<SkipNode> head;        // 0x0c
    bep<SkipNode> update;      // 0x10
};
void skipmap_init(SkipMap* m, u32 max_level);
void skipmap_free(SkipMap* m);
void* skipmap_find(SkipMap* m, const be<u32>* key);
void skipmap_insert(SkipMap* m, const be<u32>* key, void* value);
u32 skipmap_remove(SkipMap* m, const be<u32>* key, void* value);

struct CacheEntry {
    be<s32> created;           // 0x00
    be<s32> free_count;        // 0x04
    be<s32> max;               // 0x08
    DList list;                // 0x0c
};
static_assert(offsetof(CacheEntry, list) == 0xc);

extern be<s32> g_instance_cache_max;

void instance_construct(Instance* in, const ObjDef* def, ObjClass* mgr);
void instance_destruct(Instance* in);
void instance_attach(Instance* in, Node* child, s16 joint);
void instance_detach(Instance* in, Node* child);
void instance_activate_children(Instance* in);
DList* list_pop_front(DList* head);
void instance_deactivate_children(Instance* in);
void instance_activate_class(Instance* in, u32 cls);
void instance_deactivate_class(Instance* in, u32 cls);
void instance_deactivate_anims(Instance* in);

void instance_cache_init(SkipMap* cache);
void instance_cache_prefill(SkipMap* cache, const ObjDef* def, s32 count);
void instance_cache_prefill_hash(u32 hash, s32 count);
void instance_cache_prefill_named(const char* name, s32 count);
void node_reparent(Instance* parent, Node* child);
void node_unparent(Instance* in, Node* child);
CacheEntry* instance_cache_find_named(const char* name);
s32 instance_cache_free_named(const char* name);
s32 instance_cache_has_named(const char* name);
s32 instance_cache_available(const ObjDef* def);
Instance* instance_cache_get(SkipMap* cache, const ObjDef* def, u32 relink);
Instance* instance_from_def(const ObjDef* def);
Instance* instance_from_name(const char* name);
void instance_cache_put(SkipMap* cache, Instance* in);
void instance_cache_destroy(SkipMap* cache);

}
