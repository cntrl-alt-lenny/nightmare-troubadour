#include "../game/model_globals.h"
typedef unsigned int u32;

extern Vec3 gG3dGlobal_BasePosition[];

void func_020355f0(const Vec3 *src) {
    G3dGlobal *state;

    gG3dGlobal_BasePosition[0] = *src;
    state = &gG3dGlobal;
    state->flags &= ~0xa4;
}
