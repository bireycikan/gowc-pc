#pragma once

#include <memory>
#include <vector>

#include "gowc/types.h"

namespace gowc::sdk::mpeg2 {

struct Picture {
    u16 width = 0, height = 0;
    u16 mb_width = 0, mb_height = 0;
    u8 aspect_ratio = 0;
    u8 frame_rate_code = 0;
    u8 progressive_sequence = 0;
    u8 picture_coding_type = 0;
    u8 top_field_first = 0, repeat_first_field = 0, progressive_frame = 0;
    u16 temporal_reference = 0;
    u32 bit_rate = 0;
    u64 tag = 0;
    std::vector<u8> y, cb, cr;

    u32 y_pitch() const { return u32(mb_width) * 16; }
    u32 c_pitch() const { return u32(mb_width) * 8; }
};

using PicturePtr = std::shared_ptr<const Picture>;

class Decoder {
public:
    Decoder();
    ~Decoder();
    Decoder(const Decoder&) = delete;
    Decoder& operator=(const Decoder&) = delete;

    void decode(const u8* data, size_t size, u64 tag, std::vector<PicturePtr>& out);
    void flush(std::vector<PicturePtr>& out);
    void reset();

    u16 width() const;
    u16 height() const;
    u8 frame_rate_code() const;
    u32 errors() const;

private:
    struct State;
    std::unique_ptr<State> s_;
};

enum ColorMatrix : int { kBt601 = 0, kBt709 = 1 };

void to_rgba32(const Picture& p, u8* out, u32 out_pitch, bool rgba_order, u8 alpha, ColorMatrix matrix);

}
