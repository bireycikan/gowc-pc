#include "gow1/engine/name_hash.h"
#include "gowc/types.h"

namespace gowc::engine {
void upper_copy_ext(char* dst, const char* src);   // 0x1b69ac
}

namespace gowc::game {

struct CreatureAiState;
void creature_ai_state_resolve(CreatureAiState* s, u8* anims);   // 0x12704

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }

void rename(u8* ai, u8* states, u32 id, const char* name) {
    u8* s = states + id * 0x1c;
    char buf[0x28];
    engine::upper_copy_ext(buf, name);
    at<be<u32>>(s, 4) = engine::name_hash_cased(buf, 0);
    creature_ai_state_resolve(reinterpret_cast<CreatureAiState*>(s), ptr<u8>(u32(at<be<u32>>(ai, 4))));
}
}

// @gow1 00012798
void creature_ai_state_rename_all(u8* ai, u32 id, const char* name) {
    for (u32 off = 0; off <= 0xc; off += 4) {
        const u32 arr = u32(at<be<u32>>(ai, 8 + off));
        if (arr != 0) rename(ai, ptr<u8>(arr), id, name);
    }
}

// @gow1 00012868
void creature_ai_state_rename(u8* ai, s32 kind, u32 id, const char* name) {
    rename(ai, ptr<u8>(u32(at<be<u32>>(ai, 8 + 4 * kind))), id, name);
}

}
