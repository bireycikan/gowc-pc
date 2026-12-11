#pragma once
#include "gowc/types.h"
#include "sdk/fs/fios/fios.h"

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
extern const FileVt g_file_vt;

void file_construct(File* f);
void file_destruct(File* f);
void file_destroy(File* f);
void file_close(File* f);
bool file_open_asset(File* f, const char* name, u32 flags);
bool file_open(File* f, const char* path, u32 flags);
bool file_poll_open(File* f);
bool file_poll_read(File* f);
u32 file_read(File* f, void* buf, u32 size);
s32 stream_file_open(const char* name, s32* fd, s32 mode, s32 flags, u32 user);
s64 stream_file_seek(u32 fd, s64 offset, s32 whence, u32 user);
s32 stream_file_read(u32 fd, void* buf, s32 size, s32* got, s32 ms, s32 b, u32 user);
s32 stream_file_close(u32 fd, u32 user);

struct MemStream : File {
    be<s32> remaining;                    // 0x18
    bep<u8> cursor;                       // 0x1c
};
GOWC_SIZE(MemStream, 0x20);
s32 memstream_read(MemStream* s, void* buf, u32 size);
bool memstream_at_end(MemStream* s);
s32 memstream_write(MemStream* s, const void* buf, s32 size);
void memstream_destruct(MemStream* s);
void memstream_destroy(MemStream* s);
extern const FileVt g_memstream_vt;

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
extern MediaState g_media;
extern be<s32> g_media_type;

s32 media_type();
const char* media_build_path(const char* name, char* out, s32 type);
const char* media_path(const char* name);
s32 media_init(s32 argc, char** argv, void* boot_args);
void path_to_lower(char* s);
const char* media_root();
const char* data_root();
void set_data_root(const char* path);
void media_fios_init();
void media_fios_term(MediaState* m);
void media_fatal_error(u32 arg);
bool media_file_exists(const char* path);
s32 media_open_sync(const char* path, bep<fios::filehandle>* fh);
s32 media_close_sync(fios::filehandle* fh);
s32 media_seek(fios::filehandle* fh, s64 offset, u8 whence);
s32 media_read_sync(fios::filehandle* fh, void* buf, u32 size, be<u32>* nread);

struct MoviePlayer;
extern MoviePlayer g_movie;
void movie_start(const char* name, mem::Heap* heap, u32 groups, u32 widescreen);
void movie_play(u8 run_now);
void movie_stop();
void movie_frame();
f32 movie_sound_time();
u32 movie_reading();
u32 movie_idle();
void movie_set_skippable(u8 on);
u8 movie_take_skip();

u32 pad_code_entered(void* pad, u32 code);

}
