#include "gowc/game.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/engine/c13_part.h"
#include "gow1/engine/flash_player.h"
#include "gow1/engine/sound_voice.h"
#include "gow1/engine/stencil_volume.h"

#include <bit>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/heap_array.h"
#include "gow1/engine/record_types.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/world_level.h"
#include "sdk/libc.h"
#include "gow1/render/material.h"
#include "gow1/render/gfx.h"
#include "gow1/assets/embedded_asset.h"
#include "gow1/game/std_string.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/camera.h"
#include "gow1/engine/light.h"
#include "gow1/engine/model.h"
#include "gow1/engine/model_obj.h"
#include "gow1/engine/material_pages.h"
#include "gow1/render/view.h"
#include "gow1/render/draw_context.h"
#include "gow1/render/draw_list.h"
#include "gow1/render/mesh.h"
#include "gow1/render/video.h"
#include "gow1/render/vu_batch.h"
#include "gow1/engine/view_camera.h"
#include "gow1/mem/heap.h"
#include "gow1/mem/frame_arena.h"
#include "gow1/core/trig.h"
#include "gow1/scream/plugin.h"

extern "C" {
extern gowc::u8 g_006cfe0c[0x194];
extern char g_006a20b0[];
extern gowc::be<gowc::u32> g_006d084c;
extern gowc::bep<gowc::render::View> g_006a0fe0;
extern gowc::be<gowc::u32> g_006a0ff4;
extern gowc::be<gowc::u32> g_006a0fd8;
extern gowc::be<gowc::u32> g_006a0fdc;
extern gowc::bep<gowc::engine::ObjClass> g_006a0fc8;
extern gowc::u8 g_0052bbc0[0x2c];   // +0x28
extern gowc::be<gowc::u32> g_0052b4d8;
}
namespace gowc::engine { u32 model_desc_make_empty(ObjClass*); }   // 0x38cd20
namespace {
gowc::u32 obj_class_slot_none(gowc::engine::ObjClass*) { return 0; }
}

namespace gowc::render {
void material_nop_1e272c();
struct GsDrawPacket;
extern u8 g_renderer_state[0x134980];   // 0x563a78
extern DrawList& g_gs_draw_list;         // 0x6583c0
void gs_shader_fill_kind0(GsDrawPacket* p, const engine::Mat4* proj, const engine::Mat4* extra, u32 extra_ptr,
                          u64 flags, u32 pass_kind, u32 pass, u32 slot, const be<f32>* colour);   // 0x200790
u64 gs_packet_begin_strip(GsDrawPacket* p, u32 count);                                            // 0x2008fc
void gs_strip_emit_positions(GsDrawPacket* p, s32 count, const be<f32>* in);                      // 0x200260
void gs_packet_bind_positions(GsDrawPacket* p);                                                   // 0x201208
u32 gs_packet_set_vertices(GsDrawPacket* p, s32 count, u32 primitive, u32 extra);                  // 0x2009e8
void gs_strip_emit_vertices(GsDrawPacket* p, s32 count, const be<s32>* pos, const be<s32>* a, const be<s32>* b,
                            const be<s32>* c);                                                    // 0x200378
void gs_packet_bind_streams(GsDrawPacket* p);                                                     // 0x200bac
}

namespace gowc::engine {

struct RecordHeader;
ObjHdr* model_record_load(ObjClass*, RecordHeader* rec, u8* data);   // 0x191ce8
void model_level_end(ObjClass*, void* rec, ObjHdr* o);                // 0x38ca54
ObjHdr* model_obj_alloc(ObjClass*, const ObjDef* def);                // 0x38c9b4
void model_obj_free(ObjClass*, ObjHdr* o);                            // 0x38c96c
ObjHdr* flp_record_load(ObjClass*, RecordHeader* rec, u8* data);      // 0x182530

namespace {
PooledServer* ps(ObjClass* c) { return static_cast<PooledServer*>(c); }
}

void* sound_server_load(ObjClass* c, ObjHdr* record, const void* data);

struct SoundServer : PooledServer {
    ObjLink rings[3];   // 0x4c
};
GOWC_SIZE(SoundServer, 0x64);

// @gow1 001b2734
const ObjDef* sound_bank_entry(const ObjDef* bank, u32 i) {
    return ptr<const ObjDef>(u32(*reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(bank) + 0x2c)) + i * 8);
}

// @gow1 001b30b0 @gow1 001b3218
void sound_voice_construct(SoundVoice* v, const ObjDef* def) {
    v->id = (u32(def->id) & 0x0fffffff) | 0x40000000;
    v->state = 0x20;
    v->next = nullptr;
    v->prev = nullptr;
    v->link.next = nullptr;
    v->link.prev = nullptr;
    v->play_state = 0;
    v->busy = 0;
    v->vflags = 0;
    v->handle = u32(def->_04);
    std::memset(&v->voice, 0, 0x18);   // 0x20
}

// @gow1 001b3124
ObjHdr* sound_voice_alloc(ObjClass* c, const ObjDef* def) {
    const u32 type = obj_type(u32(def->id));
    if (type == 0) def = sound_bank_entry(def, 0);
    else if (type > 2) return nullptr;
    auto* s = reinterpret_cast<SoundServer*>(c);
    auto* v = static_cast<SoundVoice*>(mem::pool_alloc(s->pool.get()));
    if (!v) return nullptr;
    sound_voice_construct(v, def);
    auto* n = static_cast<LevelLinkRing*>(mem::pool_alloc(mem::g_heaps.pool_12.get()));
    ObjLink* head = &s->rings[2];   // +0x5c
    n->prev = nullptr;
    n->object = reinterpret_cast<ObjClass*>(v);
    n->next = reinterpret_cast<LevelLinkRing*>(head);
    auto* tail = reinterpret_cast<LevelLinkRing*>(head->prev.get());
    head->prev = reinterpret_cast<ObjLink*>(n);
    n->prev = tail;
    tail->next = n;
    return reinterpret_cast<ObjHdr*>(v);
}

