#include "gowc/types.h"
#include "gow1/render/compiled_shader.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/gfx.h"
#include "gow1/render/shader.h"
#include "gow1/render/shader_hashes.h"

extern "C" {
extern gowc::render::CommonParamHashes g_0060e3a8;
extern gowc::u8 g_006b6490[0x21d0];
}

namespace gowc::render {

namespace {
u32 wd(u32 a, u32 off) { return *ptr<be<u32>>(a + off); }
u32 table_word_c12(u32 off) { return *reinterpret_cast<const be<u32>*>(g_006b6490 + off); }
}

// @gow2 0017f690
void shader_bind_passes_c12(Shader* self, u32 entry) {
    const auto* item = ptr<const DrawEntry>(entry);
    const u32 mat = u32(item->_08);
    self->unk_34 = 1;
    if (!mat) {
        self->pass_count = 0;
        return;
    }
    if (g_006b6490[0x2048]) {
        self->pass_count = 1;
        return;
    }
    if (wd(mat, 8) == 1 && !ptr<u8>(mat)[0xce]) {
        bool twice;
        if (wd(mat, 0) == 1) twice = ptr<u8>(mat)[0x69] != 0;
        else twice = ((u64(item->key) >> 53) & 3) == 2 || wd(mat, 4) != 0;
        if (twice) {
            const u32 blend = wd(mat, 0x44);
            if (blend == 0 || blend == 3) self->unk_34 = 2;
        }
    }
    self->pass_count = s32(wd(mat, 8) * u32(self->unk_34));
}

// @gow2 0017fc00
void shader_set_skin_c12(Shader*, s32, const DrawEntry* item, u32 kind, u32, ConstWriter* w) {
    if (kind == 0) {
        const_writer_put64(w, g_0060e3a8.projection, ptr<u8>(addr_of(g_gfx.get())) + 0x50);
        return;
    }
    const u32 node = addr_of(item->node.get());
    const u32 joints = wd(node, 0x18 + u32(u64(item->key) >> 63) * 4);
    if (!joints) return;
    const u32 bones = wd(node, 0x14) + 0x30;
    const u32 first = wd(bones, 4);
    if (!first || wd(bones, 8) - first + 3 <= 6) {
        const_writer_put64(w, table_word_c12(0x2080), ptr<void>(joints));
        return;
    }
    u32 i = 0;
    do {
        const u32 index = wd(wd(bones, 4) + i * 4, 0);
        const_writer_put64(w, table_word_c12(0x2080 + i * 4), ptr<u8>(joints) + index * 64);
        ++i;
        if (!wd(bones, 4)) break;
    } while (u32(s32(wd(bones, 8) - wd(bones, 4)) >> 2) > i);
}

}
