#include "engine/game/view_packets.h"
#include "gow1/render/vif_packet.h"
#include "gow1/engine/object.h"

extern "C" {
extern gowc::u8 g_006ba044[0x44];
extern gowc::u8 g_00821fc8[0x414];
}

namespace gowc::render::vif {
void begin_direct();
void end_direct();
}

namespace gowc::game {
u8* frame_tree_find2(u8* node, const char* name);   // 0x2babc4

namespace {
bep<mem::Arena>* packet_arenas2() { return reinterpret_cast<bep<mem::Arena>*>(g_006ba044); }

void square_pass2(u64 frame_at, u64 tex_at, u32 fbw_bits, u64 tex_bits, mem::Arena* call) {
    namespace vif = render::vif;
    vif::begin_dma(0x10000000u);
    *gsp::cursor() = 0u;
    gsp::set_cursor(gsp::cursor() + 1);
    vif::begin_direct();
    be<u32>* t = gsp::cursor();
    t[0] = 2u;
    t[1] = 0x10000000u;
    t[2] = 0xeu;
    t[3] = 0u;
    auto* d = reinterpret_cast<be<u64>*>(t + 4);
    d[0] = u64(u32(render::g_video.fmt_14)) << 24 | fbw_bits | (frame_at >> 5 & 0x7ffffff) | 0xff00000000000000ull;
    d[1] = 0x4d;
    d[2] = (tex_at & 0xffffffffull) | tex_bits;
    d[3] = 7;
    gsp::set_cursor(t + 0xc);
    vif::end_direct();
    vif::end_dma();
    gsp::dma_call(call);
}
}

// @gow2 0023a714
void squares_64_2(u64 a, u64 b) {
    square_pass2(b, a, 0x10000, 0x598104000ull, packet_arenas2()[0].get());
    square_pass2(a, b, 0x10000, 0x598104000ull, packet_arenas2()[1].get());
}

// @gow2 002b2468
u8* frame_tree_find_current2(const char* name) {
    engine::ObjClass* world = ptr<engine::ObjClass>(u32(*reinterpret_cast<be<u32>*>(g_00821fc8 + 0x58)));
    return frame_tree_find2(ptr<u8>(world->vt->slot_48(world)), name);
}

}

extern "C" {
extern gowc::u8 g_008226f0[0x300];
extern gowc::be<gowc::s32> g_008226c8;
extern gowc::be<gowc::u32> g_0056bae8;
}

namespace gowc::engine {
void objdef_init(ObjDef* d, u32 id, u32 flags);   // 0x24b0ec
void* find_named(const char* name);              // 0x2b27b4

namespace {
ObjHdr* loader_obj() { return ptr<ObjHdr>(u32(*reinterpret_cast<be<u32>*>(g_008226f0)) + 4); }
}

// @gow2 002b9640
void loader_obj_activate2() {
    ObjHdr* h = loader_obj();
    if (u16(h->state) & kObjStateActive) return;
    ObjClass* c = obj_class_of(h);
    c->vt->activate(c, h);
}

// @gow2 002b9e34
void loader_obj_deactivate2() {
    ObjHdr* h = loader_obj();
    if (!(u16(h->state) & kObjStateActive)) return;
    ObjClass* c = obj_class_of(h);
    c->vt->deactivate(c, h);
}

// @gow2 002b9da4
void loader_obj_kill2() {
    ObjHdr* h = loader_obj();
    h->state = u16(u16(h->state) | 3);
    if (u16(h->state) & kObjStateActive) return;
    ObjClass* c = obj_class_of(h);
    c->vt->destroy(c, h);
}

// @gow2 002a46f8 @gow2 002a47b8
void c26_def_init_named2(ObjDef* d, const char* name, f32 a, f32 b) {
    objdef_init(d, 0x15, 0);
    u8* p = reinterpret_cast<u8*>(d);
    void* named = find_named(name);
    *reinterpret_cast<be<f32>*>(p + 0x48) = a;
    *reinterpret_cast<be<f32>*>(p + 0x4c) = b;
    *reinterpret_cast<be<u32>*>(p + 0x50) = 0u;
    *reinterpret_cast<be<u32>*>(p + 0x10) = addr_of(named);
    p[0x44] = 1;
    for (u32 off = 0x14; off <= 0x40; off += 4) *reinterpret_cast<be<u32>*>(p + off) = 0u;
    p[0x45] = 0;
    *reinterpret_cast<be<u16>*>(p + 0x46) = 0;
    *reinterpret_cast<be<u32>*>(p + 0x54) = 0u;
}

}

namespace gowc::game {
namespace {
s32 blanks_now2() { return s32(__builtin_bswap32(*reinterpret_cast<volatile u32*>(&g_008226c8))); }
}

// @gow2 002b2030
void wait_blank_count2(s32 target) {
    if (target == -1) target = blanks_now2() + 1;
    if (target > blanks_now2()) {
        while (target > blanks_now2()) {
        }
    } else if ((u32(g_0056bae8) & 4) == 0) {
        const s32 next = blanks_now2() + 1;
        while (next > blanks_now2()) {
        }
    }
    *reinterpret_cast<volatile u32*>(&g_008226c8) = 0u;
}
}

#include "gow1/engine/model.h"
#include "gow1/mem/heap.h"
#include "gow1/render/view.h"

extern "C" {
extern gowc::u8 g_007efbbc[0xbd4];
}

namespace gowc::engine {
void model_skin(Model* m, Mat4* out, const Mat4* root);   // 0x258240

// @gow2 0025db94
void collision_shape_skin_owner2(u8* s) {
    auto word = [](u32 a) { return u32(*ptr<be<u32>>(a)); };
    const u32 in = word(word(addr_of(s) + 4) + 0x18);
    const u32 model = word(in + 0xfc);
    u32 base = model;
    if (s32(word(word(model + 0x64) + 0x18)) < 0) base = word(model + 0x50) + u32(*ptr<be<u16>>(model + 0x8a)) * 0x40;
    u32 m = in + 0x20;
    if (s16(*ptr<be<s16>>(in + 0x60)) != -1) {
        if (u64(*ptr<be<u64>>(in + 0x68)) != u64(g_xform_stamp)) node_update_world(ptr<WorldNode>(in), g_xform_stamp);
        m = in + 0x70;
    }
    Mat4 tmp;
    render::mat4_mul(&tmp, ptr<Mat4>(base), ptr<Mat4>(m));
    auto& slot = *reinterpret_cast<be<u32>*>(g_007efbbc);
    u32 buffer = slot;
    if (!buffer) {
        buffer = addr_of(mem::heap_alloc(mem::heap_current(), 0x4000, 0x10));
        slot = buffer;
    }
    model_skin(ptr<Model>(model), ptr<Mat4>(buffer), &tmp);
}
}