// @gow1 001b3b1c
void sound_voice_free(ObjClass* c, ObjHdr* o) {
    auto* s = reinterpret_cast<SoundServer*>(c);
    auto* head = reinterpret_cast<LevelLinkRing*>(&s->rings[2]);
    LevelLinkRing* n = head->next.get();
    while (n != head && addr_of(n->object.get()) != addr_of(o)) n = n->next.get();
    if (n == head) n = nullptr;
    LevelLinkRing* prev = n->prev.get();
    prev->next = n->next.get();
    LevelLinkRing* next = n->next.get();
    n->next = nullptr;
    next->prev = prev;
    n->prev = nullptr;
    mem::pool_free(mem::g_heaps.pool_12.get(), n);
    mem::pool_free(s->pool.get(), o);
}

// @gow1 001b2828
void sound_voice_take_handle(SoundVoice* v) {
    if (!sound_handle_alive(&v->handle)) {
        v->handle = 0xffffffffu;
        return;
    }
    v->play_state = 1;
    if (u32(v->handle) & 0x10) v->vflags = u16(u32(v->vflags) | 0x2000);
}

// @gow1 001b28b4
void sound_voice_set_handle(SoundVoice* v, u32 handle) {
    v->handle = handle;
    sound_voice_take_handle(v);
}

// @gow1 001b3980
bool sound_voice_can_activate(ObjClass*, ObjHdr* h) {
    auto* v = reinterpret_cast<SoundVoice*>(h);
    if (u32(v->handle) & 0x10) {
        const be<u32> copy = v->handle;
        if (sound_handle_alive(&copy)) sound_voice_set_handle(v, u32(v->handle));
    }
    return true;
}

// @gow1 001b42b8
bool sound_voice_can_deactivate(ObjClass*, ObjHdr* h) {
    auto* v = reinterpret_cast<SoundVoice*>(h);
    const u32 voice = v->voice;
    if (voice == 0) return true;
    if (v->busy) {
        const volatile u32* st = reinterpret_cast<const volatile u32*>(g_006cfe0c);
        while (st[0x188 / 4] != st[0xc / 4]) {
        }
    }
    if ((u32(v->handle) & 0x10) || v->play_state == 3 || (u32(v->vflags) & 0x800))
        snd::plugin_call5(0x534d5044, 0xc, u32(s32(voice)), 0, 0, 0, 0);
    v->play_state = 0;
    v->voice = 0;
    return true;
}

// @gow1 001b28c0
void sound_voice_set_voice(u32 voice, SoundVoice* v) {
    v->voice = voice;
    v->busy = 0;
}

// @gow1 001b4d3c
void sound_server_update_all(ObjClass* c) {
    u8* settings = g_006cfe0c;
    auto& waiting = *reinterpret_cast<be<u32>*>(settings + 0x18c);
    const auto& tick = *reinterpret_cast<const be<u32>*>(settings + 0x190);
    for (ObjLink* link = c->active.get(); link;) {
        auto* v = reinterpret_cast<SoundVoice*>(reinterpret_cast<u8*>(link) - 8);
        link = link->next.get();
        const u16 state = v->state;
        if (state & kObjStatePaused) continue;
        if (state & (kObjStateKill | kObjStateDestroy)) {
            c->vt->deactivate(c, reinterpret_cast<ObjHdr*>(v));
            continue;
        }
        if (!sound_handle_alive(&v->handle)) {
            v->handle = 0xffffffffu;
            continue;
        }
        s32 vol = s16(v->vol_l) < 0 ? 0 : s32(s16(v->vol_l));
        if (!(vol > s32(s16(v->vol_r)))) vol = s16(v->vol_r);
        bool audible = true;
        if (vol <= 0) audible = (u32(v->vflags) >> 14) & 1;
        if (v->busy) {
            waiting = u32(waiting) + 1;
            continue;
        }
        enum { kStart, kStop, kState, kUpdate } step;
        if (u32(v->voice) == 0) {
            if (!(u32(v->vflags) & 0x2000) || !audible) {
                step = kState;
            } else {
                v->play_state = 1;
                step = kStart;
            }
        } else {
            const s8 ps = s8(v->play_state);
            if (!audible && ps == 2) {
                v->play_state = 3;
                step = kStop;
            } else if (ps == 0) {
                continue;
            } else if (ps == 1 || ps == 3) {
                step = kStop;
            } else if (audible) {
                step = kState;
            } else if (ps == 4) {
                step = kUpdate;
            } else {
                step = kStop;
            }
        }
        if (step == kStop) {
            snd::plugin_call5(0x534d5044, 0xc, u32(s32(v->voice)), 0, 0, 0, 0);
            v->voice = 0;
            step = kState;
        }
        if (step == kState) {
            const s8 ps = s8(v->play_state);
            if (ps == 2 || ps == 4) {
                step = kUpdate;
            } else if (ps == 3) {
                v->play_state = 4;
                step = kUpdate;
            } else if (ps != 1) {
                continue;
            } else if (audible) {
                step = kStart;
            } else {
                if (!(u32(v->vflags) & 0x2000)) v->play_state = 0;
                continue;
            }
        }
        if (step == kStart) {
            if (!sound_handle_alive(&v->handle)) {
                if (!(u32(v->vflags) & 0x2000)) v->play_state = 0;
                continue;
            }
            const u32 f = v->vflags;
            u32 mode = ((f >> 12) & 1) << 1;
            if (f & 0x800) mode |= 1;
            v->busy = u8(u32(tick));
            v->voice = 0xffffffffu;
            const u8* w = reinterpret_cast<const u8*>(v);
            be<u32> args[8];
            args[0] = 0xffffffffu;
            for (u32 i = 1; i < 6; ++i) args[i] = u32(*reinterpret_cast<const be<u32>*>(w + 0x20 + i * 4));
            args[6] = u32(v->handle);
            args[7] = mode;
            sound_voice_set_voice(u32(snd::plugin_call(0x534d5044, 10, 0x20, addr_of(args))), v);
            v->play_state = 2;
            if (!((u32(v->handle) >> 4) & 1)) v->vflags = u16(u32(v->vflags) & ~0x2000u);
            continue;
        }
        if (u32(v->voice) == 0) {
            v->play_state = 0;
            continue;
        }
        v->busy = u8(u32(tick));
        sound_voice_set_voice(u32(snd::plugin_call(0x534d5044, 0xb, 0x18, addr_of(&v->voice))), v);
        v->dirty = 0;
    }
}

