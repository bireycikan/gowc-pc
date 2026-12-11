#include "gow1/engine/view_packet.h"
#include "gow1/engine/pooled_server.h"
#include "gow1/engine/flash_player.h"
#include "gow1/engine/world_level.h"
#include "gow1/engine/level_set.h"
#include "gow1/engine/object.h"
#include "gow1/game/creature_aura.h"
#include "gow1/game/hfsm.h"
#include "gow1/game/script_entities.h"
#include "gow1/game/listener.h"
#include "gow1/render/mesh.h"
#include "gow1/render/model_file.h"
#include "gow1/vfs/tweak_template.h"

namespace gowc::engine {

// @gow1 001a353c
void view_packet_build_copy(ViewPacket* p, render::View* v) { view_packet_build(p, v); }

// @gow1 001a06d0
void c12_texture_clone_copy(u8* d, u32 source, u8* map) { c12_texture_clone(d, source, map); }

// @gow1 00183100
void flash_inst_construct_copy(FlashInst* f, const ObjDef* def) { flash_inst_construct(f, def); }

// @gow1 00351090 @gow2 0039e3e0 @gow1 003928a4 @gow1 003a0240 @gow2 0042f1c0
void world_register_copy(ObjClass* c) { world_register(c); }

// @gow1 00385c18 @gow2 0041fd08 @gow1 0038b80c @gow2 00423ca4
void obj_class_dtor_copy(ObjClass* c) { obj_class_dtor(c); }

// @gow1 0013ba0c
void hfsm_def_init_copy(HfsmDef* d, const char* name, const void* data, u16 flags) {
    hfsm_def_init(d, name, data, flags);
}

// @gow1 0036984c @gow1 00380be4
void behaviour_destruct_copy(Behaviour* b) { behaviour_destruct(b); }

// @gow1 0010fa08 @gow2 00205e48 @gow2 002a669c
s32 listener_slot_5_copy(void* self) { return listener_slot_5(self); }

}

namespace gowc::game {

// @gow1 000c2784
void effect_destruct_copy(u8* e) { effect_destruct(e); }

// @gow1 00015770
void script_entity_release_copy(ScriptEntity* e) { script_entity_release(e); }

}

namespace gowc::render {

// @gow1 00219d84 @gow2 0016ba84
void mesh_stream_construct_copy(MeshStream* s, const Bounds* bounds, s16 material, u32 primitive, u32 first_vertex,
                                u32 vertex_count, u32 first_index, u32 index_count,
                                const ps3std::vector<be<u32>>* bones) {
    mesh_stream_construct(s, bounds, material, primitive, first_vertex, vertex_count, first_index, index_count, bones);
}

// @gow1 002694b8 @gow2 0018a4d0
void vertex_attributes_free_data_copy(VertexAttributes* l) { vertex_attributes_free_data(l); }

// @gow1 00219ef4 @gow2 0016bbf4
void mesh_stream_read_copy(MeshStream* s, core::Reader* r) { mesh_stream_read(s, r); }

// @gow1 0021b0c8
void vertex_format_construct_copy(VertexFormat* f, VertexAttributes* attrs, ps3std::vector<be<u32>>* indices) {
    vertex_format_construct(f, attrs, indices);
}

}

namespace gowc::vfs {

// @gow1 001cacac
void tweak_template_construct_copy(TweakTemplate* t, const char* name) { tweak_template_construct(t, name); }

}
