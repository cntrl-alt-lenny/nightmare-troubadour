#include "../game/ov000_story.h"

void func_ov000_021b5db0(int screen, int window, ScreenRect rect, int inside, int outside) {
    gOv000_ScreenWindows[screen].windows[window].rect = rect;
    gOv000_Screens.states[screen].windows[window].planes.inside = inside;
    gOv000_Screens.states[screen].windows[window].planes.changed = 1;
    gOv000_Screens.states[screen].outside = outside;
}
