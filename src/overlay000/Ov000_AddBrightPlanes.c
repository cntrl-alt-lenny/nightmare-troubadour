typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[8];
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    u32 unk8_9 : 23;
    u8 padC[0x1c];
    u32 unk28_0 : 3;
    u32 unk28_3 : 29;
} Ov000Screen;

extern Ov000Screen gOv000_Screens[];

void Ov000_AddBrightPlanes(int screen, int planes) {
    Ov000Screen *state = &gOv000_Screens[screen];

    state->brightPlanes = planes | state->brightPlanes;
    state->brightChanged = 1;
}
