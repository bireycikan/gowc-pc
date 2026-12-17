#pragma once
#include "gow1/engine/object.h"

namespace gowc::engine {

struct HfsmDef {
    be<u32> id;       // 0x00
    bep<u8> data;     // 0x04
    s8 type;          // 0x08
    u8 owned;         // 0x09
    be<u16> flags;    // 0x0a
    be<u32> kind;     // 0x0c
};
GOWC_SIZE(HfsmDef, 0x10);
void hfsm_def_init(HfsmDef* d, const char* name, const void* data, u16 flags);

struct HfsmMsg {
    be<u16> type;     // 0x00
    u8 _02[2];
    be<u32> a;        // 0x04
    be<u32> b;        // 0x08
    be<u32> c;        // 0x0c
    be<u32> d;        // 0x10
};
GOWC_SIZE(HfsmMsg, 0x14);

struct Hfsm;
struct HfsmState;
struct HfsmStateVt {
    HfsmState* (*handle)(HfsmState* self, Hfsm* h, HfsmMsg* msg);              // 0x00
    void (*exit)(HfsmState* self, HfsmState* next, Hfsm* h, HfsmMsg* msg);     // 0x04
};
struct HfsmState {
    bep<const HfsmStateVt> vt;    // 0x00
};
struct HfsmChildState : HfsmState {
    bep<HfsmState> parent;        // 0x04
};
GOWC_SIZE(HfsmChildState, 8);

struct Behaviour;
struct BehaviourVt {
    void (*dtor)(Behaviour* self);                                  // 0x00
    void (*destroy)(Behaviour* self);                               // 0x04
    HfsmState* (*enter)(Behaviour* self, Hfsm* h, HfsmMsg* msg);    // 0x08
};
struct Behaviour {
    bep<const BehaviourVt> vt;    // 0x00
};
extern const BehaviourVt g_behaviour_base_vt;   // 0x4d2e40
void behaviour_destruct(Behaviour* b);           // 0x361d64
void behaviour_destroy(Behaviour* b);            // 0x361be0

struct Hfsm;
struct HfsmVt {
    void (*dtor)(Hfsm* self);                       // 0x00
    void (*destroy)(Hfsm* self);                    // 0x04
    void (*handle)(Hfsm* self, HfsmMsg* msg);       // 0x08
    u32 (*slot_0c)(Hfsm* self);                     // 0x0c
    void (*slot_10)(Hfsm* self);                    // 0x10
    void (*update)(Hfsm* self);                     // 0x14
    void (*on_finish)(Hfsm* self);                  // 0x18
    void (*reset)(Hfsm* self, u32 restart);         // 0x1c
    void (*finish)(Hfsm* self);                     // 0x20
};

struct Hfsm {
    bep<const HfsmVt> vt;                         // 0x00
    Obj obj;                                      // 0x04
    bfn<void(Hfsm*, HfsmMsg*)> fallback;          // 0x24
    be<u32> _28;                                  // 0x28
    be<u32> finished;                             // 0x2c
    bep<Behaviour> behaviour;                     // 0x30
    bep<HfsmState> state;                         // 0x34
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(Hfsm, obj, 0x04);
GOWC_OFFSET(Hfsm, fallback, 0x24);
GOWC_OFFSET(Hfsm, state, 0x34);
#pragma clang diagnostic pop
GOWC_SIZE(Hfsm, 0x38);

inline Hfsm* hfsm_of(ObjHdr* o) { return o ? reinterpret_cast<Hfsm*>(reinterpret_cast<u8*>(o) - 4) : nullptr; }

void hfsm_class_update_all(ObjClass* c);                              // 0x13bea0
ObjHdr* hfsm_class_alloc(ObjClass* c, const ObjDef* def);             // 0x13bdcc
void hfsm_class_free(ObjClass* c, ObjHdr* o);                         // 0x13bc14
bool hfsm_class_can_free(ObjClass* c, ObjHdr* o);                     // 0x13c01c
bool hfsm_class_can_deactivate(ObjClass* c, ObjHdr* o);               // 0x13c074

}
