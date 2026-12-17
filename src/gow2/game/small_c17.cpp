#include <cstring>

#include "engine/game/obj_handles.h"
#include "gow1/engine/object.h"
#include "gow2/game/follow_cam2.h"
#include "gow2/game/level_system2.h"
#include "gowc/types.h"

extern "C" {
extern gowc::u8 g_00543448[0x58];        // +0x48
extern gowc::be<gowc::u32> g_00577968;
extern gowc::be<gowc::u32> g_00577518;
}

namespace gowc::engine {
void sprite_hidden2(u32 s);   // 0x269388
}

namespace gowc::game {

void* cam_def_find2(const char* name);           // 0x57028
void follow_entry_position2(engine::Vec4* out, u8* e);   // 0x61444
void player_state_snapshot2(u8* dst);             // 0x94f34
engine::Vec4* curve_near_segment_c16(engine::Vec4* out, const u8* seg, f32 t0, f32 total, f32 v, f32 eps,
                                     u32 looped);   // 0x3a0ad8

namespace {
be<u32>& w32(u8* p, u32 off) { return *reinterpret_cast<be<u32>*>(p + off); }
be<f32>& f32_at(u8* p, u32 off) { return *reinterpret_cast<be<f32>*>(p + off); }
CamVol2* vol_at(FollowVols2& g, s32 i) { return reinterpret_cast<CamVol2*>(reinterpret_cast<u8*>(&g) + 8 + i * 0x1c); }
}

// @gow2 000406f8
void hero_swap_keep_c17(s32 n) {
    be<s32>& last = *reinterpret_cast<be<s32>*>(g_00543448 + 0x48);
    if (s32(last) == n) return;
    if (const u32 pl = g_00577968) {
        u8* c = ptr<u8>(u32(*ptr<be<u32>>(pl + 4)));
        auto* in = ptr<engine::WorldNode>(u32(w32(c, 4)));
        const engine::Mat4* m = &in->local;
        if (s16(in->joint) != -1) {
            if (u64(in->stamp) != u64(engine::g_xform_stamp)) engine::node_update_world(in, engine::g_xform_stamp);
            m = &in->world;
        }
        engine::Mat4 copy;
        std::memcpy(&copy, m, sizeof copy);
        std::memcpy(c + 0x10, &copy, sizeof copy);
    }
    player_state_snapshot2(level_system2().hero_saved);
    level_post2(kLvl2UnloadHero, 0, 0, nullptr);
    level_post2(kLvl2LoadHero, 0, n, nullptr);
    level_post2(kLvl2Call, 1, s32(u32(bfn<void(u32)>(hero_level_ready2).addr)), nullptr);
    last = n;
}

// @gow2 00038200
void game_flash_objects_show_c17(u8* game, s32 show) {
    for (u32 i = 0; i < 3; ++i) {
        const u32 x = w32(game, 0x1fcc + 4 * i);
        if (!x) continue;
        auto* o = ptr<engine::ObjHdr>(x);
        const bool active = (u16(o->state) & engine::kObjStateActive) != 0;
        if (show) {
            if (!active) {
                engine::ObjClass* c = engine::obj_class_of(o);
                c->vt->activate(c, o);
            }
        } else if (active) {
            engine::ObjClass* c = engine::obj_class_of(o);
            c->vt->deactivate(c, o);
            const u32 movie = w32(ptr<u8>(u32(w32(game, 0x1fcc + 4 * i))), 0xdc);
            engine::sprite_hidden2(w32(ptr<u8>(movie), 0xc54));
        }
    }
}

// @gow2 000570c4
void follow_volume_kept_weight_c17(const char* name, f32 w) {
    const u32 def = addr_of(cam_def_find2(name));
    FollowVols2& g = g_follow_vols2;
    const s32 n = g.next_count;
    for (s32 i = 0; i < n; ++i) {
        if (u32(vol_at(g, i)->obj) == def) {
            vol_at(g, i)->weight = w;
            return;
        }
    }
}

// @gow2 00057168
void follow_volume_kept_drop_c17(const char* name) {
    const u32 def = addr_of(cam_def_find2(name));
    FollowVols2& g = g_follow_vols2;
    const s32 n = g.next_count;
    for (s32 i = 0; i < n; ++i) {
        if (u32(vol_at(g, i)->obj) != def) continue;
        g.next_count = n - 1;
        const s32 c = s32(g.count) - 1;
        g.count = c;
        for (s32 j = i; j < c; ++j) std::memcpy(vol_at(g, j), vol_at(g, j + 1), sizeof(CamVol2));
        return;
    }
}

// @gow2 00057274
void follow_volume_keep_c17(const char* name) {
    const u32 def = addr_of(cam_def_find2(name));
    FollowVols2& g = g_follow_vols2;
    const s32 n = g.next_count;
    for (s32 i = 0; i < n; ++i)
        if (u32(vol_at(g, i)->obj) == def) return;
    const s32 c = g.count;
    for (s32 j = c; j > n; --j) std::memcpy(vol_at(g, j), vol_at(g, j - 1), sizeof(CamVol2));
    g.next_count = n + 1;
    g.count = c + 1;
    CamVol2* v = vol_at(g, n);
    v->mode = 0u;
    v->obj = def;
    v->weight = 0.0f;
}

// @gow2 00061224
u8* follow_list_find_c17(u8* list, u32 obj, s32 joint) {
    const u32 table = g_00577518;
    for (u32 n = w32(list, 0); n; n = w32(ptr<u8>(n), 0)) {
        u8* e = ptr<u8>(n);
        const u32 st = w32(e, 0x48);
        if (st == 3 || st == 0) continue;
        if (w32(e, 0x44)) continue;
        const u32 h = w32(e, 0x18);
        u8* rec = ptr<u8>(table + 8 + (h & 0x1ff) * 12);
        const u32 o = u32(w32(rec, 0)) == h ? u32(w32(rec, 4)) : 0u;
        if (o != obj) continue;
        if (s32(u32(w32(e, 0x1c))) == joint) return e;
    }
    return nullptr;
}

// @gow2 00061b40
void follow_entry_attach_c17(u8* e, engine::Instance* in, s32 joint, f32 t, engine::Vec4 off) {
    be<u32> h;
    engine::obj_handle_create(&h, ptr<engine::HandleTable>(u32(g_00577518)), in, e, 3);
    w32(e, 0x18) = u32(h);
    f32_at(e, 8) = f32(off.x);
    f32_at(e, 0x14) = f32(off.w);
    f32_at(e, 0xc) = f32(off.y);
    f32_at(e, 0x10) = f32(off.z);
    w32(e, 0x1c) = u32(joint);
    f32_at(e, 0x20) = t;
    w32(e, 0x24) = u32(w32(e, 0x24)) | 0x80000000u;
    engine::Vec4 at;
    follow_entry_position2(&at, e);
    f32_at(e, 0x64) = f32(at.x);
    f32_at(e, 0x6c) = f32(at.z);
    f32_at(e, 0x68) = f32(at.y);
    f32_at(e, 0x70) = f32(at.w);
}

// @gow2 0005e0e8
f32 segment_near_t_c17(u8* , engine::Vec4 a, engine::Vec4 b) {
    u8 seg[0x20];
    std::memcpy(seg, &a, 0x10);
    std::memcpy(seg + 0x10, &b, 0x10);
    engine::Vec4 out;
    curve_near_segment_c16(&out, seg, 0.0f, 1.0f, 0.05f, 0.0015f, 0u);
    return f32(out.w);
}

}
