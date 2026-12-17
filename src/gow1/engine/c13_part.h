#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct C13Obj {
    ObjDef def;            // 0x00
    HeapArray class8;      // 0x10
    char name[0x18];       // 0x28
    be<u32> _40;           // 0x40
    be<f32> _44;           // 0x44
    be<u32> _48;           // 0x48
    be<f32> fade_near;     // 0x4c
    be<f32> fade_far;      // 0x50
    be<u32> flags;         // 0x54
    be<u32> pos_count;     // 0x58
    be<u32> _5c;           // 0x5c
    be<u32> _60;           // 0x60
    be<u32> _64;           // 0x64
    be<u32> extra;         // 0x68
    bep<u8> data;          // 0x6c
    bep<void> level;       // 0x70
    be<u32> _74;           // 0x74
    be<f32> scale;         // 0x78
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C13Obj, class8, 0x10);
GOWC_OFFSET(C13Obj, name, 0x28);
GOWC_OFFSET(C13Obj, fade_near, 0x4c);
GOWC_OFFSET(C13Obj, data, 0x6c);
GOWC_OFFSET(C13Obj, scale, 0x78);
#pragma clang diagnostic pop
GOWC_SIZE(C13Obj, 0x7c);

struct C13Part;
struct C13PartFrameFn {
    void (*fn)(f32 step, u32 arg, C13Part* part);
};

struct C13Part : WorldNode {
    be<f32> color[4];          // 0xb0
    be<u64> bits_c0;           // 0xc0
    be<u64> bits_c8;           // 0xc8
    bep<void> class8;          // 0xd0
    be<u32> sounds;            // 0xd4
    be<u32> mask;              // 0xd8
    Mat4 mtx;                  // 0xdc
    be<f32> _11c, _120, _124;  // 0x11c
    be<u32> _128;              // 0x128
    be<f32> rand[4];           // 0x12c
    be<u32> _13c;              // 0x13c
    be<u64> _140;              // 0x140
    be<u32> _148, _14c, _150;  // 0x148
    be<u32> block_qwords;      // 0x154
    be<u32> _158;              // 0x158
    be<s32> max_count;         // 0x15c
    be<s32> emitted;           // 0x160
    be<u32> _164;              // 0x164
    be<f32> _168;              // 0x168
    be<s32> block_records;     // 0x16c
    be<u32> mode;              // 0x170
    bep<ObjClass> mgr;         // 0x174
    be<u32> block_tail;        // 0x178
    be<u32> block_head;        // 0x17c
    bep<const C13PartFrameFn> frame_fn;   // 0x180
    be<u32> frame_arg;         // 0x184
#if GOWC_GAME == 2
    be<u16> _188;              // 0x188
    be<u16> _18a;              // 0x18a
    u8 _18c[4];
#endif
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(C13Part, color, 0xb0);
GOWC_OFFSET(C13Part, mtx, 0xdc);
GOWC_OFFSET(C13Part, rand, 0x12c);
GOWC_OFFSET(C13Part, _148, 0x148);
GOWC_OFFSET(C13Part, max_count, 0x15c);
GOWC_OFFSET(C13Part, mgr, 0x174);
GOWC_OFFSET(C13Part, block_head, 0x17c);
#pragma clang diagnostic pop
GOWC_SIZE(C13Part, GOWC_PICK(0x188, 0x190));

inline const C13Obj* c13_def(const C13Part* p) { return reinterpret_cast<const C13Obj*>(p->def.get()); }
inline const u8* c13_format(const C13Part* p) { return reinterpret_cast<const u8*>(&p->_148); }

void c13_part_mask(C13Part* o, u32 bits);              // 0x186f4c
void c13_part_set_alpha(C13Part* o, f32 alpha);        // 0x186ed8
void c13_part_init_class8(C13Part* o);                 // 0x1871e0
void c13_part_reset_colours(C13Part* o);               // 0x187100
void c13_part_set_layer_mode(C13Part* o, s32 mode);    // 0x186fb0
void c13_part_free_node(ObjClass* mgr, u8* node);      // 0x197520
void c13_part_release(void* part);                     // 0x1959dc
void c13_block_return(ObjClass* mgr, u8* block);       // 0x19776c
void c13_part_base(C13Part* o, const ObjDef* def, void* class8);   // 0x1872fc
void c13_seed_take(be<f32>* out);

}