// @gow1 001b2bb8 @gow1 001b4218
void sound_item_release_e(u8* item) {
    const s32 id = *reinterpret_cast<const be<s32>*>(item + 0x24);
    if (id != 0) snd::plugin_call5(0x534d5044, 0xe, u32(id), 0, 0, 0, 0);
}
// @gow1 001b4268 @gow1 001b2c70
void sound_item_release_4(u8* item) {
    const s32 id = *reinterpret_cast<const be<s32>*>(item + 0x24);
    if (id >= 0) snd::plugin_call5(0x534d5044, 4, u32(id), 0, 0, 0, 0);
}
namespace {
void sound_ring_free(ObjLink* head, void (*release)(u8*)) {
    ObjLink* l = head->next.get();
    u8* item = l ? reinterpret_cast<u8*>(l) - 4 : nullptr;
    while ((item ? reinterpret_cast<ObjLink*>(item + 4) : nullptr) != head) {
        ObjLink* nl = reinterpret_cast<ObjLink*>(item + 4)->next.get();
        u8* next = nl ? reinterpret_cast<u8*>(nl) - 4 : nullptr;
        release(item);
        mem::free_checked(item);
        item = next;
    }
    head->next = head;
    head->prev = head;
}
}

// @gow1 001b5a10 @gow1 001b5c0c
void sound_server_dtor(ObjClass* c) {
    auto* s = static_cast<SoundServer*>(static_cast<PooledServer*>(c));
    ObjLink* voices = &s->rings[2];
    while (voices->next.get() != voices) {
        auto* n = reinterpret_cast<LevelLinkRing*>(voices->next.get());
        sound_voice_free(c, reinterpret_cast<ObjHdr*>(n->object.get()));
    }
    sound_ring_free(&s->rings[0], sound_item_release_e);
    sound_ring_free(&s->rings[1], sound_item_release_4);
    for (ObjLink* n = voices->next.get(); n != voices;) {
        ObjLink* next = n->next.get();
        mem::pool_free(mem::g_heaps.pool_12.get(), n);
        n = next;
    }
    voices->next = voices;
    voices->prev = voices;
    pooled_server_release_nodes(s);
}
// @gow1 001b6144
void sound_server_destroy_self(ObjClass* c) {
    sound_server_dtor(c);
    mem::free_checked(c);
}

const ObjClassVt g_sound_server_vt = {   // @gow1 004d62e8
    sound_server_dtor, sound_server_destroy_self, pooled_register, sound_server_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(sound_server_load),
    obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, obj_class_slot_38, obj_class_slot_3c,
    obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, sound_voice_alloc, obj_class_slot_50, sound_voice_free,
    pooled_construct, obj_class_can_free, sound_voice_can_deactivate, sound_voice_can_activate, obj_class_find_existing,
};

// @gow1 001b44ec @gow1 001b4370 @gow1 001b3bec
ObjHdr* sound_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<SoundServer*>(mem::alloc(sizeof(SoundServer)));
    pooled_server_init(s, def, &g_sound_server_vt, 0x38, 8, 0x10);
    for (ObjLink& r : s->rings) {
        r.next = &r;
        r.prev = &r;
    }
    s->hdr.state = u16(s->hdr.state) & ~kObjStateNew;
    return &s->hdr;
}

bool lights_can_deactivate(ObjClass*, ObjHdr*);
bool lights_can_activate(ObjClass*, ObjHdr*);

// @gow1 00187d1c
void light_target_forget(ObjHdr* o) { reinterpret_cast<Light*>(o)->_e8 = 0u; }

// @gow1 00187d98 @gow1 00187fbc
void light_bind_target(ObjHdr* o) {
    auto* l = reinterpret_cast<Light*>(o);
    if (!l->target || u32(l->_e8)) return;
    ObjHdr* def = l->target.get();
    ObjClass* c = obj_class_of(def);
    ObjHdr* inst = c->vt->create(c, reinterpret_cast<const ObjDef*>(def));
    l->_e8 = addr_of(inst);
    ObjClass* ic = obj_class_of(inst);
    ic->vt->activate(ic, inst);
    const u32 head = u32(l->_e8) + 0x20;
    for (u32 link = *ptr<be<u32>>(head); link != head; link = *ptr<be<u32>>(link)) {
        u8* ch = link ? ptr<u8>(link - 4) : nullptr;
        **reinterpret_cast<bep<be<u32>>*>(ch + 0x60) = addr_of(l->pos);
        **reinterpret_cast<bep<be<u32>>*>(ch + 0x64) = 0xc;
        u8* data = anim_first_frame(*reinterpret_cast<bep<u8>*>(ch + 0xc));
        void* track = class3_channel_open_track(ch, data, 2);
        vcall<void>(track, 3);
    }
}

namespace {
}
void lights_server_dtor(ObjClass* c);
namespace {
}
void lights_server_destroy(ObjClass* c);
namespace {
}
ObjHdr* lights_server_alloc(ObjClass* c, const ObjDef* def);
namespace {
// @gow1 00188e04
void* lights_server_load(ObjClass*, ObjHdr* rec, const void* data) {
    const u32 size = *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(rec) + 4);
    g_types.material_loaded = 1;
    std::memcpy(g_types.material, data, size);
    auto* words = reinterpret_cast<u32*>(g_types.material);
    for (int i = 2; i <= 0x15; ++i) words[i] = bswap(words[i]);
    return g_types.material;
}
// @gow1 00188bc0
void lights_server_made(ObjClass* c, ObjHdr* rec, const ObjDef* data) {
    ObjHdr* o = c->vt->alloc(c, data);
    c->vt->construct(c, o, nullptr);
    c->vt->activate(c, o);
    frame_set(current_frame(), reinterpret_cast<const char*>(rec) + 8, addr_of(o));
    g_types.material_loaded = 0;
}
// @gow1 0038a5b0 @gow2-twin 00422b70
void lights_server_free(ObjClass* c, ObjHdr* o) { mem::pool_free(ps(c)->pool.get(), o); }
}

