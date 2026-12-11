#pragma once
#include "gow1/render/model_file.h"

namespace gowc::render {

struct GameModelVt {
    void (*dtor)(GameModel* self);      // 0x00
    void (*destroy)(GameModel* self);   // 0x04
};
extern const GameModelVt g_game_model_vt;

void game_model_construct(GameModel* gm);
void game_model_destruct(GameModel* gm);
void game_model_destroy(GameModel* gm);

}
