#include "gow1/spu/lr1_spu.h"

#include <bit>
#include <cstring>

#include "gow1/spu/mix_spu.h"
#include "gow1/spu/pan_spu.h"
#include "gow1/spu/spu_math.h"

namespace gowc::spu::lr1 {

// @spu lr1 095a8
f32 mix_sum4(const f32* src, f32* dst, u32 frames, f32 g0, f32 dg) {
    f32 g[4];
    g[0] = g0;
    g[1] = g0 + dg;
    g[2] = g[1] + dg;
    g[3] = g[2] + dg;
    const f32 d4 = dg * 4.0f;
    for (u32 b = 0; b < frames / 4; ++b) {
        for (u32 k = 0; k < 4; ++k) {
            const f32* x = src + (b * 4 + k) * 4;
            const f32 l0 = g[k] * x[0], l1 = g[k] * x[1], l2 = g[k] * x[2], l3 = g[k] * x[3];
            dst[b * 4 + k] = dst[b * 4 + k] + (((l0 + l1) + l2) + l3);
            g[k] = g[k] + d4;
        }
    }
    return g[0];
}

// @spu lr1 09768
f32 mix_lane4(const f32* src, f32* dst, u32 frames, s32 ch, f32 g0, f32 dg) {
    f32 g[4];
    g[0] = g0;
    g[1] = g0 + dg;
    g[2] = g0 + (dg + dg);
    g[3] = fma(dg, 3.0f, g0);
    const f32 d4 = dg * 4.0f;
    const u32 lane = u32(ch) & 3;
    for (u32 b = 0; b < frames / 4; ++b) {
        for (u32 k = 0; k < 4; ++k) {
            dst[b * 4 + k] = dst[b * 4 + k] + g[k] * src[(b * 4 + k) * 4 + lane];
            g[k] = g[k] + d4;
        }
    }
    return g[0];
}

// @spu lr1 088a0
void mix_sends(GainRamp& r, const Info& info, f32* const* buses, u32 count, u32 frames) {
    for (u32 i = 0; i < count; ++i) {
        if (r.gain[i] == 0.0f && r.step[i] == 0.0f) continue;
        if (info.lanes > 3) {
            r.gain[i] = mix_sum4(info.out, buses[i], frames, r.gain[i] * 0.25f, r.step[i] * 0.25f) * 4.0f;
        } else {
            r.gain[i] = mix::ramp(info.out, buses[i], frames, r.gain[i], r.step[i]);
        }
    }
}

// @spu lr1 09910
void mix_speakers(PlaceRamp& r, const Info& info, f32* const* out, u32 mask, u32 frames) {
    if (info.lanes <= 3) {
        for (u32 i = 0; i < 8; ++i) {
            if (!(mask & (1u << i))) continue;
            if (r.gain[i] == 0.0f && r.step[i] == 0.0f) continue;
            r.gain[i] = mix::ramp(info.out, out[i], frames, r.gain[i], r.step[i]);
        }
        return;
    }
    f32 loudest = 0.0f;
    s32 lfe_ch = -1;
    for (u32 i = 0; i < 7; ++i) {
        if (!(mask & (1u << i))) continue;
        const s32 ch = r.channel[i];
        if (ch < 0 || ch >= s32(info.channels)) continue;
        if (r.gain[i] == 0.0f && r.step[i] == 0.0f) continue;
        const f32 g = mix_lane4(info.out, out[i], frames, ch, r.gain[i], r.step[i]);
        r.gain[i] = g;
        if (g > loudest) {
            loudest = g;
            lfe_ch = ch;
        }
    }
    if (!(mask & 0x80u) || lfe_ch < 0) return;
    if (r.gain[7] == 0.0f && r.step[7] == 0.0f) return;
    r.gain[7] = mix_lane4(info.out, out[7], frames, lfe_ch, r.gain[7], r.step[7]);
}

// @spu lr1 09c08
u32 delay_memory_size(u32 block_frames) {
    static constexpr f32 kDelayLines[16] = {601, 691, 773, 839, 919, 997, 1061, 1093,
                                            1129, 1151, 1171, 1187, 1237, 1289, 1361, 1447};
    u32 size = ((block_frames + 47999) & (0u - block_frames)) * 4;
    for (f32 frames : kDelayLines) size += (u32(frames + 6.0f) * 4 + 0x7f) & ~0x7fu;
    return size;
}

// @spu lr1 087e8
void send_setup(const be<f32>* levels, GainRamp& r, const Info& info, const Ctx& ctx) {
    if (ctx.first) {
        for (u32 i = 0; i < 8; ++i) {
            r.gain[i] = levels[i];
            r.step[i] = 0.0f;
        }
        return;
    }
    for (u32 i = 0; i < 8; ++i) r.step[i] = (f32(levels[i]) - f32(r.gain[i])) * info.inv_frames;
}

// @spu lr1 08ac0
void place_setup(snd::EffectPlacement& pl, PlaceRamp& r, const Info& info, const Ctx& ctx) {
    if (f32(pl.marker) == std::bit_cast<f32>(0xe4969569u)) {
        if (info.lanes > 3) pan::assign(*ctx.panner, pl, 4, r.channel);
        const f32 lfe = f32(pl.level_a) * f32(pl.level_b);
        auto* gains = reinterpret_cast<be<f32>*>(&pl);
        pan::gains(*ctx.panner, pl, gains, pl.level_a);
        gains[7] = lfe;
    }
    send_setup(reinterpret_cast<const be<f32>*>(&pl), *reinterpret_cast<GainRamp*>(&r), info, ctx);
}

namespace {

alignas(128) u8 g_params_copy[sizeof(snd::Lr1SpuParams)];
alignas(128) u8 g_heap_memory[0x30000];
snd::nsynth::Panner g_panner_copy;

}

// @spu lr1 0bcd8
void job(const Job& j) {
    std::memcpy(g_params_copy, j.params, sizeof(g_params_copy));
    g_panner_copy = *j.panner;
    auto& P = *reinterpret_cast<snd::Lr1SpuParams*>(g_params_copy);
    auto& S = *reinterpret_cast<State*>(j.state);
    Heap heap;
    heap_init(heap, g_heap_memory, sizeof(g_heap_memory), 16);
    Ctx ctx{&heap, 0, &g_panner_copy};
    if (u32(S.reset_serial) != u32(P.reset_serial)) {
        S.reset_serial = u32(P.reset_serial);
        S.ready = 1;
        ctx.first = 1;
    }
    S.serial = u32(P.serial);
    if (u32(S.ready) == 0) return;

    Info info{};
    info.frames = kBlockFrames;
    info.channels = 4;
    info.lanes = 4;
    info.rate = 48000;
    info.inv_rate = fbits(0x37aec33e);
    info.inv_frames = div(1.0f, f32(kBlockFrames));
    info.block_time = f32(kBlockFrames) * info.inv_rate;
    info.bytes = kBlockFrames * 4;
    info.out = reinterpret_cast<f32*>(alloc_high(heap, 0x1000));

    auto& work = *reinterpret_cast<Work*>(g_params_copy + 0x10);
    const f32* in = j.buses[j.bus];
    reverb_setup(work, S, info, ctx);
    send_setup(P.levels, S.send, info, ctx);
    filter_design4(P.filter, S.out_filter, info.inv_rate);
    place_setup(P.placement, S.place, info, ctx);
    reverb(work, S, in, info, ctx);
    mix_sends(S.send, info, j.buses, 8, kBlockFrames);
    biquad(P.filter, S.out_filter, info.out, info.out, kBlockFrames);
    mix_speakers(S.place, info, j.port, j.mask, kBlockFrames);
    free_high(heap, 0x1000);
}

}
