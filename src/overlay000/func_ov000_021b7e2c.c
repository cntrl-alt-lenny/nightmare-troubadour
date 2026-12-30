#include "game/ov000_story.h"

void func_ov000_021b7e2c(int screen, int mode) {
    gOv000_Screens.states[screen].windowMode |= mode;
}
