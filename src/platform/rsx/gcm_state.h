#pragma once
#include <atomic>
#include <cstring>
#include <mutex>

#include "gowc/types.h"

namespace gowc::rsx {

inline u8* mem(u32 a) { return reinterpret_cast<u8*>(static_cast<std::uintptr_t>(a)); }
inline u8 rd8(u32 a) { return *mem(a); }
inline u16 rd16(u32 a) { u16 v; std::memcpy(&v, mem(a), 2); return __builtin_bswap16(v); }
inline u32 rd32(u32 a) { u32 v; std::memcpy(&v, mem(a), 4); return __builtin_bswap32(v); }
inline u64 rd64(u32 a) { u64 v; std::memcpy(&v, mem(a), 8); return __builtin_bswap64(v); }
inline void wr8(u32 a, u8 v) { *mem(a) = v; }
inline void wr16(u32 a, u16 v) { v = __builtin_bswap16(v); std::memcpy(mem(a), &v, 2); }
inline void wr32(u32 a, u32 v) { v = __builtin_bswap32(v); std::memcpy(mem(a), &v, 4); }
inline void wr64(u32 a, u64 v) { v = __builtin_bswap64(v); std::memcpy(mem(a), &v, 8); }
inline u32 ld32_acq(u32 a) { return __builtin_bswap32(__atomic_load_n(reinterpret_cast<u32*>(mem(a)), __ATOMIC_ACQUIRE)); }
inline void st32_rel(u32 a, u32 v) { __atomic_store_n(reinterpret_cast<u32*>(mem(a)), __builtin_bswap32(v), __ATOMIC_RELEASE); }

constexpr u32 LOCAL_SIZE = 0x10000000;
constexpr u32 LOCAL_REPORTED = 0x0F900000;
constexpr u32 IO_SPACE = 0x20000000;
constexpr u32 SYS_SIZE = 0x200000;

constexpr u32 SYS_CTRL = 0x40;
constexpr u32 SYS_CONTEXT = 0x1000;
constexpr u32 SYS_OFFSET_TABLE = 0x2000;
constexpr u32 SYS_IO_OF_EA = 0x3000;
constexpr u32 SYS_EA_OF_IO = 0x5000;
constexpr u32 SYS_DISPLAY_INFO = 0x6000;
constexpr u32 SYS_TILE_INFO = 0x7000;
constexpr u32 SYS_ZCULL_INFO = 0x8000;
constexpr u32 SYS_REPORTS = 0x100000;
constexpr u32 REPORTS_LABELS = 0, REPORTS_NOTIFY = 0x4000, REPORTS_REPORT = 0x4400, REPORTS_SIZE = 0x4400 + 2048 * 16;
constexpr u32 MAIN_REPORT_IO = 0x0E000000;

struct Memory {
    u32 local = 0;
    u32 sys = 0;
};
extern Memory g_mem;

inline u32 ctrl_addr() { return g_mem.sys + SYS_CTRL; }
inline u32 labels_addr() { return g_mem.sys + SYS_REPORTS + REPORTS_LABELS; }
inline u32 notify_addr() { return g_mem.sys + SYS_REPORTS + REPORTS_NOTIFY; }
inline u32 report_addr() { return g_mem.sys + SYS_REPORTS + REPORTS_REPORT; }
inline bool is_local(u32 a) { return g_mem.local && a - g_mem.local < LOCAL_SIZE; }

constexpr u32 DMA_LOCAL = 0xFEED0000, DMA_MAIN = 0xFEED0001;
constexpr u32 DMA_SEMAPHORE_RW = 0x66606660, DMA_SEMAPHORE_R = 0x66616661;
constexpr u32 DMA_REPORT_LOCAL = 0x66626660, DMA_REPORT_MAIN = 0xBAD68000;
constexpr u32 DMA_NOTIFY_MAIN_0 = 0x6660420F;

constexpr u32 GCM_FLIP_COMMAND = 0xFEAC;
constexpr u32 GCM_SET_USER_COMMAND = 0xEB00;
constexpr u32 GCM_FLIP_HEAD = 0xE920;
constexpr u32 GCM_DRIVER_QUEUE = 0xE944;
constexpr u32 GCM_SET_DRIVER_OBJECT = 0xE000;

constexpr u32 FLIP_LABEL = 1;

struct DisplayBuffer { u32 offset, pitch, width, height; };
using Handler = void (*)(u32 arg);

struct State {
    u32 io_address = 0, io_size = 0;
    u32 cmd_size = 0;
    u32 segment = 0x8000;
    u32 default_command_words = 0x400, default_segment_words = 0x100;
    DisplayBuffer display[8]{};
    std::atomic<u32> flip_mode{2};
    std::atomic<Handler> flip_handler{nullptr}, vblank_handler{nullptr}, user_handler{nullptr}, queue_handler{nullptr};
    std::atomic<u32> flip_status{0};
    std::atomic<u64> vblank_count{0}, last_flip_time{0}, flip_count{0};
    std::atomic<u32> current_display{0};
    std::atomic<bool> started{false};
    std::atomic<float> display_aspect{16.0f / 9.0f};
    std::mutex io_mx;
};
extern State g;

inline u32 io_to_ea(u32 io) {
    u16 e = rd16(g_mem.sys + SYS_EA_OF_IO + 2 * ((io >> 20) & 511));
    return e == 0xFFFF ? 0 : (u32(e) << 20) | (io & 0xFFFFF);
}
inline u32 offset_to_ea(u32 off, u32 location) { return location == 0 ? g_mem.local + (off & (LOCAL_SIZE - 1)) : io_to_ea(off); }
u32 dma_address(u32 handle, u32 offset);

u64 time_ns();
void start();
bool headless();

}
