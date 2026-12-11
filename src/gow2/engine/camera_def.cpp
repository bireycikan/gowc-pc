#include <cstdio>
#include <cstring>

#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

namespace {
constexpr u32 kClassCamera = 9;
constexpr f32 kDefaultFov = 0.95002f;
}

struct CameraDef2 : ObjDef {
    be<f32> fov;               // 0x10
    u8 params_rest[0x60];      // 0x14
    char name[0x18];           // 0x74
    be<s32> key_count;         // 0x8c
    be<u32> keys;              // 0x90
    be<u32> curve;             // 0x94
};
GOWC_SIZE(CameraDef2, 0x98);

// @gow2 00264388 @gow2 002644f4
void camera_def_init(CameraDef2* def, const char* name) {
    objdef_init(def, kClassCamera, 0);
    def->curve = 0;
    std::sprintf(def->name, "RCM_%s", name);
    std::memset(&def->fov, 0, 0x64);
    def->fov = kDefaultFov;
    def->key_count = 0;
    def->keys = 0;
}

}

extern "C" gowc::u8 g_007f06e0[0x98];

namespace gowc::engine {

// @gow2 00264428
static void camera_init_and_destruction(int initialize, int priority) {
    if (initialize != 1 || priority != 0xffff) return;
    camera_def_init(reinterpret_cast<CameraDef2*>(g_007f06e0), "NULL");
}
// @gow2 0026445c
void camera_def_static_init() { camera_init_and_destruction(1, 0xffff); }
// @gow2 0026444c
void camera_def_static_term() { camera_init_and_destruction(0, 0xffff); }

}
