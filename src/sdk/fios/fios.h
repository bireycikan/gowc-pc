#pragma once
#include "gowc/types.h"

namespace gowc::fios {

enum : s32 {
    kErrOk = 0,
    kErrRetry = s32(0x80010701),
    kErrTimeout = s32(0x80010704),
    kErrNotFound = s32(0x80010705),
    kErrBadHandle = s32(0x80010706),
    kErrBadParam = s32(0x80010707),
    kErrCancelled = s32(0x80010708),
    kErrEof = s32(0x80010709),
    kErrNoMem = s32(0x8001070a),
    kErrBadOffset = s32(0x8001070b),
    kErrAccess = s32(0x8001070e),
    kErrReadOnly = s32(0x80010710),
    kErrMedia = s32(0x80010713),
};

enum : u32 {
    kO_RDONLY = 1, kO_WRONLY = 2, kO_RDWR = 3, kO_CREAT = 4, kO_TRUNC = 8, kO_APPEND = 0x10,
    kO_NOPOOL = 0x80,
};
enum : s32 { kSEEK_SET = 0, kSEEK_CUR = 1, kSEEK_END = 2 };
enum : s32 { kOpEventComplete = 1 };
enum : u32 { kStatFull = 1, kStatFileSize = 3, kStatFileExists = 4, kStatDirExists = 5, kStatItemExists = 6 };

struct allocator;
struct AllocatorVt {
    void* (*allocate)(allocator* self, u32 size, u32 flags, const char* file, s32 line);           // 0x00
    void (*deallocate)(allocator* self, void* p, u32 flags, const char* file, s32 line);           // 0x04
    void* (*reallocate)(allocator* self, void* p, u32 size, u32 flags, const char* file, s32 line);  // 0x08
    void (*dtor)(allocator* self);                                                                 // 0x0c
    void (*destroy)(allocator* self);                                                              // 0x10
};
struct allocator {
    bep<const AllocatorVt> vt;
};

struct decompress_request {          // 0x2c
    bep<allocator> alloc;            // 0x00
    be<u32> _04, _08;                // 0x04
    bep<const u8> src;               // 0x0c
    be<u32> src_size;                // 0x10
    bep<u8> dst;                     // 0x14
    be<u32> dst_size;                // 0x18
    bep<u8> dst_part;                // 0x1c
    be<u32> part_offset;             // 0x20
    be<u32> part_size;               // 0x24
    be<u32> busy;                    // 0x28
};
GOWC_SIZE(decompress_request, 0x2c);
struct decompressor;
struct DecompressorVt {
    void (*dtor)(decompressor* self);                                        // 0x00
    void (*destroy)(decompressor* self);                                     // 0x04
    s32 (*decompress)(decompressor* self, decompress_request* r);           // 0x08
    void* (*start)(decompressor* self, decompress_request* r);              // 0x0c
    bool (*is_done)(decompressor* self, void* job);                          // 0x10
    s32 (*wait)(decompressor* self, void* job, be<u32>* out_size);           // 0x14
};
struct decompressor {
    bep<const DecompressorVt> vt;    // 0x00
    be<u32> type;                    // 0x04
    be<u32> max_block;               // 0x08
    be<u32> max_compressed;          // 0x0c
    be<u64> caps;                    // 0x10
};
GOWC_OFFSET(decompressor, caps, 0x10);

struct fios_parameters_t {
    be<u32> size;                    // 0x00
    be<u32> version;                 // 0x04
    bep<allocator> alloc;            // 0x08
    u8 shared_paths;                 // 0x0c
    u8 _0d;
    be<u16> max_path;                // 0x0e
    bep<void> platform;              // 0x10
    be<u32> thread_params[11];       // 0x14
};
GOWC_SIZE(fios_parameters_t, 0x40);

struct scheduler;
struct filehandle;
struct op;
using callback_proc = s32(void* context, op* o, s32 event, void* param);

struct opattr_t {
    be<s64> deadline;                // 0x00
    s8 priority;                     // 0x08
    u8 _09[3];
    bfn<callback_proc> callback;     // 0x0c
    bep<void> callback_context;      // 0x10
    be<u32> opflags;                 // 0x14
    be<u32> user_tag;                // 0x18
    bep<void> user_ptr;              // 0x1c
    bep<void> license;               // 0x20
    be<u32> _24;
};
GOWC_SIZE(opattr_t, 0x28);

struct op {                          // 0xe0
    bep<op> next;                    // 0x00
    be<u32> _04;
    opattr_t attr;                   // 0x08
    be<u32> state;                   // 0x30
    bep<char> path;                  // 0x34
    be<u32> path_hash;               // 0x38
    be<u32> serial;                  // 0x3c
    be<u32> type;                    // 0x40
    be<s32> err;                     // 0x44
    be<u32> _48;                     // 0x48
    be<u32> _4c;                     // 0x4c
    u8 _50[0x20];                    // 0x50
    be<s64> pos;                     // 0x70
    be<s64> remaining;               // 0x78
    u8* cursor;                      // 0x80
    be<u32> _88;
    be<u16> mode;                    // 0x8c
    be<u16> _8e;
    be<u32> done;                    // 0x90
    bep<scheduler> sched;            // 0x94
    bep<filehandle> fh;              // 0x98
    be<u32> _9c;
    be<s64> requested;               // 0xa0
    be<s64> fulfilled;               // 0xa8
    be<s64> offset;                  // 0xb0
    be<u32> _b8;                     // 0xb8
    be<u32> _bc;
    void* result;                    // 0xc0
    be<u32> action;                  // 0xc8
    be<s32> err_override;            // 0xcc
    be<u32> pc_flags;                // 0xd0
    be<u32> magic[2];                // 0xd4
    be<u32> _dc;
};
GOWC_OFFSET(op, attr, 0x08);
GOWC_OFFSET(op, err, 0x44);
GOWC_OFFSET(op, done, 0x90);
GOWC_OFFSET(op, fulfilled, 0xa8);
GOWC_OFFSET(op, action, 0xc8);
GOWC_OFFSET(op, magic, 0xd4);
GOWC_OFFSET(op, err_override, 0xcc);
GOWC_SIZE(op, 0xe0);

struct filehandle {                  // 0x58
    be<u32> magic[2];                // 0x00
    bep<scheduler> sched;            // 0x08
    bep<filehandle> next;            // 0x0c
    be<s32> media_fd;                // 0x10
    be<u32> archive;                 // 0x14
    be<u32> entry;                   // 0x18
    be<u32> _1c;
    be<u64> _20;
    be<u32> opened;                  // 0x28
    be<u32> _2c;
    bep<char> path;                  // 0x30
    be<u32> path_hash;               // 0x34
    be<s64> _38;
    be<s64> pos;                     // 0x40
    be<s64> size;                    // 0x48
    be<u32> flags;                   // 0x50
    be<u32> busy;                    // 0x54
};
GOWC_OFFSET(filehandle, pos, 0x40);
GOWC_OFFSET(filehandle, size, 0x48);
GOWC_SIZE(filehandle, 0x58);

struct media;
struct MediaRequest;
struct MediaVt {
    void (*dtor)(media* self);                        // 0x00
    void (*destroy)(media* self);                     // 0x04
    void (*execute)(media* self, MediaRequest* r);
};
struct media {
    bep<const MediaVt> vt;           // 0x00
    be<u32> magic[2];                // 0x04
    bep<scheduler> sched;            // 0x0c
    bep<media> lower;                // 0x10
    bep<media> upper;                // 0x14
    u8 _18[8];
};
GOWC_SIZE(media, 0x20);

struct ps3media : media {
    char root[0x100];                // 0x20
    void* impl;                      // 0x120
};
struct dearchiver : media {
    be<u32> n_decompressors;         // 0x20
    bep<decompressor> decompressors[8];   // 0x24
    be<u32> n_extensions;            // 0x44
    bep<const char> extensions[8];   // 0x48
    be<u32> _68;
    u8 _6c;
    u8 _6d[3];
    void* impl;                      // 0x70
};
static_assert(sizeof(ps3media) <= 0x3f0 && sizeof(dearchiver) <= 0xba8);

struct scheduler_attr_t {
    bep<allocator> alloc;            // 0x00
    be<u32> _04;
};

void FIOSInit(const fios_parameters_t* params);                       // 0x248938
void FIOSTerminate();                                                 // 0x248858
void* allocate(u32 size, u32 flags, u32 align_log2);                  // 0x23fc20
void deallocate(void* p, u32 flags, u32 align_log2);                  // 0x23fb18

scheduler* scheduler_create_for_media(media* m, const scheduler_attr_t* attr);   // 0x24d7d0
void scheduler_destroy(scheduler* s);                                 // 0x2537e0
void scheduler_set_default(scheduler* s);                             // 0x24caf0
op* scheduler_open_file(scheduler* s, const opattr_t* attr, const char* path, u32 flags,
                        bep<filehandle>* pfh);                         // 0x2524e0
op* scheduler_close_file(scheduler* s, const opattr_t* attr, filehandle* fh);   // 0x252014
op* scheduler_read_file(scheduler* s, const opattr_t* attr, filehandle* fh, void* buf, s64 size,
                        s64 offset);                                   // 0x254b68
op* scheduler_stat_op(scheduler* s, const opattr_t* attr, const char* path, void* result, u32 kind);  // 0x2513ac
s32 scheduler_seek_file_sync(scheduler* s, const opattr_t* attr, filehandle* fh, s64 offset, u8 whence,
                             be<s64>* result);                         // 0x24cb44
void scheduler_delete_op(scheduler* s, op* o);                         // 0x24fdc0
s32 op_wait_multiple(u32 count, bep<op>* ops, s64 deadline);           // 0x24b578
s32 op_sync_wait(op* o, be<s64>* bytes);                               // 0x24b744

void static_init();
void static_term();

void ps3media_construct(ps3media* m, const char* root);                // 0x255bc0
void dearchiver_construct(dearchiver* d, media* lower, decompressor* dec, u32 arg4, u8 arg5,
                          const char* extension);                      // 0x240ed0

}

