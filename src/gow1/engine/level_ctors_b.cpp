#include "gow1/engine/level_set.h"

namespace gowc::engine {

struct LevelDef;
void level_base_construct(LevelClass* l, const LevelDef* d);
extern const ObjClassVt g_c13_level_vt;
extern const ObjClassVt g_c21_level_vt;

// @gow1 00197e60 @gow2 0028eb20 @gow1 0019761c @gow2 0028df8c
void c13_level_construct(LevelClass* l, const LevelDef* d) {
    level_base_construct(l, d);
    l->vt = &g_c13_level_vt;
}

// @gow1 00181b18 @gow2 00276e24 @gow1 0017b794 @gow2 00270c04
void c21_level_construct(LevelClass* l, const LevelDef* d) {
    level_base_construct(l, d);
    l->vt = &g_c21_level_vt;
}

}
