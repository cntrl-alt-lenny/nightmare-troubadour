typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)
#define REG_BLDALPHA (*(volatile u16 *)0x04000052)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BLDCNT (*(volatile u16 *)0x04001050)
#define REG_DB_BLDALPHA (*(volatile u16 *)0x04001052)

#define PLANES_MASK 0x1f00

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} ScreenRect;

typedef struct {
    u32 inside : 5;
    u32 changed : 1;
} WindowPlanes;

typedef struct {
    ScreenRect rect;
    WindowPlanes planes;
} ScreenWindow;

typedef struct {
    u32 blendFirst : 8;
    u32 blendSecond : 8;
    u32 blendChanged : 1;
    u32 firstWeight : 5;
    u32 secondWeight : 5;
    u32 lastWeights : 10;
    u32 unk4_10 : 22;
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    s32 brightness : 6;
    s32 lastBrightness : 6;
    u8 planes;
    u8 lastPlanes;
    ScreenWindow windows[2];
    u32 windowMode : 3;
    u32 lastWindowMode : 3;
    u32 outside : 5;
} Ov000Screen;

extern Ov000Screen gOv000_Screens[];

extern void Ov000_UpdateFade(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void G2x_SetBlendAlpha_(volatile unsigned short *reg, int planes1, int planes2, int weight1, int weight2);
extern void Ov000_WriteScreenWindow(int screen, int window, int inside, int outside);
extern void func_ov000_021b7f04(int screen, int mode);

void Ov000_UpdateScreens(void) {
    Ov000Screen *screen = gOv000_Screens;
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
            WindowPlanes *window = &screen->windows[j].planes;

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
