typedef struct {
    char pad0[0x28];
    unsigned int unk28 : 3;
} Screen;

typedef struct {
    Screen screens[2];
    int unk58;
} Screens;

extern Screens gOv000_Screens;

void func_ov000_021b7df8(int screen, int mask) {
    mask = ~mask;
    gOv000_Screens.screens[screen].unk28 &= mask;
}
