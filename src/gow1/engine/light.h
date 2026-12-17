#pragma once
#include "gowc/types.h"
#include "gowc/game.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct SphereTable;

enum : u32 {
    kLightSpot = 1,
    kLightDirected = 2,
};

struct Light {
    be<u32> id;            // 0x00
    be<u16> state;         // 0x04
    be<u16> slot;          // 0x06
    be<u32> next, prev;    // 0x08
    be<f32> pos[4];        // 0x10
    be<f32> dir[4];        // 0x20
    be<f32> color[4];      // 0x30
    be<f32> planes[4][4];  // 0x40
    u8 _80[0x40];          // 0x80
    be<u32> flags;         // 0xc0
    be<f32> _c4[3];        // 0xc4
#if GOWC_GAME == 1
    be<u16> _d0;           // 0xd0
    u8 _d2[2];
#endif
    be<f32> spread;        // 0xd4
    be<f32> cone;          // 0xd8
    be<f32> falloff;       // 0xdc
    be<f32> _e0;           // 0xe0
    be<f32> _e4;           // 0xe4
    be<u32> _e8;           // 0xe8
    bep<ObjHdr> target;    // 0xec
#if GOWC_GAME == 2
    u8 _ec[4];
#endif
};
GOWC_SIZE(Light, 0xf0);
GOWC_OFFSET(Light, spread, GOWC_PICK(0xd4, 0xd0));
GOWC_OFFSET(Light, target, GOWC_PICK(0xec, 0xe8));

enum : u32 { kLightAlways = 8 };

struct LightsLevel : LevelClass {
    be<u32> dirty;            // 0x40
    bep<Light> always[12];    // 0x44
    be<u32> always_count;     // 0x74
};
GOWC_SIZE(LightsLevel, 0x78);

struct LightsBlock {
    be<f32> dir_x[4];         // 0x00
    be<f32> dir_y[4];         // 0x10
    be<f32> dir_z[4];         // 0x20
    be<f32> color0[4];        // 0x30
    be<f32> color1[4];        // 0x40
    be<f32> ambient[4];       // 0x50
    be<u32> _60;              // 0x60
    u8 _64[0xc];
};
GOWC_SIZE(LightsBlock, 0x70);

void lights_add_server(ObjClass* server, SphereTable* table);   // 0x188874
void lights_rebuild(LightsLevel* l);                            // 0x18895c
LightsBlock* lights_on_sphere(LightsLevel* l, Vec4* dominant, Vec4 sphere, u32 desaturate);   // 0x18938c
void light_set_pos(Light* l, Vec4 p);                           // 0x187d28
void light_set_dir(Light* l, f32 x, f32 y, f32 z, f32 spread, f32 cone);   // 0x188008

bool lights_can_deactivate(ObjClass*, ObjHdr*);                // 0x188cbc
bool lights_can_activate(ObjClass*, ObjHdr*);                  // 0x188ca4
bool lights_level_can_deactivate(ObjClass* c, ObjHdr* o);      // 0x18917c
bool lights_level_can_activate(ObjClass* c, ObjHdr* o);        // 0x18906c
void lights_level_dtor(ObjClass* c);                           // 0x189f00
void lights_level_destroy_self(ObjClass* c);                   // 0x189304
void lights_set_destroy_self(ObjClass* c);                     // 0x3932c0

}
