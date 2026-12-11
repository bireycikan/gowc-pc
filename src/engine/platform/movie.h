#pragma once
#include "gowc/game.h"
#include "gowc/types.h"
#include "gow1/platform/media.h"
#include "sdk/ps3_api.h"

namespace gowc::mem { struct Heap; }

namespace gowc::media {

struct MovieAu {
    be<u32> addr;   // 0x00
    be<u32> size;   // 0x04
    be<u32> end;    // 0x08
};

struct MovieListEntry2 {
    be<u32> hash;   // 0x00
    u8 mode;        // 0x04
    u8 _05[2];
    u8 flag;        // 0x07
};

struct MoviePlayer {
    be<u32> aus_done;              // 0x000
    be<u32> ring_free_end;         // 0x004
    MovieAu aus[128];              // 0x008
    be<u32> pictures_out;          // 0x608
    u8 seq_done;                   // 0x60c
    u8 _60d[3];
    be<s32> error;                 // 0x610
#if GOWC_GAME == 2
    bep<MovieListEntry2> list;
    be<u32> list_count;
#endif
    be<s32> stage;                 // 0x614 / 0x61c
    be<u32> read_total;            // 0x618 / 0x620
    u8 skippable;                  // 0x61c / 0x624
    u8 skip_requested;             // 0x61d / 0x625
    u8 _61e[2];
    File file;                     // 0x620 / 0x628
    u8 read_pending;               // 0x638 / 0x640
    u8 _639[3];
    be<u32> read_size;             // 0x63c / 0x644
    be<u32> buf_fill;              // 0x640 / 0x648
    be<u32> file_size;             // 0x644 / 0x64c
    be<u32> parse_pos;             // 0x648 / 0x650
    bep<u8> buf;                   // 0x64c / 0x654
    be<u32> ring_pos;              // 0x650 / 0x658
    bep<u8> ring;                  // 0x654 / 0x65c
    be<u32> au_count;              // 0x658 / 0x660
    be<u32> vdec;                  // 0x65c / 0x664
    be<u32> consumed;              // 0x660 / 0x668
    char name[0x80];               // 0x664 / 0x66c
    be<u32> _6e4;                  // 0x6e4 / 0x6ec
    be<u32> _6e8;                  // 0x6e8 / 0x6f0
    be<u32> _6ec;                  // 0x6ec / 0x6f4
    be<u32> _6f0;                  // 0x6f0 / 0x6f8
    u8 _6f4[0x08];                 // 0x6f4 / 0x6fc
    be<u32> _6fc;                  // 0x6fc / 0x704
    be<u32> _700;                  // 0x700 / 0x708
    bep<mem::Heap> heap;           // 0x704 / 0x70c
    be<u32> go;                    // 0x708 / 0x710
    be<u32> fade_groups;           // 0x70c / 0x714
    u8 run_now;                    // 0x710 / 0x718
    u8 _711[3];
    be<u32> sound;                 // 0x714 / 0x71c
    bep<u8> buf_block;             // 0x718 / 0x720
    bep<u8> vdec_mem;              // 0x71c / 0x724
    bep<u8> ring_block;            // 0x720 / 0x728
#if GOWC_GAME == 1
    u8 no_video;                   // 0x724
    u8 no_sound;                   // 0x725
    u8 _726[2];
    ps3::CellVdecAttr attr;        // 0x728
    ps3::CellVdecTypeEx type;      // 0x738
    be<u32> _744;
    be<u64> start_time;            // 0x748
    be<u32> shown;                 // 0x750
    be<u32> last_wanted;           // 0x754
    be<u32> wanted;                // 0x758
    be<f32> sound_time;            // 0x75c
    be<f32> time;                  // 0x760
    be<f32> fps;                   // 0x764
    u8 color_set;                  // 0x768
    u8 _769[7];
    be<f32> color[4];              // 0x770
    u8 narrow;                     // 0x780
    u8 _781[3];
    be<u32> open_flags;            // 0x784
    ps3::CellVdecMpeg2SpecificInfo mpeg2;   // 0x788
#else
    be<u32> _72c;                  // 0x72c
    char next_name[0x10];          // 0x730
    be<u32> open_flags;            // 0x740
    u8 no_video;                   // 0x744
    u8 narrow;                     // 0x745
    u8 no_sound;                   // 0x746
    u8 _747;
    ps3::CellVdecTypeEx type;      // 0x748
    ps3::CellVdecMpeg2SpecificInfo mpeg2;   // 0x754
    ps3::CellVdecAttr attr;        // 0x75c
    be<u32> wanted;                // 0x76c
    be<u32> last_wanted;           // 0x770
    be<f32> sound_time;            // 0x774
    be<f32> time;                  // 0x778
    be<f32> fps;                   // 0x77c
    be<u32> shown;                 // 0x780
    be<u32> _784;
    be<u64> start_time;            // 0x788
    u8 color_set;                  // 0x790
    u8 _791[7];
    be<f32> color[4];              // 0x798
#endif
};
GOWC_OFFSET(MoviePlayer, pictures_out, 0x608);
GOWC_OFFSET(MoviePlayer, stage, GOWC_PICK(0x614, 0x61c));
GOWC_OFFSET(MoviePlayer, file, GOWC_PICK(0x620, 0x628));
GOWC_OFFSET(MoviePlayer, name, GOWC_PICK(0x664, 0x66c));
GOWC_OFFSET(MoviePlayer, heap, GOWC_PICK(0x704, 0x70c));
GOWC_OFFSET(MoviePlayer, ring_block, GOWC_PICK(0x720, 0x728));
GOWC_OFFSET(MoviePlayer, attr, GOWC_PICK(0x728, 0x75c));
GOWC_OFFSET(MoviePlayer, type, GOWC_PICK(0x738, 0x748));
GOWC_OFFSET(MoviePlayer, start_time, GOWC_PICK(0x748, 0x788));
GOWC_OFFSET(MoviePlayer, shown, GOWC_PICK(0x750, 0x780));
GOWC_OFFSET(MoviePlayer, color, GOWC_PICK(0x770, 0x798));
GOWC_OFFSET(MoviePlayer, open_flags, GOWC_PICK(0x784, 0x740));
GOWC_OFFSET(MoviePlayer, mpeg2, GOWC_PICK(0x788, 0x754));
GOWC_SIZE(MoviePlayer, GOWC_PICK(0x790, 0x7a8));

extern MoviePlayer g_movie;

u32 movie_vdec_message(u32 handle, u32 type, s32 data, void* arg);
void movie_read();
void movie_split();
#if GOWC_GAME == 2
void movie_start2(const char* name, u32 heap, u32 groups, u32 widescreen, u32 unused);
void movie_frame2();
#endif

}

namespace gowc::render { struct Texture; }
namespace gowc::media {
render::Texture* movie_texture_create(s32 width, s32 height);
}
