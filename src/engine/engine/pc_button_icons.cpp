// PC: the games' PlayStation button icons shown as the PC's (Xbox buttons or key caps, platform/pc_ui.h)
#include "gowc/game.h"
#include "gow1/engine/flash_movie.h"
#include "gow1/engine/flash_player.h"
#include "gow1/engine/model_obj.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/mesh.h"
#include "gow1/render/video.h"
#include "gow1/render/view.h"
#include "platform/input_bindings.h"
#include "platform/pc_overlay.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#if GOWC_GAME == 1
extern "C" {
extern gowc::u8 g_0069e7e8[0x40];
}
#endif

namespace gowc::engine {

#if GOWC_GAME == 2
u32 mesh_handle2(ModelObj* o, s32 part, s32 group, s32 level, s32 entry);   // 0x283124
#endif

namespace {

namespace bd = gowc::platform::bindings;

const bool g_log = std::getenv("GOWC_BTNLOG") != nullptr;   // PC: [btn] lines

enum class Kind : u8 {
    Face,
    Rotate,
    StickRot,
    Press,
    Badge,
    Pair,
    Wiggle,
    Keep,
};
struct PromptDef {
    const char* name;
    Kind kind;
    int action;
    int action2 = 0;
    bool discs = false;
};

struct SBox {
    f32 x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
    bool ok() const { return x1 > x0 && y1 > y0 && x1 - x0 < 4.0f && y1 - y0 < 4.0f; }
    void add(f32 x, f32 y) {
        x0 = std::fmin(x0, x);
        y0 = std::fmin(y0, y);
        x1 = std::fmax(x1, x);
        y1 = std::fmax(y1, y);
    }
    void add(const SBox& b) {
        if (!b.ok()) return;
        add(b.x0, b.y0);
        add(b.x1, b.y1);
    }
    bool holds(f32 x, f32 y) const { return ok() && x >= x0 && x <= x1 && y >= y0 && y <= y1; }
    f32 cx() const { return (x0 + x1) * 0.5f; }
    f32 cy() const { return (y0 + y1) * 0.5f; }
    f32 w() const { return x1 - x0; }
    f32 h() const { return y1 - y0; }
    SBox grown(f32 k) const {
        SBox b = *this;
        const f32 gx = w() * k, gy = h() * k;
        b.x0 -= gx;
        b.x1 += gx;
        b.y0 -= gy;
        b.y1 += gy;
        return b;
    }
};

constexpr f32 kAspect = 16.0f / 9.0f;

SBox square(f32 x, f32 y, f32 hw) {
    SBox b;
    b.x0 = x - hw;
    b.x1 = x + hw;
    b.y0 = y - hw * kAspect;
    b.y1 = y + hw * kAspect;
    return b;
}

struct ShapeLook {
    u32 parts, c0, t0, c1, t1;
    s16 cx[4];
};

f32 unit(s32 v) { return std::fmin(1.0f, std::fmax(0.0f, f32(v) / 256.0f)); }

int hue_action(u32 col) {
    if ((col >> 24) != 0xff) return -100;
    const s32 r = (col >> 16) & 0xff, g = (col >> 8) & 0xff, b = col & 0xff;
    if (b > r + 0x40 && b > g + 0x40) return bd::kCross;
    if (g > r + 0x40 && g > b + 0x20) return bd::kTriangle;
    if (r > g + 0x40 && b > g + 0x20) return bd::kSquare;
    if (r > g + 0x60 && r > b + 0x60) return bd::kCircle;
    return -100;
}

int symbol_of(const ShapeLook& s) {
    if (s.t0 || (s.parts != 1 && s.parts != 3)) return -100;
    if (s.parts == 3 && (s.t1 || (s.c1 & 0xffffffu) != 0)) return -100;
    return hue_action(s.c0);
}
bool is_badge(const ShapeLook& s) { return s.parts == 2 && (s.t0 || s.t1); }
bool is_glyph(const ShapeLook& s) { return s.parts == 1 && s.t0 && s.cx[0] <= 48 && s.cx[1] <= 48 && s.cx[2] <= 48; }
bool is_dark_plate(const ShapeLook& s) {
    return s.parts == 1 && !s.t0 && ((s.c0 >> 16) & 0xff) < 0x30 && ((s.c0 >> 8) & 0xff) < 0x30 && (s.c0 & 0xff) < 0x30;
}

void veil(const ShapeLook& s, const SBox& b) {
    if (b.x0 > 0.02f || b.y0 > 0.02f || b.x1 < 0.98f || b.y1 < 0.98f) return;
    const f32 a = f32(s.c0 >> 24) / 255.0f * unit(s.cx[3]);
    if (a > 0.004f) platform::overlay::darken_added(1.0f - a);
}

struct PromptRun {
    const PromptDef* def = nullptr;
    f32 tint[3] = {1.0f, 1.0f, 1.0f};
    SBox key, disc, head;
    SBox plates[4];
    int nplates = 0;
    f32 key_alpha = -1.0f, alpha = 0.0f;
    int textured = 0;
};

void add_plate(PromptRun& r, const SBox& box) {
    if (!box.ok()) return;
    for (int i = 0; i < r.nplates; ++i)
        if (r.plates[i].holds(box.cx(), box.cy())) {
            r.plates[i].add(box);
            return;
        }
    if (r.nplates < 4) r.plates[r.nplates++] = box;
}
bool on_plate(const PromptRun& r, const SBox& box) {
    for (int i = 0; i < r.nplates; ++i)
        if (r.plates[i].holds(box.cx(), box.cy())) return true;
    return false;
}

bool prompt_shape(PromptRun& r, const ShapeLook& s, const SBox& box) {
    const f32 a = unit(s.cx[3]);
    r.alpha = std::fmax(r.alpha, a);
    switch (r.def->kind) {
    case Kind::Face:
        if (symbol_of(s) >= 0) {
            r.key = box;
            r.key_alpha = a;
            return true;
        }
        if (s.parts == 1 && s.t0) {
            if (!r.disc.ok()) r.disc = box;
            return true;
        }
        return false;
    case Kind::Rotate:
        if (s.parts == 1 && s.t0 && !r.disc.ok()) r.disc = box;
        return false;
    case Kind::StickRot:
        if (s.t0) return true;
        r.key.add(box);
        return false;
    case Kind::Press:
        if (s.t0 && !r.disc.ok()) r.disc = box;
        return true;
    case Kind::Badge:
        if (is_badge(s)) {
            add_plate(r, box);
            r.key_alpha = a;
            return true;
        }
        if (is_glyph(s)) return !box.ok() || on_plate(r, box);
        return true;
    case Kind::Pair:
        if (r.def->discs ? (s.parts == 1 && s.t0 && !is_glyph(s)) : is_badge(s)) {
            add_plate(r, box);
            r.key_alpha = a;
            return true;
        }
        if (is_glyph(s)) return on_plate(r, box);
        return is_dark_plate(s);
    case Kind::Wiggle:
        if (s.t0) {
            if (++r.textured == 1) r.head = box;
            else if (!r.disc.ok()) r.disc = box;
        }
        return true;
    case Kind::Keep:
        return false;
    }
    return false;
}

const f32 kRotateIcon = [] { const char* e = std::getenv("GOWC_ROTATE_ICON"); return e && atof(e) > 0 ? f32(atof(e)) : 0.27f; }();

void prompt_icon(const PromptRun& r, int action, const SBox& b, f32 alpha) {
    if (!b.ok() || alpha <= 0.0f) return;
    platform::overlay::add_icon(action, b.x0, b.y0, b.x1, b.y1, alpha, false, r.tint[0], r.tint[1], r.tint[2]);
    if (g_log) {
        static int n = 0;
        if (n++ < 3000)
            std::fprintf(stderr, "[k3] prompt %s icon %d box %.4f %.4f %.4f %.4f alpha %.2f tint %.2f\n", r.def->name,
                         action, b.x0, b.y0, b.x1, b.y1, alpha, r.tint[0]);
    }
}

void prompt_done(const PromptRun& r) {
    if (!r.def) return;
    const f32 alpha = r.alpha, key_alpha = r.key_alpha >= 0.0f ? r.key_alpha : r.alpha;
    const int act = r.def->action;
    switch (r.def->kind) {
    case Kind::Face:
        if (r.key.ok())
            prompt_icon(r, act, square(r.key.cx(), r.key.cy(), std::fmax(r.key.w(), r.key.h() / kAspect) * 0.5f * 1.25f),
                        key_alpha);
        else if (r.disc.ok())
            prompt_icon(r, act, square(r.disc.cx(), r.disc.cy(), r.disc.w() * 0.5f * 0.6f), alpha);
        break;
    case Kind::Rotate:
        if (r.disc.ok()) prompt_icon(r, act, square(r.disc.cx(), r.disc.cy(), r.disc.w() * 0.5f * kRotateIcon), alpha);
        break;
    case Kind::StickRot:
        if (r.key.ok()) prompt_icon(r, act, square(r.key.cx(), r.key.cy(), r.key.w() * 0.5f * 0.5f), alpha);
        break;
    case Kind::Press:
        if (r.disc.ok()) prompt_icon(r, act, square(r.disc.cx(), r.disc.cy(), r.disc.w() * 0.5f * 0.6f), alpha);
        break;
    case Kind::Badge:
        if (r.nplates > 0) prompt_icon(r, act, r.plates[0].grown(0.08f), key_alpha);
        break;
    case Kind::Pair: {
        if (r.nplates < 2) break;
        int lo = 0, hi = 0;
        for (int i = 1; i < r.nplates; ++i) {
            if (r.plates[i].cx() < r.plates[lo].cx()) lo = i;
            if (r.plates[i].cx() > r.plates[hi].cx()) hi = i;
        }
        const auto box = [&](const SBox& p) {
            return r.def->discs ? square(p.cx(), p.cy(), p.w() * 0.5f * 0.92f) : p.grown(0.06f);
        };
        prompt_icon(r, act, box(r.plates[lo]), key_alpha);
        prompt_icon(r, r.def->action2, box(r.plates[hi]), key_alpha);
        break;
    }
    case Kind::Wiggle:
#if GOWC_GAME == 1
        if (r.head.ok())
            prompt_icon(r, act,
                        square(r.head.cx(), r.head.cy(), (r.disc.ok() ? r.disc.w() : r.head.w() * 1.6f) * 0.45f), alpha);
#else
        if (r.head.ok()) prompt_icon(r, act, square(r.head.cx(), r.head.cy(), r.head.w() * 0.95f), alpha);
#endif
        break;
    case Kind::Keep:
        break;
    }
}

bool mesh_bounds(ModelObj* model, u16 idx, f32 out[4]) {
    if (!model || !model->draw_state) return false;
#if GOWC_GAME == 1
    const u32 h = mesh_handle(model, 0, s32(idx), 0, 0);
#else
    const u32 h = mesh_handle2(model, 0, s32(idx), 0, 0);
#endif
    render::RenderNode* n0 = render::draw_context_node(render::g_draw_context.get(), h);
    if (!n0 || !u32(n0->_10)) return false;
    const render::Mesh* m = ptr<render::MeshNode>(u32(n0->_10))->mesh.get();
    if (!m) return false;
    out[0] = m->bounds.min[0];
    out[1] = m->bounds.min[1];
    out[2] = m->bounds.max[0];
    out[3] = m->bounds.max[1];
    for (int i = 0; i < 4; ++i)
        if (!std::isfinite(out[i]) || std::fabs(out[i]) > 1e6f) return false;
    return out[2] > out[0] && out[3] > out[1];
}

struct Shown {
    u32 owner;
    unsigned serial;
};
std::vector<Shown> g_marker_shown;

bool is_marker(const void* owner) {
    if (!owner) return false;
    const u32 def = u32(*ptr<be<u32>>(addr_of(owner) + 0x1c));
    if (!def) return false;
    const char* nm = ptr<const char>(def + GOWC_PICK(0xc, 8));
    static const char kName[] = "gominigamecircle";
    for (int i = 0; i < int(sizeof kName); ++i)
        if (std::tolower(u8(nm[i])) != kName[i]) return false;
    return true;
}

}

bool pc_marker_part(const void* owner, f32 x, f32 y, f32 z, f32 r, render::View* v) {
    if (bd::icon_set() == 3 || !v || !is_marker(owner)) return false;
    const u32 a = addr_of(owner);
    const unsigned serial = platform::overlay::frame_serial();
    std::erase_if(g_marker_shown, [&](const Shown& m) { return serial - m.serial > 2; });
    auto it = std::find_if(g_marker_shown.begin(), g_marker_shown.end(), [&](const Shown& m) { return m.owner == a; });
    if (it == g_marker_shown.end()) it = g_marker_shown.insert(g_marker_shown.end(), {a, serial - 1});
    if (it->serial == serial) return true;
    const Mat4& V = v->view;
    const f32 cz = x * f32(V.m[2]) + y * f32(V.m[6]) + z * f32(V.m[10]) + f32(V.m[14]);
    if (!(cz < f32(v->near_plane))) return true;
    Vec4 c, e;
    render::view_world_to_screen(&c, v, Vec4{x, y, z, 1.0f});
    const Mat4& C = v->camera_world;
    render::view_world_to_screen(&e, v, Vec4{x + r * f32(C.m[0]), y + r * f32(C.m[1]), z + r * f32(C.m[2]), 1.0f});
    const f32 w16 = f32(u32(render::g_video.render_w)) * 16.0f, h16 = f32(u32(render::g_video.render_h)) * 16.0f;
    if (!(w16 > 0.0f) || !(h16 > 0.0f)) return true;
    const f32 sx = 0.5f + (f32(c.x) - 32768.0f) / w16, sy = 0.5f + (f32(c.y) - 32768.0f) / h16;
    const f32 ex = 0.5f + (f32(e.x) - 32768.0f) / w16, ey = 0.5f + (f32(e.y) - 32768.0f) / h16;
    const f32 rw = std::hypot(ex - sx, (ey - sy) / kAspect);
    if (!std::isfinite(sx) || !std::isfinite(sy) || !std::isfinite(rw)) return true;
    it->serial = serial;
    const SBox b = square(sx, sy, rw * 0.24f);
    platform::overlay::add_icon(bd::kCircle, b.x0, b.y0, b.x1, b.y1, 1.0f);
    if (g_log) {
        static int n = 0;
        if (n++ < 2000)
            std::fprintf(stderr, "[k3] marker %08x at %.1f %.1f %.1f r %.2f -> %.4f %.4f rw %.4f\n", a, x, y, z, r, sx, sy, rw);
    }
    return true;
}

#if GOWC_GAME == 1
namespace {

struct Named { const char* name; int action; };
const Named kNamed[] = {
    {"XButton", bd::kCross}, {"CircleButton", bd::kCircle}, {"SquareButton", bd::kSquare},
    {"TriangleButton", bd::kTriangle}, {"L1Button", bd::kL1}, {"R1Button", bd::kR1}, {"L2Button", bd::kL2},
    {"R2Button", bd::kR2}, {"StartButton", bd::kStart}, {"SelectButton", bd::kSelect}, {"Joystick", -1},
    {"L3", bd::kL3}, {"R3", bd::kR3}, {"UpButton", bd::kUp}, {"DownButton", bd::kDown},
    {"LeftButton", bd::kLeft}, {"RightButton", bd::kRight},
};

const PromptDef kPrompts[15] = {
    {"XButtonGreek", Kind::Face, bd::kCross},       {"TriangleButtonGreek", Kind::Face, bd::kTriangle},
    {"CircleButtonGreek", Kind::Face, bd::kCircle}, {"SquareButtonGreek", Kind::Face, bd::kSquare},
    {"Up180CW", Kind::Rotate, -1},                  {"Up180CCW", Kind::Rotate, -1},
    {"Down180CW", Kind::Rotate, -1},                {"Down180CCW", Kind::Rotate, -1},
    {"360CW", Kind::Rotate, -1},                    {"360CCW", Kind::Rotate, -1},
    {"XButtonPress", Kind::Press, bd::kCircle},     {"R2ButtonPress", Kind::Badge, bd::kR2},
    {"WiggleStick", Kind::Wiggle, -1},              {"WiggleBackForth", Kind::Wiggle, -1},
    {"R2ButtonStatic", Kind::Badge, bd::kR2},
};

struct MovieInfo {
    std::unordered_map<u32, int> defs;
    std::unordered_map<u32, int> prompts;
};
std::unordered_map<u32, MovieInfo> g_movies;

struct PromptCtx {
    FlashPlayer* p;
    u32 def;
    PromptRun run;
};
PromptCtx g_prompt[4];
int g_prompt_n = 0;

const MovieInfo& movie_info(FlashPlayer* p) {
    auto [it, fresh] = g_movies.try_emplace(addr_of(p->movie.get()));
    if (fresh) {
        for (int i = 0; i < 15; ++i)
            if (u8* s = flash_sprite_find(p, kPrompts[i].name)) it->second.prompts.emplace(addr_of(s), i);
        for (int i = 0; i < int(sizeof kNamed / sizeof *kNamed); ++i)
            if (u8* s = flash_sprite_find(p, kNamed[i].name)) {
                it->second.defs.emplace(addr_of(s), i);
                if (g_log) {
                    const u8* d = s;
                    std::fprintf(stderr, "[btn] movie %08x %s def %08x w %u words %08x %08x\n", addr_of(p->movie.get()),
                                 kNamed[i].name, addr_of(s), u32(*reinterpret_cast<const be<u16>*>(d + 0xa)),
                                 u32(*reinterpret_cast<const be<u32>*>(d + 8)), u32(*reinterpret_cast<const be<u32>*>(d + 12)));
                }
            }
    }
    return it->second;
}

bool to_screen(FlashPlayer* p, const Mat4* m, f32 x, f32 y, f32& sx, f32& sy) {
    Mat4 t, P;
    render::mat4_mul(&t, &p->m0, m);
    if (!u32(p->packet)) return false;
    render::gs_draw_projection(ptr<u8>(u32(p->packet)), 1, &P);
    const f32 X = x * f32(t.m[0]) + y * f32(t.m[4]) + f32(t.m[12]);
    const f32 Y = x * f32(t.m[1]) + y * f32(t.m[5]) + f32(t.m[13]);
    const f32 Z = x * f32(t.m[2]) + y * f32(t.m[6]) + f32(t.m[14]);
    const f32 W = -Z;
    if (!(W > 1e-4f)) return false;
    sx = (f32(P.m[0]) * X / W) * 0.5f + 0.5f;
    sy = 0.5f - (f32(P.m[5]) * Y / W) * 0.5f;
    return std::isfinite(sx) && std::isfinite(sy);
}

void add_box(FlashPlayer* p, const Mat4* m, f32 cx, f32 cy, f32 hw, f32 hh, int action, const be<u16>* cx4) {
    f32 ax, ay, bx, by;
    if (!to_screen(p, m, cx - hw, cy - hh, ax, ay) || !to_screen(p, m, cx + hw, cy + hh, bx, by)) return;
    const f32 alpha = unit(s16(u16(cx4[3])));
    const f32 r = unit(s16(u16(cx4[0]))), g = unit(s16(u16(cx4[1]))), b = unit(s16(u16(cx4[2])));
    platform::overlay::add_icon(action, std::fmin(ax, bx), std::fmin(ay, by), std::fmax(ax, bx), std::fmax(ay, by), alpha,
                                false, r, g, b);
    if (g_log) {
        static int n = 0;
        if (n++ < 100000)
            std::fprintf(stderr, "[btn] icon %d box %.4f %.4f %.4f %.4f alpha %.2f rgb %.2f %.2f %.2f\n", action,
                         std::fmin(ax, bx), std::fmin(ay, by), std::fmax(ax, bx), std::fmax(ay, by), alpha, r, g, b);
    }
}

int symbol_action(const u8* shape, u32 parts) {
    if (parts != 1) return -100;
    const u8* pp = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(shape + 4)));
    if (u32(*reinterpret_cast<const be<u32>*>(pp + 4)) != 0) return -100;
    return hue_action(*reinterpret_cast<const be<u32>*>(pp));
}

