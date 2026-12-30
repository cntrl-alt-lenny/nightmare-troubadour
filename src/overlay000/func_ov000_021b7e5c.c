#include "game/ov000_shared.h"

typedef struct {
    Ov000ScreenWindow windows[2];
    char pad18[0x14];
} ScreenWindows;

extern ScreenWindows gOv000_ScreenWindows[];
extern Ov000Screens gOv000_Screens;

void func_ov000_021b7e5c(int screen, int window, Ov000ScreenRect rect, int inside, int outside) {
    gOv000_ScreenWindows[screen].windows[window].rect = rect;
    gOv000_Screens.screens[screen].windows[window].planes.inside = inside;
    gOv000_Screens.screens[screen].windows[window].planes.changed = 1;
    gOv000_Screens.screens[screen].outside = outside;
}
