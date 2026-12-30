#include "../game/ov000_story.h"

void func_ov000_021b5bf0(int screen, int first, int second) {
    ScreenState *state = &gOv000_Screens.states[screen];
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
