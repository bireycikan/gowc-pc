#include <cstring>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <mutex>
#include <unordered_map>
#include <vector>

#include "gowc/arena.h"
#include "sdk/ps3_api.h"
#include "sdk/libc/libc.h"
#include <new>
#include "sdk/codec/mpeg2/mpeg2_video.h"

using namespace gowc;

namespace {

struct Picture {
    CellVdecPicItem item;
    CellVdecMpeg2Info info;
    sdk::mpeg2::PicturePtr pic;
};
Picture* picture_new() { return new (sdk::malloc(sizeof(Picture))) Picture{}; }
void picture_delete(Picture* p) {
    if (!p) return;
    p->~Picture();
    sdk::free(p);
}

struct AuRec {
    u32 start = 0;
    CellCodecTimeStamp pts, dts;
    u64 user = 0;
};

struct Decoder {
    CellVdecCb cb;
    bool started = false;
    u16 width = 0, height = 0;
    u8 aspect = 0, frame_rate_code = 0, progressive = 0;
    std::deque<Picture*> ready;
    Picture* shown = nullptr;
    sdk::mpeg2::Decoder dec;
    std::unordered_map<u64, AuRec> aus;
    u64 next_tag = 0;
    u32 pictures_out = 0;
};

std::mutex g_mutex;
std::unordered_map<u32, Decoder*> g_decoders;
u32 g_next_handle = 0x0b000001;

Decoder* find(u32 handle) {
    auto it = g_decoders.find(handle);
    return it == g_decoders.end() ? nullptr : it->second;
}

void notify(Decoder* d, u32 handle, u32 type, s32 data) {
    if (d->cb.cbFunc) d->cb.cbFunc(handle, type, data, d->cb.cbArg.get());
}

u32 queue_pictures(Decoder* d, std::vector<sdk::mpeg2::PicturePtr>& out) {
    for (const sdk::mpeg2::PicturePtr& pic : out) {
        auto* p = picture_new();
        p->pic = pic;
        p->info.horizontal_size = pic->width;
        p->info.vertical_size = pic->height;
        p->info.aspect_ratio_information = pic->aspect_ratio;
        p->info.frame_rate_code = pic->frame_rate_code;
        p->info.progressive_sequence = pic->progressive_sequence;
        AuRec au;
        if (auto it = d->aus.find(pic->tag); it != d->aus.end()) au = it->second;
        p->item.codecType = CELL_VDEC_CODEC_TYPE_MPEG2;
        p->item.startAddr = au.start;
        p->item.size = u32(pic->width) * u32(pic->height) * 4;
        p->item.auNum = 1;
        p->item.auPts[0] = au.pts;
        p->item.auDts[0] = au.dts;
        p->item.auPts[1] = {0xffffffffu, 0xffffffffu};
        p->item.auDts[1] = {0xffffffffu, 0xffffffffu};
        p->item.auUserData[0] = au.user;
        p->item.picInfo = &p->info;
        d->ready.push_back(p);
    }
    if (!out.empty()) {
        const u64 last = out.back()->tag;
        for (auto it = d->aus.begin(); it != d->aus.end();)
            it = (it->first + 4 < last) ? d->aus.erase(it) : std::next(it);
    }
    return u32(out.size());
}

}

extern "C" {

// @sdk cellVdecQueryAttrEx
s32 cellVdecQueryAttrEx(const CellVdecTypeEx* type, CellVdecAttr* attr) {
    if (!type || !attr || u32(type->codecType) != CELL_VDEC_CODEC_TYPE_MPEG2) return s32(CELL_VDEC_ERROR_ARG);
    attr->memSize = 0x100000;
    attr->cmdDepth = 4;
    attr->decoderVerUpper = 0x00080000;
    attr->decoderVerLower = 0x00000000;
    return 0;
}

// @sdk cellVdecOpenEx
s32 cellVdecOpenEx(const CellVdecTypeEx* type, const CellVdecResourceEx* res, const CellVdecCb* cb, be<u32>* handle) {
    if (!type || !res || !cb || !handle || u32(type->codecType) != CELL_VDEC_CODEC_TYPE_MPEG2)
        return s32(CELL_VDEC_ERROR_ARG);
    std::lock_guard<std::mutex> lock(g_mutex);
    auto* d = new Decoder;
    d->cb = *cb;
    const u32 h = g_next_handle++;
    g_decoders[h] = d;
    *handle = h;
    log("vdec: open %08x (MPEG-2)\n", h);
    return 0;
}

// @sdk cellVdecClose
s32 cellVdecClose(u32 handle) {
    std::lock_guard<std::mutex> lock(g_mutex);
    Decoder* d = find(handle);
    if (!d) return s32(CELL_VDEC_ERROR_ARG);
    for (Picture* p : d->ready) picture_delete(p);
    picture_delete(d->shown);
    delete d;
    g_decoders.erase(handle);
    return 0;
}

// @sdk cellVdecStartSeq
s32 cellVdecStartSeq(u32 handle) {
    std::lock_guard<std::mutex> lock(g_mutex);
    Decoder* d = find(handle);
    if (!d) return s32(CELL_VDEC_ERROR_ARG);
    d->started = true;
    return 0;
}

// @sdk cellVdecEndSeq
s32 cellVdecEndSeq(u32 handle) {
    Decoder* d;
    u32 pictures;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        d = find(handle);
        if (!d || !d->started) return s32(CELL_VDEC_ERROR_SEQ);
        d->started = false;
        std::vector<sdk::mpeg2::PicturePtr> out;
        d->dec.flush(out);
        pictures = queue_pictures(d, out);
        if (d->dec.errors() != 0) log("vdec: %08x sequence end, %u slice errors", handle, d->dec.errors());
        d->dec.reset();
        d->aus.clear();
    }
    for (u32 i = 0; i < pictures; ++i) notify(d, handle, CELL_VDEC_MSG_TYPE_PICOUT, 0);
    notify(d, handle, CELL_VDEC_MSG_TYPE_SEQDONE, 0);
    return 0;
}

