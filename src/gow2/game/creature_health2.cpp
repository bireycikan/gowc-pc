#include <cmath>

#include "gow1/engine/object.h"
#include "gow1/render/video.h"

extern "C" {
extern gowc::be<gowc::u32> g_007eec74[];
extern gowc::be<gowc::u32> g_00576758;
extern gowc::be<gowc::u32> g_00576790;
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577658;
extern gowc::be<gowc::u32> g_00576730;
extern gowc::u8 g_005775b8[0x3b4];
extern gowc::be<gowc::u16> g_005434a0;
}
namespace gowc::game {
gowc::f32 hv_take_hit2(gowc::f32 dmg, gowc::u8* hv, gowc::u32 r4, gowc::u32 attacker, gowc::s32 move, gowc::s32 cls,
                       gowc::u32 want, gowc::engine::Vec4 push, gowc::u32 team, gowc::u32 flags);   // 0xeeeac
}

namespace gowc::engine {
f32 obj_time_rate2(ObjHdr* o, s32 group);                            // 0x24be88
void message_post2(ObjClass* sys, void* instance, const void* msg);   // 0x2347b4
void* find_named_hash2(u32 hash, u8* level);                         // 0x232f44
}

namespace gowc::game {
void move_events2(u8* m);                                // 0xea0ec
void model_obj_material_bind2(u8* mo, u32 a, s32 b);     // 0x282f34
void model_obj_material_drop2(u8* mo);                   // 0x282e9c
u8* difficulty_row2();

namespace {
template <class T>
T& at(void* base, u32 off) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + off); }
be<u32>& w(void* base, u32 off) { return at<be<u32>>(base, off); }
be<f32>& f(void* base, u32 off) { return at<be<f32>>(base, off); }
u8* p8(u32 a) { return ptr<u8>(a); }

u8* gbl_table(u32 off) {
    const u32 field = u32(g_00576790) + off;
    const s32 v = s32(u32(w(p8(field), 0)));
    return v ? p8(u32(v >> 12) + field) : nullptr;
}

u8* model_part(u8* c) {
    const u32 link = w(p8(u32(w(c, 4))), 0xb8 + u32(g_007eec74[15]) * 4);
    return link ? p8(link - 0x14) : nullptr;
}

void post(u8* c, u16 id) {
    u8 msg[0x14] = {};
    at<be<u16>>(msg, 0) = id;
    engine::message_post2(engine::obj_class_by_index(19), p8(u32(w(c, 4))), msg);
}

constexpr u16 kMsgKill = 0x407;
}

// @gow2 000de45c
void creature_hurt_glow2(u8* , u8* c) {
    u8* part = model_part(c);
    u8* mi = p8(w(part, 0x108));
    if (!mi || s32(u32(w(mi, 0x20))) < 0) {
        w(part, 0x11c) = 0u;
        return;
    }
    f(part, 0x11c) = 1.0f - engine::vcall<f32>(c, 27);
}

// @gow2 0009d328
void creature_health2(u8* c) {
    auto* in = ptr<engine::ObjHdr>(u32(w(c, 4)));
    bool full = !(f32(f(c, 0x170)) > 0.0f);
    if (!full) {
        u8* hv = p8(u32(w(c, 0x1c0)));
        u8* head = hv + 0xa8;
        if (!(u32(w(p8(u32(w(hv, 0x30))), 0x168)) & 0x2000)) {
            for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) {
                u8* m = p8(u32(w(n, 8)));
                const u32 frame = u32(render::g_video.frame);
                if (u32(w(m, 0x50)) != frame) {
                    w(m, 0x50) = frame;
                    move_events2(m);
                }
            }
        }
        u32 fl = u32(w(p8(u32(w(hv, 0x44))), 0x5c)) & 0x1000000u;
        for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) fl |= u32(w(p8(u32(w(n, 8))), 0x2b0)) & 0x1000000u;
        if ((fl != 0 || u32(g_00576758) != 0) && engine::vcall<s32>(c, 28) == 0 && !(u32(w(c, 0x16c)) & 0x2000))
            full = true;
        if (!full) {
            if (u32(w(c, 0x16c)) & 0x1000) {
                if (engine::vcall<s32>(c, 28) == 0) {
                    u8* part = model_part(c);
                    u8* mi = p8(w(part, 0x108));
                    if (!mi || s32(u32(w(mi, 0x20))) < 0)
                        model_obj_material_bind2(part, (u32(w(c, 0x16c)) & 0x200000) ? 1u : 3u, 0);
                    f32 h = f32(f(c, 0x308)) - f32(f(c, 0x178));
                    if (h < 0.0f) h = 0.0f;
                    const f32 most = f(c, 0x30c);
                    if (!(h < most)) h = most;
                    f(c, 0x308) = h;
                    if (h <= 0.0f) post(c, kMsgKill);
                }
                w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x1000u;
            } else {
                const f32 h = f(c, 0x308);
                if (h > 0.0f && f32(f(c, 0x30c)) != h) {
                    u8* gbl = p8(u32(g_00576790));
                    const f32 rate = (u32(w(c, 0x16c)) & 0x200000) ? f32(f(gbl, 0x34)) : f32(f(gbl, 0x40));
                    f32 nh = std::fmaf(rate, engine::obj_time_rate2(in, 0), f32(f(c, 0x308)));
                    const f32 most = f(c, 0x30c);
                    if (!(nh < most)) nh = most;
                    f(c, 0x308) = nh;
                } else if (h <= 0.0f) {
                    const u32 field = u32(w(c, 0x3ac)) + 0x54;
                    const u32 off = w(p8(field), 0);
                    const u32 death = off ? off + field : 0u;
                    const u32 set = w(hv, 0xb0);
                    const u32 cur = set ? u32(w(p8(set), 0x68)) : 0u;
                    if (death != cur) post(c, kMsgKill);
                }
            }
        }
    }
    if (full) {
        f(c, 0x308) = f32(f(c, 0x30c));
        w(c, 0x178) = 0u;
        w(c, 0x16c) = u32(w(c, 0x16c)) & ~0x1000u;
    }
    if (f32(f(c, 0x308)) == f32(f(c, 0x30c))) model_obj_material_drop2(model_part(c));
    if (engine::vcall<f32>(c, 27) != 1.0f && w(c, 0x3c8)) creature_hurt_glow2(p8(u32(w(c, 0x3c8))), c);
}

