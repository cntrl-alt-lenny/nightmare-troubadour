#include "../game/model_globals.h"
typedef unsigned int u32;

extern Vec3 data_021ac460[];

void func_020355c8(const Vec3 *src) {
    G3dGlobal *state;

    data_021ac460[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