const ObjClassVt g_lights_server_vt = {   // @gow1 004d57b8 @gow2-twin 00516530
    lights_server_dtor, lights_server_destroy, pooled_register, obj_class_update_all, obj_class_shutdown,
    obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
    reinterpret_cast<decltype(ObjClassVt::slot_28)>(lights_server_load),
    reinterpret_cast<decltype(ObjClassVt::slot_2c)>(lights_server_made), obj_class_pause_all, obj_class_resume_all, obj_class_slot_38, obj_class_slot_3c,
    obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, lights_server_alloc, obj_class_slot_50,
    lights_server_free, pooled_construct, obj_class_can_free, lights_can_deactivate, lights_can_activate, obj_class_find_existing,
};

// @gow1 0038a704
ObjHdr* lights_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<PooledServer*>(mem::alloc(sizeof(PooledServer)));
    pooled_server_init(s, def, &g_lights_server_vt, 0xf0, 0x10);
    return &s->hdr;
}

struct C21Server : PooledServer {
    be<u32> _4c;   // 0x4c
};
GOWC_SIZE(C21Server, 0x50);

namespace {
// @gow1 00389814 @gow2-twin 00421e70
void c21_server_dtor(ObjClass* c) { pooled_server_release_nodes(ps(c)); }
// @gow1 003896d0 @gow2-twin 00421fa0
void c21_server_destroy(ObjClass* c) {
    pooled_server_release_nodes(ps(c));
    mem::free_checked(c);
}
}

// @gow1 001876fc
void c21_server_update_all(ObjClass* c) {
    const u32 bits = g_006a0fe0->_3b0;
    if (!(bits & u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(c) + 0x48)))) return;
    for (ObjLink* l = c->active.get(); l;) {
        ObjHdr* h = obj_from_active_link(l);
        l = l->next.get();
        const u16 st = h->state;
        if (st & kObjStatePaused) continue;
        if (st & 3) {
            c->vt->deactivate(c, h);
            continue;
        }
        if (bits & u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(h) + 0xd8))) c->vt->update(c, h);
    }
}
// @gow1 003894dc @gow2-twin 00421c7c
u32 pooled_class_def(ObjClass* c) {
    const u32 type = obj_type(c->hdr.id);
    const u32 w1c = c->_1c, max_active = c->max_active;
    auto* d = static_cast<be<u32>*>(mem::alloc(0x14));
    d[1] = 0;
    d[0] = (type << 16) | type;
    d[4] = 0;
    d[2] = w1c;
    d[3] = max_active;
    return addr_of(d);
}

// @gow1 00389464 @gow2-twin 00421c04
void c21_server_frame_begin(ObjClass*) {}
// @gow1 00389468 @gow2-twin 00421c08
void c21_server_frame_end(ObjClass*) {}

const RenderServerVt g_c21_server_vt = {{   // @gow1 004d5400
    c21_server_dtor, c21_server_destroy, pooled_register, c21_server_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, flash_inst_update, obj_class_deactivate, obj_class_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(flp_record_load), obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, pooled_class_def, obj_class_slot_3c, obj_class_slot_40,
    obj_class_slot_44, obj_class_slot_48, flash_inst_make, obj_class_slot_50, flash_inst_free, pooled_construct,
    obj_class_can_free, obj_class_can_deactivate, obj_class_can_activate, obj_class_find_existing,},
    c21_server_frame_begin, c21_server_frame_end,
};

// @gow1 001875e8 @gow1 0018798c @gow1 0018109c @gow2-open 00080b34 @gow2-open 00080b6c @gow1 00181134
void c21_server_init(C21Server* s, const ObjDef* def, const ObjClassVt* vt) {
    pooled_server_init(s, def, vt, 0);
    s->pool = ptr<mem::Pool>(u32(g_0052b4d8));
    s->_4c = 2;
}

// @gow1 001810d4
ObjHdr* c21_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C21Server*>(mem::alloc(sizeof(C21Server)));
    c21_server_init(s, def, &g_c21_server_vt);
    return &s->hdr;
}

bool c0f_model_can_deactivate(ObjClass* c, ObjHdr* o);
bool c0f_model_can_activate(ObjClass* c, ObjHdr* o);
void c0f_server_frame_begin(ObjClass* c);
void c0f_server_update_all(ObjClass* c);
void c0f_server_dtor(ObjClass* c);
void c0f_server_destroy_self(ObjClass* c);

const RenderServerVt g_c0f_server_vt = {{   // @gow1 004d5b90 @gow2-twin 005168d0
    c0f_server_dtor, c0f_server_destroy_self, pooled_register, c0f_server_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(model_record_load),
    reinterpret_cast<void (*)(ObjClass*)>(model_level_end),
    obj_class_pause_all, obj_class_resume_all, gowc::engine::model_desc_make_empty, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, model_obj_alloc, obj_class_slot_50, model_obj_free, pooled_construct, obj_class_can_free,
    c0f_model_can_deactivate, c0f_model_can_activate, obj_class_find_existing,},
    c0f_server_frame_begin, c21_server_frame_end,
};

void c1c_server_dtor(ObjClass* c);
void c1c_server_destroy_self(ObjClass* c);
void c1c_server_update_all(ObjClass* cl);
const RenderServerVt g_c1c_server_vt = {{   // @gow1 004d7940 @gow2-twin 00518040
    c1c_server_dtor, c1c_server_destroy_self, pooled_register, c1c_server_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy, obj_class_slot_28, obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, pooled_class_def, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, c1c_alloc, obj_class_slot_50, c1c_free, pooled_construct, obj_class_can_free,
    obj_class_can_deactivate, obj_class_can_activate, obj_class_find_existing,},
    obj_class_deactivate_pending, c21_server_frame_end,
};

