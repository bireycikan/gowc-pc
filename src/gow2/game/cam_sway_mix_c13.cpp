#include <cstring>

#include "gowc/types.h"

namespace gowc::game {
void mat_blend_identity_c9(f32 t, u8* m, u8* out);
void mat_blend_c9(f32 t, u8* a, u8* b, u8* out);

namespace {
u32 w(u32 base, u32 off) { return *ptr<be<u32>>(base + off); }
f32 f(u32 base, u32 off) { return *ptr<be<f32>>(base + off); }
}

// @gow2 003b4948
s32 cam_sway_mix_c13(u8* out, u32 keys) {
    f32 total = 0.0f;
    u8* res = nullptr;
    s32 blended = 0;
    if (keys) {
        alignas(16) u8 group_buf[0x54] = {};
        alignas(16) u8 acc_buf[0x54] = {};
        u8* acc = nullptr;
        u32 node = keys;
        for (;;) {
            const s32 key = s32(w(node, 0xc));
            u8* cur = nullptr;
            f32 sum = 0.0f;
            do {
                const f32 wt = f(node, 0x10);
                sum += wt;
                if (cur) {
                    mat_blend_c9(wt / sum, cur, ptr<u8>(w(node, 8)), group_buf);
                    blended = 1;
                    cur = group_buf;
                } else {
                    cur = ptr<u8>(w(node, 8));
                }
                node = w(node, 0);
            } while (node && s32(w(node, 0xc)) == key);
            total += sum;
            const f32 t = sum <= 1.0f ? sum : 1.0f;
            if (acc) {
                mat_blend_c9(t, acc, cur, acc_buf);
                blended = 1;
                acc = acc_buf;
                if (!node) { res = acc_buf; break; }
            } else {
                if (!node) { res = cur; break; }
                std::memcpy(acc_buf, cur, 0x54);
                acc = acc_buf;
            }
        }
        if (!(total <= 0.9999f)) {
            std::memcpy(out, res, 0x54);
            return blended;
        }
    }
    // PC: an empty list is left out (the PS3 reads a matrix at address 0x10)
    if (!res) return blended;
    mat_blend_identity_c9(total, res, out);
    return blended;
}

}
