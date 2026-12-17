// SuperMedo God of War Collection PC - PC feature: the launcher's lines in gowc.ini, see gowc_ini.h.
#include "platform/gowc_ini.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <strings.h>
#include "platform/linux_compat.h"
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gowc::platform::gowc_ini {
namespace fs = std::filesystem;
namespace {

fs::path exe_dir() {
#ifdef _WIN32
    std::wstring buf(32768, L'\0');
    const DWORD n = GetModuleFileNameW(nullptr, buf.data(), DWORD(buf.size()));
    buf.resize(n);
    return fs::path(buf).parent_path();
#else
    return gowc::linux_compat::exe_dir();
#endif
}

bool same_key(const std::string& a, const char* b) {
#ifdef _WIN32
    return _stricmp(a.c_str(), b) == 0;
#else
    return strcasecmp(a.c_str(), b) == 0;
#endif
}

std::string trim(const std::string& s, const char* cut) {
    const size_t a = s.find_first_not_of(cut);
    if (a == std::string::npos) return {};
    return s.substr(a, s.find_last_not_of(cut) - a + 1);
}

const std::string& text() {
    static const std::string t = [] {
        std::string out;
#ifdef _WIN32
        FILE* f = _wfopen((exe_dir() / L"gowc.ini").c_str(), L"rb");
#else
        FILE* f = std::fopen((exe_dir() / "gowc.ini").c_str(), "rb");
#endif
        if (!f) return out;
        char buf[4096];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof buf, f)) > 0 && out.size() < (1u << 20)) out.append(buf, n);
        std::fclose(f);
        if (out.rfind("\xef\xbb\xbf", 0) == 0) out.erase(0, 3);
        return out;
    }();
    return t;
}

fs::path from_utf8(const std::string& s) {
#ifdef _WIN32
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n > 0 ? n : 0), L'\0');
    if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return fs::path(w);
#else
    return fs::path(s);
#endif
}

}  // namespace

std::optional<std::string> value(const char* key) {
    const std::string& t = text();
    size_t s = 0;
    while (s < t.size()) {
        size_t e = t.find('\n', s);
        if (e == std::string::npos) e = t.size();
        const std::string line = t.substr(s, e - s);
        const size_t eq = line.find('=');
        if (eq != std::string::npos && same_key(trim(line.substr(0, eq), " \t"), key))
            return trim(line.substr(eq + 1), " \t\r\"");
        s = e + 1;
    }
    return std::nullopt;
}

int number(const char* key, int lo, int hi, int fallback) {
    const std::optional<std::string> v = value(key);
    if (!v || v->empty()) return fallback;
    char* end = nullptr;
    const long n = std::strtol(v->c_str(), &end, 10);
    if (*end != 0 || n < lo || n > hi) return fallback;
    return int(n);
}

fs::path userdata_folder() {
    const std::optional<std::string> v = value("userdata");
    if (!v || v->empty()) return exe_dir() / "userdata";
    const fs::path p = from_utf8(*v);
    return p.is_relative() ? exe_dir() / p : p;
}

}  // namespace gowc::platform::gowc_ini