u32 shape_parts(FlashPlayer* p, const u8* shape) {
    const u8* base = ptr<u8>(u32(*ptr<be<u32>>(u32(*reinterpret_cast<const be<u32>*>(
        reinterpret_cast<const u8*>(p->model.get()) + 0xe8)))));
    const u16 idx = *reinterpret_cast<const be<u16>*>(shape);
    const u8* rec = base + u32(*reinterpret_cast<const be<u32>*>(base + 0x50 + idx * 4));
    const u8* sub = rec + u32(*reinterpret_cast<const be<u32>*>(rec + 4));
    return u32(*reinterpret_cast<const be<u32>*>(sub + 4));
}

bool is_disc(const u8* shape, u32 parts) {
    if (parts != 2) return false;
    const u8* pp = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(shape + 4)));
    const u32 c0 = *reinterpret_cast<const be<u32>*>(pp);
    const u32 t0 = *reinterpret_cast<const be<u32>*>(pp + 4), t1 = *reinterpret_cast<const be<u32>*>(pp + 12);
    return t0 == 0 && t1 != 0 && (c0 >> 24) >= 0x80 && ((c0 >> 16) & 0xff) < 0x30 && ((c0 >> 8) & 0xff) < 0x30 &&
           (c0 & 0xff) < 0x30;
}

