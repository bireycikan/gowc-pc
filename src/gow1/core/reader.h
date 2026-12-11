#pragma once
#include "gowc/types.h"

namespace gowc::core {

struct Reader;
struct ReaderVt {
    void (*dtor)(Reader* self);                         // 0x00
    void (*destroy)(Reader* self);                      // 0x04
    u32 (*fill)(Reader* self, u8* buf, u32 size);       // 0x08
};
struct Reader {
    bep<const ReaderVt> vt;   // 0x00
    be<u32> pos;              // 0x04
    be<u32> end;              // 0x08
    be<u32> buf_size;         // 0x0c
    bep<u8> buf;              // 0x10
    u8 owns_buf, _15[3];      // 0x14
    be<u32> total;            // 0x18
};
static_assert(sizeof(Reader) == 0x1c);

void reader_construct(Reader* r, u8* buf, u32 size, bool owns);
void reader_destruct(Reader* r);
void reader_read(Reader* r, void* out, u32 n);

u8* reader_take(Reader* r, u32 n);

void read_u32(be<u32>* out, Reader* r);
void read_vec2(be<f32>* v, Reader* r);
void read_vec3(be<f32>* v, Reader* r);
void read_vec4(be<f32>* v, Reader* r);
void read_16(u8* out, Reader* r);

void mem_reader_construct(Reader* r, u8* data, u32 size, u32 owned);
void mem_reader_destruct(Reader* r);

template <class T>
T read_be(Reader* r) {
    T v;
    reader_read(r, &v, sizeof(T));
    return v;
}

}