// @gow1 001deba8
void c1c_server_update_all(ObjClass* cl) {
    render::View* view = g_006a0fe0.get();
    Camera* cam = view_camera(view);
    if (!cam) return;
    const u32 view_bits = view->_3b0;
    if (!(view_bits & u32(*reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(cl) + 0x48)))) return;
    for (ObjLink* l = cl->active.get(); l; l = l->next.get()) {
        auto* b = reinterpret_cast<render::VuBatch*>(obj_from_active_link(l));
        auto* part = reinterpret_cast<C13Part*>(b);
        const s32 slot = s8(b->slot);
        b->single = u8(slot);
        render::VuChain* chain = b->chain[slot].get();
        if (!chain) continue;
        if (!(u32(part->mask) & view_bits)) continue;
        const Mat4 cview = *camera_view(cam);
        const Mat4* world = &part->local;
        if (s16(part->joint) != kJointNone) {
            if (u64(part->stamp) != u64(g_xform_stamp)) node_update_world(part, g_xform_stamp);
            world = &part->world;
        }
        Mat4 mv;
        render::mat4_mul(&mv, world, &cview);
        if (u32(b->info->flags) & 0x10) {
            const f32 sx = b->_dc[0], sy = b->_dc[1], sz = b->_dc[2];
            const be<f32>* m = mv.m;
            const f32 x = std::fmaf(sz, m[8], std::fmaf(sx, m[0], sy * f32(m[4]))) + f32(m[12]);
            const f32 y = std::fmaf(sz, m[9], std::fmaf(sx, m[1], sy * f32(m[5]))) + f32(m[13]);
            const f32 z = std::fmaf(sz, m[10], std::fmaf(sx, m[2], sy * f32(m[6]))) + f32(m[14]);
            if (sphere_in_view(x, y, z, b->_dc[3], view) == 0x80000000u) return;
        }

        const u32 used = g_006a0fdc;
        g_006a0fdc = used + sizeof(ModelDrawRec);
        auto* rec = ptr<ModelDrawRec>(used + u32(g_006a0fd8));
        rec->packet = &g_006a0ff4;
        rec->obj = reinterpret_cast<ModelObj*>(b);
        mem::Arena* arena = render::g_video.arena.get();
        auto* mats = reinterpret_cast<Mat4*>(arena->hi.get()) - 2;
        arena->hi = reinterpret_cast<u8*>(mats);
        rec->joints = mats;
        mats[1] = mv;
        mats[0] = mats[1];
        u32 lights = 0;
        const u64 bits = part->bits_c0;
        if (bits & 0x800) {
            Vec4 s;
            s.x = world->m[12];
            s.y = world->m[13];
            s.z = world->m[14];
            s.w = 1.0f;
            lights = addr_of(lights_on_sphere(static_cast<LightsLevel*>(g_006a0fc8.get()), nullptr, s,
                                                u32(bits) & 8));
        }
        rec->lights = lights;

        auto* list = static_cast<HeapArray*>(part->class8.get());
        auto* mat = ptr<render::Material>(
            u32(reinterpret_cast<be<u32>*>(list->data.get())[u32(chain->_08)]));
        if (Obj* anim = reinterpret_cast<Obj*>(mat->linked.get()); anim && (u16(anim->state) & 4))
            class3_late_push(anim);
        u32 mflags = mat->flags;
        if (f32(part->color[3]) != 1.0f || (u64(part->bits_c0) & 0x80000)) mflags |= 0x8000;
        const u32 records = b->built;
        const u32 per_record = b->info->block_qwords;
        auto* node = reinterpret_cast<render::GsDrawPacket*>(
            render::draw_context_node(render::g_draw_context.get(), b->handle));
        if (!node) continue;
        Mat4 proj;
        render::gs_draw_projection(ptr<u8>(u32(g_006a0ff4)), 0, &proj);
        const u32 slot_id = (mflags & 0x8000) ? u32(mat->_3e) : 0u;
        render::MaterialLayer* layer = mat->layers[0].get();
        auto* p = reinterpret_cast<render::LayerParams*>(arena->hi.get() - 0x40);
        arena->hi = reinterpret_cast<u8*>(p);
        p->flags = 0;
        const f32 tint[4] = {part->color[0], part->color[1], part->color[2], part->color[3]};
        const u64 lflags = layer->flags;
        render::layer_params_make(mat, p, layer, lflags, layer->flags2, tint);
        u32 pass_kind = 0;
        if ((lflags & 0xff000000u) == 0x42000000u) pass_kind = 2;
        else if ((lflags & 0xff000000u) == 0x48000000u) pass_kind = 1;
        be<f32> colour[4];
        colour[0] = p->color[0];
        colour[1] = p->color[1];
        colour[2] = p->color[2];
        colour[3] = f32(p->alpha) * f32(part->color[3]);
        u32 tex_ptr = 0;
        u64 tex_bits = 0;
        if (const u32 tex = layer->texture) {
            tex_bits = u64(*ptr<be<u64>>(tex + 0x20)) & 0x500000u;
            tex_ptr = *ptr<be<u32>>(tex + 0x70);
        }
        const u32 field = u32(lflags >> 32) & 0x1f;
        const s32 lg = 31 - s32(std::countl_zero(field));
        render::gs_shader_fill_kind0(node, &proj, &mv, tex_ptr, tex_bits, pass_kind, u32(lg < 0 ? 0 : lg), slot_id,
                                     colour);

        const u32 kinds = u32(b->info->flags);
        auto count_of = [&](u32 r) {
            render::VuRecord& rr = b->record.get()[r];
            return s32(u32(rr.start[slot].get()[s32(rr.head_words)]) & ~0x8000u);
        };
        render::DrawList* out;
        if (u32(b->_148)) {
            render::gs_packet_begin_strip(node, records * per_record);
            for (u32 r = 0; r < records; ++r) {
                const s32 n = count_of(r);
                render::gs_strip_emit_positions(
                    node, n, reinterpret_cast<const be<f32>*>(render::vu_batch_data(b, 0, 0, s32(r), slot)));
            }
            render::gs_packet_bind_positions(node);
        } else {
            const u32 attrs = (kinds & 0xf) | 0x10;
            render::gs_packet_set_vertices(node, s32(records * per_record), 0, attrs & 0x1f);
            for (u32 r = 0; r < records; ++r) {
                const s32 n = count_of(r);
                auto data = [&](s32 kind) {
                    return reinterpret_cast<const be<s32>*>(render::vu_batch_data(b, kind, 0, s32(r), slot));
                };
                const be<s32>* pos = data(0);
                const be<s32>* a = (attrs & 4) ? data(2) : nullptr;
                const be<s32>* c1 = (attrs & 2) ? data(1) : nullptr;
                const be<s32>* c3 = (attrs & 8) ? data(3) : nullptr;
                render::gs_strip_emit_vertices(node, n, pos, a, c1, c3);
            }
            render::gs_packet_bind_streams(node);
        }
        out = u32(b->_148) ? reinterpret_cast<render::DrawList*>(render::g_renderer_state + 0x748b8)
                           : &render::g_gs_draw_list;
        const u32 i = u32(out->count) + 1;
        out->count = i;
        render::DrawEntry& e = out->entries[i - 1];
        e.key = 0x8020000000000000ull;
        e._08 = 0xdeadbeefu;
        e.node = reinterpret_cast<render::RenderNode*>(node);
    }
}

