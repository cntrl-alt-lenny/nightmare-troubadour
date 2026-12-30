#include "game/ov000_shared.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_BLDALPHA (*(volatile u16 *)0x04000052)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_BLDALPHA (*(volatile u16 *)0x04001052)

#define PLANES_MASK 0x1f00

extern Ov000Screens gOv000_Screens;

extern void Ov000_UpdateFade(void);
extern void Ov000_WriteScreenWindow(int screen, int window, int inside, int outside);
extern void func_ov000_021b7f04(int screen, int mode);

void Ov000_UpdateScreens(void) {
    Ov000Screen *screen = gOv000_Screens.screens;
    int i, j;

    Ov000_UpdateFade();
    for (i = 0; i < 2; i++, screen++) {
        if (screen->planes != screen->lastPlanes) {
            switch (i) {
            case 0:
                REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | (screen->planes << 8);
                break;
            case 1:
                REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | (screen->planes << 8);
                break;
            }
            screen->lastPlanes = screen->planes;
        }

        if (screen->brightChanged) {
            int brightness;
            int planes;

            screen->brightChanged = 0;
            brightness = screen->brightness;
            planes = screen->brightPlanes;
            switch (i) {
            case 0:
                G2x_SetPlaneBrightness(&REG_BLDCNT, planes, brightness);
                break;
            case 1:
                G2x_SetPlaneBrightness(&REG_DB_BLDCNT, planes, brightness);
                break;
            }
        } else if (screen->brightness != screen->lastBrightness) {
            int brightness = screen->brightness;
            int planes = screen->brightPlanes;

            switch (i) {
            case 0:
                G2x_SetPlaneBrightness(&REG_BLDCNT, planes, brightness);
                break;
            case 1:
                G2x_SetPlaneBrightness(&REG_DB_BLDCNT, planes, brightness);
                break;
            }
            screen->lastBrightness = screen->brightness;
        }

        if (screen->blendChanged) {
            int weight2;
            int weight1;
            int second;
            int first;

            screen->blendChanged = 0;
            weight2 = screen->secondWeight;
            weight1 = screen->firstWeight;
            second = screen->blendSecond;
            first = screen->blendFirst;
            switch (i) {
            case 0:
                G2x_SetBlendAlpha_(&REG_BLDCNT, first, second, weight1, weight2);
                break;
            case 1:
                G2x_SetBlendAlpha_(&REG_DB_BLDCNT, first, second, weight1, weight2);
                break;
            }
        } else {
            int weight2 = screen->secondWeight;
            int weight1 = screen->firstWeight;

            if (screen->lastWeights != (u16)(weight1 | weight2 << 5)) {
                switch (i) {
                case 0:
                    REG_BLDALPHA = weight1 | weight2 << 8;
                    break;
                case 1:
                    REG_DB_BLDALPHA = weight1 | weight2 << 8;
                    break;
                }
                screen->lastWeights = (u16)(screen->firstWeight | screen->secondWeight << 5);
            }
        }

        for (j = 0; j < 2; j++) {
            Ov000WindowPlanes *window = &screen->windows[j].planes;

            if (window->changed) {
                Ov000_WriteScreenWindow(i, j, window->inside, screen->outside);
                window->changed = 0;
            }
        }
        if (screen->windowMode != screen->lastWindowMode) {
            func_ov000_021b7f04(i, screen->windowMode);
            screen->lastWindowMode = screen->windowMode;
        }
    }
}