ShapeLook look(FlashPlayer* p, const u8* shape, const be<u16>* cx) {
    const u8* pp = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(shape + 4)));
    auto wd = [&](u32 off) { return u32(*reinterpret_cast<const be<u32>*>(pp + off)); };
    ShapeLook s{};
    s.parts = shape_parts(p, shape);
    s.c0 = wd(0);
    s.t0 = wd(4);
    if (s.parts > 1) {
        s.c1 = wd(8);
        s.t1 = wd(12);
    }
    for (int i = 0; i < 4; ++i) s.cx[i] = s16(u16(cx[i]));
    return s;
}
SBox shape_box(FlashPlayer* p, const u8* shape, const Mat4* m) {
    SBox b;
    f32 bb[4];
    if (!mesh_bounds(reinterpret_cast<ModelObj*>(p->model.get()), *reinterpret_cast<const be<u16>*>(shape), bb)) return b;
    for (int k = 0; k < 4; ++k) {
        f32 sx, sy;
        if (!to_screen(p, m, bb[(k & 1) ? 2 : 0], bb[(k & 2) ? 3 : 1], sx, sy)) return SBox{};
        b.add(sx, sy);
    }
    return b;
}

FlashPlayer* g_last_player = nullptr;
be<u32>* g_last_flag = nullptr;
bool g_last_disc = false;
Mat4 g_disc_m{};

