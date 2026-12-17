#pragma once
#include "gow1/scream/scream.h"

namespace gowc::snd {

void init_banks();                                    // 0x3d6ac8
void bank_shutdown();                                 // 0x3d6b30
void snd_RegisterMainMemAllocator(void* (*alloc)(u32 size, u32 use, u32 flags), void (*free)(void* p));   // 0x3d6b38
s32 get_load_error();                                 // 0x3d6b88
void announce_loaded_blocks();                        // 0x3d6b98
u32 get_block_sram_size(const SFXBlock* b);           // 0x3d6c30
s32 is_sound_bank_loaded(const void* bank);           // 0x3d6c38
s32 is_block_loaded(const void* block);               // 0x3d6c98
SFXBlock* find_block_by_name8(const char name[8]);    // 0x3d6cf8
SFXBlock* find_block_by_id(u32 bank_id);              // 0x3d6d70
SFXBlock* find_bank_by_id(u32 bank_id);               // 0x3d6dc0
SFXBlock* find_block_by_num(s8 num);                  // 0x3d6e10
SFXBlock* find_bank_by_num(s8 num);                   // 0x3d6e68
MidiBlock* find_midi_block(u32 id);                   // 0x3d6ec0
void add_midi_block(MidiBlock* m);                    // 0x3d6f00
void default_mem_free(void* p);                       // 0x3d6f38
void* default_mem_alloc(u32 size, u32 use, u32 flags);   // 0x3d6f60
void detach_midi(MidiBlock* m);                       // 0x3d6f90
void unload_midi(MidiBlock* m);                       // 0x3d70b0
void unload_all_midi();                               // 0x3d7200
void append_block(SFXBlock* b, bep<SFXBlock>* list);  // 0x3d72b0
void add_block_812400(SFXBlock* b);                   // 0x3d7348
void add_block(SFXBlock* b);                          // 0x3d7350
s32 relocate_bank(SFXBlock* b);                       // 0x3d7358
s32 relocate_midi(MidiBlock* m);                      // 0x3d7690
void resolve_banks();                                 // 0x3d78c8
MidiBlock* relocate_midi_chunk(u8* chunk);            // 0x3d7a00
SFXBlock* setup_bank_file(u8* file);                  // 0x3d7a78
SFXBlock* load_bank_from_memory(u8* file);            // 0x3d7bc0
void remove_block(SFXBlock* b, bep<SFXBlock>* list);  // 0x3d7c50
void remove_block_812400(SFXBlock* b);                // 0x3d7d38
void remove_block2(SFXBlock* b);                      // 0x3d7d40
void remove_bank(SFXBlock* b);                        // 0x3d7d48
void unload_block(SFXBlock* b);                       // 0x3d7e90
void unload_bank(SFXBlock* b);                        // 0x3d8010
void unload_all_banks();                              // 0x3d81e0
s32 bank_file_read(void* buf, u32 size);              // 0x3d8250
void mark_chunk_base();                               // 0x3d82c0
s32 bank_file_seek(s32 offset, s32 from_chunk);       // 0x3d8308
MidiBlock* read_midi_chunk();                         // 0x3d8398
u32 bank_file_size();                                 // 0x3d8518
SFXBlock* read_bank_file();                           // 0x3d8650
void close_bank_file();                               // 0x3d87e0
s32 open_bank_file(const char* path, s32 offset);     // 0x3d8828
MidiBlock* load_midi_file(const char* path, s32 offset);   // 0x3d88a0
SFXBlock* load_bank_file(const char* path, s32 offset);    // 0x3d88e8

}
