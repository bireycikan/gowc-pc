#pragma once
#include "platform/input_bindings.h"
#include "platform/pc_ui.h"

namespace gowc::platform::pc_menu {

bool poll(const bindings::RawPad* pad, bool focused);

enum Mode { kSettings, kBindings, kTrophies };
void open(Mode mode);
bool is_open();

void draw(ui::Canvas& c);

struct ExtraRow {
    const char* name = nullptr;
    const char* (*value)() = nullptr;
    void (*press)() = nullptr;
    const char* ask = nullptr;
    const char* ask_note = nullptr;
    bool last = false;
};
void add_extra_row(const ExtraRow& row);

int resolution_step();
void set_resolution_step(int step);

}