constexpr f32 kFaceHalf = 29.0f;

struct DefBox {
    FlashPlayer* p;
    Mat4 world;
    f32 adv, top;
    int action;
};
DefBox g_def_box{};

struct CoinBox {
    FlashPlayer* p;
    SBox box;
};
CoinBox g_coin{};

}

bool pc_button_sprite(FlashPlayer* p, const FlashSpriteDef* def, const Mat4* world, const be<u16>* cx) {
    if (bd::icon_set() == 3) return false;
    const MovieInfo& mi = movie_info(p);
    if (const auto pt = mi.prompts.find(addr_of(def)); pt != mi.prompts.end()) {
        if (g_prompt_n < 4) {
            PromptCtx& c = g_prompt[g_prompt_n++];
            c.p = p;
            c.def = addr_of(def);
            c.run = PromptRun{};
            c.run.def = &kPrompts[pt->second];
            for (int i = 0; i < 3; ++i) c.run.tint[i] = unit(s16(u16(cx[i])));
        }
        return false;
    }
    const auto it = mi.defs.find(addr_of(def));
    if (it == mi.defs.end()) return false;
    const Named& n = kNamed[it->second];
    const u8* d = reinterpret_cast<const u8*>(def);
    const f32 adv = f32(u32(*reinterpret_cast<const be<u16>*>(d + 0xa))) / 16.0f;
    const f32 top = f32(s16(u16(*reinterpret_cast<const be<u16>*>(d + 8)))) / 16.0f;
    if (adv < 1.0f || top > -1.0f) return false;
    if (it->second < 4) {
        g_def_box = {p, *world, adv, top, n.action};
        return false;
    }
    add_box(p, world, adv * 0.5f, top * 0.375f, adv * 0.5f, -top * 0.625f, n.action, cx);
    return true;
}