void c27_server_dtor(ObjClass* c);
void c27_server_destroy(ObjClass* c);

const RenderServerVt g_c27_server_vt = {{   // @gow1 004d5f10 @gow2-twin 00516c18
    c27_server_dtor, c27_server_destroy, pooled_register, c27_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, c27_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(c27_record_load), obj_class_slot_2c,
    obj_class_pause_all, obj_class_resume_all, pooled_class_def, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, c27_alloc, obj_class_slot_50, c27_free, pooled_construct, obj_class_can_free,
    c27_can_deactivate, c27_can_activate, obj_class_find_existing,},
    c27_frame_begin, c21_server_frame_end,
};

struct C0fServer : C21Server {
    be<u32> _50, _54, _58, _5c, _60, _64;   // 0x50
    bep<mem::Pool> items;                   // 0x68
};
GOWC_SIZE(C0fServer, 0x6c);

void c0f_server_dtor(ObjClass* c);
void c0f_server_destroy_self(ObjClass* c);

namespace {
be<u32>& hword(void* p, u32 off) { return *reinterpret_cast<be<u32>*>(static_cast<u8*>(p) + off); }

}

u32 sphere_tree_size(u32 n);
void c0f_model_frame_begin(ObjClass*, ObjHdr* h);
BoundSphere* sphere_merge(BoundSphere* out, const BoundSphere* a, const BoundSphere* b);
BoundSphere* sphere_tree_set(BoundSphere* out, BoundSphere* tree, s32 node, const BoundSphere* s);
void sphere_swap(BoundSphere* e, s32 i, s32 j);
BoundSphere* sphere_tree_build(BoundSphere* out, BoundSphere* e, BoundSphere* tree, s32 node, s32 lo, s32 hi, s32 cap);

namespace {

Model* c0f_model_of(u8* h) { return ptr<Model>(u32(hword(ptr<u8>(u32(hword(h, 0x18))), 0xfc))); }

// @gow1 001923c0
void c0f_build_sphere_tree(C0fServer* c) {
    if (u32(c->_50)) {
        ObjHdr* list[0x400];
        s32 n = 0;
        for (ObjLink* l = c->active.get(); l; l = l->next.get()) {
            ObjHdr* h = obj_from_active_link(l);
            if (u16(h->state) & 3) continue;
            if (u32(hword(ptr<u8>(u32(hword(h, 0x18))), 0xf0)) & 2) continue;
            if (u64(*reinterpret_cast<be<u64>*>(reinterpret_cast<u8*>(h) + 0xc0)) & 0x4000000000000000ull) continue;
            if (n > 0x3ff) break;
            list[n++] = h;
        }
        c->_58 = u32(n);
        if (n > 0) {
            mem::heap_push(ptr<mem::Heap>(u32(hword(ptr<u8>(u32(hword(c, 0x44))), 0x74))));
            const u32 nodes = sphere_tree_size(u32(n));
            auto* e = static_cast<BoundSphere*>(mem::heap_alloc(mem::heap_current(), u32(n) * 0x14, 0x20));
            mem::heap_pop();
            BoundSphere acc{};
            for (s32 k = 0; k < n; ++k) {
                u8* h = reinterpret_cast<u8*>(list[k]);
                const u32 parts = u32(hword(h, 0xe4));
                for (u32 j = 0; j < parts; ++j) {
                    u8* part = ptr<u8>(u32(ptr<be<u32>>(u32(hword(h, 0xe8)))[j]));
                    Model* model = c0f_model_of(h);
                    const s32 joint = s32(u32(hword(part, 0x34)));
                    Mat4 m;
                    if (u64(model->stamp) == u64(g_xform_stamp)) m = model->world_joints.get()[joint];
                    else model_joint_world(&m, model, joint);
                    const auto* b = reinterpret_cast<const be<f32>*>(part + (u32(hword(part, 8)) + 5) * 4 + 0x3c);
                    const f32 x = b[2], y = b[3], z = b[4];
                    auto M = [&](u32 i) { return f32(m.m[i]); };
                    BoundSphere s{};
                    s.x = std::fmaf(M(8), z, std::fmaf(M(0), x, M(4) * y)) + M(12);
                    s.y = std::fmaf(M(9), z, std::fmaf(M(1), x, M(5) * y)) + M(13);
                    s.z = std::fmaf(M(10), z, std::fmaf(M(2), x, M(6) * y)) + M(14);
                    s.r = std::sqrt(std::fmaf(M(2), M(2), std::fmaf(M(0), M(0), M(1) * M(1)))) * f32(b[1]);
                    if (j == 0) {
                        acc = s;
                    } else {
                        BoundSphere merged;
                        sphere_merge(&merged, &s, &acc);
                        acc = merged;
                    }
                }
                ptr<be<u32>>(u32(c->_50))[k] = addr_of(h);
                *reinterpret_cast<be<s16>*>(h + 0x11a) = s16(k);
                if (Obj* anim = c0f_model_of(h)->anim.get()) hword(anim, 0x34) = u32(hword(anim, 0x34)) | 2;
                e[k] = acc;
                e[k].index = s16(k);
                e[k]._2 = 0;
            }
            auto* tree = ptr<BoundSphere>(u32(c->_5c));
            for (u32 i = 0; i < nodes; ++i) {
                tree[i]._2 = 0;
                tree[i].z = 0.0f;
                tree[i].y = 0.0f;
                tree[i].x = 0.0f;
                tree[i].r = 0.0f;
                tree[i].index = -0x2a;
            }
            BoundSphere root;
            sphere_tree_build(&root, e, tree, 1, 0, n, s32(nodes));
            mem::free(e);
        }
    }
    c->_60 = 1;
    c->_64 = 0;
}
}

