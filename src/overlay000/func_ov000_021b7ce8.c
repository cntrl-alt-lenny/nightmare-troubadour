#include "game/ov000_shared.h"

extern Ov000Screens gOv000_Screens;

void func_ov000_021b7ce8(int screen, int first, int second) {
    Ov000Screen *state = &gOv000_Screens.screens[screen];
    int oldFirst = state->blendFirst;
    int oldSecond = state->blendSecond;

    state->blendFirst = first | oldFirst;
    state->blendSecond = second | oldSecond;
    state->blendChanged = 1;
}
