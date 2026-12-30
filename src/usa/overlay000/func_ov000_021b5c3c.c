#include "../game/ov000_story.h"

void func_ov000_021b5c3c(int screen, int first, int second) {
    ScreenState *state = &gOv000_Screens.states[screen];
    int oldFirst = state->blendFirst;
    int oldSecond = state->blendSecond;

    state->blendFirst = first | oldFirst;
    state->blendSecond = second | oldSecond;
    state->blendChanged = 1;
}
