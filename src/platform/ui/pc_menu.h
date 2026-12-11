#pragma once
#include <cstdint>

#include "platform/input/input_bindings.h"
#include "platform/ui/pc_ui.h"

namespace gowc::platform::pc_menu {

bool poll(const bindings::RawPad* pad, bool focused);

void open();
void disable();
bool is_open();
uint64_t content_key();

void draw(ui::Canvas& c);

}
