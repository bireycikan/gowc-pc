#include "gow1/core/stream.h"

namespace gowc::assets {
be<s32>* reloc_marks_index(core::RelocMarkMap* m, const game::StdString* key);
}

namespace gowc::core {

// @gow1 0010f6e4 @gow2 00187e5c
void stream_write_string(Stream* s, const game::StdString* str) {
    stream_write(s, str->myptr(), u32(str->size) + 1);
}

// @gow1 00264d4c @gow2 00184904
void stream_fill(Stream* s, s32 n, u8 v) {
    for (s32 i = 0; i < n; i++) stream_put(s, v);
}

// @gow1 00265320 @gow2 00184ed8
void byte_stream_reserve(ByteStream* s, u32 n) { s->data.reserve(n); }

// @gow1 00265718 @gow2 001860a8
s32 reloc_stream_mark_of(RelocStream* s, const game::StdString* name) {
    RelocMarkMap::Node* n = s->marks.find(name);
    return n == s->marks.head.get() ? -1 : s32(n->value.second);
}

// @gow1 00266aa0 @gow2 00187430
void reloc_stream_fixup16(RelocStream* s, const game::StdString* name, const game::StdString* base) {
    reloc_stream_add_fixup(s, 0, name, base);
    stream_write_be<u16>(s, 0xfeed);
}

// @gow1 00266e64 @gow2 001877f4
void reloc_stream_mark_aligned(RelocStream* s, const game::StdString* name, s32 align) {
    const s32 at = (byte_stream_tell(s) + align - 1) & -align;
    *assets::reloc_marks_index(&s->marks, name) = at;
}

}
