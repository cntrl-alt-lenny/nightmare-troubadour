#include "game/model_globals.h"
typedef unsigned int u32;

extern Vec3 data_021ae9c8[];

void func_02037754(const Vec3 *src) {
    G3dGlobal *state;

    data_021ae9c8[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
