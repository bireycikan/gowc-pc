#include "gow1/render/game_model.h"

#include "gow1/mem/heap.h"

namespace gowc::render {

// @gow1 004d8198 @gow2 005132e8
const GameModelVt g_game_model_vt = {game_model_destruct, game_model_destroy};

// @gow1 00215eb8 @gow1 002161ac @gow2 001845d0 @gow2 001848c4
void game_model_construct(GameModel* gm) {
    gm->vt = &g_game_model_vt;
    gm->per_cell = 0;
    gm->dims[0] = 0;
    gm->meshes.construct();
    gm->dims[1] = 0;
    gm->dims[2] = 0;
}

namespace {

// @gow1 002161e0 @gow2 00180a20 @gow1 001b6ac8 @gow1 002161ec @gow2 00180a2c
void pair_set(be<u32>* p, u32 first, u32 second) {
    p[1] = second;
    p[0] = first;
}
// @gow1 002161f8 @gow2 00180a38
u32 pair_second_word(const be<u32>* p) { return u32(*ptr<be<u32>>(u32(p[1]))); }
// @gow1 00216204 @gow2 00180a44
void empty_216204() {}

}

// @gow1 00215b60 @gow1 00215c70 @gow2 00184278 @gow2 00184388
void game_model_destruct(GameModel* gm) {
    gm->vt = &g_game_model_vt;
    auto& meshes = gm->meshes;
    if (meshes.first) {
        for (u32 i = 0; i < meshes.size(); ++i) {
            if (Mesh* m = meshes.first.get()[i]) m->vt->destroy(m);
            if (!meshes.first) {
                meshes.construct();
                return;
            }
        }
        mem::free_checked(meshes.first.get());
    }
    meshes.construct();
}

// @gow1 00215d80 @gow2 00184498
void game_model_destroy(GameModel* gm) {
    game_model_destruct(gm);
    mem::free_checked(gm);
}

}
