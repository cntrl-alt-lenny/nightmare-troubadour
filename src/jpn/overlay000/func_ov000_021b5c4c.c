#include "../game/ov000_story.h"

void func_ov000_021b5c4c(int screen, int modes) {
    modes = ~modes;
    gOv000_Screens.states[screen].windowMode &= modes;
}