void pc_button_sprite_done(FlashPlayer* p, const FlashSpriteDef* def) {
    if (g_prompt_n <= 0) return;
    const PromptCtx& c = g_prompt[g_prompt_n - 1];
    if (c.p != p || c.def != addr_of(def)) return;
    prompt_done(c.run);
    --g_prompt_n;
}

bool pc_button_shape(FlashPlayer* p, const u8* shape, const Mat4* m, const be<u16>* cx) {
    if (bd::icon_set() == 3) return false;
    if (g_prompt_n > 0 && g_prompt[g_prompt_n - 1].p == p) {
        PromptRun& r = g_prompt[g_prompt_n - 1].run;
        const ShapeLook s = look(p, shape, cx);
        const SBox box = shape_box(p, shape, m);
        const bool out = prompt_shape(r, s, box);
        if (g_log) {
            static std::unordered_map<u64, int> seen;
            if (seen.emplace((u64(addr_of(shape)) << 8) | u64(r.def - kPrompts), 0).second)
                std::fprintf(stderr, "[k3] %s shape idx %u parts %u c0 %08x t0 %08x cx %d %d %d %d box %.4f %.4f %.4f %.4f %s\n",
                             r.def->name, u32(*reinterpret_cast<const be<u16>*>(shape)), s.parts, s.c0, s.t0, s.cx[0],
                             s.cx[1], s.cx[2], s.cx[3], box.x0, box.y0, box.x1, box.y1, out ? "out" : "kept");
        }
        return out;
    }
    {
        const ShapeLook s = look(p, shape, cx);
        if (s.parts == 1 && !s.t0 && is_dark_plate(s)) veil(s, shape_box(p, shape, m));
        if (g_coin.p == p && s.parts == 1 && s.t0) {
            const SBox b = shape_box(p, shape, m);
            if (g_coin.box.holds(b.cx(), b.cy())) return true;
        }
        g_coin.p = nullptr;
        if (addr_of(p->movie.get()) == u32(*reinterpret_cast<const be<u32>*>(g_0069e7e8 + 0x38))) {
            const u16 idx = *reinterpret_cast<const be<u16>*>(shape);
            if (idx == 187 || idx == 188) {
                const SBox b = shape_box(p, shape, m);
                if (b.ok()) {
                    const f32 x = b.x0 + b.w() * (idx == 188 ? 0.72f : 0.28f), y = b.cy() - b.h() * 0.02f;
                    const f32 d = b.w() * 0.21f;
                    g_coin.p = p;
                    g_coin.box = square(x, y, d);
                    const f32 hy = d * kAspect * 0.61f;
                    platform::overlay::add_icon(idx == 188 ? bd::kL1 : bd::kR1, x - d * 1.8f, y - hy, x + d * 1.8f,
                                                y + hy, unit(s.cx[3]), false, unit(s.cx[0]), unit(s.cx[1]),
                                                unit(s.cx[2]));
                }
                return false;
            }
        }
    }
    const u32 parts = shape_parts(p, shape);
    const int action = g_last_disc && g_last_player == p ? symbol_action(shape, parts) : -100;
    if (g_log) {
        static std::unordered_map<u32, int> seen;
        if (seen.emplace(addr_of(shape), 0).second) {
            const u8* pp = ptr<u8>(u32(*reinterpret_cast<const be<u32>*>(shape + 4)));
            const SBox bx = shape_box(p, shape, m);
            std::fprintf(stderr, "[btn] shape %08x movie %08x idx %u parts %u c0 %08x t0 %08x c1 %08x t1 %08x disc-before %d action %d box %.3f %.3f %.3f %.3f cx %d %d %d %d\n",
                         addr_of(shape), addr_of(p->movie.get()), u32(*reinterpret_cast<const be<u16>*>(shape)), parts,
                         u32(*reinterpret_cast<const be<u32>*>(pp)), u32(*reinterpret_cast<const be<u32>*>(pp + 4)),
                         parts > 1 ? u32(*reinterpret_cast<const be<u32>*>(pp + 8)) : 0u,
                         parts > 1 ? u32(*reinterpret_cast<const be<u32>*>(pp + 12)) : 0u, int(g_last_disc), action,
                         bx.x0, bx.y0, bx.x1, bx.y1, s16(u16(cx[0])), s16(u16(cx[1])), s16(u16(cx[2])), s16(u16(cx[3])));
        }
    }
    if (action < 0) {
        g_last_disc = is_disc(shape, parts);
        if (g_last_disc) g_disc_m = *m;
        g_last_player = p;
        return false;
    }
    if (g_last_disc && g_last_player == p && g_last_flag) *g_last_flag = u32(*g_last_flag) | 0x80000000u;
    g_last_disc = false;
    if (g_def_box.p == p) {
        const DefBox b = g_def_box;
        g_def_box.p = nullptr;
        add_box(p, &b.world, b.adv * 0.5f, b.top * 0.375f, b.adv * 0.5f, -b.top * 0.625f, b.action, cx);
        return true;
    }
    add_box(p, &g_disc_m, 0.0f, 0.0f, kFaceHalf, kFaceHalf, action, cx);
    return true;
}

