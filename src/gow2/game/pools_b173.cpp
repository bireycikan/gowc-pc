#include "gowc/types.h"
#include "engine/mem/heap.h"
#include "gowc/arena.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>

extern "C" {
extern gowc::u8 g_005753e4[];
extern gowc::u8 g_00577ac8[];
extern gowc::u8 g_0058cbe8[0x18];
extern gowc::u8 g_0058cc00[0x18];
extern gowc::u8 g_0058cc18[0x18];
extern gowc::u8 g_0058cc30[0x18];
extern gowc::u8 g_0058cc48[0x18];
extern gowc::u8 g_0058cc60[0x18];
extern gowc::u8 g_0058cc78[0x18];
extern gowc::u8 g_0058cc90[0x18];
extern gowc::u8 g_0058cca8[0x18];
extern gowc::u8 g_0058ccc0[0x18];
extern gowc::u8 g_0058ccd8[0x18];
extern gowc::u8 g_0058ccf0[0x18];
extern gowc::u8 g_0058cd08[0x18];
extern gowc::u8 g_00577504[0x14];
extern gowc::u8 g_00577590[0x14];
extern gowc::u8 g_005775a4[0x14];
extern gowc::u8 g_00578680[0x14];
extern gowc::u8 g_00578698[0x18];
extern gowc::u8 g_005786b0[0x14];
extern gowc::u8 g_0058b98c[0x14];
extern gowc::u8 g_0058ba64[0x14];
extern gowc::u8 g_0058ba90[0x14];
extern gowc::u8 g_0058baa4[0x14];
extern gowc::u8 g_0058bab8[0x18];
extern gowc::u8 g_0058bad0[0x64];
extern gowc::u8 g_00577538[0x18];
extern gowc::u8 g_0057755c[0x14];
extern gowc::u8 g_00577570[0x10];   // +0xc
extern gowc::u8 g_00577ac4[0x48];   // +0x18
extern gowc::u8 g_0058b9b4[0x14];
extern gowc::u8 g_0058b9d0[0x14];
extern gowc::u8 g_0058ba78[0x14];
extern gowc::u8 g_0058cd7c[0x14];
}

namespace gowc::engine {
mem::Pool* dyna_pool_find(u8* desc, mem::Heap* heap);   // 0x2abbb8
}

