#pragma once
#include "gowc/types.h"
#include "gow1/scream/scream.h"
#include "sdk/ps3_api.h"

namespace gowc::snd::stream {

struct FileIo {
    be<u32> fn[9];
};

struct Params {
    be<u32> size;             // 0x00
    be<u32> _04;
    be<s32> priority;         // 0x08
    be<s32> _0c;              // 0x0c
    be<s32> _10;              // 0x10
    be<u32> _14;
    be<s32> log_level;        // 0x18
    be<u32> multichannel_count;   // 0x1c
    be<u32> mp3_count;        // 0x20
    be<u32> extra_count;      // 0x24
    be<u32> extra_size;       // 0x28
    be<f32> tick_rate;        // 0x2c
    be<u32> flags;            // 0x30
};
static_assert(sizeof(Params) == 0x34);

struct QueuedFile {
    char name[0x100];         // 0x000
    bep<FileIo> io;           // 0x100
    be<s32> fd;               // 0x104
    be<u32> _108, _10c;       // 0x108
    be<u32> _110;             // 0x110
    be<u32> byte_length;      // 0x114
    be<u32> _118;             // 0x118
    be<u32> _11c;             // 0x11c
    be<s32> _120;             // 0x120
    be<s32> _124;             // 0x124
    be<f32> time_base;        // 0x128
    be<s32> block_bytes;      // 0x12c
    be<u32> file_pos;         // 0x130
    be<u32> _134;
    be<u32> format;           // 0x138
    be<u32> sample_bytes;     // 0x13c
    be<u32> sample_rate;      // 0x140
    be<f32> sample_rate_f;    // 0x144
    be<u32> channels;         // 0x148
    be<s32> loop_count;       // 0x14c
    be<s32> loop_accum;       // 0x150
    be<s32> loop_base;        // 0x154
    be<u64> file_base;        // 0x158
    u8 _160[0x2f9 - 0x160];
    u8 timing_ready;          // 0x2f9
    u8 _2fa[2];
    bep<u8> info;             // 0x2fc
    u8 flag_300;              // 0x300
    u8 _301[3];
    be<u32> _304;             // 0x304
};
static_assert(sizeof(QueuedFile) == 0x308);
GOWC_OFFSET(QueuedFile, byte_length, 0x114);
GOWC_OFFSET(QueuedFile, time_base, 0x128);
GOWC_OFFSET(QueuedFile, block_bytes, 0x12c);
GOWC_OFFSET(QueuedFile, file_pos, 0x130);
GOWC_OFFSET(QueuedFile, format, 0x138);
GOWC_OFFSET(QueuedFile, sample_bytes, 0x13c);
GOWC_OFFSET(QueuedFile, loop_count, 0x14c);
GOWC_OFFSET(QueuedFile, loop_accum, 0x150);
GOWC_OFFSET(QueuedFile, file_base, 0x158);
GOWC_OFFSET(QueuedFile, timing_ready, 0x2f9);
GOWC_OFFSET(QueuedFile, info, 0x2fc);
GOWC_OFFSET(QueuedFile, flag_300, 0x300);

struct Stream {
    u8 handler[0xe0];         // 0x000
    be<u64> thread;           // 0x0e0
    ps3::sys_lwcond_t wake;   // 0x0e8
    ps3::sys_lwmutex_t lock;  // 0x0f0
    ps3::sys_lwmutex_t lock2; // 0x108
    bep<u8> buffer;           // 0x120
    bep<u8> decode_src;       // 0x124
    u8 _128;
    u8 skip_mc_vol_atten;     // 0x129
    u8 _12a[2];
    be<u32> flags;            // 0x12c
    be<u32> burst_bytes;      // 0x130
    be<u32> pending;          // 0x134
    be<u32> buffer_size;      // 0x138
    be<u32> buf_span;         // 0x13c
    be<u32> read_pos;         // 0x140
    be<u32> _144;             // 0x144
    be<u32> write_pos;        // 0x148
    be<u32> decode_pos;       // 0x14c
    be<u32> prev_write;       // 0x150
    be<u32> byte_pos;         // 0x154
    be<u32> file_end[17];     // 0x158
    be<u32> seek_aligned;     // 0x19c
    be<u32> prev_format;      // 0x1a0
    be<u32> prev_rate;        // 0x1a4
    be<u32> prev_channels;    // 0x1a8
    be<u32> pad_accum;        // 0x1ac
    be<u32> state;            // 0x1b0
    be<u32> thread_running;   // 0x1b4
    be<u32> _1b8;             // 0x1b8
    be<u32> quit;             // 0x1bc
    be<u32> _1c0;             // 0x1c0
    be<s32> voices[8];        // 0x1c4
    be<u32> current_file;     // 0x1e4
    be<u32> file_count;       // 0x1e8
    be<u32> file_sel;         // 0x1ec
    be<f32> rate;             // 0x1f0
    be<f32> gains[8];         // 0x1f4
    be<u32> sync_handle;      // 0x214
    be<u32> sync_flags;       // 0x218
    be<u32> sync_align;       // 0x21c
    QueuedFile files[17];     // 0x220
};
static_assert(sizeof(Stream) == 0x35a8);
GOWC_OFFSET(Stream, files, 0x220);
GOWC_OFFSET(Stream, skip_mc_vol_atten, 0x129);
GOWC_OFFSET(Stream, flags, 0x12c);
GOWC_OFFSET(Stream, decode_src, 0x124);
GOWC_OFFSET(Stream, buf_span, 0x13c);
GOWC_OFFSET(Stream, read_pos, 0x140);
GOWC_OFFSET(Stream, write_pos, 0x148);
GOWC_OFFSET(Stream, decode_pos, 0x14c);
GOWC_OFFSET(Stream, byte_pos, 0x154);
GOWC_OFFSET(Stream, file_end, 0x158);
GOWC_OFFSET(Stream, seek_aligned, 0x19c);
GOWC_OFFSET(Stream, state, 0x1b0);
GOWC_OFFSET(Stream, rate, 0x1f0);
GOWC_OFFSET(Stream, gains, 0x1f4);
GOWC_OFFSET(Stream, sync_handle, 0x214);

struct Globals {
    bep<FileIo> io;               // 0x00
    bep<Stream> streams;          // 0x04
    be<s32> stream_count;         // 0x08
    be<u32> single_thread;        // 0x0c
    be<u32> flag_4;               // 0x10
    be<u32> flag_2;               // 0x14
    be<u32> multichannel_mask;    // 0x18
    be<u32> multichannel_size;    // 0x1c
    be<u32> multichannel_count;   // 0x20
    be<u32> mp3_mask;             // 0x24
    be<u32> mp3_count;            // 0x28
    be<u32> extra_size;           // 0x2c
    be<u32> extra_count;          // 0x30
    bep<u8> multichannel_buffers; // 0x34
    bep<u8> mp3_buffers;          // 0x38
    bep<u8> extra_buffers;        // 0x3c
    bep<u8> extra_slots;          // 0x40
    be<u32> _44;
};
extern Globals g_stream;

void* alloc_aligned(u32 size, u32 align, u32 use);   // 0x3efdb8
void free_aligned(void* p);                          // 0x3efe78
u8* alloc_multichannel();                            // 0x3efec0
void free_multichannel(u8* p);                       // 0x3eff58
u8* alloc_mp3();                                     // 0x3effd8
void free_mp3(u8* p);                                // 0x3f0068
void release_memory();                               // 0x3f00e0
s32 stream_index_ready(s32 index);                   // 0x3f0140
void volume_changed_nop(Handler* h);                 // 0x3f0190
be<u32>* handler_type_version();                     // 0x3f0198
u32 handler_type_version_value();                    // 0x3f01a0
s64 stub_neg1();                                     // 0x3f01b0
void stub_nop();                                     // 0x3f01b8
s32 set_file_io(const FileIo* io);                   // 0x3f01c0
s32 file_flag_300(u32 handle);                       // 0x3f0240
s32 copy_gains(u32 handle, s32 count, be<f32>* out); // 0x3f0290
s32 buffer_progress(u32 handle, f32* remain_frac, f32* avail_frac, s32* remain, s32* avail);  // 0x3f0320
s32 file_field_150(u32 handle);                      // 0x3f0438
s32 handle_ok(u32 handle);                           // 0x3f0488
s32 get_1b8(u32 handle);                             // 0x3f04c8
s32 handle_stream_ready(u32 handle);                 // 0x3f0500
s32 query_file_info(u32 handle, be<u32>* out);       // 0x3f0588
s32 align_seek(u32 handle, u32 pos);                 // 0x3f07f8
s32 queue_depth(u32 handle);                         // 0x3f08b8
f32 play_time_sec(u32 handle);                       // 0x3f09a0
u32 play_time_1024(u32 handle);                      // 0x3f0ac8
f32 remain_time_sec(u32 handle);                     // 0x3f0b00
u32 remain_time_1024(u32 handle);                    // 0x3f0ca0
f32 duration_sec(u32 handle);                        // 0x3f0cd8
u32 duration_1024(u32 handle);                       // 0x3f0e28
void set_rate(u32 handle, f32 rate);                 // 0x3f0e60
s32 service_update(u32 handle, s32 mode);            // 0x3f0ed8
void set_fx(u32 handle, const be<f32>* fx);          // 0x3f1060
void set_vol_pan(u32 handle, s32 vol, s32 pan, s32 x);  // 0x3f1250
s32 set_track_gains(u32 handle, s32 count, be<f32>* gains);  // 0x3f1448
void default_stream_params(::gowc::snd::StreamParams* p);  // 0x3f1768
void detach_from_parent(Handler* h);                 // 0x3f1870
void detach_from_parent_locked(u32 unused, Handler* h);  // 0x3f1a18
s32 update(Handler* h);                              // 0x3f1ac8
Handler* lookup(u32 handle);                         // 0x3f1db0
void wait_index_idle(s32 index);                     // 0x3f1e60
void stop_all_streams();                             // 0x3f1f00
s32 shutdown();                                      // 0x3f2008
void wait_handle_idle(u32 handle);                   // 0x3f2158
void set_loop_count(u32 handle, s32 count);          // 0x3f21e8
void pause(Handler* h, s32 paused);                  // 0x3f2328
void stop(Handler* h, s32 immediate);                // 0x3f2520
s32 buffer_looping(Stream* s, StreamParams* p);      // 0x3f26f8
void setup_stream_file(Stream* s, StreamParams* p);  // 0x3f2b10
u32 start_stream(StreamParams* p);                   // 0x3f3450
u32 start_args(u32 a, u32 b, s32 vol, s32 pan, s32 vol_group, u32 e4, u32 flags,
               u32 sync);                            // 0x3f3828
u32 start_args_sync(u32 a, u32 b, s32 vol, s32 pan, s32 vol_group, u32 flags,
                    u32 sync);                       // 0x3f3900
u32 start_args_nosync(u32 a, u32 b, s32 vol, s32 pan, s32 vol_group, u32 e4,
                      u32 flags);                    // 0x3f3910
u32 start_args_nosync_e0(u32 a, u32 b, s32 vol, s32 pan, s32 vol_group,
                         u32 flags);                 // 0x3f39d8
u32 start_args_marked(u32 a, u32 b, s32 ec, s32 vol, s32 pan, s32 vol_group, u32 e4,
                      u32 flags);                    // 0x3f39e8
u32 start_args_marked_e0(u32 a, u32 b, s32 ec, s32 vol, s32 pan, s32 vol_group,
                         u32 flags);                 // 0x3f3ac8
void copy_bytes_rev(const void* src, void* dst, s32 n);  // 0x3f4278
u32 bswap_u32(u32 v);                                // 0x3f42b8
u32 bswap_u32_alt(u32 v);                            // 0x3f4300
u16 bswap_u16(u16 v);                                // 0x3f4348
s16 bswap_s16(s16 v);                                // 0x3f4390
s32 fourcc_eq(const void* a, const void* b);         // 0x3f43d8
s32 find_riff_chunk(const char* fourcc, u32 fd, FileIo* io, u32 user);  // 0x3f4430
void decode_pcm16(Stream* s, QueuedFile* qf, u32 nbytes); // 0x3f45c0
void decode_bytes(Stream* s, QueuedFile* qf, u32 nbytes); // 0x3f4860
void seek_pcm(f32 sec, QueuedFile* qf);               // 0x3f4ac0
void seek_vag(f32 sec, QueuedFile* qf);               // 0x3f4bf0
s32 dec_open_nop();                                  // 0x3f4d60
s32 dec_open_nop2();                                 // 0x3f4d68
s32 dec_open_mem(u32 base, s32* out);                // 0x3f4d70
s32 dec_read_nop();                                  // 0x3f4df0
s32 dec_seek_mem(u32 h, s64 off, s32 whence);        // 0x3f4df8
s32 dec_tell_nop();                                  // 0x3f4ea0
s32 dec_close_mem(u32 h);                            // 0x3f4ea8
s32 dec_ok();                                        // 0x3f4ed0
s32 dec_read_mem(u32 h, void* dst, u32 nbytes, s32* got);  // 0x3f6c48
s32 open_xvag(Stream* s, QueuedFile* qf);            // 0x3f4f00
s32 open_vag(Stream* s, QueuedFile* qf);             // 0x3f5200
s32 open_wav(Stream* s, QueuedFile* qf);             // 0x3f53c8
void decode_playback_buf(Stream* s, QueuedFile* qf, u32 buf_off, u32 nbytes);  // 0x3f5780
u8* alloc_extra_slot(Stream* s);                     // 0x3f5840
s32 loop_seek(Stream* s, QueuedFile* qf);            // 0x3f5948
s32 open_mid(Stream* s, QueuedFile* qf);             // 0x3f5a78
s32 open_xvag_chunks(Stream* s, QueuedFile* qf);     // 0x3f5c78
s32 open_by_magic(Stream* s, QueuedFile* qf);        // 0x3f6498
void zero_ring(Stream* s, QueuedFile* qf, u32 nbytes);  // 0x3f6740
s32 open_queued_file(Stream* s);                     // 0x3f6878
void copy_blocks_to_ring(Stream* s, QueuedFile* qf, u32 nbytes);  // 0x3f6d10
void set_xvag_chunk_plugin(const char* fourcc, u32 fnp, u32 arg);  // 0x3f6f18
void release_stream_voices(Stream* s);               // 0x3f6f58
void close_or_advance_file(Stream* s);               // 0x3f7028
s32 fill_stream(Stream* s);                          // 0x3f7208
s32 start_stream_voices(Stream* s);                  // 0x3f7c90
void key_off_stream_voices(Stream* s);               // 0x3f7c40
s32 default_params(Params* p);                       // 0x3f17f8
void log(s32 level, const char* fmt, ...);           // 0x3f2170
s32 init(s32 handle_count, u32 buffer_size, Params* p);   // 0x3f3fd8

}
