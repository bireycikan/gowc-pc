#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "engine/engine/flash_values.h"
#include "gow1/engine/object.h"
#include "gow1/render/view.h"
#include "gow2/engine/flash_player2.h"
#include "sdk/libc.h"

extern "C" {
extern gowc::u8 g_0056b918[0x30];
extern gowc::u8 g_007f0e30[8];
extern gowc::be<gowc::f32> g_0056baec;
}

namespace gowc::engine {

extern FlashPoolSlot g_flash_pools2[8];
void pc_button_text_sprite2(u32 def, const char* name);   // PC: pc_button_icons.cpp

u8 g_edit_max_made2;                      // @gow2 007f0de0
s32 g_edit_max_items2;                    // @gow2 007f0de8
u32 g_edit_keep2[16];                     // @gow2 007f0dec
s32 g_edit_keep_count2;                   // @gow2 007f0e2c

namespace {

u32 w32(u32 a) { return *ptr<be<u32>>(a); }
be<u32>& wr(u32 a) { return *ptr<be<u32>>(a); }
f32 f32at(u32 a) { return *ptr<be<f32>>(a); }
be<u16>& hr(u32 a) { return *ptr<be<u16>>(a); }
const char* mstr(u32 mv, u32 off) { return ptr<const char>(off + w32(mv + 0x2c)); }

s32 fctiwz(f32 v) {
    if (!(v > -2147483648.0f)) return INT32_MIN;
    if (v >= 2147483648.0f) return INT32_MAX;
    return s32(v);
}

u32 font_of2(u32 mv, u32 chr) { return w32(mv + 0xc) + u32(hr(w32(mv + 4) + chr * 4 + 2)) * 0x24; }

s16 advance2(u32 font, u32 g) { return s16(u16(hr(w32(font + 8) + g * 2))); }

void put_translation(Mat4* out, const Mat4* m, f32 x, f32 y, f32 z) {
    for (u32 c = 0; c < 4; ++c) {
        out->m[12 + c] = std::fmaf(f32(m->m[8 + c]), z, std::fmaf(x, f32(m->m[c]), y * f32(m->m[4 + c]))) +
                         f32(m->m[12 + c]);
    }
}

be<u16> mul_color(u32 byte, s16 c) { return u16((s32(byte + 1) * s32(c)) >> 8); }

int code_compare2(const void* a, const void* b) {
    return s32(u32(*static_cast<const be<u16>*>(a))) - s32(u32(*static_cast<const be<u16>*>(b)));
}

}

// @gow2 0026c3bc
void edit_put_glyph2(u32 o, u32 shape, s32 k, s16 x, s16 style) {
    if (s32(u32(hr(o + 0x16))) <= k) return;
    const u32 e = w32(o + 0xc) + u32(k) * 8;
    wr(e) = shape;
    hr(e + 4) = u16(x);
    hr(e + 6) = u16(style);
}

// @gow2 0026c7d4
u16 glyph_search2(u32 font, u16 c) {
    be<u16> key;
    key = c;
    const u32 codes = w32(font + 0xc);
    const void* hit = std::bsearch(&key, ptr<void>(codes), w32(font + 0x10), 2, code_compare2);
    if (!hit) return 0xffff;
    return u16((addr_of(hit) - codes) >> 1);
}

namespace {
u16 glyph_of2(u32 font, bool mapped, u32 c) {
    if (!mapped) return glyph_search2(font, u16(c));
    if (u16(c) > 0xff) return 0xffff;
    return hr(w32(font + 0xc) + u32(u16(c)) * 2);
}
}

// @gow2 0026c90c
void edit_alloc2(u32 o, s32 entries, s32 glyphs, s32 sprites) {
    if (!g_edit_max_made2) {
        g_edit_max_items2 = s32(u32(g_flash_pools2[7].elem_size) >> 3);
        g_edit_max_made2 = 1;
    }
    s32 total = glyphs + sprites;
    if (total > g_edit_max_items2) {
        total = g_edit_max_items2;
        glyphs = g_edit_max_items2 - sprites;
    }
    if (s32(u32(hr(o + 0x14))) != entries || s32(u32(hr(o + 0x18))) != sprites) {
        edit_release2(o);
        hr(o + 0x14) = u16(entries);
        hr(o + 0x16) = u16(glyphs);
        hr(o + 0x18) = u16(sprites);
        if (total == 0) return;
        wr(o + 0xc) = addr_of(flash_alloc2(u32(total) * 8));
        return;
    }
    for (s32 k = 0; k < sprites; ++k) g_edit_keep2[k] = w32(w32(o + 0xc) + (u32(hr(o + 0x16)) + u32(k)) * 8);
    g_edit_keep_count2 = sprites;
    if (s32(u32(hr(o + 0x16))) == glyphs) return;
    hr(o + 0x16) = u16(glyphs);
    if (const u32 items = w32(o + 0xc)) flash_free2(ptr<void>(items));
    wr(o + 0xc) = total ? addr_of(flash_alloc2(u32(total) * 8)) : 0;
}

// @gow2 0026d3d0
void edit_put_sprite2(u32 o, u32 def, s32 k, s16 x, s16 style) {
    u32 s = 0;
    if (const u32 kept = g_edit_keep2[k]) {
        g_edit_keep_count2 = g_edit_keep_count2 - 1;
        if (w32(kept + 0x1c) == def) {
            g_edit_keep2[k] = 0;
            s = kept;
        } else {
            vcall<void>(ptr<void>(kept), 0);
            flash_free2(ptr<void>(kept));
            g_edit_keep2[k] = 0;
        }
    }
    if (!s) s = sprite_new2(0, 0, def, w32(o + 8));
    const u32 e = w32(o + 0xc) + (u32(k) + u32(hr(o + 0x16))) * 8;
    wr(e) = s;
    hr(e + 4) = u16(x);
    hr(e + 6) = u16(style);
}

// @gow2 0026d630
void edit_layout2(u32 def, u32 o, const Mat4* m, const char* text) {
    const u32 s = sprite_of2(o);
    const u32 p = w32(s + 0x20);
    const u32 font = font_of2(w32(p + 0xc50), hr(def + 4));
    const bool mapped = (u32(hr(font + 0x20)) & 1) != 0;
    const auto* t8 = reinterpret_cast<const u8*>(text);
    const s32 n = s32(std::strlen(text));
    if (n <= 0) {
        edit_alloc2(o, 0, 0, 0);
        return;
    }
    char name[32];
    s16 widths[16];
    u32 texts[16];
    s32 starts[16], lens[16];
    u32 sprites[16];
    s32 glyphs = 0, nspr = 0, entries = 0, width = 0, open = -1;
    const u32 count = w32(font + 0x10);
    for (s32 i = 0; i < n; ++i) {
        const u16 c = u16(utf8_char(t8, &i, n));
        if (c == '[') {
            open = i + 1;
            continue;
        }
        if (c == ']' && open >= 0) {
            if (i <= open) continue;
            s32 len = i - open;
            if (len > 0x1e) len = 0x1f;
            std::strncpy(name, text + open, u32(len));
            name[len] = 0;
            if (name[0] != '*' && entries <= 0xf) {
                const s32 k = entries;
                texts[k] = 0;
                sprites[k] = 0;
                u16 w = 0;
                if (const u32 sd = flash_sprite_find2(p, name, 0)) {
                    sprites[k] = sd;
                    pc_button_text_sprite2(sd, name);   // PC: a button badge's PC icon
                    w = hr(sd + 0x12);
                    ++nspr;
                } else {
                    u32 type;
                    const void* val;
                    if (get_variable2(s, name, &type, &val) == 0) {
                        char* v = value_text(type, val);
                        const s32 vn = s32(std::strlen(v));
                        u32 sum = 0;
                        for (s32 j = 0; j < vn; ++j) {
                            const u16 g = glyph_of2(font, mapped, u32(utf8_char(reinterpret_cast<u8*>(v), &j, vn)));
                            if (g == 0xffff || count <= g) continue;
                            ++glyphs;
                            sum += hr(w32(font + 8) + u32(g) * 2);
                        }
                        texts[k] = addr_of(v);
                        w = u16(sum);
                    }
                }
                width += s16(w);
                ++entries;
                starts[k] = open;
                lens[k] = len;
                widths[k] = s16(w);
            }
            open = -1;
            continue;
        }
        if (open >= 0) continue;
        const u16 g = glyph_of2(font, mapped, c);
        if (g == 0xffff || count <= g) continue;
        ++glyphs;
        width += advance2(font, g);
    }
    edit_alloc2(o, entries, glyphs, nspr);
    if (glyphs + entries == 0) return;

    s32 x = s32(u32(hr(def + 0xe)) + u32(hr(def + 0x12)) + u32(hr(def + 0x16)));
    const f32 scale = f32(u32(hr(def + 6))) * 0.0009765625f;
    if (const u32 align = *ptr<u8>(def + 0x1e)) {
        const s32 room = s32(u32(hr(def + 0x1a))) - fctiwz(scale * f32(width));
        if (align == 1) x += room;
        else if (align == 2) x += room / 2;
    }
    u32 shapes;
    switch (u32(hr(font + 0x20)) & 6) {
        case 4: shapes = w32(font + 4); break;
        case 6: {
            const f32 sx = scale * f32(m->m[0]), sy = scale * f32(m->m[5]);
            shapes = std::fmaf(sx, sx, sy * sy) > f32at(font + 0x14) ? w32(font) : w32(font + 4);
            break;
        }
        case 2: shapes = w32(font); break;
        default: shapes = 0; break;
    }

    s32 k = 0, ks = 0, kspr = 0;
    s16 style = 0;
    for (s32 i = 0; i < n; ++i) {
        const u16 c = u16(utf8_char(t8, &i, n));
        if (c != '[') {
            const u16 g = glyph_of2(font, mapped, c);
            if (count <= g) continue;
            edit_put_glyph2(o, shapes + u32(g) * 8, k++, s16(x), style);
            x += fctiwz(scale * f32(advance2(font, g)));
            continue;
        }
        ++i;
        if (text[i] == '*') {
            ++i;
            style = 0;
            if (text[i] != ']') style = s16(s8(text[i++]) - 0x30);
            continue;
        }
        if (entries <= ks || starts[ks] != i) continue;
        i += lens[ks];
        if (const u32 sd = sprites[ks]) {
            edit_put_sprite2(o, sd, kspr++, s16(x), style);
            x += fctiwz(scale * f32(widths[ks]));
        } else if (const u32 v = texts[ks]) {
            const s32 vn = s32(std::strlen(ptr<const char>(v)));
            for (s32 j = 0; j < vn; ++j) {
                const u16 g = glyph_of2(font, mapped, u32(utf8_char(ptr<const u8>(v), &j, vn)));
                if (g == 0xffff || count <= g) continue;
                edit_put_glyph2(o, shapes + u32(g) * 8, k++, s16(x), style);
                x += fctiwz(scale * f32(advance2(font, g)));
            }
            flash_value_free(ptr<void>(v));
        }
        ++ks;
    }
}

// @gow2 0026df3c
void text_update2(u32 def, u32 o, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag) {
    const u32 s = sprite_of2(o);
    const u32 mv = w32(w32(s + 0x20) + 0xc50);
    f32 x = 0.0f, y = 0.0f, scale = 1.0f;
    Mat4 sm{};
    sm.m[0] = 1.0f;
    sm.m[5] = 1.0f;
    sm.m[10] = 1.0f;
    sm.m[15] = 1.0f;
    Mat4 tm;
    place_matrix2(&tm, def + 4, m);
    u32 font = 0;
    s16 col[4] = {0x100, 0x100, 0x100, 0x100};
    u32 at = w32(def);
    auto le16 = [](u32 a) { return u16(*ptr<u8>(a) | *ptr<u8>(a + 1) << 8); };
    bool glyphs_next = false;
    while (w32(def) + w32(def + 0x18) > at) {
        const u8 b = *ptr<u8>(at++);
        const bool style = !glyphs_next && (b >> 7) != 0;
        glyphs_next = style;
        if (style) {
            if (b & 8) {
                const u16 fid = le16(at);
                const u16 h = le16(at + 2);
                at += 4;
                font = font_of2(mv, fid);
                scale = f32(u32(h)) * 0.0009765625f;
                sm.m[0] = scale;
                sm.m[5] = scale;
            }
            if (b & 4) {
                for (u32 i = 0; i < 4; ++i) col[i] = s16(*ptr<u8>(at + i) + 1);
                at += 4;
            }
            if (b & 2) {
                x = f32(s16(le16(at)));
                at += 2;
            }
            if (b & 1) {
                y = f32(s16(le16(at)));
                at += 2;
            }
            continue;
        }
        const u32 count = b;
        u32 shapes;
        switch (u32(hr(font + 0x20)) & 6) {
            case 4: shapes = w32(font + 4); break;
            case 6: {
                Mat4 q;
                render::mat4_mul(&q, &sm, &tm);
                shapes = std::fmaf(f32(q.m[0]), f32(q.m[0]), f32(q.m[5]) * f32(q.m[5])) > f32at(font + 0x14)
                             ? w32(font)
                             : w32(font + 4);
                break;
            }
            case 2: shapes = w32(font); break;
            default: shapes = 0; break;
        }
        Mat4 gm;
        render::mat4_mul(&gm, &sm, &tm);
        const u32 shadow = w32(s + 0x2c);
        if (shadow & 0xff000000u) {
            const f32 off = (scale * f32at(s + 0x30)) * f32(u32(hr(font + 0x1a)));
            if (std::fabs(off) > 0.0001f && count != 0) {
                be<u16> sc[4];
                sc[0] = mul_color((shadow >> 16) & 0xff, s16(u16(cx[0])));
                sc[1] = mul_color((shadow >> 8) & 0xff, s16(u16(cx[1])));
                sc[2] = mul_color(shadow & 0xff, s16(u16(cx[2])));
                sc[3] = mul_color(shadow >> 24, s16(u16(cx[3])));
                const f32 sy = y + off;
                f32 sx = x;
                u32 e = at;
                for (u32 i = 0; i < count;) {
                    const u16 g = le16(e);
                    const s16 adv = s16(le16(e + 2));
                    e += 4;
                    ++i;
                    if (w32(font + 0x10) > g) {
                        put_translation(&gm, &tm, sx, sy, 0.0f);
                        flash_shape_draw2(shapes + u32(g) * 8, o, u16(depth), &gm, sc, flag, 1);
                    }
                    if (i == count) break;
                    sx += f32(adv);
                }
            }
        }
        be<u16> c[4];
        c[0] = u16((s32(col[2]) * s32(s16(u16(cx[0])))) >> 8);
        c[1] = u16((s32(col[1]) * s32(s16(u16(cx[1])))) >> 8);
        c[2] = u16((s32(col[0]) * s32(s16(u16(cx[2])))) >> 8);
        c[3] = u16((s32(col[3]) * s32(s16(u16(cx[3])))) >> 8);
        for (u32 i = 0; i < count;) {
            const u16 g = le16(at);
            const s16 adv = s16(le16(at + 2));
            at += 4;
            ++i;
            if (w32(font + 0x10) > g) {
                put_translation(&gm, &tm, x, y, 0.0f);
                flash_shape_draw2(shapes + u32(g) * 8, o, u16(depth), &gm, c, flag, 1);
            }
            x += f32(adv);
        }
    }
}

// @gow2 0026e720
void edit_update2(u32 def, u32 o, u32 depth, const Mat4* m, const be<u16>* cx, s32 flag) {
    const u32 s = sprite_of2(o);
    const u32 p = w32(s + 0x20);
    const u32 mv = w32(p + 0xc50);
    u32 type = 0;
    const void* val = nullptr;
    if (!(w32(o + 0x18) & 0x8000) && u32(hr(def)) != 0xffff && u32(hr(def + 2)) != 0xffff) {
        if (get_variable2(s, mstr(mv, hr(def)), &type, &val) != 0) {
            set_variable2(s, mstr(mv, hr(def)), 0, mstr(mv, hr(def + 2)));
        }
    }
    if (u32(hr(def + 4)) == 0 || u32(hr(def + 6)) == 0) return;
    if (u32(hr(def)) == 0xffff) {
        if (u32(hr(def + 2)) == 0xffff) return;
        type = 0;
        val = mstr(mv, hr(def + 2));
    } else if (get_variable2(s, mstr(mv, hr(def)), &type, &val) != 0) {
        return;
    }
    const u32 flags = w32(o + 0x18) | 0x8000;
    const u32 first = (w32(o + 0x18) & 0x8000) ? 0 : 1;
    wr(o + 0x18) = flags;

    auto take_text = [&](const char* v) {
        auto* c = static_cast<char*>(value_alloc(s32(std::strlen(v) + 1)));
        wr(o + 0x10) = addr_of(c);
        std::strcpy(c, v);
        hr(o + 0x14) = 0xffff;
    };
    u32 changed;
    switch (type) {
        case 0: {
            wr(o + 0x18) = flags | 0x4000;
            const char* v = static_cast<const char*>(val);
            const u32 old = w32(o + 0x10);
            if (first) {
                if (!v) {
                    hr(o + 0x14) = 0;
                    wr(o + 0x10) = 0;
                    return;
                }
                take_text(v);
                changed = 1;
            } else if (!v) {
                if (!old) return;
                flash_value_free(ptr<void>(old));
                hr(o + 0x14) = 0;
                wr(o + 0x10) = 0;
                changed = 1;
            } else if (!old) {
                take_text(v);
                changed = 1;
            } else if (std::strcmp(ptr<const char>(old), v) != 0) {
                flash_value_free(ptr<void>(old));
                take_text(v);
                changed = 1;
            } else {
                changed = u32(hr(o + 0x14)) > u32(hr(o + 0x18)) ? 1 : 0;
            }
            break;
        }
        case 1: {
            const f32 v = *static_cast<const be<f32>*>(val);
            changed = first ? 1 : (f32at(o + 0x10) != v ? 1 : 0);
            *ptr<be<f32>>(o + 0x10) = v;
            break;
        }
        case 5: {
            const u32 v = *static_cast<const u8*>(val);
            changed = first ? 1 : (v != w32(o + 0x10) ? 1 : 0);
            wr(o + 0x10) = v;
            break;
        }
        case 7: {
            const u32 v = *static_cast<const be<u32>*>(val);
            changed = first ? 1 : (v != w32(o + 0x10) ? 1 : 0);
            wr(o + 0x10) = v;
            break;
        }
        case 2: return;
        default: changed = first; break;
    }

    FlashTypeOn& t = g_flash_type_on;
    bool ps2_off = false;
    if (t.first) {
        const char* name = mstr(mv, hr(def));
        const u32 at = sdk::stricmp(name, t.first.get()) == 0 ? 1 : 0;
        t.at_first = at;
        bool on = true;
        if (u32(t.active) == 0) {
            t.active = at;
            on = at != 0;
        }
        if (on && std::strncmp(name, "PS2_", 4) != 0) {
            ps2_off = true;
            t.active = 0;
        }
    }
    if (changed) {
        const char* text;
        if (type != 0) text = value_text(type, val);
        else text = val ? static_cast<const char*>(val) : "";
        edit_layout2(def, o, m, text);
        if (type != 0) flash_value_free(const_cast<char*>(text));
        if (u32(t.at_first)) {
            t.shown = 0;
            t.time = 0.0f;
        }
    } else if (u32(t.at_first)) {
        t.shown = 0;
        t.time = f32(g_0056baec) + f32(t.time);
    }
    if (!w32(o + 0xc)) return;
    const s32 limit = u32(t.done) ? 9999 : fctiwz(f32at(addr_of(g_0056b918)) * f32(t.time));

    const u32 color = w32(def + 8);
    const s16 c0 = s16(u16(cx[0])), c1 = s16(u16(cx[1])), c2 = s16(u16(cx[2])), c3 = s16(u16(cx[3]));
    be<u16> cols[5][4];
    cols[0][0] = mul_color((color >> 16) & 0xff, c0);
    cols[0][1] = mul_color((color >> 8) & 0xff, c1);
    cols[0][2] = mul_color(color & 0xff, c2);
    cols[0][3] = mul_color(color >> 24, c3);
    for (u32 i = 0; i < 4; ++i) {
        cols[i + 1][0] = mul_color(g_0056b918[0x20 + i], c0);
        cols[i + 1][1] = mul_color(g_0056b918[0x28 + i], c1);
        cols[i + 1][2] = mul_color(g_007f0e30[i], c2);
        cols[i + 1][3] = u16(c3);
    }

    const f32 scale = f32(u32(hr(def + 6))) * 0.0009765625f;
    Mat4 sm{};
    sm.m[0] = scale;
    sm.m[5] = scale;
    sm.m[10] = 1.0f;
    sm.m[15] = 1.0f;
    Mat4 ms[5];
    render::mat4_mul(&ms[0], &sm, m);
    for (u32 i = 0; i < 4; ++i) {
        sm.m[4] = -f32at(addr_of(g_0056b918) + 4 + 4 * i);
        render::mat4_mul(&ms[i + 1], &sm, m);
    }

    const u32 font = font_of2(mv, hr(def + 4));
    const f32 fh = f32(u32(hr(font + 0x1a)));
    const s16 baseline = s16(u16(u32(fctiwz(scale * fh))));

    const u32 sh = w32(s + 0x2c);
    if (sh & 0xff000000u) {
        const f32 off = fh * (scale * f32at(s + 0x30));
        if (std::fabs(off) > 0.0001f) {
            be<u16> sc[4];
            sc[0] = mul_color((sh >> 16) & 0xff, c0);
            sc[1] = mul_color((sh >> 8) & 0xff, c1);
            sc[2] = mul_color(sh & 0xff, c2);
            sc[3] = mul_color(sh >> 24, c3);
            const s32 saved = t.shown;
            u32 g = w32(o + 0xc);
            for (s32 i = 0; i < s32(u32(hr(o + 0x16))); ++i, g += 8) {
                if (u32(t.active)) {
                    if (limit <= s32(t.shown)) break;
                    t.shown = s32(t.shown) + 1;
                }
                Mat4& gm = ms[s16(u16(hr(g + 6)))];
                put_translation(&gm, m, off + f32(s16(u16(hr(g + 4)))), off + f32(baseline), 0.0f);
                flash_shape_draw2(w32(g), o, u16(depth), &gm, sc, flag, 1);
            }
            t.shown = saved;
        }
    }

    s32 drawn = 0;
    u16 last_x = 0;
    u32 n = hr(o + 0x16);
    if (s32(n) > 0) {
        for (u32 g = w32(o + 0xc);; g += 8) {
            if (u32(t.active)) {
                if (limit <= s32(t.shown)) break;
                t.shown = s32(t.shown) + 1;
                last_x = hr(g + 4);
            }
            const s16 st = s16(u16(hr(g + 6)));
            put_translation(&ms[st], m, f32(s16(u16(hr(g + 4)))), f32(baseline), 0.0f);
            ++drawn;
            flash_shape_draw2(w32(g), o, u16(depth), &ms[st], cols[st], flag, 1);
            n = hr(o + 0x16);
            if (s32(n) <= drawn) break;
        }
    }
    const bool all = s32(n) == drawn;
    const s32 nspr = s32(u32(hr(o + 0x18)));
    if (nspr > 0) {
        u32 e = w32(o + 0xc) + n * 8;
        for (s32 j = 0;; e += 8) {
            if (u32(t.active) && !all && s16(last_x) < s16(u16(hr(e + 4)))) break;
            put_translation(&ms[0], m, f32(s16(u16(hr(e + 4)))), f32(baseline), 0.0f);
            ++j;
            const u32 sp = w32(e);
            flash_sprite_update2(w32(sp + 0x1c), sp, u16(depth), &ms[0], cx, flag);
            if (s32(u32(hr(o + 0x18))) <= j) break;
        }
    }
    if (ps2_off) t.active = 1;
    else if (u32(t.active) == 0) return;
    const u32 still = sdk::stricmp(mstr(mv, hr(def)), t.last.get()) != 0 ? 1 : 0;
    t.active = still;
    if (!still) t.done = all ? 1 : 0;
}

}