namespace gowc::game {
namespace {
mem::Heap* level_heap(const u8* level) { return ptr<mem::Heap>(u32(*reinterpret_cast<const be<u32>*>(level + 0x9c))); }
void level_free(u8* desc, void* rec, const u8* level) {
    if (mem::Pool* p = engine::dyna_pool_find(desc, level_heap(level))) mem::pool_free(p, rec);
}
void own_free(u8* desc, void* rec) {
    if (mem::Pool* p = engine::dyna_pool_find(desc, mem::heap_of(addr_of(rec)))) mem::pool_free(p, rec);
}
// PC: GOWC_ARROWLOG=1: every arrow record taken / given back, with the live count; =drop: none given
bool pc_arrow_log() {
    static const bool on = [] { const char* e = std::getenv("GOWC_ARROWLOG"); return e && *e && *e != '0'; }();
    return on;
}
s32 g_arrows_live = 0;
u32 pool_free_count(mem::Pool* p) {
    if (!p) return 0;
    u32 n = 0;
    for (u32 e = addr_of(p->free.get()); e && n < 999; e = u32(*ptr<be<u32>>(e))) ++n;
    return n;
}
f64 pc_secs() {
    static const auto t0 = std::chrono::steady_clock::now();
    return std::chrono::duration<f64>(std::chrono::steady_clock::now() - t0).count();
}
void* level_alloc(u8* desc, const u8* level) {
    mem::Pool* p = engine::dyna_pool_find(desc, level_heap(level));
    return p ? mem::pool_alloc(p) : nullptr;
}
}

// @gow2 0002e5dc
void pool_2e5dc_b173(void* rec, const u8* level) { level_free(g_005753e4, rec, level); }
// @gow2 0009a60c
void pool_9a60c_b173(void* rec, const u8* level) { level_free(g_00577ac8, rec, level); }
// @gow2 0009a72c
void pool_9a72c_b173(void* rec) { own_free(g_00577ac8, rec); }
// @gow2 000f7754
void pool_f7754_b173(void* rec, const u8* level) { level_free(g_0058cbe8 + 4, rec, level); }
// @gow2 000f77ac
void pool_f77ac_b173(void* rec) { own_free(g_0058cbe8 + 4, rec); }
// @gow2 000f7810
void* pool_f7810_b173(const u8* level) { return level_alloc(g_0058cbe8 + 4, level); }
// @gow2 000f7a60
void pool_f7a60_b173(void* rec, const u8* level) { level_free(g_0058cc00 + 4, rec, level); }
// @gow2 000f7ab8
void pool_f7ab8_b173(void* rec) { own_free(g_0058cc00 + 4, rec); }
// @gow2 000f7b1c
void* pool_f7b1c_b173(const u8* level) { return level_alloc(g_0058cc00 + 4, level); }
// @gow2 000f7f48
void pool_f7f48_b173(void* rec, const u8* level) { level_free(g_0058cc18 + 4, rec, level); }
// @gow2 000f82d0
void pool_f82d0_b173(void* rec, const u8* level) { level_free(g_0058cc30 + 4, rec, level); }
// @gow2 000f8d94
void pool_f8d94_b173(void* rec, const u8* level) { level_free(g_0058cc48 + 4, rec, level); }
// @gow2 000f8dec
void pool_f8dec_b173(void* rec) { own_free(g_0058cc48 + 4, rec); }
// @gow2 000f8e50
void* pool_f8e50_b173(const u8* level) { return level_alloc(g_0058cc48 + 4, level); }
// @gow2 000f90b4
void pool_f90b4_b173(void* rec, const u8* level) { level_free(g_0058cc60 + 4, rec, level); }
// @gow2 000f9580
void pool_f9580_b173(void* rec, const u8* level) { level_free(g_0058cc78 + 4, rec, level); }
// @gow2 000f9a3c
void pool_f9a3c_b173(void* rec, const u8* level) { level_free(g_0058cc90 + 4, rec, level); }
// @gow2 000f9a94
void pool_f9a94_b173(void* rec) { own_free(g_0058cc90 + 4, rec); }
// @gow2 000f9af8
void* pool_f9af8_b173(const u8* level) { return level_alloc(g_0058cc90 + 4, level); }
// @gow2 000f9f30
void pool_f9f30_b173(void* rec, const u8* level) { level_free(g_0058cca8 + 4, rec, level); }
// @gow2 000f9f88
void pool_f9f88_b173(void* rec) { own_free(g_0058cca8 + 4, rec); }
// @gow2 000f9fec
void* pool_f9fec_b173(const u8* level) { return level_alloc(g_0058cca8 + 4, level); }
// @gow2 000fa5dc
void pool_fa5dc_b173(void* rec, const u8* level) { level_free(g_0058ccc0 + 4, rec, level); }
// @gow2 000fa9e0
void pool_fa9e0_b173(void* rec, const u8* level) { level_free(g_0058ccd8 + 4, rec, level); }
// @gow2 000fae9c
void pool_fae9c_b173(void* rec, const u8* level) { level_free(g_0058ccf0 + 4, rec, level); }
// @gow2 000fb3ec
void pool_fb3ec_b173(void* rec, const u8* level) { level_free(g_0058cd08 + 4, rec, level); }
// @gow2 000fb444
void pool_fb444_b173(void* rec) { own_free(g_0058cd08 + 4, rec); }
// @gow2 000fb4a8
void* pool_fb4a8_b173(const u8* level) { return level_alloc(g_0058cd08 + 4, level); }

// @gow2 000713cc
void pool_713cc_b173(void* rec, const u8* level) { level_free(g_00577504, rec, level); }
// @gow2 00071790
void* pool_71790_b173(const u8* level) { return level_alloc(g_00577504, level); }
// @gow2 0007bd64
void pool_7bd64_b173(void* rec, const u8* level) { level_free(g_00577590, rec, level); }
// @gow2 00080c04
void* pool_80c04_b173(const u8* level) { return level_alloc(g_005775a4, level); }
// @gow2 00080de0
void pool_80de0_b173(void* rec, const u8* level) { level_free(g_005775a4, rec, level); }
// @gow2 000bcecc
void pool_bcecc_b173(void* rec, const u8* level) { level_free(g_00578680, rec, level); }
// @gow2 000bcf20
void pool_bcf20_b173(void* rec) {
    own_free(g_00578680, rec);
    if (pc_arrow_log()) {
        --g_arrows_live;
        std::fprintf(stderr, "[arrow] free %08x (%d live) at %.2f\n", addr_of(rec), g_arrows_live, pc_secs());
    }
}
// @gow2 000bcf80
void* pool_bcf80_b173(const u8* level) {
    static const bool drop = [] { const char* e = std::getenv("GOWC_ARROWLOG"); return e && *e == 'd'; }();
    void* r = drop ? nullptr : level_alloc(g_00578680, level);
    if (pc_arrow_log()) {
        if (r) ++g_arrows_live;
        mem::Pool* p = engine::dyna_pool_find(g_00578680, level_heap(level));
        std::fprintf(stderr, "[arrow] alloc %08x level %08x heap %08x pool %08x (%d live, %u free left) at %.2f\n",
                     addr_of(r), addr_of(level), addr_of(level_heap(level)), addr_of(p), g_arrows_live, pool_free_count(p),
                     pc_secs());
    }
    return r;
}
// PC: why a level gave no arrow record: its heap has no "odbArrow" pool
void pc_arrow_pool_report(const u8* level, const char* name, u32 wad_kind) {
    mem::Pool* p = engine::dyna_pool_find(g_00578680, level_heap(level));
    char buf[256];
    std::snprintf(buf, sizeof buf, "[arrow] no arrow record for \"%s\" (wad kind %u) in level %08x (%s) heap %08x: %s, shot dropped\n",
                  name, wad_kind, addr_of(level), ptr<const char>(u32(*reinterpret_cast<const be<u32>*>(level + 0x34)) + 0x38),
                  addr_of(level_heap(level)), !p ? "no arrow pool" : (u32(p->grow) ? "heap full" : "pool used up"));
    std::fputs(buf, stderr);
    gowc::log("%s", buf);
}
// @gow2 000c3e2c
void pool_c3e2c_b173(void* rec, const u8* level) { level_free(g_00578698, rec, level); }
// @gow2 000c6dcc
void pool_c6dcc_b173(void* rec, const u8* level) { level_free(g_005786b0, rec, level); }
// @gow2 000ceca8
void pool_ceca8_b173(void* rec, const u8* level) { level_free(g_0058b98c, rec, level); }
// @gow2 000de2f0
void pool_de2f0_b173(void* rec, const u8* level) { level_free(g_0058ba64, rec, level); }
// @gow2 000e1ad8
void pool_e1ad8_b173(void* rec, const u8* level) { level_free(g_0058ba90, rec, level); }
// @gow2 000e1cb8
void pool_e1cb8_b173(void* rec) { own_free(g_0058baa4, rec); }
// @gow2 000e1d64
void pool_e1d64_b173(void* rec, const u8* level) { level_free(g_0058baa4, rec, level); }
// @gow2 000e29ac
void pool_e29ac_b173(void* rec, const u8* level) { level_free(g_0058bab8, rec, level); }
// @gow2 000e41c4
void pool_e41c4_b173(void* rec, const u8* level) { level_free(g_0058bad0, rec, level); }
// @gow2 000fe08c
void pool_fe08c_b173(void* rec, const u8* level) { level_free(g_0058cd7c, rec, level); }
// @gow2 000fe0e0
void pool_fe0e0_b173(void* rec) { own_free(g_0058cd7c, rec); }
// @gow2 000fe140
void* pool_fe140_b173(const u8* level) { return level_alloc(g_0058cd7c, level); }

// @gow2 00073be8
void pool_73be8_b173(void* rec, const u8* level) { level_free(g_00577538, rec, level); }
// @gow2 0007856c
void pool_7856c_b173(void* rec, const u8* level) { level_free(g_0057755c, rec, level); }
// @gow2 00079608
void pool_79608_b173(void* rec, const u8* level) { level_free(g_00577570 + 0xc, rec, level); }
// @gow2 0009a6c8
void pool_9a6c8_b173(void* rec) { own_free(g_00577ac4 + 0x2c, rec); }
// @gow2 0009b8e0
void pool_9b8e0_b173(void* rec, const u8* level) { level_free(g_00577ac4 + 0x18, rec, level); }
// @gow2 0009b988
void pool_9b988_b173(void* rec, const u8* level) { level_free(g_00577ac4 + 0x2c, rec, level); }
// @gow2 000d0dec
void pool_d0dec_b173(void* rec, const u8* level) { level_free(g_0058b9b4, rec, level); }
// @gow2 000d51e8
void pool_d51e8_b173(void* rec, const u8* level) { level_free(g_0058b9d0, rec, level); }
// @gow2 000de390
void pool_de390_b173(void* rec, const u8* level) { level_free(g_0058ba78, rec, level); }
// @gow2 000e4264
void pool_e4264_b173(void* rec) { own_free(g_0058bad0 + 0x14, rec); }
// @gow2 000e438c
void pool_e438c_b173(void* rec, const u8* level) { level_free(g_0058bad0 + 0x14, rec, level); }
// @gow2 000e43e4
void* pool_e43e4_b173(const u8* level) { return level_alloc(g_0058bad0 + 0x14, level); }
// @gow2 000e4434
void pool_e4434_b173(void* rec, const u8* level) { level_free(g_0058bad0 + 0x28, rec, level); }

}