namespace {
// @gow1 00194ffc
void c0f_tree_draw(C0fServer* c, BoundSphere* tree, const Mat4* v, u32 node) {
    render::View* view = g_006a0fe0.get();
    auto* table = ptr<be<u32>>(u32(c->_50));
    const u32 bits = view->_3b0;
    auto V = [&](u32 i) { return f32(v->m[i]); };
    u32 stack[32];
    u32 sp = 0;
    for (;;) {
        const BoundSphere& s = tree[node - 1];
        const f32 x = s.x, y = s.y, z = s.z, r = s.r;
        if (s16(s.index) != -1) {
            auto* h = ptr<ObjHdr>(u32(table[s16(s.index)]));
            if (h && (bits & u32(hword(h, 0xd8)))) {
                const f32 cz = std::fmaf(z, V(10), std::fmaf(x, V(2), V(6) * y)) + V(14);
                const f32 nearp = view->near_plane, farp = view->far_plane;
                if (!(cz - r >= nearp) && !(cz + r <= farp)) {
                    u32 in = nearp > cz + r ? 0x20 : 0;
                    if (cz - r > farp) in |= 0x10;
                    const f32 xs = (std::fmaf(z, V(8), std::fmaf(x, V(0), V(4) * y)) + V(12)) * f32(view->planes[0].x);
                    const f32 xd = cz * f32(view->planes[0].z);
                    if (!(std::fabs(xs) - r >= xd)) {
                        if (xs + xd > r) in |= 1;
                        if (xd - xs > r) in |= 2;
                        const f32 ys =
                            (std::fmaf(z, V(9), std::fmaf(x, V(1), V(5) * y)) + V(13)) * f32(view->planes[1].y);
                        const f32 yd = cz * f32(view->planes[1].z);
                        if (!(std::fabs(ys) - r >= yd)) {
                            if (ys + yd > r) in |= 8;
                            if (yd - ys > r) in |= 4;
                            model_obj_draw(c, static_cast<ModelObj*>(static_cast<Obj*>(h)), (in & 0x3f) == 0x3f);
                        }
                    }
                }
            }
        } else {
            const f32 cz = V(14) + std::fmaf(V(10), z, std::fmaf(x, V(2), V(6) * y));
            const f32 xs = (V(12) + std::fmaf(V(8), z, std::fmaf(V(0), x, V(4) * y))) * f32(view->planes[0].x);
            const f32 ys = (V(13) + std::fmaf(V(9), z, std::fmaf(V(1), x, V(5) * y))) * f32(view->planes[1].y);
            if (!(cz - r >= f32(view->near_plane)) && !(cz + r <= f32(view->far_plane)) &&
                !(cz * f32(view->planes[0].z) <= std::fabs(xs) - r) &&
                !(cz * f32(view->planes[1].z) <= std::fabs(ys) - r)) {
                stack[sp++] = node * 2;
                node = node * 2 + 1;
                continue;
            }
        }
        if (sp == 0) return;
        node = stack[--sp];
    }
}
}

// @gow1 00195520
void c0f_server_update_all(ObjClass* cl) {
    auto* c = static_cast<C0fServer*>(cl);
    render::View* view = g_006a0fe0.get();
    const u32 bits = view->_3b0;
    const bool tree = u32(c->_60) && s32(u32(c->_58)) != 0;
    if (!(bits & u32(hword(c, 0x48)))) return;
    for (ObjLink* l = cl->active.get(); l; l = l->next.get()) {
        ObjHdr* h = obj_from_active_link(l);
        if (!(bits & u32(hword(h, 0xd8)))) continue;
        if (tree && *reinterpret_cast<be<s16>*>(reinterpret_cast<u8*>(h) + 0x11a) >= 0) continue;
        model_obj_draw(cl, static_cast<ModelObj*>(static_cast<Obj*>(h)), 0);
    }
    if (!tree) return;
    auto* head = reinterpret_cast<render::ViewLink*>(&view->cameras);
    render::ViewLink* first = view->cameras.next.get();
    Camera* cam = first != head ? first->camera.get() : nullptr;
    const Mat4* world = &cam->local;
    if (s16(cam->joint) != kJointNone) {
        if (u64(cam->stamp) != u64(g_xform_stamp)) node_update_world(cam, g_xform_stamp);
        world = &cam->world;
    }
    if (u64(cam->_f0) < u64(cam->stamp)) {
        cam->_f0 = u64(cam->stamp);
        Mat4 inv;
        render::mat4_inverse_rigid(&inv, world);
        cam->projection = inv;
        cam->dirty = 1;
    }
    Mat4 v = cam->projection;
    c0f_tree_draw(c, ptr<BoundSphere>(u32(c->_5c)), &v, 1);
}

// @gow1 00192940 @gow2-open 00288e5c
void c0f_server_frame_begin(ObjClass* cl) {
    auto* c = static_cast<C0fServer*>(cl);
    for (ObjLink* l = cl->active.get(); l;) {
        ObjHdr* h = obj_from_active_link(l);
        l = l->next.get();
        if (u16(h->state) & kObjStatePaused) continue;
        if (u16(h->state) & 3) cl->vt->deactivate(cl, h);
        else c0f_model_frame_begin(cl, h);
    }
    if (u32(c->_60)) return;
    c->_64 = u32(c->_64) + 1;
    if (u32(c->_64) > 2) c0f_build_sphere_tree(c);
}

bool c0f_model_can_deactivate(ObjClass* c, ObjHdr* o);
bool c0f_model_can_activate(ObjClass* c, ObjHdr* o);

// @gow1 0038cf08 @gow2-open 00425104 @gow1 0019198c @gow2-open 00287c04 @gow1 00191268 @gow2-open 002874e0
ObjHdr* c0f_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C0fServer*>(mem::alloc(sizeof(C0fServer)));
    c21_server_init(s, def, &g_c0f_server_vt);
    s->hdr.state = u16(s->hdr.state) & ~kObjStateNew;
    s->_5c = 0;
    s->_60 = 0;
    s->_64 = 0;
    s->_54 = 0;
    s->_58 = 0;
    s->_50 = 0;
    s->items = mem::pool_create(mem::heap_current(), 0x24, 0, 0x10, 4);
    return &s->hdr;
}

