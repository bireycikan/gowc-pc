#include "gowc/types.h"
#include "gow1/engine/anim_swap.h"
#include "gow1/engine/model.h"
#include "gow1/engine/object.h"
#include "gow1/engine/view_packet.h"
#include "gow1/engine/world_level.h"
#include "gow1/render/shader.h"
#include "gow1/render/view.h"

namespace gowc::game {
struct GameView;
void game_view_frame2(GameView* g);                                         // 0x237284
u32 cone_test2(f32 cos, f32 len, engine::Vec4 origin, engine::Vec4 dir, engine::Vec4 p);   // 0x118310
s32 model_find_joint2(engine::Model* m, u32 hash);                          // 0x256c6c
void script_event_post2(u32 event, u32 arg, u32 a, u32 b, u32 instance);    // 0x1fc8c

void game_view_frame(GameView* g) { game_view_frame2(g); }
void script_event_post(u32 event, u32 arg, u32 a, u32 b, engine::Instance* in) {
    script_event_post2(event, arg, a, b, addr_of(in));
}
}

namespace gowc::magic {
u32 cone_test(f32 cos, f32 len, engine::Vec4 p, engine::Vec4 origin, engine::Vec4 dir) {
    return game::cone_test2(cos, len, origin, dir, p);
}
}

namespace gowc::engine {
struct HfsmDef;
void game_frame2();                                                         // 0x2b29e4
void hfsm_def_init2(HfsmDef* d, const char* name, const void* data, u16 flags);   // 0x22db80
u32 view_packet_new2(render::View* v);                                      // 0x29c5f4
void anim_player_seek2(Obj* anim, f32 t);                                   // 0x20f1d0
f32 anim_player_length2(void* anim);                                        // 0x20ea10
s32 anim_player_clip_evals2(Obj* anim, u32 idx, u32 layer, bep<u8>* out, s32 max);   // 0x20f01c
void class3_late_update2(ObjClass* c);                                      // 0x227d60
void instance_def_release2(Instance* in);                                   // 0x24ea98
s32 anim_record_find_anim2(u8* record, u32 hash, s32 any_kind);             // 0x224c10
u8* anim_record_find_group2(u8* record, u32 hash);                          // 0x224bb0
bool node_level_construct_obj2(ObjClass* c, ObjHdr* o, const ObjDef* def);  // 0x41c45c
void class3_late_update(ObjClass* c);

void game_frame() { game_frame2(); }
void hfsm_def_init(HfsmDef* d, const char* name, const void* data, u16 flags) { hfsm_def_init2(d, name, data, flags); }
u32 view_packet_new(render::View* v) { return view_packet_new2(v); }
void anim_player_seek(Obj* anim, f32 time) { anim_player_seek2(anim, time); }
f32 anim_player_length(Obj* anim) { return anim_player_length2(anim); }
s32 anim_player_clip_evals(Obj* anim, u32 idx, u32 layer, bep<u8>* out, s32 max) {
    return anim_player_clip_evals2(anim, idx, layer, out, max);
}
void class3_late_update(ObjClass* c) { class3_late_update2(c); }
void instance_def_release(void* def) { instance_def_release2(static_cast<Instance*>(def)); }
s32 anim_record_find_anim(u8* record, u32 hash, s32 any_kind) { return anim_record_find_anim2(record, hash, any_kind); }
u8* anim_record_find_group(u8* record, u32 hash) { return anim_record_find_group2(record, hash); }
bool node_level_construct_obj(ObjClass* c, ObjHdr* o, const ObjDef* def) { return node_level_construct_obj2(c, o, def); }
s32 model_find_joint(Model* m, u32 id) { return game::model_find_joint2(m, id); }
}

namespace gowc::render {
engine::Vec4* view_world_to_screen2(engine::Vec4* out, View* v, engine::Vec4 p);    // 0x29b328
void gow_shader_begin_pass2(Shader* self, s32, const DrawEntry* items);     // 0x180458

engine::Vec4* view_world_to_screen(engine::Vec4* out, View* v, engine::Vec4 p) { return view_world_to_screen2(out, v, p); }
void gow_shader_begin_pass(Shader* self, s32 pass, const DrawEntry* items) { gow_shader_begin_pass2(self, pass, items); }
}