// @gow2 0009de08
void creature_take_hit2(f32 rate, u8* c) {
    f32 dmg = f(c, 0x300);
    bool apply = false;
    if (dmg != 0.0f) {
        if (dmg < 0.0f) dmg = 0.0f;
        u8* diff = gbl_table(0xc4) + s32(s16(u16(g_005434a0))) * 0x38;
        if (u32(g_00577968) != 0) {
            if (dmg < 999.0f) {
                u8* lvl = gbl_table(0xc0) + u32(w(p8(u32(g_00576730)), 4)) * 0x24;
                dmg = dmg * f32(f(diff, 4)) * f32(f(lvl, 4));
                if (u32(g_00577658) & 0x200) dmg = dmg * f32(f(gbl_table(0xbc) + u32(g_005775b8[0x8a]) * 0x50, 0x34));
            }
        } else {
            dmg = dmg * f32(f(diff, 4));
        }
        apply = f32(f(c, 0x170)) <= dmg || f32(f(c, 0x334)) == 0.0f;
    }
    if (apply) {
        f(c, 0x334) = 0.0f;
        auto* node = ptr<engine::WorldNode>(u32(w(c, 4)));
        u8* m = reinterpret_cast<u8*>(node) + 0x20;
        if (s16(at<be<u16>>(node, 0x60)) != -1) {
            if (u64(at<be<u64>>(node, 0x68)) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            m = reinterpret_cast<u8*>(node) + 0x70;
        }
        f32 x = f32(f(c, 0x2f0)) + f32(f(m, 0x20));
        f32 z = f32(f(c, 0x2f8)) + f32(f(m, 0x28));
        const f32 hw = f32(f(c, 0x2fc)) + f32(f(m, 0x2c));
        f32 y = 0.0f;
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, 0.0f)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            y = ((inv * 0.0f) * 6.0f) * 16.0f;
            x = x * inv;
            z = z * inv;
        }
        const f32 sc = engine::vcall<f32>(c, 23);
        s32 kind = 8;
        void* fx = nullptr;
        if (const u32 h = w(c, 0x304)) {
            fx = engine::find_named_hash2(h, nullptr);
            if (fx && (static_cast<u8*>(fx)[0x2b] & 0x10)) kind = 0xe;
        }
        const engine::Vec4 push{(rate * ((x * 6.0f) * 16.0f)) * sc, (rate * y) * sc, (rate * ((z * 6.0f) * 16.0f)) * sc,
                                (rate * ((hw * 6.0f) * 16.0f)) * sc};
        hv_take_hit2(dmg, p8(u32(w(c, 0x1c0))), 0, 0, -1, -1, u32(addr_of(fx)), push, 0, kind);
        f(c, 0x334) = 1.0f;
    } else {
        f32 t = f32(f(c, 0x334)) - rate;
        if (t < 0.0f) t = 0.0f;
        f(c, 0x334) = t;
    }
    alignas(16) be<f32> zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    engine::vcall<void>(c, 22, 0.0f, static_cast<const be<f32>*>(zero), 0u, 0u);
}

