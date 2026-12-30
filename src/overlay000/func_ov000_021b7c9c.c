#include "game/ov000_shared.h"

extern Ov000Screens gOv000_Screens;

void func_ov000_021b7c9c(int screen, int first, int second) {
    Ov000Screen *state = &gOv000_Screens.screens[screen];
    unsigned char restFirst;
    int restSecond;

    restFirst = ~first & state->blendFirst;
    restSecond = state->blendSecond;
    second = ~second & restSecond;
    restSecond = (unsigned char)second;
    state->blendFirst = restFirst;
    state->blendSecond = restSecond;
    state->blendChanged = 1;
}
