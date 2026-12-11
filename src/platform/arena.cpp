#include "gowc/arena.h"
#include "platform/exit_trace.h"

#include <io.h>
#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace gowc {

namespace {

std::wstring log_path() {
    std::wstring path(32768, L'\0');
    path.resize(GetModuleFileNameW(nullptr, path.data(), DWORD(path.size())));
    if (path.empty()) return L"gowc.log";
    const size_t slash = path.find_last_of(L"\\/");
    const size_t dot = path.find_last_of(L'.');
    if (dot != std::wstring::npos && (slash == std::wstring::npos || dot > slash)) path.resize(dot);
    return path + L".log";
}

FILE* log_file() {
    static FILE* const file = _wfopen(log_path().c_str(), L"w");
    return file;
}

bool g_stdio_in_log = false;

}

void log_stdio() {
    FILE* const file = log_file();
    if (!file) return;
    bool moved = false;
    for (FILE* stream : {stdout, stderr}) {
        if (_fileno(stream) >= 0) continue;
        FILE* reopened = nullptr;
        if (freopen_s(&reopened, "NUL", "w", stream) != 0) continue;
        if (_dup2(_fileno(file), _fileno(stream)) != 0) continue;
        std::setvbuf(stream, nullptr, _IONBF, 0);
        moved = moved || stream == stderr;
    }
    g_stdio_in_log = moved;
}

bool stdio_in_log() { return g_stdio_in_log; }

const char* log_name() {
    static const std::string name = [] {
        const std::wstring path = log_path();
        const std::wstring file = path.substr(path.find_last_of(L"\\/") + 1);
        const int n = WideCharToMultiByte(CP_UTF8, 0, file.data(), int(file.size()), nullptr, 0, nullptr, nullptr);
        std::string out(size_t(n > 0 ? n : 0), '\0');
        WideCharToMultiByte(CP_UTF8, 0, file.data(), int(file.size()), out.data(), n, nullptr, nullptr);
        return out;
    }();
    return name.c_str();
}

void log(const char* fmt, ...) {
    FILE* const file = log_file();
    if (!file) return;
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(file, fmt, ap);
    va_end(ap);
    std::fflush(file);
}

void fatal(const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    log("FATAL: %s\n", buf);
    if (!stdio_in_log()) std::fprintf(stderr, "FATAL: %s\n", buf);
    if (!std::getenv("GOWC_HEADLESS")) MessageBoxA(nullptr, buf, "God of War Collection - fatal error", MB_ICONERROR);
    ExitProcess(1);
}

void not_decompiled(u32 ps3_addr) {
    fatal("function %08x is not decompiled yet", ps3_addr);
}

void not_implemented(const char* ps3_function) {
    fatal("PS3 system function %s is not implemented yet", ps3_function);
}

void fatal_pointer_above_4g(const void* p) {
    fatal("pointer %p does not fit a 32-bit game address (allocate it from the arena)", p);
}

namespace arena {

static std::mutex g_lock;
static std::map<std::uintptr_t, std::uintptr_t> g_free;
static std::map<std::uintptr_t, std::uintptr_t> g_used;
static std::vector<std::pair<std::uintptr_t, std::uintptr_t>> g_regions;
static std::uintptr_t g_total;

void init() {
    platform::exit_trace::install();
    constexpr std::uintptr_t lo = 0x04000000, hi = 0xff000000, kMin = 64u << 20;
    std::uintptr_t a = lo;
    while (a < hi) {
        MEMORY_BASIC_INFORMATION mi;
        if (!VirtualQuery(reinterpret_cast<void*>(a), &mi, sizeof mi)) break;
        std::uintptr_t s = reinterpret_cast<std::uintptr_t>(mi.BaseAddress);
        std::uintptr_t e = s + mi.RegionSize;
        if (e > hi) e = hi;
        if (mi.State == MEM_FREE) {
            std::uintptr_t rs = (std::max(s, a) + 0xffff) & ~std::uintptr_t(0xffff);
            std::uintptr_t re = e & ~std::uintptr_t(0xffff);
            if (re > rs && re - rs >= kMin &&
                VirtualAlloc(reinterpret_cast<void*>(rs), re - rs, MEM_RESERVE, PAGE_READWRITE)) {
                g_regions.emplace_back(rs, re - rs);
                g_free[rs] = re - rs;
                g_total += re - rs;
            }
        }
        a = e;
    }
    if (g_total < (1024u << 20)) fatal("only %llu MB of address space free below 4 GB", (unsigned long long)(g_total >> 20));
    for (auto& r : g_regions) log("[arena] %08llx-%08llx\n", (unsigned long long)r.first, (unsigned long long)(r.first + r.second));
}

void* alloc_block(u32 size, u32 align) {
    std::lock_guard lk(g_lock);
    std::uintptr_t need = (std::uintptr_t(size) + 0xffff) & ~std::uintptr_t(0xffff);
    if (align < 0x10000) align = 0x10000;
    for (auto it = g_free.begin(); it != g_free.end(); ++it) {
        std::uintptr_t s = (it->first + align - 1) & ~std::uintptr_t(align - 1);
        if (s + need > it->first + it->second) continue;
        std::uintptr_t fs = it->first, fz = it->second;
        g_free.erase(it);
        if (s > fs) g_free[fs] = s - fs;
        if (s + need < fs + fz) g_free[s + need] = fs + fz - (s + need);
        if (!VirtualAlloc(reinterpret_cast<void*>(s), need, MEM_COMMIT, PAGE_READWRITE))
            fatal("arena commit of %u bytes failed (error %lu)", size, GetLastError());
        g_used[s] = need;
        static int high_logged = 0;
        if (s + need > 0x80000000u && high_logged < 4) {
            ++high_logged;
            std::uintptr_t used = 0;
            for (auto& u : g_used) used += u.second;
            log("[arena] block %08llx (%u bytes) above 2 GB; %llu MB in use\n", (unsigned long long)s, size,
                (unsigned long long)(used >> 20));
        }
        return reinterpret_cast<void*>(s);
    }
    fatal("game arena exhausted (request %u bytes)", size);
}

static bool same_region(std::uintptr_t a, std::uintptr_t b) {
    for (auto& r : g_regions)
        if (a >= r.first && a < r.first + r.second) return b >= r.first && b < r.first + r.second;
    return false;
}

void free_block(void* p) {
    if (!p) return;
    std::lock_guard lk(g_lock);
    auto it = g_used.find(reinterpret_cast<std::uintptr_t>(p));
    if (it == g_used.end()) fatal("free_block: %p is not an arena block", p);
    std::uintptr_t s = it->first, z = it->second;
    g_used.erase(it);
    VirtualFree(p, z, MEM_DECOMMIT);
    auto n = g_free.emplace(s, z).first;
    auto next = std::next(n);
    if (next != g_free.end() && n->first + n->second == next->first && same_region(n->first, next->first)) {
        n->second += next->second;
        g_free.erase(next);
    }
    if (n != g_free.begin()) {
        auto prev = std::prev(n);
        if (prev->first + prev->second == n->first && same_region(prev->first, n->first)) {
            prev->second += n->second;
            g_free.erase(n);
        }
    }
}

bool contains(const void* p) {
    auto v = reinterpret_cast<std::uintptr_t>(p);
    for (auto& r : g_regions)
        if (v >= r.first && v < r.first + r.second) return true;
    return false;
}

}
}
