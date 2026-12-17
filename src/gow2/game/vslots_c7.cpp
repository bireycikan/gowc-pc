#include "gowc/types.h"
#include "gow1/engine/c4_object.h"
#include "gow1/engine/frame_registry.h"
#include "gow1/engine/object.h"
#include "gow1/platform/trophy.h"

using namespace gowc;

extern "C" {
extern gowc::u8 g_0058d778[0x54];
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577518;
extern gowc::be<gowc::u32> g_007eec6c;
extern gowc::u8 g_0058d7f4[0x24c];
extern gowc::u8 g_0058db78[8];
}

namespace gowc::game {

void viewports_set_far2(f32 far_plane);   // 0x10bf7c
void lightning_end2();                    // 0x10ef50

namespace {
u32 word(const void* p, u32 off) { return *reinterpret_cast<const be<u32>*>(static_cast<const u8*>(p) + off); }
void set_word(void* p, u32 off, u32 v) { *reinterpret_cast<be<u32>*>(static_cast<u8*>(p) + off) = v; }
}

struct FarClip {
    bep<engine::C4Obj> obj;   // 0x00
    be<f32> far_clip;         // 0x04
    be<f32> applied;          // 0x08
};
GOWC_SIZE(FarClip, 0xc);

// @gow2 0010bee0 @gow2 0010bef8
void far_clip_construct(FarClip* f, engine::C4Obj* o, const u8* data) {
    f->obj = o;
    const f32 v = f32(*reinterpret_cast<const be<f32>*>(data));
    f->applied = -1.0f;
    f->far_clip = v;
}

// @gow2 0010bfe4
void far_clip_apply(FarClip* f) {
    if (f32(f->applied) == f32(f->far_clip)) return;
    viewports_set_far2(f32(f->far_clip) * 16.0f);
    f->applied = f32(f->far_clip);
}

// @gow2 0010ef94
void lightning_keep2(u32 keep) {
    set_word(g_0058d778, 0x4c, keep);
    if (keep) lightning_end2();
}

// @gow2 00100e90
u8* state_list_entries_c7(const u8* o) { return ptr<u8>(word(ptr<u8>(word(o, 0x50)), 0x1c) + 0xc); }

// @gow2 00114394
void link_drop_c7(u8* a, u8* b) {
    set_word(b, 0x44, 0);
    set_word(a, 0x14, 0);
    a[0x4d] = 4;
}

// @gow2 0011853c
void count_58db78_down_c7() { set_word(g_0058db78, 0, word(g_0058db78, 0) - 1); }

// @gow2 0011f428
void set_1f4_c7(u8* o, u32 v) { set_word(o, 0x1f4, v); }

// @gow2 00135d34
void hide_129c_c7(u8* o) {
    auto& st = *reinterpret_cast<be<u16>*>(ptr<u8>(word(o, 0x129c)) + 4);
    st = u16(u16(st) | 3);
}

// @gow2 001406ac @gow2 001406b8
void clear_10_c7(u8* o) { set_word(o, 0x10, 0); }

}

namespace gowc::engine {
void c26_obj_play2(void* emitter, u32 sound);   // 0x2a3f68
struct Instance;
void instance_def_release2(Instance* in);       // 0x24ea98
ObjClass* c4_obj_parent_level(ObjHdr* o);       // 0x24eed8
}

namespace gowc::magic {

// @gow2 00119164
void medusa_nuke_refused() {
    u8* creature = ptr<u8>(*ptr<be<u32>>(u32(g_00577968) + 4));
    engine::ObjClass* c = engine::obj_class_by_index(1);
    auto* level = static_cast<u8*>(c->vt->slot_50(c, ptr<engine::ObjHdr>(*ptr<be<u32>>(addr_of(creature) + 4))));
    const u32 snd = engine::level_find(ptr<u8>(*ptr<be<u32>>(addr_of(level) + 0x88)), "SND_IG_MAGICOUT");
    if (snd) engine::c26_obj_play2(ptr<void>(*ptr<be<u32>>(addr_of(creature) + 0x1a0)), snd);
}

}

namespace gowc::game {

namespace {
u8* handle_obj_c7(u32 h) {
    const u8* e = ptr<u8>(u32(g_00577518) + (h & 0x1ff) * 12 + 8);
    if (word(e, 0) != h) return nullptr;
    return ptr<u8>(word(e, 8));
}
bool handle_live_c7(u32 h) {
    const u8* e = ptr<u8>(u32(g_00577518) + (h & 0x1ff) * 12 + 8);
    return word(e, 0) == h;
}
}

// @gow2 00148a14
void trophy_30_unlock_c7() { platform::trophy_unlock(0x1e); }

// @gow2 0010a59c
void instance_slot_drop_c7(u8* slot) {
    if (!word(slot, 0)) return;
    engine::instance_def_release2(ptr<engine::Instance>(word(slot, 0)));
    set_word(slot, 0, 0);
}

// @gow2 00142aa8
bool word20_set_c7(const u8* o) { return word(o, 0x20) != 0; }
// @gow2 00142b1c
bool word0_set_c7(const u8* o) { return word(o, 0) != 0; }

// @gow2 00142c20
void instance_slot_free_c7(u8* slot) {
    if (!word0_set_c7(slot)) return;
    engine::instance_def_release2(ptr<engine::Instance>(word(slot, 0)));
    set_word(slot, 0, 0);
}

// @gow2 00106fc4 @gow2 00107018
void effect_end_c7(u8* s) {
    if (u8* obj = handle_obj_c7(word(s, 0x14))) set_word(obj, 4, word(obj, 4) | 2);
}

// @gow2 001185fc @gow2 00118ee0
void beam_stop_c7(u8* ea) {
    u8* beam = handle_obj_c7(word(ea, 4));
    if (!beam) return;
    auto* lvl = reinterpret_cast<u8*>(engine::c4_obj_parent_level(ptr<engine::ObjHdr>(u32(g_007eec6c))));
    if (u16(*reinterpret_cast<be<u16>*>(lvl + 8)) & 2) return;
    set_word(beam, 4, word(beam, 4) | 2);
}

// @gow2 001107d8
void hammer_clear_c7(engine::C4Obj*) {
    for (u32 off = 0x24; off != 0x264; off += 0x48) {
        if (const u32 in = word(g_0058d7f4, off)) engine::instance_def_release2(ptr<engine::Instance>(in));
        set_word(g_0058d7f4, off, 0);
    }
    set_word(g_0058d7f4, 0x244, 0);
}

void sub_track_frame_c10(u8* s, u8* c);   // 0x107754

// @gow2 00108074
void sub_track_run_c7(u8* o) {
    const u32 h = word(o, 0x64);
    u8* c = nullptr;
    if (!(h & 0xe0000000u)) c = handle_obj_c7(h);
    if (const u32 st = word(o, 0x50)) sub_track_frame_c10(ptr<u8>(st), c);
}

}
