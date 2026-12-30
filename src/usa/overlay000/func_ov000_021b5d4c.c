#include "../game/ov000_story.h"

void func_ov000_021b5d4c(int screen, int modes) {
    modes = ~modes;
    gOv000_Screens.states[screen].windowMode &= modes;
}
