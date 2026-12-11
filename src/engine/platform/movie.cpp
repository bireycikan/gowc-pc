#include <cstdio>
#include <cstring>

#include "gow1/core/ps2clock.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/platform/media.h"
#include "gow1/platform/sysutil_manager.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/font.h"
#include "gow1/render/gfx.h"
#include "gow1/scream/play.h"
#include "gow1/scream/plugin.h"
#include "gow1/scream/sound_api.h"
#include "gow1/scream/stream.h"
#include "gow1/sound/sound_init.h"
#if GOWC_GAME == 2
namespace gowc::snd { void sound_groups_fade2(s32 in, u32 mask); }
#endif
#include "sdk/libc.h"
#include "sdk/ps3_api.h"
#include "engine/platform/movie.h"

extern "C" {
extern gowc::u8 g_006cfe0c[0x194];
extern gowc::u8 g_006d074c[];
extern gowc::bep<void> g_00810340;
}
namespace gowc::game {
u8 movie_cancel_check();
}

namespace gowc::engine {
bfn<void()> set_frame_end_hook(bfn<void()> hook);
void sound_groups_fade(s32 in, u32 mask);
}
namespace gowc::render {
void draw_quad(Shader* shader, const be<f32>* pos, const be<f32>* uv, const be<f32>* color);
Texture* texture_create(s32 width, s32 height, u32 unused, u32 format_index, u32 kind, u32 aa, u32 location,
                        const struct ZcullOptions* zcull);
}

namespace gowc::media {

void pads_update();

MoviePlayer g_movie;   // @gow1 006d0cd0 @gow2 00822958

namespace {

constexpr u32 kSmpd = 0x534d5044;

#if GOWC_GAME == 1
const be<f32> kFrameRates[9] = {0.0f, 23.976f, 24.0f, 25.0f, 29.97f, 30.0f, 50.0f, 59.9401f, 60.0f};   // @gow1 0047829c
const be<f32> kQuadCorners[8] = {-1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f};
const be<f32> kQuadUv[8] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.933333f, 1.0f, 0.933333f};             // @gow1 004782e0

struct MovieGroups {
    bep<const char> name;
    be<u32> groups;
};
const MovieGroups kMovieGroups[3] = {   // @gow1 005316dc
    {"A01MP05", 0x7cfd}, {"A01MP02", 0x7eff}, {"A01MP03", 0x7eff},
};

const bep<const char> kBonusMovies[14] = {   // @gow1 004d08dc
    "bonus03", "bonus06", "bonus10", "bonus12", "bonus14", "bonus16", "bonus17",
    "bonus18", "bonus24", "bonus25", "bonus21", "bonus20", "bonus19", "bonus01",
};

#endif

MoviePlayer& M() { return g_movie; }

}

// @gow1 001d2298 @gow2 002bf3d4
u32 movie_vdec_message(u32, u32 type, s32 data, void*) {
    MoviePlayer& m = M();
    switch (type) {
    case ps3::CELL_VDEC_MSG_TYPE_AUDONE: {
        const u32 n = m.aus_done;
        m.aus_done = n + 1;
        m.ring_free_end = u32(m.aus[n & 0x7f].end);
        break;
    }
    case ps3::CELL_VDEC_MSG_TYPE_PICOUT: m.pictures_out = u32(m.pictures_out) + 1; break;
    case ps3::CELL_VDEC_MSG_TYPE_SEQDONE: m.seq_done = 1; break;
    case ps3::CELL_VDEC_MSG_TYPE_ERROR: m.error = data; break;
    default: m.error = 0x2a; break;
    }
    return 0;
}

// @gow1 001d2340 @gow2 002bf48c
u32 movie_reading() {
    if (s32(M().stage) != 10) return 0;
    return u32(M().read_total) != 0 ? 1 : 0;
}

// @gow1 001d23b8 @gow2 002be728 @gow2 002be7f0 @gow2 002bf504
void movie_nop() {}

