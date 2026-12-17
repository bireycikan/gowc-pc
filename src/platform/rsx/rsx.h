#pragma once
#include <cstdint>

namespace gowc::rsx {

extern uint32_t regs[0x4000];

struct RsxTimes { uint64_t sem = 0, jts = 0, flip = 0, draw = 0, phase[9] = {}, idx_hit = 0, idx_miss = 0; };
extern RsxTimes g_rsx_times;
uint64_t rsx_ticks();
struct RsxTimer {
    uint64_t& acc;
    uint64_t t0;
    explicit RsxTimer(uint64_t& a) : acc(a), t0(rsx_ticks()) {}
    ~RsxTimer() { acc += rsx_ticks() - t0; }
};

struct Blit {
    uint32_t src, src_pitch, src_bpp, src_w, src_h;
    double u0, v0, du, dv;
    uint32_t dst, dst_pitch, dst_bpp;
    int32_t x, y; uint32_t w, h;
    bool swizzled;
    bool linear;
};

struct Backend {
    virtual ~Backend() = default;
    virtual const char* name() = 0;
    virtual void reset() {}
    virtual void method(uint32_t m, uint32_t arg, uint32_t old) = 0;
    virtual void flip(uint32_t display_id) = 0;
    virtual void sync() {}
    virtual void idle() {}
    virtual uint32_t report_value(uint32_t type) { (void)type; return 0xFFFFFFFF; }
    virtual void clear_report(uint32_t type) { (void)type; }
    virtual void before_cpu_copy(uint32_t src, uint32_t dst, uint32_t len, uint32_t lines, int32_t pin, int32_t pout) {
        (void)src; (void)dst; (void)len; (void)lines; (void)pin; (void)pout; }
    virtual void after_cpu_copy(uint32_t dst, uint32_t len, uint32_t lines, int32_t pout) { (void)dst; (void)len; (void)lines; (void)pout; }
    virtual bool gpu_blit(const Blit& b) { (void)b; return false; }
};

extern Backend* g_backend;
Backend* create_d3d12_backend();
#ifndef _WIN32
Backend* create_vulkan_backend();
#endif
Backend* create_null_backend();

uint64_t methods_processed();
void where();
uint32_t ring_get();

}
