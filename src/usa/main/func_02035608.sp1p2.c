#include "../game/model_globals.h"
typedef unsigned int u32;

extern Vec3 data_021ac560[];

void func_02035608(const Vec3 *src) {
    G3dGlobal *state;

    data_021ac560[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
