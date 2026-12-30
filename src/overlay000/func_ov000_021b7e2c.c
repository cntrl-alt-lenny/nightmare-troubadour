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

void func_ov000_021b7e2c(int screen, int flags) {
    gOv000_Screens[screen].unk28_0 |= flags;
}
