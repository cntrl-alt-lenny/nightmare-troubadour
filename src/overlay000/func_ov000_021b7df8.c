#include "game/ov000_story.h"

void func_ov000_021b7df8(int screen, int modes) {
    modes = ~modes;
    gOv000_Screens.states[screen].windowMode &= modes;
}