void pc_button_queued(be<u32>* flag) { g_last_flag = flag; }
#else
bool pc_button_shape(FlashPlayer*, const u8*, const Mat4*, const be<u16>*) { return false; }
void pc_button_queued(be<u32>*) {}

namespace {

u32 g2_last_player = 0, g2_last_entry = 0;
bool g2_last_disc = false;
Mat4 g2_disc_m{};

struct Face2 {
    int action;
    u32 check;
};
std::unordered_map<u32, Face2> g2_face_named;
struct Face2Ctx {
    u32 def, p;
    int action;
};
Face2Ctx g2_face[4];
int g2_face_n = 0;

u32 part_word(u32 shape, u32 i, u32 off) { return u32(*ptr<be<u32>>(u32(*ptr<be<u32>>(shape)) + i * 8 + off)); }

int symbol_action2(u32 shape, u32 parts) {
    if (parts != 1 || part_word(shape, 0, 4) != 0) return -100;
    return hue_action(part_word(shape, 0, 0));
}

bool is_disc2(u32 shape, u32 parts) {
    if (parts != 2) return false;
    const u32 c0 = part_word(shape, 0, 0);
    return part_word(shape, 0, 4) == 0 && part_word(shape, 1, 4) != 0 && (c0 >> 24) >= 0x80 &&
           ((c0 >> 16) & 0xff) < 0x30 && ((c0 >> 8) & 0xff) < 0x30 && (c0 & 0xff) < 0x30;
}

const PromptDef kPrompts2[] = {
    {"XBtn", Kind::Face, bd::kCross},
    {"CircleBtn", Kind::Face, bd::kCircle},
    {"SquareBtn", Kind::Face, bd::kSquare},
    {"TriangleBtn", Kind::Face, bd::kTriangle},
    {"CircleBtnStatic", Kind::Face, bd::kCircle},
    {"CircleBtnSmash", Kind::Face, bd::kCircle},
    {"R1BtnStatic", Kind::Badge, bd::kR1},
    {"R1BtnHold", Kind::Badge, bd::kR1},
    {"Up180CW", Kind::Rotate, -1},
    {"Up180CCW", Kind::Rotate, -1},
    {"Down180CW", Kind::Rotate, -1},
    {"Down180CCW", Kind::Rotate, -1},
    {"360CW", Kind::Rotate, -1},
    {"360CCW", Kind::Rotate, -1},
    {"Stick360CW", Kind::StickRot, -1},
    {"Stick360CCW", Kind::StickRot, -1},
    {"Stick360CWF", Kind::StickRot, -1},
    {"Stick360CCWF", Kind::StickRot, -1},
    {"StickShake", Kind::Wiggle, -1},
    {"StickBack", Kind::Wiggle, -1},
    {"L1-R1", Kind::Pair, bd::kL1, bd::kR1},
    {"L3-R3", Kind::Pair, bd::kL3, bd::kR3, true},
    {"CSBtnFail", Kind::Keep, -1},
};

struct Named2 {
    const PromptDef* d;
    u32 check;
};
std::unordered_map<u32, Named2> g2_named;
u32 def_check(u32 def) { return u32(*ptr<be<u32>>(def + 4)) ^ (u32(*ptr<be<u32>>(def + 8)) * 0x9e3779b1u); }
struct Prompt2Ctx {
    u32 def, p;
    PromptRun run;
};
Prompt2Ctx g2_prompt[4];
int g2_prompt_n = 0;

bool to_screen2(u32 p, const Mat4* mm, f32 x, f32 y, f32& sx, f32& sy) {
    Mat4 P;
    render::gs_draw_projection(ptr<u8>(u32(*ptr<be<u32>>(p + 0xc68))), 1, &P);
    const Mat4& dm = *mm;
    const f32 X = x * f32(dm.m[0]) + y * f32(dm.m[4]) + f32(dm.m[12]);
    const f32 Y = x * f32(dm.m[1]) + y * f32(dm.m[5]) + f32(dm.m[13]);
    const f32 Z = x * f32(dm.m[2]) + y * f32(dm.m[6]) + f32(dm.m[14]);
    const f32 W = -Z;
    if (!(W > 1e-4f)) return false;
    sx = (f32(P.m[0]) * X / W) * 0.5f + 0.5f;
    sy = 0.5f - (f32(P.m[5]) * Y / W) * 0.5f;
    return std::isfinite(sx) && std::isfinite(sy);
}

SBox shape_box2(u32 p, u32 shape, const Mat4* mm) {
    SBox box;
    f32 bb[4];
    if (!mesh_bounds(ptr<ModelObj>(u32(*ptr<be<u32>>(p + 0xc64))), u16(*ptr<be<u16>>(shape + 4)), bb)) return box;
    for (int k = 0; k < 4; ++k) {
        f32 sx, sy;
        if (!to_screen2(p, mm, bb[(k & 1) ? 2 : 0], bb[(k & 2) ? 3 : 1], sx, sy)) return SBox{};
        box.add(sx, sy);
    }
    return box;
}

}