// @gow1 001d2460 @gow2 002bf5ac
void movie_read() {
    MoviePlayer& m = M();
    if (m.read_pending && file_poll_read(&m.file)) {
        m.read_total = u32(m.read_total) + u32(m.read_size);
        m.read_pending = 0;
        m.buf_fill = u32(m.buf_fill) + u32(m.read_size);
    }
    if (u32(m.read_total) >= u32(m.file_size)) return;
    if (m.read_pending) return;
    if (u32(m.parse_pos) > 0xc0000) {
        std::memmove(m.buf.get(), m.buf.get() + 0xc0000, u32(m.buf_fill) - 0xc0000);
        m.buf_fill = u32(m.buf_fill) - 0xc0000;
        m.parse_pos = u32(m.parse_pos) - 0xc0000;
    }
    if (u32(m.buf_fill) > 0x23ffff) return;
    u32 n = u32(m.file_size) - u32(m.read_total);
    if (n > 0xbffff) n = 0xc0000;
    m.read_size = n;
    m.read_size = file_read(&m.file, m.buf.get() + u32(m.buf_fill), n);
    m.read_pending = 1;
}

// @gow1 001d25d4 @gow2 002bf720
void movie_split() {
    MoviePlayer& m = M();
    for (;;) {
        const u32 avail = u32(m.buf_fill) - u32(m.parse_pos);
        const u8* p = m.buf.get() + u32(m.parse_pos);
        u32 i = 0;
        bool picture = false;
        const u8* start = nullptr;
        u32 start_at = 0;
        u32 end = 0;
        for (;;) {
            if (avail < i + 4) return;
            const u8* q = p + i;
            if (q[0] != 0 || q[1] != 0 || q[2] != 1) {
                ++i;
                continue;
            }
            const u8 code = q[3];
            if (!(u8(code + 0x49) <= 1 || code == 0x00 || code == 0xb3)) {
                i += 4;
                continue;
            }
            if (!picture) {
                picture = code == 0x00;
                if (start) {
                    i += 4;
                    continue;
                }
                start_at = i;
                start = q;
                i += 4;
                continue;
            }
            end = code == 0xb7 ? i + 4 : i;
            break;
        }
        if (end == 0) return;
        const u32 size = end - start_at;
        if (u32(m.ring_pos) + size > 0x100000) m.ring_pos = 0;
        const u32 at = m.ring_pos;
        const u32 free_end = m.ring_free_end;
        if (at < free_end) {
            if (!(at + size < free_end)) return;
        } else if (at > 0xfffff) {
            return;
        }
        std::memcpy(m.ring.get() + at, start, size);
        const s32 count = s32(u32(m.au_count));
        MovieAu& au = m.aus[count % 128];
        au.end = at + size;
        au.addr = addr_of(m.ring.get() + at);
        au.size = size;
        ps3::CellVdecAuInfo info;
        info.startAddr = addr_of(m.ring.get() + at);
        info.size = size;
        info.pts = {0xffffffffu, 0xffffffffu};
        info.dts = {0xffffffffu, 0xffffffffu};
        info.userData = 0;
        info.codecSpecificData = 0;
        if (cellVdecDecodeAu(m.vdec, 0, &info) != 0) return;
        m.ring_pos = u32(m.ring_pos) + size;
        m.au_count = u32(m.au_count) + 1;
        m.parse_pos = end + u32(m.parse_pos);
        m.consumed = end + u32(m.consumed);
    }
}

// @gow1 001d2828 @gow2 002bf974
void movie_play(u8 run_now) {
    MoviePlayer& m = M();
    m.run_now = run_now;
    m.skip_requested = 0;
    m.go = 1;
    snd::plugin_call5(kSmpd, 0x1c, 1, 0, 0, 0, 0);
}

// @gow1 001d2884 @gow2 002bf9d0
f32 movie_sound_time() { return snd::stream::play_time_sec(M().sound); }

// @gow1 001d28b0 @gow2 002bf9fc
void movie_stop() {
    MoviePlayer& m = M();
    const s32 stage = m.stage;
    if (stage >= 1 && stage <= 11) {
#if GOWC_GAME == 2
        if (stage == 11) snd::sound_groups_fade2(0, s32(u32(m.fade_groups)));
#else
        if (stage == 11) engine::sound_groups_fade(0, s32(u32(m.fade_groups)));
#endif
        engine::set_frame_end_hook(nullptr);
        cellVdecClose(m.vdec);
        file_close(&m.file);
        if (m.buf_block) {
            mem::free(m.buf_block.get());
            m.buf_block = nullptr;
        }
        if (m.vdec_mem) {
            mem::free(m.vdec_mem.get());
            m.vdec_mem = nullptr;
        }
        if (m.ring_block) {
            mem::free(m.ring_block.get());
            m.ring_block = nullptr;
        }
        snd::stop_sound(m.sound);
        m.sound = 0;
    }
    m.stage = 0;
    snd::plugin_call5(kSmpd, 0x1c, 0, 0, 0, 0, 0);
}

