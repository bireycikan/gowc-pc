#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

struct XPathStreamFlags {
    u8 _pad[0x38];
    be<u32> flags;   // 0x38
};

// @gow1 00313ff8 @gow2 0020c160
void stream_set_flag_30(XPathStreamFlags* self) {
    self->flags = u32(self->flags) | 0x40000000u;
}

// @gow1 00314008 @gow2 0020c170
void stream_rotate_flags_left(XPathStreamFlags* self) {
    self->flags = u32(self->flags) & ~0x40000000u;
}

// @gow1 0031401c @gow2 0020c184
u32 stream_flag_31(XPathStreamFlags* self) { return u32(self->flags) >> 31; }

// @gow1 0031402c @gow2 0020c194
u32 stream_flag_29(XPathStreamFlags* self) { return (u32(self->flags) >> 29) & 1; }

}
