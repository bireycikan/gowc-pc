#pragma once
#include "gow1/component/component.h"

namespace gowc::component {

extern const ComponentTypeVt g_component_type_base_vt;   // 0x4d85b8

void component_type_base_construct(ComponentType* self, const be<u64>* id);   // 0x26b1dc
void component_type_base_destruct(ComponentType* self);    // 0x26afa8
void component_type_base_destroy(ComponentType* self);     // 0x26ae9c
void component_type_base_copy(ComponentType* self, const ComponentType* from);

extern const ComponentTypeVt g_component_engine_base_vt;   // 0x4d8270
void component_engine_base_destruct(ComponentType* self);   // 0x3c8250
void component_engine_base_destroy(ComponentType* self);    // 0x3c820c

}
