#include "gow1/assets/asset_path.h"
#include "gow1/core/log.h"
#include "sdk/libc/libc.h"
#include "sdk/ps3_api.h"

namespace gowc::assets {

// @gow1 00111a78 @gow2 00207eb8
s64 load_file_as_string(const char* path, string* body) {
    body->erase(0, body->size());
    be<s32> fd;
    fd = 0;
    const s32 err = cellFsOpen(path, 0, &fd, nullptr, 0);
    if (err != 0) {
        if (err != s32(0x80010006))
            core::game_log("CFileUtils::LoadFileAsString: %s - PS3 Error: %d\n", path, s64(err));
        return -1;
    }
    CellFsStat st;
    cellFsFstat(fd, &st);
    const s64 size = s64((u64(u32(st.st_size_hi)) << 32) | u32(st.st_size_lo));
    char* buf = static_cast<char*>(sdk::malloc(u32(size + 1)));
    be<u64> nread;
    nread = 0;
    if (buf != nullptr) {
        cellFsRead(fd, buf, u64(size), &nread);
        buf[u32(size)] = 0;
    }
    cellFsClose(fd);
    if (buf == nullptr) return size;
    {
        const string tmp(buf);
        *body = tmp;
    }
    sdk::free(buf);
    return size;
}

}
