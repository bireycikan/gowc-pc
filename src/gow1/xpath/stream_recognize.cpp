#include "gow1/xpath/xpath.h"

namespace gowc::xpath {

// @gow1 00313eec @gow2 00364da4
void stream_syntax_decode(void* decoder) {
    stream_tokenize_expression(decoder);
    auto* base = static_cast<u8*>(decoder);
    u32 cur = *reinterpret_cast<be<u32>*>(base + 4);
    if (cur != 0) {
        u32 mid = *reinterpret_cast<be<u32>*>(ptr<u8>(cur) + 8);
        if (mid != 0) {
            u32 v = *reinterpret_cast<be<u32>*>(ptr<u8>(mid) + 4);
            s32 s = s32(v) >> 31;
            mid = mid & u32((s - (s ^ s32(v))) >> 31);
            cur = mid;
        }
    }
    *reinterpret_cast<be<u32>*>(base + 0xc) = cur;
    *reinterpret_cast<be<u32>*>(base + 0x10) = 0;
    token_recognize(reinterpret_cast<TokenSyntaxDecoder*>(decoder), kXcExpr, true);
}

}