ObjHdr* c13_record_load(ObjClass*, void* rec, void* payload);   // 0x198840
void c13_level_end(ObjClass*, void* rec, ObjHdr* o);            // 0x197744
ObjHdr* c13_obj_alloc(ObjClass* c, const ObjDef* def);          // 0x199200
void c13_obj_free(ObjClass* c, ObjHdr* o);                      // 0x1977cc
void c13_server_frame_begin(ObjClass* mgr);                     // 0x19998c
void c13_server_update_all(ObjClass* mgr);                      // 0x197860

// @gow1 00197dfc
bool c13_obj_can_deactivate(ObjClass*, ObjHdr* o) {
    if (obj_type(u32(o->id)) == 0) {
        const u8* def = reinterpret_cast<const u8*>(static_cast<Obj*>(o)->def.get());
        if (!(u32(*reinterpret_cast<const be<u32>*>(def + 0x54)) & 0x1000)) c13_part_release(o);
    }
    return true;
}

void c13_server_dtor(ObjClass* c);
void c13_server_destroy_self(ObjClass* c);
const RenderServerVt g_c13_server_vt = {{   // @gow1 004d5da8 @gow2-twin 00516ab0
    c13_server_dtor, c13_server_destroy_self, pooled_register, c13_server_update_all, obj_class_shutdown, obj_class_create,
    obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
    reinterpret_cast<void (*)(ObjClass*, ObjHdr*)>(c13_record_load),
    reinterpret_cast<void (*)(ObjClass*)>(c13_level_end),
    obj_class_pause_all, obj_class_resume_all, obj_class_slot_none, obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44,
    obj_class_slot_48, c13_obj_alloc, obj_class_slot_50, c13_obj_free, pooled_construct, obj_class_can_free,
    c13_obj_can_deactivate, obj_class_can_activate, obj_class_find_existing,},
    c13_server_frame_begin, c21_server_frame_end,
};

struct C13Shared {
    be<u32> _00;            // 0x00
    bep<mem::Pool> pool;    // 0x04
};
struct C13PoolSize {
    const char* level;
    u32 count;
    u16 grow;
};
const C13PoolSize g_c13_pool_size = {"wad_r_perm", 0x5a, 0};   // @gow1 00531628

struct C13Server : C21Server {
    bep<C13Shared> shared;  // 0x50
};
GOWC_SIZE(C13Server, 0x54);

// @gow1 00198658 @gow2-open 002766ec @gow1 001984d0 @gow1 001986b8
ObjHdr* c13_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C13Server*>(mem::alloc(sizeof(C13Server)));
    c21_server_init(s, def, &g_c13_server_vt);
    s->hdr.state = u16(s->hdr.state) & ~kObjStateNew;
    auto* w = ptr<WorldLevel>(g_level_stacks.outer);
    if (!w) {
        ObjClass* wc = world_class();
        w = ptr<WorldLevel>(wc->vt->slot_48(wc));
    }
    PoolRing* ring = w->outer ? world_pools(w->outer, 19) : w->pools[19].get();
    if (!ring) {
        auto* sh = static_cast<C13Shared*>(mem::alloc(sizeof(C13Shared)));
        const C13PoolSize& z = g_c13_pool_size;
        const bool named = sdk::stricmp(z.level, w->def->name) == 0;
        sh->pool = world_pool_create(w, 19, 0x800, named ? z.count : 0, named ? z.grow : 4, 0x40);
        sh->_00 = 0;
        w->_44 = addr_of(sh);
    }
    s->shared = ptr<C13Shared>(u32(w->_44));
    return &s->hdr;
}

// @gow1 001de398 @gow2-open 002d739c
ObjHdr* c1c_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C21Server*>(mem::alloc(sizeof(C21Server)));
    c21_server_init(s, def, &g_c1c_server_vt);
    return &s->hdr;
}

// @gow1 0038d5a8 @gow2-open 00426604
ObjHdr* c27_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C21Server*>(mem::alloc(sizeof(C21Server)));
    c21_server_init(s, def, &g_c27_server_vt);
    return &s->hdr;
}

namespace {
// @gow1 003a6c4c
void line_server_dtor(ObjClass* c) { pooled_server_release_nodes(ps(c)); }
// @gow1 003a6b8c
void line_server_destroy(ObjClass* c) {
    pooled_server_release_nodes(ps(c));
    mem::free_checked(c);
}
// @gow1 003a6b84
void line_server_update_all(ObjClass*) {}
}

// @gow1 003a6b80
void line_server_frame_begin(ObjClass*) {}
// @gow1 003a6b88
void line_server_frame_end(ObjClass*) {}

const RenderServerVt g_line_server_vt = {{   // @gow1 004d7a38
    line_server_dtor, line_server_destroy, pooled_register, line_server_update_all, obj_class_shutdown,
    obj_class_create, obj_class_activate, obj_class_update, obj_class_deactivate, obj_class_destroy,
    obj_class_slot_28, obj_class_slot_2c, obj_class_pause_all, obj_class_resume_all, pooled_class_def,
    obj_class_slot_3c, obj_class_slot_40, obj_class_slot_44, obj_class_slot_48, obj_class_alloc,
    obj_class_slot_50, obj_class_free, pooled_construct, obj_class_can_free, obj_class_can_deactivate,
    obj_class_can_activate, obj_class_find_existing,},
    line_server_frame_begin, line_server_frame_end,
};

// @gow1 001e1ff4
ObjHdr* line_server_make(ObjClass*, const ObjDef* def) {
    auto* s = static_cast<C21Server*>(mem::alloc(sizeof(C21Server)));
    pooled_server_init(s, def, &g_line_server_vt, 0);
    s->pool = ptr<mem::Pool>(u32(g_0052b4d8));
    s->_4c = 2;
    s->_1c = 0x2800;
    s->max_active = 0x2800;
    return &s->hdr;
}

}
