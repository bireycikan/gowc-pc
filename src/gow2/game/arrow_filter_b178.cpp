#include "gowc/types.h"
#include "gow2/engine/coll2.h"

extern "C" {
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_0057683c;
}

namespace gowc::game {
namespace {
u32 word(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }

u32 hentry(u32 h) { return u32(g_00577518) + 8 + (h & 0x1ff) * 12; }
u32 hinstance(u32 h) { const u32 e = hentry(h); return word(e, 0) == h ? word(e, 4) : 0u; }
u32 hobject(u32 h) { const u32 e = hentry(h); return word(e, 0) == h ? word(e, 8) : 0u; }

u32 first_live(u32 in) {
    const u32 head = word(in, 0xf4);
    if (head == 0) return 0;
    for (u32 n = word(head, 0); n != head; n = word(n, 0)) {
        const u32 h = word(n, 8);
        if (!(h & 0xe0000000u)) return h;
    }
    return 0;
}
u32 live_object(u32 in) {
    const u32 h = first_live(in);
    return (h & 0xe0000000u) ? 0u : hobject(h);
}
}

// @gow2 000bd6ec
s32 arrow_hit_filter2(u32 a) {
    const CollHit2& hit = coll_hit2();
    const u32 shape = hit.shape;
    const u32 hi = shape != 0 ? word(shape, 0x18) : 0u;
    u32 root = hi;
    if (root != 0)
        while (word(root, 0x18) != 0) root = word(root, 0x18);
    const u32 own = hinstance(word(a, 0x38));
    const u32 own_obj = own != 0 ? live_object(own) : 0u;
    const u32 hi_obj = hi != 0 ? live_object(hi) : 0u;
    if (own_obj != 0) {
        const u32 h = word(own_obj, 0x1b8);
        if (!(h & 0xe0000000u)) {
            const u32 o = hobject(h);
            if (o != 0 && word(o, 4) == hi) return 0xb;
        }
    }
    if (hi_obj != 0) {
        const u32 h = word(hi_obj, 0x1b4);
        if (!(h & 0xe0000000u)) {
            const u32 o = hobject(h);
            if (o != 0 && o == own_obj) return 0xb;
        }
    }
    u32 obj = 0;
    bool flagged = false;
    if (root != 0) {
        if (root == own) return 0xb;
        if (word(root, 0xec) & 3) {
            obj = live_object(root);
            if (obj != 0) flagged = (word(u32(hit.material), u32(g_0057683c)) & 1) != 0;
        }
    }
    if (hi == 0 || obj == 0 || flagged) return 0;
    return 0xb;
}

}