// @gow2 0007cd68
void passive_health2(u8* o) {
    u8* hv = p8(u32(w(o, 0x1c0)));
    u8* head = hv + 0xa8;
    if (!(u32(w(p8(u32(w(hv, 0x30))), 0x168)) & 0x2000)) {
        for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) {
            u8* m = p8(u32(w(n, 8)));
            const u32 frame = u32(render::g_video.frame);
            if (u32(w(m, 0x50)) != frame) {
                w(m, 0x50) = frame;
                move_events2(m);
            }
        }
    }
    u32 fl = u32(w(p8(u32(w(hv, 0x44))), 0x5c)) & 0x1000000u;
    for (u8* n = p8(u32(w(head, 0))); n != head; n = p8(u32(w(n, 0)))) fl |= u32(w(p8(u32(w(n, 8))), 0x2b0)) & 0x1000000u;
    if (fl != 0 || u32(g_00576758) != 0 || f32(f(o, 0x170)) <= 0.0f) {
        f(o, 0x2cc) = f32(f(o, 0x2d0));
    } else if (u32(w(o, 0x16c)) & 0x1000) {
        w(o, 0x16c) = u32(w(o, 0x16c)) & ~0x1000u;
        if (f32(f(o, 0x2cc)) > 0.0f) {
            u8* part = model_part(o);
            u8* mi = p8(w(part, 0x108));
            if (!mi || s32(u32(w(mi, 0x20))) < 0)
                model_obj_material_bind2(part, (u32(w(o, 0x16c)) & 0x200000) ? 1u : 3u, 0);
            f32 h = f32(f(o, 0x2cc)) - f32(f(o, 0x178));
            if (h < 0.0f) h = 0.0f;
            const f32 most = f(o, 0x2d0);
            if (!(h < most)) h = most;
            f(o, 0x2cc) = h;
            if (h <= 0.0f) post(o, kMsgKill);
        }
    } else {
        const f32 h = f(o, 0x2cc);
        if (h > 0.0f && f32(f(o, 0x2d0)) != h) {
            const f32 rate = f(p8(u32(g_00576790)), 0x40);
            f32 nh = std::fmaf(rate, engine::obj_time_rate2(ptr<engine::ObjHdr>(u32(w(o, 4))), 0), f32(f(o, 0x2cc)));
            const f32 most = f(o, 0x2d0);
            if (!(nh < most)) nh = most;
            f(o, 0x2cc) = nh;
        } else if (h <= 0.0f) {
            const u32 field = u32(w(o, 0x2b8)) + 0x54;
            const u32 off = w(p8(field), 0);
            const u32 death = off ? off + field : 0u;
            const u32 set = w(p8(u32(w(o, 0x1c0))), 0xb0);
            const u32 cur = set ? u32(w(p8(set), 0x68)) : 0u;
            if (death != cur) post(o, kMsgKill);
        }
    }
    if (f32(f(o, 0x2cc)) == f32(f(o, 0x2d0))) model_obj_material_drop2(model_part(o));
    if (engine::vcall<f32>(o, 27) != 1.0f && w(o, 0x2c4)) creature_hurt_glow2(p8(u32(w(o, 0x2c4))), o);
}

// @gow2 0007c144
void passive_take_hit2(f32 rate, u8* o) {
    const f32 amount = f(o, 0x2b0);
    if (amount != 0.0f && f32(f(o, 0x2e0)) == 0.0f) {
        auto* node = ptr<engine::WorldNode>(u32(w(o, 4)));
        u8* m = reinterpret_cast<u8*>(node) + 0x20;
        if (s16(at<be<u16>>(node, 0x60)) != -1) {
            if (u64(at<be<u64>>(node, 0x68)) != u64(engine::g_xform_stamp)) engine::node_update_world(node, engine::g_xform_stamp);
            m = reinterpret_cast<u8*>(node) + 0x70;
        }
        f32 x = f32(f(o, 0x2a0)) + f32(f(m, 0x20));
        f32 z = f32(f(m, 0x28)) + f32(f(o, 0x2a8));
        const f32 hw = f32(f(m, 0x2c)) + f32(f(o, 0x2ac));
        f32 y = 0.0f;
        const f32 len = std::sqrt(std::fmaf(z, z, std::fmaf(x, x, 0.0f)));
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            y = ((inv * 0.0f) * 6.0f) * 16.0f;
            x = x * inv;
            z = z * inv;
        }
        const f32 sc = engine::vcall<f32>(o, 23);
        s32 kind = 8;
        void* fx = nullptr;
        if (const u32 h = w(o, 0x2b4)) {
            fx = engine::find_named_hash2(h, nullptr);
            if (fx && (static_cast<u8*>(fx)[0x2b] & 0x10)) kind = 0xe;
        }
        u8* diff = gbl_table(0xc4) + s32(s16(u16(g_005434a0))) * 0x38;
        const engine::Vec4 push{(rate * ((x * 6.0f) * 16.0f)) * sc, (rate * y) * sc, (rate * ((z * 6.0f) * 16.0f)) * sc,
                                (rate * ((hw * 6.0f) * 16.0f)) * sc};
        hv_take_hit2(f32(f(diff, 4)) * amount, p8(u32(w(o, 0x1c0))), 0, 0, -1, -1, u32(addr_of(fx)), push, 0, kind);
        f(o, 0x2e0) = 1.0f;
    } else {
        f32 t = f32(f(o, 0x2e0)) - rate;
        if (t < 0.0f) t = 0.0f;
        f(o, 0x2e0) = t;
    }
    alignas(16) be<f32> zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    engine::vcall<void>(o, 22, 0.0f, static_cast<const be<f32>*>(zero), 0u, 0u);
}

}
