#include "gow1/engine/object.h"

namespace gowc::engine {

f32 class3_eval_dt2(u8* e);                               // 0x2267d0
void class3_track_blend_at2(u8* t, f32 start, f32 at);   // 0x2279f4

namespace {
template <typename T>
T& fld(u8* base, u32 off) { return *reinterpret_cast<T*>(base + off); }
u8* node(u32 link) { return link ? ptr<u8>(link - 4) : nullptr; }
u32 link_of(u8* n) { return n ? addr_of(n) + 4 : 0u; }
f32 getf(u8* o, u32 off) { return fld<be<f32>>(o, off); }
void setf(u8* o, u32 off, f32 v) { fld<be<f32>>(o, off) = v; }
f32 clip_len(u8* e) { u8* c = ptr<u8>(u32(fld<be<u32>>(e, 0x3c))); return c ? getf(c, 0x14) : 0.0f; }
}

// @gow2 00214f98
void anim_channel_seek_all2(u8* ch, f32 t) {
    u8* end = ch + 0x14;
    for (u8* tr = node(fld<be<u32>>(ch, 0x18)); tr != end; tr = node(fld<be<u32>>(tr, 4))) {
        const u32 tf = fld<be<u32>>(tr, 0x14);
        if ((tf & 0x20) && !(tf & 0x40000)) continue;
        u8* eend = tr + 8;
        for (u8* e = node(fld<be<u32>>(tr, 0xc)); e != eend; e = node(fld<be<u32>>(e, 4))) {
            setf(e, 0x54, t);
            fld<be<u32>>(e, 0x58) = u32(fld<be<u32>>(e, 0x3c));
            const f32 stop = clip_len(e) + class3_eval_dt2(e);
            setf(e, 0xc, t >= stop ? stop : t);
        }
    }
}

// @gow2 002150f0
void anim_channel_advance_all2(f32 dt, u8* ch) {
    u8* end = ch + 0x14;
    for (u8* tr = node(fld<be<u32>>(ch, 0x18)); tr != end; tr = node(fld<be<u32>>(tr, 4))) {
        u8* eend = tr + 8;
        for (u8* e = node(fld<be<u32>>(tr, 0xc)); e != eend; e = node(fld<be<u32>>(e, 4))) {
            f32 t = dt + getf(e, 0xc);
            const f32 stop = clip_len(e) + class3_eval_dt2(e);
            if (!(t < stop)) t = stop;
            setf(e, 0xc, t);
        }
    }
}

// @gow2 0020f1d0
void anim_player_seek2(Obj* anim, f32 t) {
    u8* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = ptr<u8>(u32(fld<be<u32>>(head, 0))); n != head; n = ptr<u8>(u32(fld<be<u32>>(n, 0))))
        anim_channel_seek_all2(n ? n - 4 : nullptr, t);
}

// @gow2 00211b84
void class3_channel_tell_done2(u8* ch, f32 a, f32 b) {
    u8* head = ch + 0x18;
    for (u8* t = node(fld<be<u32>>(ch, 0x18)); link_of(t) != addr_of(head); t = node(fld<be<u32>>(t, 4)))
        if (u32(fld<be<u32>>(t, 0x14)) & 0x20) class3_track_blend_at2(t, a, b);
}

// @gow2 0020e980
void anim_player_tell_done2(Obj* anim, f32 a, f32 b) {
    u8* head = reinterpret_cast<u8*>(anim) + 0x20;
    for (u8* n = ptr<u8>(u32(fld<be<u32>>(head, 0))); n != head; n = ptr<u8>(u32(fld<be<u32>>(n, 0))))
        class3_channel_tell_done2(n ? n - 4 : nullptr, a, b);
}

// @gow2 004113b0
void morph_channel_tell_done2(u8* ch, f32 a, f32 b) {
    if (u32(fld<be<u32>>(ch, 0x100)) == 0) class3_channel_tell_done2(ch, a, b);
}

}