// @sdk cellVdecDecodeAu
s32 cellVdecDecodeAu(u32 handle, u32, const CellVdecAuInfo* au) {
    Decoder* d;
    u32 pictures;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        d = find(handle);
        if (!d || !au) return s32(CELL_VDEC_ERROR_ARG);
        if (!d->started) return s32(CELL_VDEC_ERROR_SEQ);
        constexpr size_t kMaxWaiting = 8;
        if (d->ready.size() >= kMaxWaiting) return s32(CELL_VDEC_ERROR_BUSY);
        const u64 tag = d->next_tag++;
        AuRec& rec = d->aus[tag];
        rec.start = u32(au->startAddr);
        rec.pts = au->pts;
        rec.dts = au->dts;
        rec.user = u64(au->userData);
        std::vector<sdk::mpeg2::PicturePtr> out;
        static const bool tl = std::getenv("GOWC_VDECTIME") != nullptr;
        const auto t0 = std::chrono::steady_clock::now();
        d->dec.decode(ptr<const u8>(u32(au->startAddr)), u32(au->size), tag, out);
        if (tl) {
            static double sum = 0, most = 0;
            static u32 n = 0, bytes = 0;
            const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            sum += ms;
            most = ms > most ? ms : most;
            bytes += u32(au->size);
            if (++n % 60 == 0) {
                std::fprintf(stderr, "[vdectime] 60 AUs: decode %.2f ms avg, %.2f most, %u bytes avg\n", sum / 60, most, bytes / 60);
                sum = most = 0;
                bytes = 0;
            }
        }
        if (d->dec.width() != 0) {
            d->width = d->dec.width();
            d->height = d->dec.height();
            d->frame_rate_code = d->dec.frame_rate_code();
        }
        pictures = queue_pictures(d, out);
    }
    notify(d, handle, CELL_VDEC_MSG_TYPE_AUDONE, 0);
    for (u32 i = 0; i < pictures; ++i) notify(d, handle, CELL_VDEC_MSG_TYPE_PICOUT, 0);
    return 0;
}

// @sdk cellVdecGetPicItem
s32 cellVdecGetPicItem(u32 handle, bep<const CellVdecPicItem>* item) {
    std::lock_guard<std::mutex> lock(g_mutex);
    Decoder* d = find(handle);
    if (!d || !item) return s32(CELL_VDEC_ERROR_ARG);
    if (d->ready.empty()) return s32(CELL_VDEC_ERROR_EMPTY);
    *item = &d->ready.front()->item;
    return 0;
}

// @sdk cellVdecGetPicture
s32 cellVdecGetPicture(u32 handle, const CellVdecPicFormat* format, u8* out) {
    std::lock_guard<std::mutex> lock(g_mutex);
    Decoder* d = find(handle);
    if (!d || !format) return s32(CELL_VDEC_ERROR_ARG);
    if (d->ready.empty()) return s32(CELL_VDEC_ERROR_EMPTY);
    Picture* p = d->ready.front();
    d->ready.pop_front();
    if (++d->pictures_out == 1 || d->pictures_out % 300 == 0)
        log("vdec: %08x picture %u (%ux%u)\n", handle, d->pictures_out, u32(p->pic->width), u32(p->pic->height));
    if (out) {
        const bool rgba = u32(format->formatType) == CELL_VDEC_PICFMT_RGBA32_ILV;
        const auto matrix = u32(format->colorMatrixType) == 1 ? sdk::mpeg2::kBt709 : sdk::mpeg2::kBt601;
        static const bool tl = std::getenv("GOWC_VDECTIME") != nullptr;
        const auto t0 = std::chrono::steady_clock::now();
        sdk::mpeg2::to_rgba32(*p->pic, out, u32(p->pic->width) * 4, rgba, format->alpha, matrix);
        if (tl) {
            static double sum = 0;
            static u32 n = 0;
            sum += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (++n % 60 == 0) {
                std::fprintf(stderr, "[vdectime] 60 pictures: to_rgba32 %.2f ms avg\n", sum / 60);
                sum = 0;
            }
        }
    }
    picture_delete(d->shown);
    d->shown = p;
    return 0;
}

}
