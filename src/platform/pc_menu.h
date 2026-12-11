#pragma once
#include "platform/input_bindings.h"
#include "platform/pc_ui.h"

namespace gowc::platform::pc_menu {

bool poll(const bindings::RawPad* pad, bool focused);

void open();
bool is_open();

void draw(ui::Canvas& c);

}
