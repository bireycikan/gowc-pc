#pragma once
#include "gowc/types.h"
#include "gow1/game/std_string.h"
#include "sdk/ps3std/tree.h"
#include "sdk/ps3std/vector.h"

namespace gowc::core {

struct Stream;
struct StreamVt {
    void (*dtor)(Stream* self);                                  // 0x00
    void (*destroy)(Stream* self);                               // 0x04
    void (*write_out)(Stream* self, const u8* data, u32 size);   // 0x08
};

struct Stream {
    bep<const StreamVt> vt;   // 0x00
    be<u32> used;             // 0x04
    be<u32> capacity;         // 0x08
    bep<u8> buffer;           // 0x0c
    be<u32> total;            // 0x10
    be<u32> owns_buffer;      // 0x14
};
static_assert(sizeof(Stream) == 0x18);

void stream_construct(Stream* s, u32 capacity);                // 0x10f370
void stream_destruct(Stream* s);                               // 0x10f2dc
void stream_flush(Stream* s);                                  // 0x10f1f8
void stream_write(Stream* s, const void* data, u32 size);      // 0x10f3d0
inline void stream_put(Stream* s, u8 b) {
    if (u32(s->used) >= u32(s->capacity)) stream_flush(s);
    s->buffer.get()[u32(s->used)] = b;
    s->total = u32(s->total) + 1;
    s->used = u32(s->used) + 1;
}
template <class T>
void stream_write_be(Stream* s, T v) {
    be<T> t = v;
    stream_write(s, &t, sizeof(t));
}

struct ByteStream : Stream {
    ps3std::vector<u8> data;   // 0x18
};
static_assert(sizeof(ByteStream) == 0x28);

void byte_stream_construct(ByteStream* s, u32 capacity);   // 0x2652c8
void byte_stream_destruct(ByteStream* s);                  // 0x264f1c
s32 byte_stream_tell(const ByteStream* s);                 // 0x264d40
u8* byte_stream_data(ByteStream* s);                       // 0x264e2c
void byte_stream_align(ByteStream* s, u32 align);          // 0x265498

struct RelocFixup {
    be<u32> type;               // 0x00
    be<u32> offset;             // 0x04
    be<s32> base_offset;        // 0x08
    game::StdString name;       // 0x0c
    game::StdString base;       // 0x28
};
static_assert(sizeof(RelocFixup) == 0x44);

struct RelocFixupNode {
    bep<RelocFixupNode> next, prev;   // 0x00
    RelocFixup value;                 // 0x08
};
static_assert(sizeof(RelocFixupNode) == 0x4c);

struct RelocFixupList {
    u8 alloc_pad[4];
    bep<RelocFixupNode> head;
    be<u32> size;
};

struct RelocMark {
    game::StdString first;
    be<s32> second;
    RelocMark(const RelocMark& o) : second(o.second) { game::copy_construct(&first, &o.first); }
    ~RelocMark() { game::destruct(&first); }
};
struct RelocMarkKey {
    const game::StdString* operator()(const RelocMark& m) const { return &m.first; }
};
struct RelocMarkLess {
    bool operator()(const game::StdString* a, const game::StdString* b) const;
};
using RelocMarkMap = ps3std::Tree<RelocMark, RelocMarkKey, RelocMarkLess>;
static_assert(sizeof(ps3std::TreeNode<RelocMark>) == 0x30);

struct RelocStream : ByteStream {
    RelocFixupList fixups;   // 0x28
    RelocMarkMap marks;      // 0x34
};
static_assert(sizeof(RelocStream) == 0x40);

void reloc_stream_construct(RelocStream* s, u32 capacity);    // 0x265560
void reloc_stream_destruct(RelocStream* s);                   // 0x265ff0
void reloc_stream_mark(RelocStream* s, const game::StdString* name);   // 0x266ee4
void reloc_stream_add_fixup(RelocStream* s, u32 type, const game::StdString* name,
                            const game::StdString* base);     // 0x2661c4
void reloc_stream_fixup32(RelocStream* s, const game::StdString* name,
                          const game::StdString* base);       // 0x266a48
void reloc_stream_resolve(RelocStream* s);                    // 0x2659b4

}