// @gow1 0021f8f8 @gow2 001812f0
render::Texture* movie_texture_create(s32 width, s32 height) {
    render::Texture* t = render::texture_create(width, height, 1, 0, 0, 0, 1, nullptr);
    t->tex.remap = 0xaa93;
    return t;
}

#if GOWC_GAME == 1

namespace {

void movie_end() {
    MoviePlayer& m = M();
    m.run_now = 0;
    engine::sound_groups_fade(0, s32(u32(m.fade_groups)));
    movie_stop();
}

void movie_clock() {
    MoviePlayer& m = M();
    m.last_wanted = u32(m.wanted);
    const u64 freq = sys_time_get_timebase_frequency();
    const u64 elapsed = ps2clock::timebase() - u64(m.start_time);
    if (m.no_sound) {
        m.sound_time = 0.0f;
        m.time = f32(f64(elapsed) / f64(freq));
    } else {
        const f32 sound = movie_sound_time();
        m.sound_time = sound;
        const f32 t = f32(f64(elapsed) / f64(freq));
        m.time = t;
        if (t + 0.25f < sound || t - 0.25f > sound) m.time = sound;
    }
    m.wanted = u32(s32(f32(m.time) * f32(m.fps)));
}

void movie_draw_pictures() {
    MoviePlayer& m = M();
    const u32 wanted = m.wanted;
    bep<const ps3::CellVdecPicItem> item = nullptr;
    while (u32(m.shown) < u32(m.pictures_out) && u32(m.shown) <= wanted) {
        if (cellVdecGetPicItem(m.vdec, &item) == 0) m.fps = f32(kFrameRates[item->picInfo->frame_rate_code]);
        ps3::CellVdecPicFormat format;
        format.formatType = ps3::CELL_VDEC_PICFMT_RGBA32_ILV;
        format.colorMatrixType = 1;
        format.alpha = 0xff;
        mem::heap_push(mem::g_heaps.bp.get());
        render::Texture* tex = movie_texture_create(0x280, 0x1e0);
        bep<u8> data;
        be<u32> pitch = 0;
        tex->vt->lock(tex, &data, &pitch);
        mem::heap_pop();
        if (cellVdecGetPicture(m.vdec, &format, data.get()) != 0) return;
        m.shown = u32(m.shown) + 1;
        mem::heap_push(mem::g_heaps.bp.get());
        tex->vt->unlock(tex);
        render::draw_context_begin_frame(render::g_draw_context.get());
        render::RenderTargets targets;
        for (auto& c : targets.color) c = nullptr;
        targets.depth = nullptr;
        targets.zmin = 0.0f;
        targets.zmax = 1.0f;
        targets.viewport_mode = 2;
        targets.scissor_inset = 0;
        render::gfx_set_targets(render::g_gfx.get(), &targets);
        render::gfx_clear(render::g_gfx.get(), 1, 0xff000000u, 1.0f, 0, 0);
        const u8 is_448 = item ? (u16(item->picInfo->vertical_size) == 0x1c0 ? 1 : 0) : 0;
        render::FontShader shader;
        render::movie_shader_construct(&shader, is_448);
        *reinterpret_cast<bep<render::Texture>*>(&shader.texture) = tex;
        shader._94 = 0;
        shader._98 = 0;
        shader._99 = 0;
        if (!m.color_set) {
            m.color[3] = 1.0f;
            m.color[0] = 1.0f;
            m.color[1] = 1.0f;
            m.color[2] = 1.0f;
            m.color_set = 1;
        }
        be<f32> quad[8];
        for (int i = 0; i < 8; ++i) quad[i] = f32(kQuadCorners[i]);
        if (m.narrow) {
            for (int i = 0; i < 8; i += 2) quad[i] = f32(quad[i]) * 0.75f;
        }
        render::draw_quad(&shader, quad, kQuadUv, m.color);
        if (tex) tex->vt->destroy(tex);
        render::draw_context_end_frame(render::g_draw_context.get());
        render::draw_context_flip(render::g_draw_context.get());
        mem::heap_pop();
        shader.vt->destruct(&shader);
    }
}

void movie_run() {
    MoviePlayer& m = M();
    if (!m.no_sound) snd::continue_sound(m.sound);
    m.start_time = ps2clock::timebase();
    s32 skip_wait = 15;
    // PC: a button held since before the movie began does not end it when let go (issue #17)
    u32 stale = u32(*reinterpret_cast<const be<u32>*>(g_006d074c + 8 + 0x28));
    m._6e4 = 3;
    for (;;) {
        platform::sysutil_poll(platform::g_sysutil.get());
        if (m.no_video || platform::g_sysutil->exit_requested) {
            return movie_end();
        }
        movie_read();
        movie_split();
        if (u32(m.pictures_out) == 0) continue;
        if (s32(u32(m.consumed)) == s32(u32(m.file_size)) && u32(m.pictures_out) == u32(m.shown)) {
            cellVdecEndSeq(m.vdec);
            return movie_end();
        }
        movie_clock();
        movie_draw_pictures();
        if (m.skippable && --skip_wait < 0) {
            const auto* pad = reinterpret_cast<const be<u32>*>(g_006d074c + 8 + 0x28);
            const u32 held = pad[0];
            const u32 released = (held ^ u32(pad[1])) & ~held & ~stale;
            if (released & (0x40 | 0x20 | 0x80)) {
                if (released & 0x10) m.skip_requested = 1;
                return movie_end();
            }
            if (released & 0x10) {
                m.skip_requested = 1;
                return movie_end();
            }
        }
        stale &= u32(*reinterpret_cast<const be<u32>*>(g_006d074c + 8 + 0x28));   // PC: let go, a new press counts
        if (u32(*reinterpret_cast<const be<u32>*>(sound::g_smpd_shared.state_ptr.get() + 0x54c)) == 2) {
            return movie_end();
        }
        pads_update();
        auto* sound_class = ptr<engine::ObjClass>(u32(*reinterpret_cast<be<u32>*>(g_006cfe0c + 0x34)));
        sound_class->vt->update_all(sound_class);
        if (game::movie_cancel_check()) {
            return movie_end();
        }
        if (!m.no_sound && snd::sound_is_still_playing(m.sound) == 0) {
            return movie_end();
        }
        if (m.seq_done) {
            return movie_end();
        }
    }
}

}

