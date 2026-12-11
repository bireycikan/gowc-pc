#include "gow1/mem/heap.h"
#include "gow1/vfs/vfs.h"

namespace gowc::vfs {

void stream_destruct2(Stream* s);
void stream_destroy2(Stream* s);

// @gow2 00518318
extern const StreamVt k_stream_vt2 = {stream_destruct2, stream_destroy2, nullptr, nullptr};

// @gow2 003171d8 @gow2 003171e4
void stream_destruct2(Stream* s) { s->vt = &k_stream_vt2; }

// @gow2 003171a8
void stream_destroy2(Stream* s) {
    s->vt = &k_stream_vt2;
    mem::free_checked(s);
}

}
