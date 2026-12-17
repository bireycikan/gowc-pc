#pragma once
#include <cstdint>

#include "platform/pc_ui.h"

namespace gowc::platform::trophies {

void open_set(const char* comm_id, int num);
int unlock(int id);

bool loaded();
const char* grade_name(char grade);
ui::Rgba grade_colour(char grade);
void grade_gem(ui::Canvas& c, float cx, float cy, float r, char grade, float alpha = 1.0f);

bool popup_tick();
void draw_popup(ui::Canvas& c);

}