// @gow1 001d2a04
void movie_frame() {
    MoviePlayer& m = M();
    do {
        switch (u32(s32(m.stage))) {
        case 1:
            if (!m.no_video) {
                if (!file_poll_open(&m.file)) break;
                m.file_size = u32(s32(m.file.size));
            }
            m.stage = 2;
            [[fallthrough]];
        case 2:
            m.stage = 3;
            [[fallthrough]];
        case 3:
            if (m.no_video) {
                m.stage = 4;
                m.stage = 5;
                break;
            }
            if (!m.no_sound && snd::stream::get_1b8(m.sound) == 0) break;
            m.stage = 4;
            [[fallthrough]];
        case 4: {
            if (m.no_video) {
                m.stage = 5;
                break;
            }
            m.buf = m.buf_block.get();
            m.ring = m.ring_block.get();
            struct {
                be<u32> spurs;
                u8 priority[8];
                be<u32> max_contention;
            } spurs_info;
            spurs_info.spurs = u32(*reinterpret_cast<be<u32>*>(static_cast<u8*>(g_00810340.get()) + 4));
            for (u8& p : spurs_info.priority) p = 1;
            spurs_info.max_contention = 2;
            ps3::CellVdecResourceEx res;
            res.memAddr = addr_of(m.vdec_mem.get());
            res.memSize = u32(m.attr.memSize);
            res.ppuThreadPriority = 1000;
            res.ppuThreadStackSize = 0x2000;
            res.spuThreadPriority = 100;
            res.numOfSpus = 2;
            res.spursResource = addr_of(&spurs_info);
            ps3::CellVdecCb cb;
            cb.cbFunc = movie_vdec_message;
            cb.cbArg = nullptr;
            cellVdecOpenEx(&m.type, &res, &cb, &m.vdec);
            cellVdecStartSeq(m.vdec);
            m.stage = 5;
        }
            [[fallthrough]];
        case 5:
            m.stage = 6;
            [[fallthrough]];
        case 6:
            m.stage = 7;
            [[fallthrough]];
        case 7:
            m.stage = 8;
            [[fallthrough]];
        case 8:
            m.stage = 9;
            [[fallthrough]];
        case 9:
            m.stage = 10;
            [[fallthrough]];
        case 10:
            if (!m.no_video) {
                movie_read();
                movie_split();
            }
            if (u32(m.go) == 0) break;
            engine::sound_groups_fade(1, s32(u32(m.fade_groups)));
            m.stage = 11;
            break;
        case 11:
            movie_run();
            return;
        default:
            break;
        }
    } while (m.run_now);
}

