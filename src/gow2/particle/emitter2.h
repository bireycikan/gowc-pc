#pragma once
#include "gow1/particle/emitter.h"

namespace gowc::particle {

void emitter_init2(Emitter* o, const engine::ObjDef* def);
void emitter_dtor2(Emitter* o);
void emitter_destroy2(Emitter* o);
void emitter_on_activate2(Emitter* o);
void emitter_reset2(Emitter* o);

extern const EmitterVt g_emitter_base_vt2;
extern const EmitterVt g_emitter_vt2_7ae0;
extern const EmitterVt g_emitter_vt2_7b18;
extern const EmitterVt g_emitter_vt2_7b50;
extern const EmitterVt g_emitter_vt2_7b88;
extern const EmitterVt g_emitter_vt2_7bc0;
extern const EmitterVt g_emitter_vt2_7be0;
extern const EmitterVt g_emitter_vt2_7c18;
extern const EmitterVt g_emitter_vt2_7c50;
extern const EmitterVt g_emitter_vt2_7c88;
extern const EmitterVt g_emitter_vt2_7cc0;
extern const EmitterVt g_emitter_vt2_7d40;

}