// @lib gow1 0023fae0 fios @lib gow2 002fa4b0 fios
// @lib gow1 0023fafc FIOS @lib gow2 002fa4cc FIOS
// @lib gow1 0023fba8 FIOS @lib gow2 002fa578 FIOS
// @lib gow1 0023fbe4 FIOS @lib gow2 002fa5b4 FIOS
// @lib gow1 0023fcb4 deallocate @lib gow2 002fa684 deallocate
// @lib gow1 0023fd40 allocate @lib gow2 002fa710 allocate
// @lib gow1 0023fdd0 dearchiver @lib gow2 002fa7a0 dearchiver
// @lib gow1 0023fe94 dearchiver @lib gow2 002fa864 dearchiver
// @lib gow1 0023fed8 dearchiver @lib gow2 002fa8a8 dearchiver
// @lib gow1 0023ffa0 dearchiver @lib gow2 002fa970 dearchiver
// @lib gow1 00240100 dearchiver @lib gow2 002faad0 dearchiver
// @lib gow1 00240168 dearchiver @lib gow2 002fab38 dearchiver
// @lib gow1 00240280 dearchiver @lib gow2 002fac50 dearchiver
// @lib gow1 00240370 dearchiver @lib gow2 002fad40 dearchiver
// @lib gow1 00240510 dearchiver @lib gow2 002faee0 dearchiver
// @lib gow1 0024061c dearchiver @lib gow2 002fafec dearchiver
// @lib gow1 002407ec dearchiver @lib gow2 002fb1bc dearchiver
// @lib gow1 00240a64 dearchiver @lib gow2 002fb434 dearchiver
// @lib gow1 00240bb0 dearchiver @lib gow2 002fb580 dearchiver
// @lib gow1 00240d40 dearchiver @lib gow2 002fb710 dearchiver
// @lib gow1 00241054 dearchiver @lib gow2 002fba24 dearchiver
// @lib gow1 002411d8 dearchiver @lib gow2 002fbba8 dearchiver
// @lib gow1 00241378 dearchiver @lib gow2 002fbd48 dearchiver
// @lib gow1 00241518 dearchiver @lib gow2 002fbee8 dearchiver
// @lib gow1 002415e4 dearchiver @lib gow2 002fbfb4 dearchiver
// @lib gow1 002418dc dearchiver @lib gow2 002fc2ac dearchiver
// @lib gow1 002419b0 dearchiver @lib gow2 002fc380 dearchiver
// @lib gow1 00241a88 dearchiver @lib gow2 002fc458 dearchiver
// @lib gow1 00241b58 dearchiver @lib gow2 002fc528 dearchiver
// @lib gow1 00241be0 dearchiver @lib gow2 002fc5b0 dearchiver
// @lib gow1 00241d20 dearchiver @lib gow2 002fc6f0 dearchiver
// @lib gow1 00241d9c dearchiver @lib gow2 002fc76c dearchiver
// @lib gow1 00241e98 dearchiver @lib gow2 002fc868 dearchiver
// @lib gow1 002420fc dearchiver @lib gow2 002fcacc dearchiver
// @lib gow1 002421ac dearchiver @lib gow2 002fcb7c dearchiver
// @lib gow1 002422a0 dearchiver @lib gow2 002fcc70 dearchiver
// @lib gow1 002423b4 dearchiver @lib gow2 002fcd84 dearchiver
// @lib gow1 002425cc dearchiver @lib gow2 002fcf9c dearchiver
// @lib gow1 002427e4 dearchiver @lib gow2 002fd1b4 dearchiver
// @lib gow1 00242e9c dearchiver @lib gow2 002fd86c dearchiver
// @lib gow1 0024310c dearchiver @lib gow2 002fdadc dearchiver
// @lib gow1 00243448 dearchiver @lib gow2 002fde18 dearchiver
// @lib gow1 002436a8 dearchiver @lib gow2 002fe078 dearchiver
// @lib gow1 00243824 dearchiver @lib gow2 002fe1f4 dearchiver
// @lib gow1 00244760 dearchiver @lib gow2 002ff130 dearchiver
// @lib gow1 00244bd4 dearchiver @lib gow2 002ff5a4 dearchiver
// @lib gow1 002450b8 dearchiver @lib gow2 002ffa88 dearchiver
// @lib gow1 002455c4 dearchiver @lib gow2 002fff94 dearchiver
// @lib gow1 00245dac dearchiver @lib gow2 0030077c dearchiver
// @lib gow1 00245f88 dearchiver @lib gow2 00300958 dearchiver
// @lib gow1 00246280 dearchiver @lib gow2 00300c50 dearchiver
// @lib gow1 00246564 dearchiver @lib gow2 00300f34 dearchiver
// @lib gow1 00246828 dearchiver @lib gow2 003011f8 dearchiver
// @lib gow1 00246a00 dearchiver @lib gow2 003013d0 dearchiver
// @lib gow1 00246d08 dearchiver @lib gow2 003016d8 dearchiver
// @lib gow1 00247340 dearchiver @lib gow2 00301d10 dearchiver
// @lib gow1 00247de4 dearchiver @lib gow2 003027b4 dearchiver
// @lib gow1 002483e0 FIOS @lib gow2 00302db0 FIOS
// @lib gow1 002483ec dearchiver @lib gow2 00302dbc dearchiver
// @lib gow1 002483f8 dearchiver @lib gow2 00302dc8 dearchiver
// @lib gow1 00248400 path @lib gow2 00302dd0 path
// @lib gow1 00248564 FIOS @lib gow2 00302f34 FIOS
// @lib gow1 00248618 FIOS @lib gow2 00302fe8 FIOS
// @lib gow1 00248650 FIOS @lib gow2 00303020 FIOS
// @lib gow1 00248724 FIOS @lib gow2 003030f4 FIOS
// @lib gow1 002487e0 bounded @lib gow2 003031b0 bounded
// @lib gow1 00248b60 FIOS @lib gow2 00303530 FIOS
// @lib gow1 00248c3c FIOS @lib gow2 0030360c FIOS
// @lib gow1 00248d0c FIOS @lib gow2 003036dc FIOS
// @lib gow1 00248e0c static @lib gow2 003037dc static
// @lib gow1 00248e6c media @lib gow2 0030383c media
// @lib gow1 00248edc media @lib gow2 003038ac media
// @lib gow1 00248fd4 media @lib gow2 003039a4 media
// @lib gow1 002491bc media @lib gow2 00303b8c media
// @lib gow1 002493a4 media @lib gow2 00303d74 media
// @lib gow1 002493fc media @lib gow2 00303dcc media
// @lib gow1 00249454 path @lib gow2 00303e24 path
// @lib gow1 00249654 media @lib gow2 00304024 media
// @lib gow1 0024979c media @lib gow2 0030416c media
// @lib gow1 00249824 media @lib gow2 003041f4 media
// @lib gow1 0024988c media @lib gow2 0030425c media
// @lib gow1 00249914 media @lib gow2 003042e4 media
// @lib gow1 002499b0 media @lib gow2 00304380 media
// @lib gow1 00249a58 media @lib gow2 00304428 media
// @lib gow1 00249ba0 media @lib gow2 00304570 media
// @lib gow1 00249c84 media @lib gow2 00304654 media
// @lib gow1 00249d88 media @lib gow2 00304758 media
// @lib gow1 00249f20 media @lib gow2 003048f0 media
// @lib gow1 0024a098 media @lib gow2 00304a68 media
// @lib gow1 0024a210 media @lib gow2 00304be0 media
// @lib gow1 0024a274 media @lib gow2 00304c44 media
// @lib gow1 0024a29c media @lib gow2 00304c6c media
// @lib gow1 0024a2c4 media @lib gow2 00304c94 media
// @lib gow1 0024a39c media @lib gow2 00304d6c media
// @lib gow1 0024a404 media @lib gow2 00304dd4 media
// @lib gow1 0024a470 media @lib gow2 00304e40 media
// @lib gow1 0024a4dc media @lib gow2 00304eac media
// @lib gow1 0024a5a0 media @lib gow2 00304f70 media
// @lib gow1 0024a71c media @lib gow2 003050ec media
// @lib gow1 0024a848 media @lib gow2 00305218 media
// @lib gow1 0024a8fc media @lib gow2 003052cc media
// @lib gow1 0024a970 media @lib gow2 00305340 media
// @lib gow1 0024ac44 static @lib gow2 00305614 static
// @lib gow1 0024ac80 op @lib gow2 00305650 op
// @lib gow1 0024acb4 opWait @lib gow2 00305684 opWait
// @lib gow1 0024adf4 op @lib gow2 003057c4 op
// @lib gow1 0024af74 opWait @lib gow2 00305944 opWait
// @lib gow1 0024b230 op @lib gow2 00305c00 op
// @lib gow1 0024b2a4 op @lib gow2 00305c74 op
// @lib gow1 0024b340 op @lib gow2 00305d10 op
// @lib gow1 0024b3b4 op @lib gow2 00305d84 op
// @lib gow1 0024b814 op @lib gow2 003061e4 op
// @lib gow1 0024b934 op @lib gow2 00306304 op
// @lib gow1 0024b988 op @lib gow2 00306358 op
// @lib gow1 0024b9e4 op @lib gow2 003063b4 op
// @lib gow1 0024ba2c op @lib gow2 003063fc op
// @lib gow1 0024bab8 op @lib gow2 00306488 op
// @lib gow1 0024bdc0 op @lib gow2 00306790 op
// @lib gow1 0024be18 op @lib gow2 003067e8 op
// @lib gow1 0024be5c op @lib gow2 0030682c op
// @lib gow1 0024bf3c op @lib gow2 0030690c op
// @lib gow1 0024bf6c path @lib gow2 0030693c path
// @lib gow1 0024c048 op @lib gow2 00306a18 op
// @lib gow1 0024c1cc path @lib gow2 00306b9c path
// @lib gow1 0024c3b0 op @lib gow2 00306d80 op
// @lib gow1 0024c434 path @lib gow2 00306e04 path
// @lib gow1 0024c6dc op @lib gow2 003070ac op
// @lib gow1 0024c7c0 scheduler @lib gow2 00307190 scheduler
// @lib gow1 0024c7e4 scheduler @lib gow2 003071b4 scheduler
// @lib gow1 0024c808 op @lib gow2 003071d8 op
// @lib gow1 0024c868 op @lib gow2 00307238 op
// @lib gow1 0024c87c op @lib gow2 0030724c op
// @lib gow1 0024c990 op
// @lib gow1 0024c9c0 op @lib gow2 00307390 op
// @lib gow1 0024ca48 op @lib gow2 00307418 op
// @lib gow1 0024ca78 op @lib gow2 00307448 op
// @lib gow1 0024cbf4 scheduler @lib gow2 003075c4 scheduler
// @lib gow1 0024cf34 scheduler @lib gow2 00307904 scheduler
// @lib gow1 0024d9f0 op @lib gow2 003083c0 op
// @lib gow1 0024da38 static @lib gow2 00308408 static
// @lib gow1 0024da74 scheduler @lib gow2 00308444 scheduler
// @lib gow1 0024dcc0 scheduler @lib gow2 00308690 scheduler
// @lib gow1 0024e168 scheduler @lib gow2 00308b38 scheduler
// @lib gow1 0024e394 scheduler @lib gow2 00308d64 scheduler
// @lib gow1 0024ec30 scheduler @lib gow2 00309600 scheduler
// @lib gow1 0024ed8c scheduler @lib gow2 0030975c scheduler
// @lib gow1 0024f408 scheduler @lib gow2 00309dd8 scheduler
// @lib gow1 0024f6d8 @lib gow2 0030a0a8 scheduler
// @lib gow1 0024fa00 scheduler @lib gow2 0030a3d0 scheduler
// @lib gow1 0024fd54 scheduler @lib gow2 0030a724 scheduler
// @lib gow1 0024ff38 scheduler @lib gow2 0030a908 scheduler
// @lib gow1 0024ffc0 scheduler @lib gow2 0030a990 scheduler
// @lib gow1 002502ec scheduler @lib gow2 0030acbc scheduler
// @lib gow1 002504bc scheduler @lib gow2 0030ae8c scheduler
// @lib gow1 00250620 scheduler @lib gow2 0030aff0 scheduler
// @lib gow1 0025080c scheduler @lib gow2 0030b1dc scheduler
// @lib gow1 00250970 scheduler @lib gow2 0030b340 scheduler
// @lib gow1 00250aa4 scheduler @lib gow2 0030b474 scheduler
// @lib gow1 00250b9c scheduler @lib gow2 0030b56c scheduler
// @lib gow1 00250d98 scheduler @lib gow2 0030b768 scheduler
// @lib gow1 00250ea8 scheduler @lib gow2 0030b878 scheduler
// @lib gow1 00250fb8 scheduler @lib gow2 0030b988 scheduler
// @lib gow1 002511a8 scheduler @lib gow2 0030bb78 scheduler
// @lib gow1 002515b8 scheduler @lib gow2 0030bf88 scheduler
// @lib gow1 00251760 scheduler @lib gow2 0030c130 scheduler
// @lib gow1 00251cb0 scheduler @lib gow2 0030c680 scheduler
// @lib gow1 00251dec scheduler @lib gow2 0030c7bc scheduler
// @lib gow1 00252204 scheduler @lib gow2 0030cbd4 scheduler
// @lib gow1 00252740 scheduler @lib gow2 0030d110 scheduler
// @lib gow1 00252c9c scheduler @lib gow2 0030d66c scheduler
// @lib gow1 00252cac scheduler @lib gow2 0030d67c scheduler
// @lib gow1 00252f80 scheduler @lib gow2 0030d950 scheduler
// @lib gow1 002530e4 scheduler @lib gow2 0030dab4 scheduler
// @lib gow1 00253748 scheduler @lib gow2 0030e118 scheduler
// @lib gow1 002539cc scheduler @lib gow2 0030e39c scheduler
// @lib gow1 00253ab0 scheduler @lib gow2 0030e480 scheduler
// @lib gow1 00253bfc scheduler @lib gow2 0030e5cc scheduler
// @lib gow1 00253cd0 scheduler @lib gow2 0030e6a0 scheduler
// @lib gow1 00254b60 scheduler @lib gow2 0030f530 scheduler
// @lib gow1 00254e70 scheduler @lib gow2 0030f840 scheduler
// @lib gow1 00254fa4 scheduler @lib gow2 0030f974 scheduler
// @lib gow1 00255608 scheduler @lib gow2 0030ffd8 scheduler
// @lib gow1 00255620 scheduler @lib gow2 0030fff0 scheduler
// @lib gow1 00255644 ps3media @lib gow2 00310014 ps3media
// @lib gow1 00255724 cellFs @lib gow2 003100f4 cellFs
// @lib gow1 002558a4 scheduler @lib gow2 00310274 scheduler
// @lib gow1 00255918 static @lib gow2 003102e8 static
// @lib gow1 002559d0 ps3media @lib gow2 003103a0 ps3media
// @lib gow1 00255a18 ps3media @lib gow2 003103e8 ps3media
// @lib gow1 00255a7c ps3media @lib gow2 0031044c ps3media
// @lib gow1 00255e3c ps3media @lib gow2 0031080c ps3media
// @lib gow1 002560b8 ps3media @lib gow2 00310a88 ps3media
// @lib gow1 0025619c ps3media @lib gow2 00310b6c ps3media
// @lib gow1 00256218 ps3media @lib gow2 00310be8 ps3media
// @lib gow1 0025677c ps3media @lib gow2 0031114c ps3media
// @lib gow1 002567ec ps3media @lib gow2 003111bc ps3media
// @lib gow1 00256da8 ps3media @lib gow2 00311778 ps3media
// @lib gow1 00258db8 ps3media @lib gow2 00313788 ps3media
// @lib gow1 00258dfc ps3media @lib gow2 003137cc ps3media
// @lib gow1 00258e10 ps3media @lib gow2 003137e0 ps3media
// @lib gow1 00258e30 ps3media @lib gow2 00313800 ps3media
// @lib gow1 00258f30 static @lib gow2 00313900 static
// @lib gow1 0025904c platform @lib gow2 00313a1c platform
// @lib gow1 002590c4 FIOS @lib gow2 00313a94 FIOS
// @lib gow1 0025910c rwlock @lib gow2 00313adc rwlock
// @lib gow1 002591b8 rwlock @lib gow2 00313b88 rwlock
// @lib gow1 00259268 rwlock @lib gow2 00313c38 rwlock
// @lib gow1 00259314 rwlock @lib gow2 00313ce4 rwlock
// @lib gow1 002593c4 thread @lib gow2 00313d94 thread
// @lib gow1 00259458 rwlock @lib gow2 00313e28 rwlock
// @lib gow1 002594fc thread @lib gow2 00313ecc thread
// @lib gow1 00259560 thread @lib gow2 00313f30 thread
// @lib gow1 002595c4 rwlock @lib gow2 00313f94 rwlock
// @lib gow1 002596b8 cond @lib gow2 00314088 cond
// @lib gow1 0025976c cond @lib gow2 0031413c cond
// @lib gow1 00259890 mutex @lib gow2 00314260 mutex
// @lib gow1 00259940 mutex @lib gow2 00314310 mutex
// @lib gow1 00259a48 mutex @lib gow2 00314418 mutex
// @lib gow1 00259b50 thread @lib gow2 00314520 thread
// @lib gow1 00259c24 thread @lib gow2 003145f4 thread
// @lib gow1 00259cf8 current @lib gow2 003146c8 current
// @lib gow1 00259d6c platform @lib gow2 0031473c platform
// @lib gow1 00259d94 platform @lib gow2 00314764 platform
// @lib gow1 00259de4 thread @lib gow2 003147b4 thread
// @lib gow1 00259edc platform @lib gow2 003148ac platform
// @lib gow1 00259fb4 platform @lib gow2 00314984 platform
// @lib gow1 0025a08c platform @lib gow2 00314a5c platform
// @lib gow1 0025a1b0 cond @lib gow2 00314b80 cond
// @lib gow1 0025a264 cond @lib gow2 00314c34 cond
// @lib gow1 0025a314 cond @lib gow2 00314ce4 cond
// @lib gow1 0025a3c4 mutex @lib gow2 00314d94 mutex
// @lib gow1 0025a47c mutex @lib gow2 00314e4c mutex
// @lib gow1 0025a538 mutex @lib gow2 00314f08 mutex
// @lib gow1 0025a5e8 cond @lib gow2 00314fb8 cond
// @lib gow1 0025a70c cond @lib gow2 003150dc cond
// @lib gow1 0025a868 rwlock @lib gow2 00315238 rwlock
// @lib gow1 0025a95c platform @lib gow2 0031532c platform
// @lib gow1 0025ab28 rwlock @lib gow2 003154f8 rwlock
// @lib gow1 0025abcc platform @lib gow2 0031559c platform
// @lib gow1 0025ad58 platform @lib gow2 00315728 platform
// @lib gow1 0025ae14 load @lib gow2 003157e4 load
// @lib gow1 0025af14 FIOS @lib gow2 003158e4 FIOS
// @lib gow1 0025af64 FIOS @lib gow2 00315934 FIOS
// @lib gow1 0025afbc FIOS @lib gow2 0031598c FIOS
// @lib gow1 0025bb08 FIOS @lib gow2 003164d8 FIOS
// @lib gow1 0025bb94 FIOS @lib gow2 00316564 FIOS
// @lib gow1 0025bb98 FIOS @lib gow2 00316568 FIOS
// @lib gow1 0025bb9c FIOS @lib gow2 0031656c FIOS
// @lib gow1 0025bd0c FIOS @lib gow2 003166dc FIOS
// @lib gow1 0025bdec FIOS @lib gow2 003167bc FIOS
// @lib gow1 0025becc FIOS @lib gow2 0031689c FIOS
// @lib gow1 0025bf24 FIOS @lib gow2 003168f4 FIOS
// @lib gow1 0025bf7c FIOS @lib gow2 0031694c FIOS
// @lib gow1 0025bfac FIOS @lib gow2 0031697c FIOS
// @lib gow1 0025bfdc FIOS @lib gow2 003169ac FIOS
// @lib gow1 0025c090 FIOS @lib gow2 00316a60 FIOS
// @lib gow1 0025c0c0 FIOS @lib gow2 00316a90 FIOS
// @lib gow1 0025c0f0 FIOS @lib gow2 00316ac0 FIOS
// @lib gow1 0025c160 FIOS @lib gow2 00316b30 FIOS
// @lib gow1 0025c3f0 FIOS @lib gow2 00316dc0 FIOS
// @lib gow1 0025c584 FIOS @lib gow2 00316f54 FIOS
// @lib gow1 0025c718 FIOS @lib gow2 003170e8 FIOS
// @lib gow1 0025c74c FIOS @lib gow2 0031711c FIOS
// @lib gow1 0025c778 FIOS @lib gow2 00317148 FIOS
// @lib gow1 0025c7d8 small
// @lib gow1 0025c808 small
// @lib gow1 0025c814 FIOS
// @lib gow1 0025c820 FIOS @lib gow2 003171f0 FIOS
// @lib gow1 0025c914 FIOS @lib gow2 003172e4 FIOS
// @lib gow1 0025c96c FIOS @lib gow2 0031733c FIOS
// @lib gow1 0025ca60 FIOS @lib gow2 00317430 FIOS
// @lib gow1 0025cb5c FIOS @lib gow2 0031752c FIOS
// @lib gow1 0025cbac FIOS @lib gow2 0031757c FIOS
// @lib gow1 0025cbb0 FIOS @lib gow2 00317580 FIOS
// @lib gow1 0025cbc0 scheduler @lib gow2 00317590 scheduler
// @lib gow1 0025cc18 cache @lib gow2 003175e8 cache
// @lib gow1 0025cdc8 scheduler @lib gow2 00317798 scheduler
// @lib gow1 0025cee4 scheduler @lib gow2 003178b4 scheduler
// @lib gow1 0025d0b0 scheduler @lib gow2 00317a80 scheduler
// @lib gow1 0025d174 scheduler @lib gow2 00317b44 scheduler
// @lib gow1 0025d340 scheduler @lib gow2 00317d10 scheduler
// @lib gow1 0025d3d8 scheduler @lib gow2 00317da8 scheduler
// @lib gow1 0025d4d8 scheduler @lib gow2 00317ea8 scheduler
// @lib gow1 0025d58c cache @lib gow2 00317f5c cache
// @lib gow1 0025d734 ramcache @lib gow2 00318104 ramcache
// @lib gow1 0025d7f0 ramcache @lib gow2 003181c0 ramcache
// @lib gow1 0025d8ac cache @lib gow2 0031827c cache
// @lib gow1 0025da54 scheduler @lib gow2 00318424 scheduler
// @lib gow1 0025db20 scheduler @lib gow2 003184f0 scheduler
// @lib gow1 0025dbd4 scheduler @lib gow2 003185a4 scheduler
// @lib gow1 0025ddc8 scheduler @lib gow2 00318798 scheduler
// @lib gow1 0025e048 scheduler @lib gow2 00318a18 scheduler
// @lib gow1 0025e208 scheduler @lib gow2 00318bd8 scheduler
// @lib gow1 0025e280 cache @lib gow2 00318c50 cache
// @lib gow1 0025e3c0 cache @lib gow2 00318d90 cache
// @lib gow1 0025e5c0 scheduler @lib gow2 00318f90 scheduler
// @lib gow1 0025e73c scheduler @lib gow2 0031910c scheduler
// @lib gow1 0025e814 cache @lib gow2 003191e4 cache
// @lib gow1 0025e94c RAM @lib gow2 0031931c RAM
// @lib gow1 0025ea38 RAM @lib gow2 00319408 RAM
// @lib gow1 0025eaec RAM @lib gow2 003194bc RAM
// @lib gow1 0025eba0 cache @lib gow2 00319570 cache
// @lib gow1 0025f1b8 cache @lib gow2 00319b88 cache
// @lib gow1 0025f458 cache @lib gow2 00319e28 cache
// @lib gow1 0025f8a4 @lib gow2 0031a274 cache
// @lib gow1 0025fbc0 cache @lib gow2 0031a590 cache
// @lib gow1 00260448 scheduler @lib gow2 0031ae18 scheduler
// @lib gow1 00260720 scheduler @lib gow2 0031b0f0 scheduler
// @lib gow1 002609f8 scheduler @lib gow2 0031b3c8 scheduler
// @lib gow1 00260ba8 scheduler @lib gow2 0031b578 scheduler
// @lib gow1 00260d68 scheduler @lib gow2 0031b738 scheduler
// @lib gow1 00260f28 scheduler @lib gow2 0031b8f8 scheduler
// @lib gow1 00261400 scheduler @lib gow2 0031bdd0 scheduler
// @lib gow1 002623b8 scheduler @lib gow2 0031cd88 scheduler
// @lib gow1 002626f0 scheduler @lib gow2 0031d0c0 scheduler
// @lib gow1 00262d1c scheduler @lib gow2 0031d6ec scheduler
// @lib gow1 002640ac filehandle @lib gow2 0031ea7c filehandle
// @lib gow1 0026410c filehandle @lib gow2 0031eadc filehandle
// @lib gow1 002641ec filehandle @lib gow2 0031ebbc filehandle
// @lib gow1 002642cc filehandle @lib gow2 0031ec9c filehandle
// @lib gow1 00264360 filehandle @lib gow2 0031ed30 filehandle
// @lib gow1 002644a8 filehandle @lib gow2 0031ee78 filehandle
// @lib gow1 003fa788 isFiosObject @lib gow2 00464a58 isFiosObject
// @lib gow1 003fa7b0 media @lib gow2 00464a80 media
// @lib gow1 003fa80c media @lib gow2 00464adc media
// @lib gow1 003fa874 media @lib gow2 00464b44 media
// @lib gow1 003fa8c4 media @lib gow2 00464b94 media
// @lib gow1 003fa924 isValidMedia @lib gow2 00464bf4 isValidMedia
// @lib gow1 003fa94c isValidOp @lib gow2 00464c1c isValidOp
// @lib gow1 003fa974 isValidFilehandle @lib gow2 00464c44 isValidFilehandle
// @lib gow1 003fa99c isValidScheduler @lib gow2 00464c6c isValidScheduler
// @lib gow1 003fa9c4 isValidRwlock @lib gow2 00464c94 isValidRwlock
// @lib gow1 003fa9ec isValidCond @lib gow2 00464cbc isValidCond
// @lib gow1 003faa14 isValidMutex @lib gow2 00464ce4 isValidMutex
// @lib gow1 003faa3c isValidThread @lib gow2 00464d0c isValidThread
// @lib gow1 003faa64 cache @lib gow2 00464d34 cache
// @lib gow1 003faab0 cache @lib gow2 00464d80 cache
// @lib gow1 003faab4 cache @lib gow2 00464d84 cache
// @lib gow1 003faab8 cache @lib gow2 00464d88 cache
