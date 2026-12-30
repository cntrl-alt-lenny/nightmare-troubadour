#include "../game/ov000_core.h"
#include "../game/ov000_story.h"

void Ov000_AddBrightPlanes(int screen, int planes) {
    ScreenState *state = &gOv000_Screens.states[screen];

    state->brightPlanes = planes | state->brightPlanes;
    state->brightChanged = 1;
}