void pc_button_named_sprite2(u32 def, const char* name) {
    for (const PromptDef& d : kPrompts2)
        if (std::strcmp(d.name, name) == 0) {
            g2_named[def] = {&d, def_check(def)};
            return;
        }
    g2_named.erase(def);
    if (g_log) std::fprintf(stderr, "[k3] PB_%s def %08x: not a known prompt\n", name, def);
}

void pc_button_text_sprite2(u32 def, const char* name) {
    static const PromptDef kText2[] = {
        {"L1Button", Kind::Badge, bd::kL1}, {"R1Button", Kind::Badge, bd::kR1},
        {"L2Button", Kind::Badge, bd::kL2}, {"R2Button", Kind::Badge, bd::kR2},
    };
    struct FaceName {
        const char* name;
        int action;
    };
    static const FaceName kFace2[] = {
        {"XButton", bd::kCross}, {"CircleButton", bd::kCircle}, {"SquareButton", bd::kSquare},
        {"TriangleButton", bd::kTriangle},
    };
    if (g_log) {
        static std::unordered_map<u32, int> seen;
        if (seen.emplace(def, 0).second) std::fprintf(stderr, "[k3] text sprite [%s] def %08x\n", name, def);
    }
    for (const PromptDef& d : kText2)
        if (std::strcmp(d.name, name) == 0) {
            g2_named[def] = {&d, def_check(def)};
            return;
        }
    for (const FaceName& f : kFace2)
        if (std::strcmp(f.name, name) == 0) {
            g2_face_named[def] = {f.action, def_check(def)};
            return;
        }
}

void pc_button_sprite2(u32 def, u32 p, const Mat4*, const be<u16>* cx) {
    if (bd::icon_set() == 3) return;
    if (!g2_face_named.empty() && g2_face_n < 4) {
        const auto f = g2_face_named.find(def);
        if (f != g2_face_named.end() && f->second.check == def_check(def)) g2_face[g2_face_n++] = {def, p, f->second.action};
    }
    if (g2_named.empty()) return;
    const auto it = g2_named.find(def);
    if (it == g2_named.end() || g2_prompt_n >= 4 || it->second.check != def_check(def)) return;
    Prompt2Ctx& c = g2_prompt[g2_prompt_n++];
    c.def = def;
    c.p = p;
    c.run = PromptRun{};
    c.run.def = it->second.d;
    for (int i = 0; i < 3; ++i) c.run.tint[i] = unit(s16(u16(cx[i])));
}

