typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[8];
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    s32 brightness : 6;
    s32 lastBrightness : 6;
    u8 padC[0x20];
} Ov000Screen;

extern Ov000Screen gOv000_Screens[];

void Ov000_SetBrightness(int screen, int brightness) {
    gOv000_Screens[screen].brightness = (u8)brightness;
}