// @gow1 001d33c4
void movie_start(const char* name, mem::Heap* heap, u32 groups, u32 widescreen) {
    MoviePlayer& m = M();
    if (s32(m.stage) != 0) movie_stop();
    std::strcpy(m.name, name);
    if (char* dot = std::strchr(m.name, '.')) *dot = 0;
    for (const MovieGroups& g : kMovieGroups) {
        if (sdk::stricmp(m.name, g.name.get()) == 0) {
            groups = g.groups;
            break;
        }
    }
    m._6f0 = 1;
    m.heap = heap;
    m.fade_groups = groups;
    m.open_flags = kFileMovie;
    m._6e8 = 0;
    m._700 = 0;
    m.go = 0;
    if (widescreen) m.open_flags = 0xa0;
    char wav[0x80], m2v[0x80];
    std::sprintf(wav, "/_movies/%s.wav", name);
    std::sprintf(m2v, "/_movies/%s.m2v", name);
    m.no_sound = 0;
    m.no_video = 0;
    m.narrow = 0;
    for (const auto& b : kBonusMovies)
        if (sdk::stricmp(name, b.get()) == 0) m.narrow = 1;
    if (sdk::stricmp(name, "bonus20") == 0) {
        m.sound = 0;
        m.no_sound = 1;
    } else {
        snd::StreamParams params;
        snd::stream::default_stream_params(&params);
        params.vol_base = 0x400;
        params.mask = 8;
        params.filename = wav;
        params.queue_mark = 1;
        params.vol_group = 8;
        m.sound = snd::stream::start_stream(&params);
    }
    file_open_asset(&m.file, name, m.open_flags);
    m.type.codecType = ps3::CELL_VDEC_CODEC_TYPE_MPEG2;
    m.type.profileLevel = 3;
    m.type.codecSpecificInfo = addr_of(&m.mpeg2);
    m.mpeg2.thisSize = 8;
    m.mpeg2.maxDecodedFrameWidth = 0x280;
    m.mpeg2.maxDecodedFrameHeight = 0x1e0;
    cellVdecQueryAttrEx(&m.type, &m.attr);
    mem::Heap* bp = mem::g_heaps.bp.get();
    const u32 vdec_size = m.attr.memSize;
    m.buf_block = static_cast<u8*>(mem::heap_alloc(bp, 0x400000, 0x40));
    m.vdec_mem = static_cast<u8*>(mem::heap_alloc(bp, vdec_size, 0x40));
    m.ring_block = static_cast<u8*>(mem::heap_alloc(bp, 0x100000, 0x40));
    m.ring_free_end = 0x100000;
    m.shown = 0;
    m.read_pending = 0;
    m.read_total = 0;
    m.buf_fill = 0;
    m.parse_pos = 0;
    m.read_size = 0;
    m.ring_pos = 0;
    m.au_count = 0;
    m.pictures_out = 0;
    m.aus_done = 0;
    m.consumed = 0;
    m.wanted = 0;
    m.last_wanted = 0;
    m.seq_done = 0;
    m.fps = 0.0f;
    m.sound_time = 0.0f;
    m.time = 0.0f;
    engine::set_frame_end_hook(movie_frame);
    m.stage = 1;
}

#endif

// @gow1 001d36fc @gow2 002c090c
const char* skip_word(const char* p) {
    char c = *p;
    if (c == 0 || c == '\n') return p;
    if (c != ' ' && c != '\t') {
        for (;;) {
            c = *++p;
            if (c == 0 || c == '\n') return p;
            if (c == ' ' || c == '\t') break;
        }
    }
    while (c == ' ' || c == '\t') {
        c = *++p;
        if (c == 0 || c == '\n') return p;
    }
    return p;
}

}