#include "game/ov000_story.h"

void func_ov000_021b7df8(int screen, int mask) {
    mask = ~mask;
    gOv000_Screens.states[screen].windowMode &= mask;
}
