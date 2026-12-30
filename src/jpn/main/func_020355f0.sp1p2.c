#include "../game/model_globals.h"
#include "../game/model_matrices.h"

void func_020355f0(const Vec3 *src) {
    G3dGlobal *state;

    gG3dGlobal_BasePosition = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
