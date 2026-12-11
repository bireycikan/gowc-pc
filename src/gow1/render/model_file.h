#pragma once
#include "gowc/types.h"
#include "gow1/assets/embedded_asset.h"
#include "gow1/render/mesh.h"

namespace gowc::core {
struct Reader;
}

namespace gowc::render {

struct GameModel {
    bep<const void> vt;                  // 0x00
    be<u32> dims[3];                     // 0x04
    be<u32> per_cell;                    // 0x10
    ps3std::vector<bep<Mesh>> meshes;    // 0x14
};
GOWC_SIZE(GameModel, 0x24);

struct GameModelInstance {
    be<u32> dims[3];          // 0x00
    be<u32> per_cell;         // 0x0c
    bep<GameModel> model;     // 0x10
    be<u32> _14;              // 0x14
};
GOWC_SIZE(GameModelInstance, 0x18);

GameModelInstance* game_model_instance_new(GameModel* m);

void asset_result_init(bep<assets::AssetObject>* r);
void asset_result_destruct(bep<assets::AssetObject>* r);

void bounds_read(Bounds* b, core::Reader* r);
void read_index_list(ps3std::vector<be<u32>>* v, core::Reader* r);
void mesh_stream_read(MeshStream* s, core::Reader* r);

void mesh_factory(const assets::AssetFactoryParams* p, bep<assets::AssetObject>* result);
void game_model_factory(const assets::AssetFactoryParams* p, bep<assets::AssetObject>* result);
u32 game_model_load(u8* data, s32 size);

}
