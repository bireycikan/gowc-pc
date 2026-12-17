#pragma once

#include "platform/harness/harness.h"

namespace gowc::harness {

extern Var g_var_movie_skip;

bool gow2_consume_level_load_thaw();

bool gow2_consume_menu_level_load();

void gow2_clear_level_load_flags();

}
