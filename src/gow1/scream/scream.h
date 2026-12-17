#pragma once
#include <cstdarg>
#include <utility>

#include "gowc/types.h"

namespace gowc::snd {

template <class F>
struct fnp {
    be<u32> addr;
    fnp() = default;
    fnp(std::nullptr_t) : addr(0) {}
    fnp(F* f) : addr(to_addr(f)) {}
    fnp& operator=(F* f) { addr = to_addr(f); return *this; }
    F* get() const { return reinterpret_cast<F*>(static_cast<std::uintptr_t>(u32(addr))); }
    explicit operator bool() const { return u32(addr) != 0; }
    template <class... A>
    decltype(auto) operator()(A&&... a) const { return get()(std::forward<A>(a)...); }
    static u32 to_addr(F* f) {
        auto v = reinterpret_cast<std::uintptr_t>(f);
        if (v >> 32) fatal_pointer_above_4g(reinterpret_cast<const void*>(v));
        return static_cast<u32>(v);
    }
};
static_assert(sizeof(fnp<void()>) == 4);

enum HandlerKind : u32 {
    kHandlerBasic = 0,
    kHandlerMidi = 1,
    kHandlerAme = 2,
    kHandlerAmeSubStream = 3,
    kHandlerVagStream = 4,
    kHandlerBlock = 5,
};
constexpr u32 kHandleActive = 0x80000000u;
inline u32 handle_kind(u32 handle) { return (handle >> 24) & 0x1f; }
inline u32 handle_slot(u32 handle) { return (handle >> 16) & 0xff; }

constexpr int kNumVoices = 0xc0;
struct VoiceFlags {
    be<u32> bits[6];
};
GOWC_SIZE(VoiceFlags, 0x18);

struct Effect;
struct SFX;
struct SFXBlock;
struct Handler;

struct Effect {
    be<u32> flags;          // 0x00
    be<s32> _04;            // 0x04
    be<s32> _08;            // 0x08
    bep<Effect> next;       // 0x0c
    fnp<s32(Effect*, Handler*)> callback;   // 0x10
    be<s32> _14;            // 0x14
    be<s32> _18;            // 0x18
    be<s32> _1c;            // 0x1c
    be<s32> _20;            // 0x20
};
GOWC_SIZE(Effect, 0x24);

struct Handler {
    be<u32> handle;           // 0x00
    be<u32> data;             // 0x04
    bep<Effect> effects;      // 0x08
    be<s16> sound_vol;        // 0x0c
    be<s16> _0e;              // 0x0e
    be<s16> _10;              // 0x10
    be<s16> sound_pan;        // 0x12
    be<s16> _14;              // 0x14
    be<s16> vol;              // 0x16
    be<s16> _18;              // 0x18
    be<s16> _1a;              // 0x1a
    be<s16> pan;              // 0x1c
    be<s16> _1e;              // 0x1e
    be<s16> pitch_mod;        // 0x20
    u8 flags;                 // 0x22
    s8 vol_group;             // 0x23
    VoiceFlags voices;        // 0x24
    be<u32> flags_3d;         // 0x3c
    struct Vec3Param {
        be<u32> mode;
        be<f32> x, y, z;
    } vec[4];                 // 0x40
    be<f32> range[2];         // 0x80
    be<u32> range_mode;       // 0x88
    be<u32> _8c;              // 0x8c
    be<f32> _90[3];           // 0x90
    be<f32> fx_send;          // 0x9c
    be<f32> fx_gains[8];      // 0xa0
    be<f32> vol_scale;        // 0xc0
    bep<Handler> prev_active; // 0xc4
    bep<Handler> next_active; // 0xc8
    bep<Handler> parent;      // 0xcc
    bep<Handler> first_child; // 0xd0
    bep<Handler> next_sibling; // 0xd4
};
GOWC_SIZE(Handler, 0xd8);

struct LFOTracker {
    be<s16> _00;              // 0x00
    u8 _02;                   // 0x02
    u8 _03;                   // 0x03
    u8 _04;                   // 0x04
    u8 _05;                   // 0x05
    be<u16> _06;              // 0x06
    be<u32> _08;              // 0x08
    be<u32> _0c;              // 0x0c
    be<u32> _10;              // 0x10
    be<u32> _14;              // 0x14
    be<u32> _18;              // 0x18
    be<u32> _1c;              // 0x1c
    be<s32> range;            // 0x20
    be<u32> _24;              // 0x24
    be<u32> owner;            // 0x28
    bep<Handler> handler;     // 0x2c
    bep<LFOTracker> next;     // 0x30
};
GOWC_SIZE(LFOTracker, 0x34);

struct SoundHandler : Handler {
    u8 note;                  // 0xd8
    u8 fine;                  // 0xd9
    be<s16> pitch_bend;       // 0xda
    be<s16> vol_mod;          // 0xdc
    be<s16> vol_base;         // 0xde
    be<s16> mod_18;           // 0xe0
    be<s16> base_18;          // 0xe2
    be<s16> mod_1a;           // 0xe4
    be<s16> base_1a;          // 0xe6
    be<s16> pan_mod;          // 0xe8
    be<s16> pan_base;         // 0xea
    be<s16> mod_1e;           // 0xec
    be<s16> base_1e;          // 0xee
    be<s16> pb_mod;           // 0xf0
    be<s16> pb_base;          // 0xf2
    be<s16> pm_mod;           // 0xf4
    be<s16> pm_base;          // 0xf6
    be<s16> countdown;        // 0xf8
    be<s16> next_grain;       // 0xfa
    s8 regs[4];               // 0xfc
    u8 cycle_active;          // 0x100
    u8 _101;                  // 0x101
    be<s16> cycle_left;       // 0x102
    be<s16> cycle_skip;       // 0x104
    u8 _unk_106[2];           // 0x106
    bep<SFXBlock> block;      // 0x108
    LFOTracker lfo[4];        // 0x10c
    be<s32> start_tick;       // 0x1dc
    bep<SFX> sfx;             // 0x1e0
};
GOWC_SIZE(SoundHandler, 0x1e4);

struct HandlerType {
    be<u32> id;               // 0x00
    be<u32> num_kinds;        // 0x04
    be<u32> kinds[8];         // 0x08
    fnp<void()> init;         // 0x28
    fnp<Handler*(u32 handle)> lookup;   // 0x2c
    fnp<s32(SFXBlock* b, s32 index)> is_looper;                       // 0x30
    fnp<u32(SFXBlock* b, s32 index, s32 vol, s32 pan, s16 pm, s16 pb)> play;   // 0x34
    fnp<void(u32 handle, s32 vol, s32 pan, s32 x)> set_vol_pan;       // 0x38
    fnp<void(u32 handle, s32 note)> set_note;                         // 0x3c
    fnp<void(u32 handle, s16 pb)> set_pitch_bend;                     // 0x40
    fnp<void(u32 handle, s16 pm)> set_pitch_mod;                      // 0x44
    fnp<s8(u32 handle, s32 reg)> get_reg;                             // 0x48
    fnp<void(u32 handle, s32 reg, s8 value)> set_reg;                 // 0x4c
    fnp<void(u32 handle, const be<s32>* regs)> set_regs;                 // 0x50
    fnp<s32(Handler* h)> update;        // 0x54
    fnp<void(Handler*, s32)> stop;      // 0x58
    fnp<void(Handler* h)> volume_changed;   // 0x5c
    fnp<void(Handler* h, s32 paused)> pause;   // 0x60
    fnp<void(u32 handle, const be<u32>* p)> set_params_14;            // 0x64
    fnp<void(u32 handle, const be<f32>* fx)> set_fx;                  // 0x68
    fnp<void(u32 handle, s32 vol, s32 pan, s32 x)> set_vol_pan_x;     // 0x6c
    fnp<void(u32 handle, s16 a, s16 b)> set_18_1a;                    // 0x70
    fnp<void(u32 handle, const Handler::Vec3Param* v, u32 mask)> set_vec;   // 0x74
    fnp<void(u32 handle, const be<u32>* range)> set_range;            // 0x78
    be<u32> _7c;              // 0x7c
};
GOWC_SIZE(HandlerType, 0x80);

struct PlayParams {
    be<s32> vol;              // 0x00
    be<s32> pan;              // 0x04
    be<s16> pitch_mod;        // 0x08
    be<s16> pitch_bend;       // 0x0a
    s8 regs[4];               // 0x0c
    be<u32> mask;             // 0x10
    be<u32> _14[4];           // 0x14
    be<f32> fx_send;          // 0x24
    be<f32> fx_gains[8];      // 0x28
    be<f32> vol_scale;        // 0x48
    u8 _unk_4c[4];            // 0x4c
    be<s32> _50;              // 0x50
    be<s16> _54;              // 0x54
    be<s16> _56;              // 0x56
    Handler::Vec3Param vec[4];   // 0x58
    be<f32> range[2];         // 0x98
    be<u32> range_mode;       // 0xa0
    union {
        bep<SFXBlock> block;  // 0xa4
        char bank_name[8];    // 0xa4
    };
    union {
        be<s16> index;        // 0xac
        char sound_name[16];  // 0xac
    };
};
GOWC_SIZE(PlayParams, 0xbc);

struct Grain {
    u8 type;                  // 0x00
    u8 arg[3];                // 0x01
    be<s32> delay;            // 0x04
};
GOWC_SIZE(Grain, 8);
inline u32 grain_data_offset(const Grain* g) { return u32(g->arg[0]) << 16 | u32(g->arg[1]) << 8 | g->arg[2]; }

enum GrainType : u8 {
    kGrainNull = 0, kGrainTone = 1, kGrainXrefId = 2, kGrainXrefNum = 3, kGrainLfo = 4,
    kGrainStartChildSound = 5, kGrainStopChildSound = 6, kGrainPlugin = 7, kGrainBranch = 8,
    kGrainTone2 = 9, kGrainDucker = 10, kGrainReverb = 11,
    kGrainControlNull = 20, kGrainLoopStart = 21, kGrainLoopEnd = 22, kGrainLoopContinue = 23,
    kGrainStopSound = 24, kGrainRandomPlay = 25, kGrainRandomDelay = 26, kGrainRandomPitchbend = 27,
    kGrainSetPitchbend = 28, kGrainAddPitchbend = 29, kGrainSetRegister = 30, kGrainSetRegisterRandom = 31,
    kGrainIncRegister = 32, kGrainDecRegister = 33, kGrainTestRegister = 34, kGrainMarker = 35,
    kGrainGotoMarker = 36, kGrainGotoRandomMarker = 37, kGrainWaitForVoices = 38, kGrainPlayCycle = 39,
    kGrainAddRegister = 40, kGrainKeyOffVoices = 41, kGrainSilenceVoices = 42, kGrainOnStopMarker = 43,
    kGrainCopyRegister = 44, kGrainStream = 45, kGrainGotoRandomMarkerEx = 46, kGrainDelay = 47,
    kGrainRandomPlayEx = 48, kGrainStreamMultiTrackVolumes = 49, kGrainStreamMultiTrackVolumesEx = 50,
};

struct SFX {
    s8 vol;                   // 0x00
    s8 vol_group;             // 0x01
    be<s16> pan;              // 0x02
    s8 num_grains;            // 0x04
    s8 instance_limit;        // 0x05
    be<u16> flags;            // 0x06
    bep<Grain> grains;        // 0x08
};
GOWC_SIZE(SFX, 0xc);

struct SoundName {
    char name[16];            // 0x00
    be<s16> index;            // 0x10
    be<s16> _12;              // 0x12
};
GOWC_SIZE(SoundName, 0x14);

struct BlockNames {
    char name[8];             // 0x00
    bep<SoundName> sounds;    // 0x08
    bep<u8> vag_names;        // 0x0c
    bep<u8> vag_imports;      // 0x10
    bep<u8> vag_exports;      // 0x14
    be<s16> hash_start[32];   // 0x18
};

constexpr u32 kBlockSBlk = 0x6b6c4253;
constexpr u32 kBlockSBv2 = 0x32764253;
constexpr u32 kBlockRelocated = 0x1;
constexpr u32 kBlockResolved = 0x2;
constexpr u32 kBlockHasMidi = 0x8;
constexpr u32 kBlockUserMemory = 0x20;
constexpr u32 kBlockHasNames = 0x100;
constexpr u32 kBlockHasUserData = 0x200;

struct SFXBlock {
    be<u32> data_id;          // 0x00
    be<s16> version;          // 0x04
    u8 _06;                   // 0x06
    s8 _07;                   // 0x07
    be<u32> flags;            // 0x08
    be<u32> bank_id;          // 0x0c
    s8 block_num;             // 0x10
    u8 _11;                   // 0x11
    be<s16> header_offset;    // 0x12
    be<s16> _14;              // 0x14
    be<s16> num_sounds;       // 0x16
    be<s16> num_grains;       // 0x18
    be<s16> num_vags;         // 0x1a
    bep<SFX> sounds;          // 0x1c
    be<u32> _20;              // 0x20
    be<u32> vag_data;         // 0x24
    be<u32> vag_size;         // 0x28
    be<u32> sram_size;        // 0x2c
    bep<SFXBlock> next;       // 0x30
    bep<u8> grain_data;       // 0x34
    bep<BlockNames> names;    // 0x38
    be<u32> user_data;        // 0x3c
};
GOWC_OFFSET(SFXBlock, next, 0x30);
GOWC_OFFSET(SFXBlock, names, 0x38);

struct SoundBank;
struct MidiBlock;
struct Tone;

struct BankSound {
    be<s32> type;             // 0x00
    bep<SoundBank> bank;      // 0x04
    u8 _unk_08[4];            // 0x08
    be<u32> midi_id;          // 0x0c
    u8 _unk_10[8];            // 0x10
    bep<MidiBlock> midi;      // 0x18
};
GOWC_SIZE(BankSound, 0x1c);

struct BankProgram {
    s8 num_tones;             // 0x00
    u8 _unk_01[3];            // 0x01
    bep<Tone> tones;          // 0x04
};
GOWC_SIZE(BankProgram, 8);

struct SoundBank {
    be<u32> data_id;          // 0x00
    be<u32> version;          // 0x04
    be<u32> flags;            // 0x08
    be<u32> bank_id;          // 0x0c
    s8 bank_num;              // 0x10
    u8 _11;                   // 0x11
    be<s16> header_offset;    // 0x12
    be<s16> num_sounds;       // 0x14
    be<s16> num_programs;     // 0x16
    be<s16> num_tones;        // 0x18
    be<s16> num_vags;         // 0x1a
    bep<BankSound> sounds;    // 0x1c
    bep<BankProgram> programs;   // 0x20
    bep<Tone> tones;          // 0x24
    be<u32> vag_data;         // 0x28
    be<u32> vag_size;         // 0x2c
    bep<SoundBank> next;      // 0x30
};
GOWC_SIZE(SoundBank, 0x34);

constexpr u32 kMidiMID = 0x4d494420;
constexpr u32 kMidiAME = 0x414d4520;
constexpr u32 kMidiMMID = 0x4d4d4944;
struct MidiBlock {
    be<u32> data_id;          // 0x00
    be<s16> version;          // 0x04
    s8 flags;                 // 0x06
    s8 num_blocks;            // 0x07
    be<u32> id;               // 0x08
    bep<MidiBlock> next;      // 0x0c
    be<u32> bank_id;          // 0x10
    be<u32> bank;             // 0x14
    be<u32> data;             // 0x18
    bep<MidiBlock> parent;    // 0x1c
    u8 _unk_20[8];            // 0x20
    be<u32> ame_data[2];      // 0x28
    bep<MidiBlock>* blocks() { return reinterpret_cast<bep<MidiBlock>*>(&bank_id); }   // 0x10
};

inline u8* grain_data(const SoundHandler* h, const Grain* g) { return h->block->grain_data.get() + grain_data_offset(g); }

struct Plugin {
    be<u32> id;               // 0x00
    be<s32> num_funcs;        // 0x04
    bep<Plugin> next;         // 0x08
    be<u32> _0c;              // 0x0c
    fnp<s32(u32, u32, u32, u32, u32)> funcs[1];   // 0x10
};

struct SoundCallbacks {
    fnp<void(void* bank, s32 loaded)> bank_event;   // 0x00
    fnp<void(s32 group, s32 vol)> group_volume;     // 0x04
};

struct Tone {
    s8 priority;              // 0x00
    s8 vol;                   // 0x01
    s8 center_note;           // 0x02
    s8 center_fine;           // 0x03
    be<s16> pan;              // 0x04
    s8 map_low;               // 0x06
    s8 map_high;              // 0x07
    s8 pb_low;                // 0x08
    s8 pb_high;               // 0x09
    be<u16> adsr1;            // 0x0a
    be<u16> adsr2;            // 0x0c
    be<u16> flags;            // 0x0e
    be<u32> vag;              // 0x10
    be<u32> vag_size;         // 0x14
};
GOWC_SIZE(Tone, 0x18);

enum VoiceState : s32 {
    kVoiceFree = 0,
    kVoicePlaying = 1,
    kVoiceAllocated = 2,
    kVoiceReserved = 3,
    kVoiceStream = 4,
};
enum VoiceEvent : s32 { kVoiceStolen = 1, kVoiceEnded = 2, kVoiceKilled = 3 };

struct Voice {
    bep<Voice> next;          // 0x00
    be<s32> index;            // 0x04
    be<s32> state;            // 0x08
    bep<Handler> owner;       // 0x0c
    fnp<void(s32 voice, Handler* owner, s32 reason)> callback;   // 0x10
    bep<Tone> tone;           // 0x14
    s8 note;                  // 0x18
    s8 fine;                  // 0x19
    u8 priority;              // 0x1a
    s8 vol_group;             // 0x1b
    be<u32> start_tick;       // 0x1c
    be<s32> vol;              // 0x20
    be<s32> pan;              // 0x24
    be<f32> gains[8];         // 0x28
    be<s16> _48;              // 0x48
    be<s16> detune;           // 0x4a
    be<u32> locked;           // 0x4c
    bep<void> _50;            // 0x50
    be<u16> flags;            // 0x54
    u8 _unk_56[2];            // 0x56
    s8 tone_vol;              // 0x58
    u8 _59;
    be<s16> tone_pan;         // 0x5a
    be<f32>& base_pitch() { return *reinterpret_cast<be<f32>*>(&tone_vol); }
    const be<f32>& base_pitch() const { return *reinterpret_cast<const be<f32>*>(&tone_vol); }
    s8 stream_vol;            // 0x5c
    u8 _5d;                   // 0x5d
    be<s16> stream_pan;       // 0x5e
    u8 _unk_60[4];            // 0x60
};
GOWC_SIZE(Voice, 100);

extern be<s32> g_group_volume[32];        // 0x531900
extern be<s32> g_group_atten[32];         // 0x531980
extern be<s32> g_master_volume;           // 0x531a00
extern be<s32> g_playback_mode;           // 0x531a04
extern be<s16> g_volume_curve;            // 0x531a08
extern be<s32> g_tick_thread_priority;    // 0x531a14
extern be<s32> g_system_state;            // 0x531a18
extern be<s32> g_531a1c;                  // 0x531a1c
extern be<f32> g_531a20;                  // 0x531a20
extern be<u32> g_531a24;                  // 0x531a24
extern char g_stream_root[16];            // 0x531a30
extern be<s16> g_cos_table[513];          // 0x531a40
extern be<s32> g_531e44;                  // 0x531e44
extern fnp<s32(LFOTracker* lfo, s32 phase)> g_lfo_wave_funcs[6];   // 0x531e48
extern be<s32> g_bank_fd;                 // 0x531e60
extern fnp<void*(u32 size, u32 use, u32 flags)> g_mem_alloc;   // 0x531e64
extern fnp<void(void* p)> g_mem_free;     // 0x531e68
extern be<u16> g_random_table[250];       // 0x531e6c
extern be<u32> g_random_seed;             // 0x532060
extern bep<be<s16>> g_pan_table;          // 0x532064
extern be<s16> g_default_pan_table[0x168];   // 0x532068
extern be<s16> g_pan_table2[0x168];       // 0x532338
extern fnp<void(const char*)> g_print_func;   // 0x532608
extern const char* const g_handler_type_names[6];   // 0x53260c
struct VoiceRange { be<s16> first, last; };
extern VoiceRange g_voice_ranges[32];     // 0x532624
extern be<u32> g_semitone_table[12];      // 0x5326a4
extern be<u32> g_finetune_table[128];     // 0x5326d4

using GrainFunc = s32(SoundHandler* h, SFX* sfx, Grain* g);
extern fnp<GrainFunc> g_grain_handlers[51];   // 0x5328d4

struct GroupDucker {
    be<s32> source;           // 0x00
    be<u32> mask;             // 0x04
    be<s32> target;           // 0x08
    be<s32> attack;           // 0x0c
    be<s32> release;          // 0x10
    be<s32> current;          // 0x14
};
GOWC_SIZE(GroupDucker, 0x18);
extern GroupDucker g_group_duckers[32];   // 0x812078
extern be<u32> g_812380;                  // 0x812380
extern bep<SoundCallbacks> g_sound_callbacks;   // 0x812384
extern bep<Plugin> g_plugins;             // 0x812388
extern fnp<void(s32, u32, u32, u32, u32)> g_error_callback;   // 0x81238c
extern be<u32> g_version;                 // 0x812390
extern be<s32> g_quiet;                   // 0x812394
extern be<s32> g_812398;                  // 0x812398
extern be<u32> g_user_data[16];           // 0x81239c
extern bep<LFOTracker> g_lfo_list;        // 0x8123dc
extern be<s32> g_lfo_count;               // 0x8123e0
extern be<u32> g_file_base;               // 0x8123e4
extern be<u32> g_file_chunk_base;         // 0x8123ec
extern be<s32> g_load_error;              // 0x8123f0
extern bep<SoundBank> g_sound_banks;      // 0x8123f4
extern bep<SFXBlock> g_blocks2;           // 0x8123f8
extern bep<MidiBlock> g_midi_blocks;      // 0x8123fc
extern bep<SFXBlock> g_812400;            // 0x812400
extern be<s32> g_unloading_multi_midi;    // 0x812404
extern be<s16> g_random_index;            // 0x812408
extern be<s32> g_81240c;                  // 0x81240c
extern be<s32> g_grain_debug;             // 0x812410
extern char g_print_buffer[0x200];        // 0x812418
extern fnp<s32(u32 handle)> g_812618;    // 0x812618
extern fnp<s32(u32 handle, s32 mode)> g_81261c;   // 0x81261c
extern fnp<s32(u32 handle, void* out)> g_812620;  // 0x812620
extern bep<Handler> g_active_head;        // 0x812624
extern bep<Handler> g_active_tail;        // 0x812628
extern bep<HandlerType> g_handler_types[8];   // 0x81262c
extern be<s32> g_tick;                    // 0x81264c
extern be<u32> g_in_tick, g_pending_ticks;  // 0x812650
extern bep<Voice> g_started_voices;       // 0x812658
extern be<u32> g_mutexes_ready;          // 0x81265c
extern s8 g_global_regs[64];              // 0x812660
extern be<s32> g_8126a0;                  // 0x8126a0
extern be<s32> g_8126a4;                  // 0x8126a4
extern be<s32> g_8126a8;                  // 0x8126a8
struct StreamParams;
extern fnp<u32(StreamParams* p)> g_8126ac;   // 0x8126ac
extern fnp<void(StreamParams* p)> g_8126b0;  // 0x8126b0
extern fnp<s32(u32 handle, s32 what, be<f32>* v)> g_8126b4;   // 0x8126b4
extern fnp<s32(u32 handle, s32 what, be<f32>* v)> g_8126b8;   // 0x8126b8
extern Voice g_voices[kNumVoices];        // 0x924db0
extern be<u32> g_9298b8;                  // 0x9298b8
extern Effect g_effects[64];              // 0x92a0b0
extern SoundHandler g_sound_handlers[256];   // 0x92a9b0
extern s8 g_silent_ticks[0x240];          // 0x948db0
extern VoiceFlags g_voices_released;      // 0x948ff0
extern VoiceFlags g_voices_keyed_on;      // 0x949008
extern VoiceFlags g_voices_kill;          // 0x949020
extern VoiceFlags g_voices_key_on;        // 0x949038
extern VoiceFlags g_voices_key_off;       // 0x949050
extern VoiceFlags g_voices_reserved;      // 0x949068
extern VoiceFlags g_voices_949080;        // 0x949080
struct ScreamMutex {
    be<u32> used;
    u8 _unk_04[4];
    alignas(8) u8 lwmutex[0x18];
};
GOWC_SIZE(ScreamMutex, 0x20);
extern ScreamMutex g_mutexes[8];          // 0x949098

void tick_lock();                          // 0x3d4480
void tick_unlock();                        // 0x3d4428
s32 tick_trylock();                        // 0x3d4450
void report_error(s32 cause, u32 a, u32 b, u32 c, u32 d);   // 0x3d4fa0
void vprint(const char* fmt, va_list ap);  // 0x3db520
void print(const char* fmt, ...);          // 0x3db5e8
void debug_print(const char* fmt, ...);    // 0x3db588
u16 rand16();                              // 0x3d89e8
Handler* get_handler(u32 handle);          // 0x3dcc08
HandlerType* get_handler_type(s32 kind);   // 0x3dbae0
s32 next_voice(const Handler* h, s32 from);   // 0x3db6e0
s32 get_tick();                            // 0x3dd768
bool has_voices(const Handler* h);         // 0x3ddda8

}

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#endif
GOWC_OFFSET(gowc::snd::Handler, voices, 0x24);
GOWC_OFFSET(gowc::snd::Handler, flags_3d, 0x3c);
GOWC_OFFSET(gowc::snd::Handler, prev_active, 0xc4);
GOWC_OFFSET(gowc::snd::Handler, next_sibling, 0xd4);
GOWC_OFFSET(gowc::snd::SoundHandler, countdown, 0xf8);
GOWC_OFFSET(gowc::snd::SoundHandler, block, 0x108);
GOWC_OFFSET(gowc::snd::SoundHandler, lfo, 0x10c);
GOWC_OFFSET(gowc::snd::SoundHandler, start_tick, 0x1dc);
GOWC_OFFSET(gowc::snd::HandlerType, init, 0x28);
GOWC_OFFSET(gowc::snd::HandlerType, stop, 0x58);
GOWC_OFFSET(gowc::snd::BlockNames, hash_start, 0x18);
GOWC_OFFSET(gowc::snd::Plugin, funcs, 0x10);
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
