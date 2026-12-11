#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void init_banks();
void bank_shutdown();
void snd_RegisterMainMemAllocator(void* (*alloc)(u32 size, u32 use, u32 flags), void (*free)(void* p));
s32 get_load_error();
void announce_loaded_blocks();
u32 get_block_sram_size(const SFXBlock* b);
s32 is_sound_bank_loaded(const void* bank);
s32 is_block_loaded(const void* block);
SFXBlock* find_block_by_name8(const char name[8]);
SFXBlock* find_block_by_id(u32 bank_id);
SFXBlock* find_bank_by_id(u32 bank_id);
SFXBlock* find_block_by_num(s8 num);
SFXBlock* find_bank_by_num(s8 num);
MidiBlock* find_midi_block(u32 id);
void add_midi_block(MidiBlock* m);
void default_mem_free(void* p);
void* default_mem_alloc(u32 size, u32 use, u32 flags);
void detach_midi(MidiBlock* m);
void unload_midi(MidiBlock* m);
void unload_all_midi();
void append_block(SFXBlock* b, bep<SFXBlock>* list);
void add_block_812400(SFXBlock* b);
void add_block(SFXBlock* b);
s32 relocate_bank(SFXBlock* b);
s32 relocate_midi(MidiBlock* m);
void resolve_banks();
MidiBlock* relocate_midi_chunk(u8* chunk);
SFXBlock* setup_bank_file(u8* file);
SFXBlock* load_bank_from_memory(u8* file);
void remove_block(SFXBlock* b, bep<SFXBlock>* list);
void remove_block_812400(SFXBlock* b);
void remove_block2(SFXBlock* b);
void remove_bank(SFXBlock* b);
void unload_block(SFXBlock* b);
void unload_bank(SFXBlock* b);
void unload_all_banks();
s32 bank_file_read(void* buf, u32 size);
void mark_chunk_base();
s32 bank_file_seek(s32 offset, s32 from_chunk);
MidiBlock* read_midi_chunk();
u32 bank_file_size();
SFXBlock* read_bank_file();
void close_bank_file();
s32 open_bank_file(const char* path, s32 offset);
MidiBlock* load_midi_file(const char* path, s32 offset);
SFXBlock* load_bank_file(const char* path, s32 offset);

}