void pc_button_sprite2_done(u32 def) {
    if (g2_face_n > 0 && g2_face[g2_face_n - 1].def == def) --g2_face_n;
    if (g2_prompt_n <= 0 || g2_prompt[g2_prompt_n - 1].def != def) return;
    prompt_done(g2_prompt[g2_prompt_n - 1].run);
    --g2_prompt_n;
}

void pc_button_shape2(u32 p, u32 shape, u32 parts, const Mat4* mm, const be<u16>* cx, u32 e) {
    if (bd::icon_set() == 3) return;
    if (g2_prompt_n > 0 && g2_prompt[g2_prompt_n - 1].p == p) {
        PromptRun& r = g2_prompt[g2_prompt_n - 1].run;
        ShapeLook s{};
        s.parts = parts;
        s.c0 = part_word(shape, 0, 0);
        s.t0 = part_word(shape, 0, 4);
        if (parts > 1) {
            s.c1 = part_word(shape, 1, 0);
            s.t1 = part_word(shape, 1, 4);
        }
        for (int i = 0; i < 4; ++i) s.cx[i] = s16(u16(cx[i]));
        const SBox box = shape_box2(p, shape, mm);
        const bool out = prompt_shape(r, s, box);
        if (out) *ptr<be<u32>>(e + 0x14) = u32(*ptr<be<u32>>(e + 0x14)) | 0x80000000u;
        if (g_log) {
            static std::unordered_map<u64, int> seen;
            if (seen.emplace((u64(shape) << 32) | u64(g2_prompt[g2_prompt_n - 1].def), 0).second)
                std::fprintf(stderr, "[k3] %s shape idx %u parts %u c0 %08x t0 %08x cx %d %d %d %d box %.4f %.4f %.4f %.4f %s\n",
                             r.def->name, u32(*ptr<be<u16>>(shape + 4)), parts, s.c0, s.t0, s.cx[0], s.cx[1], s.cx[2],
                             s.cx[3], box.x0, box.y0, box.x1, box.y1, out ? "out" : "kept");
        }
        return;
    }
    if (parts == 1 && part_word(shape, 0, 4) == 0) {
        ShapeLook s{};
        s.parts = 1;
        s.c0 = part_word(shape, 0, 0);
        for (int i = 0; i < 4; ++i) s.cx[i] = s16(u16(cx[i]));
        if (is_dark_plate(s)) veil(s, shape_box2(p, shape, mm));
    }
    int action = g2_last_disc && g2_last_player == p ? symbol_action2(shape, parts) : -100;
    if (action >= 0 && g2_face_n > 0 && g2_face[g2_face_n - 1].p == p) {
        if (g_log && action != g2_face[g2_face_n - 1].action) {
            static std::unordered_map<u32, int> seen;
            if (seen.emplace(shape, 0).second)
                std::fprintf(stderr, "[k3] face sprite %08x: symbol colour %08x reads %d, named %d\n",
                             g2_face[g2_face_n - 1].def, part_word(shape, 0, 0), action, g2_face[g2_face_n - 1].action);
        }
        action = g2_face[g2_face_n - 1].action;
    }
    if (g_log) {
        static std::unordered_map<u32, int> seen;
        if (seen.emplace(shape, 0).second)
            std::fprintf(stderr, "[btn2] shape %08x idx %u parts %u c0 %08x t0 %08x c1 %08x t1 %08x disc-before %d action %d\n",
                         shape, u32(*ptr<be<u16>>(shape + 4)), parts, part_word(shape, 0, 0), part_word(shape, 0, 4),
                         parts > 1 ? part_word(shape, 1, 0) : 0u, parts > 1 ? part_word(shape, 1, 4) : 0u,
                         int(g2_last_disc), action);
    }
    if (action < 0) {
        g2_last_disc = is_disc2(shape, parts);
        if (g2_last_disc) g2_disc_m = *mm;
        g2_last_player = p;
        g2_last_entry = e;
        return;
    }
    *ptr<be<u32>>(g2_last_entry + 0x14) = u32(*ptr<be<u32>>(g2_last_entry + 0x14)) | 0x80000000u;
    *ptr<be<u32>>(e + 0x14) = u32(*ptr<be<u32>>(e + 0x14)) | 0x80000000u;
    g2_last_disc = false;
    f32 sx[2], sy[2];
    for (int k = 0; k < 2; ++k) {
        const f32 x = k ? 29.0f : -29.0f;
        if (!to_screen2(p, &g2_disc_m, x, x, sx[k], sy[k])) return;
    }
    const f32 alpha = unit(s16(u16(cx[3])));
    const f32 r = unit(s16(u16(cx[0]))), g = unit(s16(u16(cx[1]))), b = unit(s16(u16(cx[2])));
    platform::overlay::add_icon(action, std::fmin(sx[0], sx[1]), std::fmin(sy[0], sy[1]), std::fmax(sx[0], sx[1]),
                                std::fmax(sy[0], sy[1]), alpha, false, r, g, b);
    if (g_log)
        std::fprintf(stderr, "[btn2] icon %d box %.4f %.4f %.4f %.4f alpha %.2f rgb %.2f %.2f %.2f\n", action,
                     std::fmin(sx[0], sx[1]), std::fmin(sy[0], sy[1]), std::fmax(sx[0], sx[1]), std::fmax(sy[0], sy[1]),
                     alpha, r, g, b);
}
#endif

}
