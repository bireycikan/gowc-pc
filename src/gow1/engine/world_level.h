#pragma once
#include "gow1/engine/instance.h"
#include "gow1/engine/object.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/system_class.h"
#include "gow1/mem/heap.h"

namespace gowc::engine {

struct PoolRing {
    bep<PoolRing> next, prev;
    bep<mem::Pool> pool;
};

struct SelfRing {
    bep<SelfRing> next, prev;
};
struct WorldLevel : System {
    be<u32> _2c;                    // 0x2c
    be<u32> _30;                    // 0x30
    bep<LevelObjDef> def;           // 0x34
    SelfRing ring;                  // 0x38
    bep<ObjClass> parent;           // 0x40
    be<u32> _44;                    // 0x44
    bep<u8> registry;               // 0x48
    bep<u8> sounds;                 // 0x4c
    be<u32> _50[6];                 // 0x50
    be<u32> _68;                    // 0x68
    be<u32> _6c;                    // 0x6c
    bep<u8> memory;                 // 0x70
    bep<mem::Heap> heap;            // 0x74
    be<u32> nodes;                  // 0x78
    SelfRing ring2;                 // 0x7c
    bep<PoolRing> pools[64];        // 0x84
    bep<WorldLevel> outer;          // 0x184
    SkipMap instances;              // 0x188
    be<u32> _19c, _1a0;             // 0x19c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(WorldLevel, registry, 0x48);
GOWC_OFFSET(WorldLevel, instances, 0x188);
#pragma clang diagnostic pop
GOWC_SIZE(WorldLevel, 0x1a4);

struct HeapBuffer;
struct HeapBufferVt {
    void (*dtor)(HeapBuffer* b);
    void (*destroy_self)(HeapBuffer* b);
};
struct HeapBuffer {
    bep<const HeapBufferVt> vt;   // 0x00
    be<u32> size;                 // 0x04
    bep<u8> data;                 // 0x08
    bep<mem::Heap> heap;          // 0x0c
};
GOWC_SIZE(HeapBuffer, 0x10);

extern const HeapBufferVt g_heap_buffer_vt;        // 0x4d50b0
extern const HeapBufferVt g_heap_buffer_base_vt;   // 0x4d50c0

struct LevelRootDef {
    be<u32> id;          // 0x00
    bep<void> deps;      // 0x04
    be<u32> _08;         // 0x08
    char name[0x18];     // 0x0c
    HeapBuffer buffer;   // 0x24
    bep<u32> hashes;     // 0x34
    bep<u8> geom;        // 0x38
    be<u32> _3c;         // 0x3c
    be<u32> _40;         // 0x40
};
GOWC_SIZE(LevelRootDef, 0x44);

ObjHdr* instance_record_load(ObjClass* c, void* rec, void* payload);   // 0x15ee28

struct LevelNodeRing {
    bep<LevelNodeRing> next, prev;
    bep<Instance> node;
};
struct LevelNode : WorldNode {
    be<u32> _b0;                    // 0xb0
    bep<LevelNodeRing> children;    // 0xb4
};
GOWC_SIZE(LevelNode, 0xb8);

struct NodeWalk {
    struct Frame {
        LevelNodeRing* head;
        LevelNodeRing* cursor;
    };
    Frame stack[32];
    s32 top = -1;

