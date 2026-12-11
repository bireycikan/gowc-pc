#pragma once

#if !defined(GOWC_GAME) || (GOWC_GAME != 1 && GOWC_GAME != 2)
#error "gowc/game.h: GOWC_GAME must be 1 or 2 (game targets only, not the platform library)"
#endif

#define GOWC_PICK(gow1, gow2) (GOWC_GAME == 1 ? (gow1) : (gow2))
