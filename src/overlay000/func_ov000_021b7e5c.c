typedef struct {
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
} ScreenRect;

typedef struct {
    ScreenRect rect;
    unsigned int inside : 5;
    unsigned int enabled : 1;
} ScreenWindow;

typedef struct {
    ScreenWindow windows[2];
    char pad18[0x14];
} ScreenWindows;

typedef struct {
    char pad0[0x10];
    ScreenWindow windows[2];
    unsigned int unk28_0 : 6;
    unsigned int outside : 5;
} Screen;

extern ScreenWindows gOv000_ScreenWindows[];
extern Screen gOv000_Screens[];

void func_ov000_021b7e5c(int screen, int window, ScreenRect rect, int inside, int outside) {
    gOv000_ScreenWindows[screen].windows[window].rect = rect;
    gOv000_Screens[screen].windows[window].inside = inside;
    gOv000_Screens[screen].windows[window].enabled = 1;
    gOv000_Screens[screen].outside = outside;
}
