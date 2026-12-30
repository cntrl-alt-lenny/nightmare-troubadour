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

void func_ov000_021b7c9c(int screen, int first, int second) {
    Screen *state = &gOv000_Screens.screens[screen];
    unsigned char restFirst;
    int restSecond;

    restFirst = ~first & state->blendFirst;
    restSecond = state->blendSecond;
    second = ~second & restSecond;
    restSecond = (unsigned char)second;
    state->blendFirst = restFirst;
    state->blendSecond = restSecond;
    state->blendChanged = 1;
}
