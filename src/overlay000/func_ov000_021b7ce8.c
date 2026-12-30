typedef struct {
    unsigned int blendFirst : 8;
    unsigned int blendSecond : 8;
    unsigned int blendChanged : 1;
    char pad4[0x28];
} Screen;

typedef struct {
    Screen screens[2];
    int unk58;
} Screens;

extern Screens gOv000_Screens;

void func_ov000_021b7ce8(int screen, int first, int second) {
    Screen *state = &gOv000_Screens.screens[screen];
    int oldFirst = state->blendFirst;
    int oldSecond = state->blendSecond;

    state->blendFirst = first | oldFirst;
    state->blendSecond = second | oldSecond;
    state->blendChanged = 1;
}
