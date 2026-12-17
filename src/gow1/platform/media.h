#pragma once
#include "gowc/types.h"
#include "sdk/fios/fios.h"

namespace gowc::mem { struct Heap; }

namespace gowc::media {

struct File;
struct FileVt {
    void (*dtor)(File* self);                             // 0x00
    void (*destroy)(File* self);                          // 0x04
    void (*close)(File* self);                            // 0x08
    u32 (*read)(File* self, void* buf, u32 size);         // 0x0c
    bool (*poll)(File* self);                             // 0x10
    s32 (*write)(File* self, const void* buf, s32 size);  // 0x14
};

enum : u32 {
    kFileWad = 0x10,
    kFileMovie = 0x20,
    kFileSync = 0x200,
    kFileReading = 0x4000,
    kFileOpened = 0x10000,
    kFileFailed = 0x20000,
};

struct File {
    bep<const FileVt> vt;                 // 0x00
    bep<fios::filehandle> fh;             // 0x04
    bep<fios::op> op;                     // 0x08
    be<u32> flags;                        // 0x0c
    be<s32> size;                         // 0x10
    be<u32> pos;                          // 0x14
};
GOWC_SIZE(File, 0x18);
extern const FileVt g_file_vt;            // 0x4d68d8

void file_construct(File* f);                                   // 0x1beb6c
void file_destruct(File* f);                                    // 0x1bf25c
void file_destroy(File* f);                                     // 0x1bf20c
void file_close(File* f);                                       // 0x1bf168
bool file_open_asset(File* f, const char* name, u32 flags);     // 0x1bf44c
bool file_open(File* f, const char* path, u32 flags);           // 0x1bf59c
bool file_poll_open(File* f);                                   // 0x1bf330
bool file_poll_read(File* f);                                   // 0x1bf6dc
u32 file_read(File* f, void* buf, u32 size);                    // 0x1bf7a0
s32 stream_file_open(const char* name, s32* fd, s32 mode, s32 flags, u32 user);                 // 0x1bf8fc
s64 stream_file_seek(u32 fd, s64 offset, s32 whence, u32 user);                                  // 0x1bf2d4
s32 stream_file_read(u32 fd, void* buf, s32 size, s32* got, s32 ms, s32 b, u32 user);            // 0x1beee8
s32 stream_file_close(u32 fd, u32 user);                                                          // 0x1bf26c

struct MemStream : File {
    be<s32> remaining;                    // 0x18
    bep<u8> cursor;                       // 0x1c
};
GOWC_SIZE(MemStream, 0x20);
s32 memstream_read(MemStream* s, void* buf, u32 size);          // 0x1bec60
bool memstream_at_end(MemStream* s);                            // 0x1becd8
s32 memstream_write(MemStream* s, const void* buf, s32 size);   // 0x1becf8
void memstream_destruct(MemStream* s);                          // 0x393958
void memstream_destroy(MemStream* s);                           // 0x393918
extern const FileVt g_memstream_vt;       // 0x4d68b8

struct MediaState {
    bep<const fios::AllocatorVt> vt;      // 0x00
    bep<fios::ps3media> ps3media;         // 0x04
    be<u32> _08;
    bep<fios::decompressor> decompressor; // 0x0c
    bep<fios::dearchiver> dearchiver;     // 0x10
    bep<fios::scheduler> scheduler;       // 0x14
    bep<fios::filehandle> psarc;          // 0x18
};
GOWC_SIZE(MediaState, 0x1c);
extern MediaState g_media;                // 0x6d0730
extern be<s32> g_media_type;              // 0x52b62c

s32 media_type();                                               // 0x1be778
const char* media_build_path(const char* name, char* out, s32 type);   // 0x1be7a4
const char* media_path(const char* name);                       // 0x1be980
s32 media_init(s32 argc, char** argv, void* boot_args);         // 0x1be98c
void path_to_lower(char* s);                                    // 0x1beac8
const char* media_root();                                       // 0x1beabc
const char* data_root();                                        // 0x10694c
void set_data_root(const char* path);                           // 0x106a10
void media_fios_init();                                         // 0x1c0024
void media_fios_term(MediaState* m);                            // 0x1bf9bc
void media_fatal_error(u32 arg);                                // 0x1bf028
bool media_file_exists(const char* path);                       // 0x1bf094
s32 media_open_sync(const char* path, bep<fios::filehandle>* fh);   // 0x1bf8fc
s32 media_close_sync(fios::filehandle* fh);                     // 0x1bf26c
s32 media_seek(fios::filehandle* fh, s64 offset, u8 whence);    // 0x1bf2d4
s32 media_read_sync(fios::filehandle* fh, void* buf, u32 size, be<u32>* nread);   // 0x1beee8

struct MoviePlayer;
extern MoviePlayer g_movie;       // 0x6d0cd0
void movie_start(const char* name, mem::Heap* heap, u32 groups, u32 widescreen);   // 0x1d33c4
void movie_play(u8 run_now);      // 0x1d2828
void movie_stop();                // 0x1d28b0
void movie_frame();               // 0x1d2a04
f32 movie_sound_time();           // 0x1d2884
u32 movie_reading();              // 0x1d2340
u32 movie_idle();                 // 0x1d2370
void movie_set_skippable(u8 on);  // 0x1d2394
u8 movie_take_skip();             // 0x1d23a0

u32 pad_code_entered(void* pad, u32 code);   // 0x1c06a0

}
