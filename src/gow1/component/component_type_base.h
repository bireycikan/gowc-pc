#pragma once
#include "gow1/component/component.h"

namespace gowc::component {

extern const ComponentTypeVt g_component_type_base_vt;

void component_type_base_construct(ComponentType* self, const be<u64>* id);
void component_type_base_destruct(ComponentType* self);
void component_type_base_destroy(ComponentType* self);
void component_type_base_copy(ComponentType* self, const ComponentType* from);

extern const ComponentTypeVt g_component_engine_base_vt;
void component_engine_base_destruct(ComponentType* self);
void component_engine_base_destroy(ComponentType* self);

}
