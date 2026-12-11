#pragma once
#include "gowc/types.h"

namespace gowc::render {

struct CompiledPass;
struct CompiledTechnique;
struct Gfx;
struct GfxReport;

void gfx_wait_for_targets(Gfx* g);
void gfx_report_alloc(GfxReport* r, s32 size, u32* ea, u32* offset);
void gfx_push_fragment_job(Gfx* g, const void* job);
void gfx_push_particle_job(Gfx* g, const void* job);

void pass_set_targets(CompiledPass* p);
void pass_restore_targets(CompiledPass* p);
void pass_apply(CompiledPass* p);

s32 technique_pass_count(const CompiledTechnique* t);
s32 technique_begin_pass(CompiledTechnique* t, s32 i);
void technique_submit(CompiledTechnique* t, const u8* params, s32 params_size, const u8* pass_consts,
                      s32 pass_consts_size, const u8* item_consts, s32 item_consts_size);
void technique_after_draw(CompiledTechnique* t);
void technique_end_pass(CompiledTechnique* t);
void technique_end(CompiledTechnique* t);

struct CompiledPass;
void pass_reset_states(CompiledPass* p);
void collect_unique_records(const u8* data, u32 size, const u8** out, u32* count);
void fragment_patch_constants(const be<u32>* const* first, const be<u32>* const* last, const u8* program,
                              u8* ucode);

}