    explicit NodeWalk(LevelNodeRing* children) { enter(children); }
    bool done() const { return top < 0; }
    Instance* node() const { return stack[top].cursor->node; }
    void advance();

private:
    bool enter(LevelNodeRing* ring) {
        if (!ring || ring->next.get() == ring) return false;
        ++top;
        stack[top] = {ring, ring->next};
        return true;
    }
};

struct NodeLevel {
    bep<const ObjClassVt> vt;       // 0x00
    ObjHdr hdr;                     // 0x04
    be<u32> max_active;             // 0x18
    be<u32> _1c;                    // 0x1c
    be<s32> _20;                    // 0x20
    bep<const ObjDef> root_def;     // 0x24
    bep<void> root;                 // 0x28
    bep<void> nodes[16];            // 0x2c
    be<s32> node_top;               // 0x6c
    be<u32> _70;                    // 0x70
    be<u32> _74;                    // 0x74
    be<u32> _78;                    // 0x78
    bep<LevelObjDef> def;           // 0x7c
    bep<LevelLinkRing> ring_next;   // 0x80
    bep<LevelLinkRing> ring_prev;   // 0x84
    bep<ObjClass> parent;           // 0x88
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(NodeLevel, node_top, 0x6c);
GOWC_OFFSET(NodeLevel, ring_next, 0x80);
#pragma clang diagnostic pop
GOWC_SIZE(NodeLevel, 0x8c);

void node_level_init(NodeLevel* l, const ObjDef* def, const ObjClassVt* vt);
void world_level_base_dtor(ObjClass* c);          // 0x3974f4
void world_level_base_destroy_self(ObjClass* c);  // 0x397410
void world_level_dtor(ObjClass* c);               // 0x1d0508
void world_level_empty(WorldLevel* l);           // 0x1d01c0
void world_level_destroy_self(ObjClass* c);       // 0x1d0bd0
void node_level_dtor(ObjClass* c);           // 0x387758
void node_level_destroy_self(ObjClass* c);   // 0x3879e8
bool node_level_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def);   // 0x383e30

struct InstanceLevel : NodeLevel {
    bep<mem::Pool> pools[3];        // 0x8c
    be<u32> _98;                    // 0x98
    be<u32> _9c, _a0;               // 0x9c
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(InstanceLevel, pools, 0x8c);
#pragma clang diagnostic pop
GOWC_SIZE(InstanceLevel, 0xa4);

void instance_level_place(InstanceLevel* l);                                          // 0x160238
void instance_level_set_callback(InstanceLevel* l, u32 fn, u32 arg);                    // 0x15d4e4
Instance* instance_level_find_node(InstanceLevel* l, ObjClass* parent, u16 node_id);  // 0x160004
Instance* instance_set_nth(ObjClass* set_class, u32 i);                              // 0x15fb50
u32 instance_set_count(ObjClass* set_class);
struct C26Obj;
void c26_obj_stop_all(C26Obj* o);                  // 0x1ae9a4
void c26_obj_set_mode(C26Obj* o, s32 mode);        // 0x1aeac0
InstanceLevel* instance_level_find(LevelClass* l, ObjClass* world, u32 key);                // 0x15d7ac
WorldLevel* level_class_find(LevelClass* l, const char* name);                       // 0x1cf108

bool c4_obj_construct(ObjClass* c, ObjHdr* o, const ObjDef* def);                 // 0x383bb8

ObjHdr* c30_level_alloc(ObjClass* c, const ObjDef* def);                          // 0x1d7a7c
bool c30_level_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def);           // 0x39fc8c
ObjHdr* c30_level_find_existing(ObjClass* c, const ObjDef* def);                   // 0x39ea9c
bool c30_level_can_activate(ObjClass* c, ObjHdr* o);                               // 0x39f8ac
bool c30_level_can_deactivate(ObjClass* c, ObjHdr* o);                             // 0x39ede8
bool c30_level_can_free(ObjClass* c, ObjHdr* o);                                   // 0x3a0470
void level_free_common(ObjClass* c, ObjHdr* o, LevelLinkRing* head, s32 slot, LevelObjDef* def);

PoolRing* world_pools(WorldLevel* l, u32 cls);                                               // 0x37f774
mem::Pool* world_pool_create(WorldLevel* l, u32 cls, u32 size, u32 count, u16 grow, u32 align);   // 0x1ceb58
mem::Pool* world_shared_pool(u32 cls, u32 size, u32 count, u16 grow, u32 align);

void* class3_channel_open_track(u8* ch, u8* data, u32 mode);   // 0x11fa94
void class3_eval_fade_out(u8* e, f32 time);   // 0x133a98
void class3_eval_fade_stop(u8* e);             // 0x133af0
void class3_track_fade_out(u8* t, f32 time);   // 0x1347d0
void class3_channel_free_track(u8* ch, u8* track);             // 0x11f778
void* class3_track_bind_frame(u8* track, u8* data, u32 mode);  // 0x134b88
void* class3_channel_add_track(u8* ch, u32 flags);              // 0x11f5a0
u32* class3_sized_info(void* obj);                              // 0x116e50
void class3_channel_apply(u8* ch);                             // 0x120278
void class3_pose_channel_apply(u8* ch);                        // 0x127ba0
void class3_pose_channel_hold(u8* ch, u32 on);                 // 0x37da44
void world_level_note_current(WorldLevel* l, u32 cur);         // 0x1ce98c
void world_level_notes_clear(WorldLevel* l);                   // 0x1cea40
void world_level_enter(WorldLevel* l);                         // 0x1cfd08

struct Class3Set : LevelSet {
    be<u32> late_count;          // 0xd8
    bep<Obj> late[0x100];        // 0xdc
};
GOWC_SIZE(Class3Set, 0x4dc);

inline void class3_late_push(Obj* anim) {
    auto* s = reinterpret_cast<Class3Set*>(g_006cffd0[kClassAnim].get());
    const u32 n = s->late_count;
    s->late_count = n + 1;
    s->late[n] = anim;
}

}
