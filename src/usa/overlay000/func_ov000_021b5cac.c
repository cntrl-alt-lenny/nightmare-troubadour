#include "../game/ov000_story.h"

void func_ov000_021b5cac(int screen, int planes) {
    ScreenState *state = &gOv000_Screens.states[screen];

    state->brightPlanes = ~planes & state->brightPlanes;
    state->brightChanged = 1;
}
