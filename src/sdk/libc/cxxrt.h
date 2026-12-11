#pragma once
#include "gowc/types.h"

namespace gowc::sdk {

void cxx_runtime_static_init();

void ios_base_init_construct(u8* obj);
void ios_base_init_destruct(u8* obj);
void winit_construct(u8* obj);
void winit_destruct(u8* obj);

[[noreturn]] void pure_virtual_called();

}
