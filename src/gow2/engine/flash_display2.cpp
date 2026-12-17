#include <cmath>
#include <cstring>

#include "engine/mem/heap.h"
#include "gow1/engine/object.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "gow2/engine/flash_player2.h"

extern "C" {
extern gowc::be<gowc::u32> g_007f2e4c;
extern gowc::be<gowc::u32> g_007f437c;
extern gowc::be<gowc::u32> g_007f2e50;
extern gowc::be<gowc::u32> g_007f2e60;
extern gowc::be<gowc::u32> g_007f2e64;
extern gowc::u8 g_00822544[];

}

namespace gowc::engine {

void pc_flash_start(const void* player);
s32 pc_flash_ticks(const void* player, s32 ticks);

namespace {

u32 w32(u32 a) { return *ptr<be<u32>>(a); }
be<u32>& wr(u32 a) { return *ptr<be<u32>>(a); }
be<f32>& fr(u32 a) { return *ptr<be<f32>>(a); }
be<u16>& hr(u32 a) { return *ptr<be<u16>>(a); }

// @gow2 0026c55c
u32 engine_pad_bits2(u32 pad) {
    const u32 base = pad * 0x7c;
    u32 bits = *reinterpret_cast<const be<u16>*>(g_00822544 + base + 0x2a);
    for (u32 i = 0, bit = 0x10; i < 2; ++i, bit += 4) {
        const u8* st = g_00822544 + base + 0x38 + i * 0x20;
        const f32 y = *reinterpret_cast<const be<f32>*>(st + 0x1c);
        const f32 x = *reinterpret_cast<const be<f32>*>(st + 0x18);
        if (!(y <= 0.5f)) bits |= 1u << bit;
        if (!(x <= 0.5f)) bits |= 1u << (bit + 1);
        if (!(y >= -0.5f)) bits |= 1u << (bit + 2);
        if (!(x >= -0.5f)) bits |= 1u << (bit + 3);
    }
    return bits;
}

// @gow2 00421740
u32 flash_obj_yes2(void*) { return 1; }

// @gow2 00421738
u32 flash_obj_no2(void*) { return 0; }

using Fn = void (*)();
#define GOWC_FN(f) reinterpret_cast<Fn>(f)
extern const Fn k_obj_vt2[];
extern const Fn k_sprite_vt2[];
extern const Fn k_text_vt2[];
extern const Fn k_button_vt2[];
extern const Fn k_edit_vt2[];

void set_vt(u32 o, const Fn* vt) { wr(o) = addr_of(vt); }

void slots_free2(u32 slots, u32 def) {
    for (s32 i = 0; i < s32(u32(hr(def + 0xa))); ++i) {
        const u32 o = w32(slots + u32(i) * 8);
        if (!o) continue;
        vcall<void>(ptr<void>(o), 0);
        flash_free2(ptr<void>(w32(slots + u32(i) * 8)));
    }
    flash_free2(ptr<void>(slots));
}

// @gow2 0026c0f4 @gow2 002694cc
void vars_free2(u32 vars) {
    for (u32 e = w32(vars); e != 0;) {
        const u32 next = w32(e + 8);
        flash_value_free(ptr<void>(w32(e)));
        flash_value_free(ptr<void>(w32(e + 4)));
        flash_free2(ptr<void>(e));
        e = next;
    }
}

}

// @gow2 0026c83c
void edit_release2(u32 o) {
    for (s32 i = 0; i < s32(u32(hr(o + 0x18))); ++i) {
        const u32 g = w32(w32(o + 0xc) + (u32(hr(o + 0x16)) + u32(i)) * 8);
        vcall<void>(ptr<void>(g), 0);
        flash_free2(ptr<void>(g));
    }
    if (w32(o + 0xc)) {
        flash_free2(ptr<void>(w32(o + 0xc)));
        wr(o + 0xc) = 0;
    }
    hr(o + 0x16) = 0;
    hr(o + 0x18) = 0;
}

namespace {

// @gow2 00421778 @gow2 0026d3c4
void flash_obj_dtor2(void* o) { set_vt(addr_of(o), k_obj_vt2); }
// @gow2 00421748
void flash_obj_destroy2(void* o) {
    set_vt(addr_of(o), k_obj_vt2);
    mem::free_checked(o);
}

// @gow2 004219d8
void sprite_dtor2(void* p) {
    const u32 s = addr_of(p);
    set_vt(s, k_sprite_vt2);
    if (auto hook = *ptr<bfn<void(u32, u32, Mat4*)>>(s + 0x5c)) hook(s, 2, nullptr);
    slots_free2(w32(s + 0x28), w32(s + 0x1c));
    vars_free2(s + 0x24);
    set_vt(s, k_obj_vt2);
}
// @gow2 00421890
void sprite_destroy2(void* p) {
    sprite_dtor2(p);
    mem::free_checked(p);
}

// @gow2 00421784
void button_dtor2(void* p) {
    const u32 b = addr_of(p);
    set_vt(b, k_button_vt2);
    slots_free2(w32(b + 0xc), w32(b + 8));
    set_vt(b, k_obj_vt2);
}
// @gow2 00421b08
void button_destroy2(void* p) {
    button_dtor2(p);
    mem::free_checked(p);
}

// @gow2 0026d3b8
void text_dtor2(void* o) { set_vt(addr_of(o), k_obj_vt2); }
// @gow2 0026d388
void text_destroy2(void* o) {
    set_vt(addr_of(o), k_obj_vt2);
    mem::free_checked(o);
}

// @gow2 0026d2a0 @gow2 0026d314
void edit_dtor2(void* p) {
    const u32 o = addr_of(p);
    set_vt(o, k_edit_vt2);
    if ((w32(o + 0x18) & 0x4000) && w32(o + 0x10)) flash_value_free(ptr<void>(w32(o + 0x10)));
    edit_release2(o);
    set_vt(o, k_obj_vt2);
}
// @gow2 0026d220
void edit_destroy2(void* p) {
    edit_dtor2(p);
    mem::free_checked(p);
}

const Fn k_obj_vt2[] = {GOWC_FN(flash_obj_dtor2), GOWC_FN(flash_obj_destroy2), GOWC_FN(flash_obj_no2)};      // @gow2 00516060
const Fn k_sprite_vt2[] = {GOWC_FN(sprite_dtor2), GOWC_FN(sprite_destroy2), GOWC_FN(flash_obj_yes2)};    // @gow2 00516048
const Fn k_text_vt2[] = {GOWC_FN(text_dtor2), GOWC_FN(text_destroy2), GOWC_FN(flash_obj_no2)};           // @gow2 00516030
const Fn k_button_vt2[] = {GOWC_FN(button_dtor2), GOWC_FN(button_destroy2), GOWC_FN(flash_obj_no2)};     // @gow2 00516078
const Fn k_edit_vt2[] = {GOWC_FN(edit_dtor2), GOWC_FN(edit_destroy2), GOWC_FN(flash_obj_no2)};           // @gow2 00516018
#undef GOWC_FN

}

FlashPoolSlot g_flash_pools2[8] = {   // @gow2 0056b948
    {8, 0x1e0, nullptr},   {0x10, 0x190, nullptr}, {0x20, 0xc8, nullptr}, {0x40, 0x50, nullptr},
    {0x64, 0x12c, nullptr}, {0xa0, 0x18, nullptr},  {0x100, 0x18, nullptr}, {0x200, 8, nullptr},
};

// @gow2 00270f3c
void* flash_alloc2(u32 size) {
    for (FlashPoolSlot& s : g_flash_pools2) {
        if (u32(s.elem_size) >= size && s.pool->free.get()) return mem::pool_alloc(s.pool.get());
    }
    return nullptr;
}

// @gow2 00270ce8
void flash_free2(void* p) {
    const u32 a = addr_of(p);
    for (FlashPoolSlot& s : g_flash_pools2) {
        const u32 first = addr_of(s.pool.get()) + 0x18;
        if (first <= a && a <= u32(s.elem_size) * u32(s.count) + first) {
            mem::pool_free(s.pool.get(), p);
            return;
        }
    }
}

// @gow2 00269064
void flash_vars_clear2(u32 vars) { wr(vars) = 0; }

// @gow2 0026c4cc
u32 sprite_of2(u32 o) {
    for (; o; o = w32(o + 4)) {
        if (vcall<u32>(ptr<void>(o), 2)) return o;
    }
    return 0;
}

u32 slot_entry2(u32 list, u32 size) {
    const u32 lists = g_007f437c;
    const u32 t = u32(g_007f2e50) * 2 + list;
    wr(lists + 0x20 + t * 4) = w32(lists + 0x20 + t * 4) + 1;
    const u32 used = g_007f2e64;
    g_007f2e64 = used + size;
    return used + u32(g_007f2e60);
}
void slot_append2(u32 list, u32 e) {
    const u32 head = g_007f437c + (u32(g_007f2e50) * 2 + list) * 8;
    if (const u32 tail = w32(head + 4)) wr(tail) = e;
    else wr(head) = e;
    wr(e) = 0;
    wr(head + 4) = e;
}

// PC: a face-button symbol taken off (and its disc), icon on the overlay
void pc_button_shape2(u32 p, u32 shape, u32 parts, const Mat4* mm, const be<u16>* cx, u32 e);
void pc_button_sprite2(u32 def, u32 p, const Mat4* world, const be<u16>* cx);
void pc_button_sprite2_done(u32 def);

// @gow2 0026cb8c
void flash_shape_draw2(u32 shape, u32 parent, u32 depth, const Mat4* m, const be<u16>* cx, s32 list, u32 extra) {
    (void)depth;
    if (u16(hr(shape + 4)) == 0xffff || u16(cx[3]) == 0) return;
    const u32 p = w32(sprite_of2(parent) + 0x20);
    const u32 cache = p + 0xca4 + u32(list) * 8;
    if (s16(u16(hr(cache))) != s16(u16(cx[0])) || s16(u16(hr(cache + 2))) != s16(u16(cx[1])) ||
        s16(u16(hr(cache + 4))) != s16(u16(cx[2])) || s16(u16(hr(cache + 6))) != s16(u16(cx[3]))) {
        const u32 e = slot_entry2(u32(list), 0x10);
        wr(e + 4) = 1;
        for (u32 i = 0; i < 4; ++i) hr(e + 8 + 2 * i) = cx[i];
        slot_append2(u32(list), e);
        for (u32 i = 0; i < 4; ++i) hr(cache + 2 * i) = cx[i];
    }
    mem::DoubleArenaStats* arena = render::g_video.arena.get();
    auto* mm = reinterpret_cast<Mat4*>(arena->hi.get()) - 1;
    arena->hi = reinterpret_cast<u8*>(mm);
    for (u32 i = 0; i < 8; ++i) mm->m[i] = f32(m->m[i]) * 16.0f;
    for (u32 i = 8; i < 16; ++i) mm->m[i] = m->m[i];
    const u32 e = slot_entry2(u32(list), 0x18);
    wr(e + 4) = 0;
    wr(e + 0xc) = addr_of(mm);
    wr(e + 0x14) = extra;
    wr(e + 8) = p;
    wr(e + 0x10) = shape;
    slot_append2(u32(list), e);
    const u32 base = w32(w32(w32(p + 0xc64) + 0xe8));
    const u32 rec = base + w32(base + 0x18 + u32(hr(shape + 4)) * 4);
    const u32 n = hr(rec + w32(rec + 4) + 4);
    wr(g_007f437c + 0x30) = w32(g_007f437c + 0x30) + n;
    pc_button_shape2(p, shape, n, mm, cx, e);   // PC: PS button icons shown as the PC's (pc_button_icons.cpp)
}

// @gow2 00269538
void action_queue2(u32 code, u32 obj, u32 at_end) {
    const u32 p = w32(sprite_of2(obj) + 0x20);
    const u32 a = addr_of(flash_alloc2(0xc));
    wr(a) = code;
    wr(a + 8) = 0;
    wr(a + 4) = obj;
    if (at_end) {
        if (!w32(p + 0xc5c)) wr(p + 0xc58) = a;
        else wr(w32(p + 0xc5c) + 8) = a;
        wr(p + 0xc5c) = a;
        return;
    }
    if (!w32(p + 0xc58)) wr(p + 0xc5c) = a;
    else wr(a + 8) = w32(p + 0xc58);
    wr(p + 0xc58) = a;
}

void flash_sprite_update2(u32 def, u32 s, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag);

// @gow2 0026c160
void place_matrix2(Mat4* out, u32 rec, const Mat4* m) {
    auto W = [&](u32 off) { return f32(s32(w32(rec + off))) * 1.52587890625e-05f; };
    auto H = [&](u32 off) { return f32(s32(s16(u16(hr(rec + off))))); };
    auto M = [&](u32 i) { return f32(m->m[i]); };
    const f32 a = W(0), b = W(4), c = W(8), d = W(0xc), tx = H(0x10), ty = H(0x12);
    for (u32 i = 0; i < 4; ++i) {
        out->m[i] = std::fmaf(M(i), a, b * M(4 + i));
        out->m[4 + i] = std::fmaf(M(i), c, d * M(4 + i));
        out->m[8 + i] = M(8 + i);
        out->m[12 + i] = std::fmaf(M(i), tx, ty * M(4 + i)) + M(12 + i);
    }
}

namespace {

void slot_release2(u32 slot) {
    const u32 o = w32(slot);
    if (!o) return;
    vcall<void>(ptr<void>(o), 0);
    flash_free2(ptr<void>(w32(slot)));
    wr(slot) = 0;
}

u32 slots_new2(u32 def) {
    const u32 slots = addr_of(flash_alloc2((u32(hr(def + 0xa)) << 3) & 0x7fff8));
    for (s32 i = 0; i < s32(u32(hr(def + 0xa))); ++i) {
        wr(slots + 8 * i + 4) = 0;
        wr(slots + 8 * i) = 0;
    }
    return slots;
}

}

u32 sprite_new2(u32 parent, u32 name, u32 def, u32 p) {
    const u32 o = addr_of(flash_alloc2(0x64));
    wr(o) = addr_of(k_sprite_vt2);
    wr(o + 4) = parent;
    flash_vars_clear2(o + 0x24);
    wr(o + 0x10) = u32(-1);
    wr(o + 8) = name;
    wr(o + 0xc) = 1;
    hr(o + 0x1a) = 0;
    wr(o + 0x14) = 0;
    hr(o + 0x18) = 0;
    wr(o + 0x1c) = def;
    wr(o + 0x20) = p;
    wr(o + 0x28) = slots_new2(def);
    wr(o + 0x2c) = 0xff0f0f0fu;
    fr(o + 0x30) = 0.1f;
    fr(o + 0x54) = 100.0f;
    fr(o + 0x48) = 100.0f;
    wr(o + 0x58) = 0;
    wr(o + 0x38) = 1;
    wr(o + 0x60) = 0;
    wr(o + 0x34) = 0;
    wr(o + 0x40) = 0;
    wr(o + 0x3c) = 0;
    fr(o + 0x44) = 100.0f;
    wr(o + 0x50) = 0;
    wr(o + 0x4c) = 0;
    wr(o + 0x5c) = 0;
    return o;
}

namespace {

void button_update2(u32 def, u32 b, u32 p, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag);

// @gow2 0026f640
void timeline_update2(u32 def, u32 parent, u32 slots, u32 p, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag,
                      u32 frame) {
    const u32 mv = w32(p + 0xc50);
    for (u32 d = 0; d < u32(hr(def + 0xa)); ++d) {
        const u32 slot = slots + 8 * d;
        const u32 track = w32(def) + 8 * d;
        const u32 places = w32(track);
        u32 rec = w32(slot + 4);
        u32 changed = 0;
        if (!rec) {
            rec = places;
            if (u32(hr(rec)) > frame) continue;
        } else if (u32(hr(rec)) > frame) {
            const u32 chr = hr(rec + 2);
            u32 q = rec - 10;
            bool found = false;
            for (; q >= places; q -= 10) {
                if (u32(hr(q + 2)) != chr) changed = 1;
                if (u32(hr(q)) <= frame) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                wr(slot + 4) = 0;
                slot_release2(slot);
                continue;
            }
            rec = q;
        }
        while (u32(hr(rec)) < frame) {
            if ((rec - places) / 10 == u32(hr(track + 6)) - 1) break;
            const u32 nx = rec + 10;
            if (u32(hr(nx)) > frame) break;
            if (hr(rec + 2) != hr(nx + 2)) changed = 1;
            rec = nx;
        }
        wr(slot + 4) = rec;
        const u32 chr = hr(rec + 2);
        if (chr == 0) {
            slot_release2(slot);
            continue;
        }
        if (w32(slot) && changed) slot_release2(slot);
        const u32 at = depth + u32(hr(track + 4));
        Mat4 pm;
        if (u32(hr(rec + 4)) == 0) pm = *m;
        else place_matrix2(&pm, w32(mv + 0x24) + u32(hr(rec + 4)) * 0x14, m);
        be<u16> c[4];
        if (u32(hr(rec + 6)) == 0) {
            for (u32 i = 0; i < 4; ++i) c[i] = cx[i];
        } else {
            const u32 e = w32(mv + 0x28) + u32(hr(rec + 6)) * 8;
            for (u32 i = 0; i < 4; ++i) c[i] = u16((s32(s16(u16(hr(e + 2 * i)))) * s32(s16(u16(cx[i])))) >> 8);
        }
        const u32 ch = w32(mv + 4) + chr * 4;
        const u32 idx = hr(ch + 2);
        switch (u32(hr(ch))) {
            case 1:
                if (u32(c[3]) != 0) flash_shape_draw2(w32(mv + 8) + idx * 8, parent, u16(at), &pm, c, flag, 0);
                break;
            case 4:
                if (u32(c[3]) == 0) break;
                if (!w32(slot)) {
                    const u32 o = addr_of(flash_alloc2(0xc));
                    wr(o) = addr_of(k_text_vt2);
                    wr(o + 4) = parent;
                    wr(o + 8) = p;
                    wr(slot) = o;
                }
                text_update2(w32(mv + 0x10) + idx * 0x1c, w32(slot), u16(at), &pm, c, flag);
                break;
            case 5:
                if (u32(c[3]) == 0) break;
                if (!w32(slot)) {
                    const u32 o = addr_of(flash_alloc2(0x1c));
                    wr(o) = addr_of(k_edit_vt2);
                    wr(o + 4) = parent;
                    hr(o + 0x18) = 0;
                    hr(o + 0x1a) = u16(u16(hr(o + 0x1a)) & 0x3fff);
                    hr(o + 0x14) = 0;
                    wr(o + 0x10) = 0;
                    wr(o + 8) = p;
                    wr(o + 0xc) = 0;
                    hr(o + 0x16) = 0;
                    wr(slot) = o;
                }
                edit_update2(w32(mv + 0x14) + idx * 0x20, w32(slot), u16(at), &pm, c, flag);
                break;
            case 6: {
                const u32 bdef = w32(mv + 0x18) + idx * 0xc;
                if (!w32(slot)) {
                    const u32 o = addr_of(flash_alloc2(0x10));
                    wr(o) = addr_of(k_button_vt2);
                    wr(o + 4) = parent;
                    wr(o + 8) = w32(bdef);
                    wr(o + 0xc) = slots_new2(w32(bdef));
                    wr(slot) = o;
                }
                button_update2(bdef, w32(slot), p, u16(at), &pm, c, flag);
                break;
            }
            case 7: {
                const u32 sdef = w32(mv + 0x1c) + idx * 0x18;
                if (!w32(slot)) {
                    u32 name = 0;
                    if (u32(hr(rec + 8)) != 0xffff) name = u32(hr(rec + 8)) + w32(mv + 0x2c);
                    wr(slot) = sprite_new2(parent, name, sdef, p);
                }
                flash_sprite_update2(sdef, w32(slot), u16(at), &pm, c, flag);
                break;
            }
            default:
                break;
        }
    }
}

// @gow2 0026fff8
void button_update2(u32 def, u32 b, u32 p, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag) {
    u32 held = 0;
    for (u32 i = 0; i < u32(hr(def + 8)); ++i) {
        const u32 c = w32(def + 4) + 0x10 * i;
        const u32 f = hr(c + 0xc);
        if (f & 1) held |= w32(c + 8) & w32(p + 0xc8c);
        if (f & 2) held |= w32(c + 8) & w32(p + 0xc90);
        if (w32(p + 0xc78)) continue;
        const u32 mask = w32(c + 8);
        u32 fire = 0;
        if (mask & w32(p + 0xc94)) fire = (f & 5) == 5;
        if (mask & w32(p + 0xc9c)) fire |= (f & 6) == 6;
        if (mask & w32(p + 0xc98)) fire |= (f & 9) == 9;
        if (mask & w32(p + 0xca0)) fire |= (f & 0xa) == 0xa;
        if ((f & 0x10) && w32(p + 0xc7c)) {
            wr(p + 0xc7c) = 0;
            fire = 1;
        }
        if (fire) action_queue2(w32(c), b, 0);
    }
    timeline_update2(w32(def), b, w32(b + 0xc), p, u16(depth), m, cx, flag, held ? 2 : 0);
}

}

// @gow2 0027024c
void flash_sprite_update2(u32 def, u32 s, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag) {
    if (!w32(s + 0x38)) return;
    if (hr(s + 0x1a)) flag = u16(hr(s + 0x1a)) == 2;
    const u32 p = w32(s + 0x20);
    if (!w32(p + 0xc78)) {
        const s32 old = s32(w32(s + 0x10));
        const u32 first = old == -1 ? 1 : 0;
        const u32 cmd = hr(s + 0x18);
        s32 cur = old;
        u32 playing;
        if (cmd == 1 || cmd == 0x81) {
            playing = 1;
            wr(s + 0xc) = 1;
            cur = s32(w32(s + 0x14));
            wr(s + 0x10) = u32(cur);
        } else if (cmd == 2) {
            playing = 0;
            wr(s + 0xc) = 0;
        } else if (cmd == 0x82) {
            playing = 0;
            wr(s + 0xc) = 0;
            cur = s32(w32(s + 0x14));
            wr(s + 0x10) = u32(cur);
        } else {
            playing = w32(s + 0xc);
            if (playing) {
                cur = s32(w32(s + 0x14));
                wr(s + 0x10) = u32(cur);
            }
        }
        const u32 frames = hr(def + 8);
        if (u32(cur) >= frames) {
            if (w32(s + 4) || w32(p + 0xc74)) wr(s + 0x10) = 0;
            else wr(s + 0x10) = frames - 1;
        }
        if ((playing && s32(w32(s + 0x10)) != old) || cmd == 0x81 || cmd == 0x82) {
            const u32 n = hr(def + 0xc);
            const s32 at = s32(w32(s + 0x10));
            u32 e = w32(def + 4);
            for (u32 i = 0; i < n; ++i, e += 0xc) {
                const u32 f = hr(e + 4);
                if (at == s32(f)) {
                    for (u32 j = 0; j < u32(hr(e + 6)); ++j) action_queue2(w32(w32(e) + j * 8), s, first);
                    playing = w32(s + 0xc);
                    break;
                }
                if (u32(at) < f) break;
            }
        }
        if (playing) wr(s + 0x14) = w32(s + 0x10) + 1;
        hr(s + 0x18) = 0;
    }
    Mat4 local;
    const f32 xs = fr(s + 0x44), ys = fr(s + 0x48);
    for (u32 i = 0; i < 16; ++i) local.m[i] = 0.0f;
    if (xs == 100.0f && ys == 100.0f) {
        local.m[0] = 1.0f;
        local.m[5] = 1.0f;
    } else {
        local.m[0] = xs * 0.01f;
        local.m[5] = ys * 0.01f;
    }
    local.m[10] = 1.0f;
    local.m[15] = 1.0f;
    const f32 rot = fr(s + 0x58);
    if (rot != 0.0f) {
        Mat4 r;
        for (u32 i = 0; i < 16; ++i) r.m[i] = (i % 5) == 0 ? 1.0f : 0.0f;
        mat_rotate_z(&r, (rot / 180.0f) * 3.14159274f);
        Mat4 t;
        render::mat4_mul(&t, &local, &r);
        local = t;
    }
    local.m[14] = 0.0f;
    local.m[15] = 1.0f;
    local.m[13] = f32(fr(s + 0x40)) * 20.0f;
    local.m[12] = f32(fr(s + 0x3c)) * 20.0f;
    Mat4 world;
    render::mat4_mul(&world, &local, m);
    local = world;
    be<u16> c[4];
    for (u32 i = 0; i < 4; ++i) c[i] = cx[i];
    const f32 alpha = fr(s + 0x54);
    if (alpha != 100.0f) c[3] = u16(s32((alpha / 100.0f) * f32(s32(s16(u16(cx[3]))))));
    if (auto hook = *ptr<bfn<void(u32, u32, Mat4*)>>(s + 0x5c)) hook(s, 0, &local);
    pc_button_sprite2(def, p, &local, c);   // PC: a level movie's button sprite starts
    timeline_update2(def, s, w32(s + 0x28), p, u16(depth), &local, c, flag, hr(s + 0x12));
    pc_button_sprite2_done(def);            // PC: feature
}

namespace {

// @gow2 00269324
void sources_frame2(FlashPlayer2* p) {
    for (u32 s = addr_of(p->sources.get()); s; s = w32(s + 0x10)) vcall<void>(ptr<void>(s), 4);
}

// @gow2 0026cfd8
void player_frame_input2(FlashPlayer2* p) {
    u32 b = engine_pad_bits2(0);
    p->pressed0 = u32(p->pressed0) | (b & ~u32(p->pad[0]));
    p->released0 = u32(p->released0) | (u32(p->pad[0]) & ~b);
    p->pad[0] = b;
    b = engine_pad_bits2(1);
    p->pressed1 = u32(p->pressed1) | (b & ~u32(p->pad[1]));
    p->released1 = u32(p->released1) | (u32(p->pad[1]) & ~b);
    p->pad[1] = b;
    const u32 mv = addr_of(p->movie.get());
    const u32 v = g_007f2e4c;
    const f32 half_w = f32(u32(hr(mv + 0x34))) * -0.5f;
    const u32 h = hr(mv + 0x36);
    const u32 head = v + 0x360;
    const u32 l = w32(head);
    const u32 cam = l != head ? w32(l + 8) : 0;
    if (w32(v + 0x3a0) != 0 || (cam && (w32(cam + 0x100) & 3) != 0)) render::view_update(ptr<render::View>(v));
    const f32 r = (f32(u32(hr(mv + 0x34))) / f32(h)) / 1.33333337f;
    const f32 tan_x = fr(v + 0x380);
    auto row = [&](u32 i, f32 a, f32 bb, f32 c, f32 d) {
        p->m0.m[i * 4 + 0] = a;
        p->m0.m[i * 4 + 1] = bb;
        p->m0.m[i * 4 + 2] = c;
        p->m0.m[i * 4 + 3] = d;
    };
    row(0, 0.1f, 0.0f, 0.0f, 0.0f);
    row(1, 0.0f, r * -0.1f, 0.0f, 0.0f);
    row(2, 0.0f, 0.0f, 0.1f, 0.0f);
    row(3, half_w * 0.1f, (f32(h) * 0.5f) * (r * 0.1f), (half_w / tan_x) * 0.1f, 0.1f);
    p->view = ptr<void>(w32(v + 0x3b8));
    std::memset(p->_ca4, 0, sizeof(p->_ca4));
}

// @gow2 0026c618
void player_clear_edges2(FlashPlayer2* p) {
    if (u32(p->same_frame)) return;
    p->released1 = 0;
    p->pressed0 = 0;
    p->released0 = 0;
    p->pressed1 = 0;
}

// @gow2 0026c064
void player_run_actions2(FlashPlayer2* p) {
    if (!u32(p->same_frame)) {
        const u32 st = addr_of(p) + 0x48;
        wr(st + 0xc04) = 0;
        wr(st + 0xc00) = 0;
        for (u32 a = addr_of(p->actions.get()); a;) {
            flash_run_action2(w32(a), w32(a + 4));
            const u32 next = w32(a + 8);
            flash_free2(ptr<void>(a));
            a = next;
        }
    }
    p->actions_tail = nullptr;
    p->actions = nullptr;
}

}

// @gow2 00276898
void flash_inst_advance2(FlashInst* f) {
    if (!g_flash_pools2[0].pool) {
        mem::heap_push(mem::g_root_heap.get());
        for (FlashPoolSlot& s : g_flash_pools2) {
            s.pool = mem::pool_create(mem::heap_current(), s.elem_size, s.count, 0, 8);
        }
        mem::heap_pop();
    }
    FlashPlayer2* p = player2(f);
    if (!p->root) {
        p->root = ptr<void>(sprite_new2(0, 0, w32(addr_of(p->movie.get()) + 0x20), addr_of(p)));
        p = player2(f);
    }
    s32 ticks;
    if (s32(p->start) < 0) {
        p->start = render::g_video.frame;
        pc_flash_start(p);
        ticks = 0;
    } else {
        ticks = s32(render::g_video.frame) - s32(p->start);
        if (s32(u32(p->ticks)) == ticks) return;
    }
    p->ticks = u32(ticks);
    const s64 frame = (s64(pc_flash_ticks(p, s32(u32(p->ticks)))) * s64(u32(hr(addr_of(p->movie.get()) + 0x32)))) / 0x3c00;
    if (s32(p->frame) < 0 || s32(frame) > s32(p->frame)) {
        p->frame = s32(frame);
        p->same_frame = 0;
    } else {
        p->same_frame = 1;
    }
    sources_frame2(p);
    player_frame_input2(p);
    p = player2(f);
    flash_sprite_update2(w32(addr_of(p->movie.get()) + 0x20), addr_of(p->root.get()), 0, &p->m0, p->cx, 0);
    for (u32 i = 0; i < 4; ++i) {
        const u32 o = w32(addr_of(f) + 0xe0 + 4 * i);
        if (!o) continue;
        FlashPlayer2* pl = player2(f);
        flash_sprite_update2(w32(o + 0x1c), o, 0, &pl->m0, pl->cx, 0);
    }
    player_clear_edges2(player2(f));
    player_run_actions2(player2(f));
}

// @gow2 00276c20
void flash_inst_update2(ObjClass* c, ObjHdr* o) {
    if (u16(c->hdr.state) & 0x10) return;
    auto& cur = *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x50);
    cur = addr_of(o);
    flash_inst_advance2(static_cast<FlashInst*>(o));
    cur = 0;
}

// @gow2 00270e70
s32 flash_inst_remove_sprite2(u32 inst, u32 s) {
    for (u32 i = 0; i < 4; ++i) {
        if (w32(inst + 0xe0 + 4 * i) != s) continue;
        vcall<void>(ptr<void>(s), 0);
        flash_free2(ptr<void>(s));
        wr(inst + 0xe0 + 4 * i) = 0;
        return 1;
    }
    return 0;
}

// @gow2 002776a4
u32 flash_inst_add_sprite2(u32 inst, u32 def) {
    const u32 p = w32(inst + 0xdc);
    const u32 defs = w32(p + 0xc50);
    const u32 first = w32(defs + 0x1c);
    if (first > def) return 0;
    if (first + w32(defs + 0x50) * 0x18 <= def) return 0;
    for (u32 i = 0; i < 4; ++i) {
        if (w32(inst + 0xe0 + 4 * i)) continue;
        const u32 s = sprite_new2(0, 0, def, p);
        wr(inst + 0xe0 + 4 * i) = s;
        return s;
    }
    return 0;
}

}
