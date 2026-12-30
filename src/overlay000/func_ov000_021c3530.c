typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    char pad0[0x18];
    u32 unk18_0 : 11;
    int brightFrom : 8;
    int brightTo : 8;
    u32 unk18_27 : 5;
    signed char blendFrom;
    signed char blendTo;
    u8 fadeStep;
    u8 fadeLeft;
    u32 fadeKind : 1;
    u32 fadeScreens : 2;
    u32 unk20_3 : 29;
} Script;

extern Script data_ov000_0225d1d4;

extern void func_ov000_021b7d58(int screen, int planes);
extern void Ov000_AddBrightPlanes(int screen, int planes);

int func_ov000_021c3530(int *args) {
    Script *script = &data_ov000_0225d1d4;
    int mainPlanes;

    script->brightFrom = script->brightTo;
    script->brightTo = args[2];
    script->fadeLeft = 255;
    script->fadeStep = args[3] ? 255 / args[3] : 255;
    script->fadeScreens = 0;
    if (args[1] & 0xff) {
        func_ov000_021b7d58(1, 0x3f);
        Ov000_AddBrightPlanes(1, (args[1] & 0xff) | 0x20);
        script->fadeScreens |= 2;
    }
    mainPlanes = args[1] >> 8;
    if (mainPlanes) {
        func_ov000_021b7d58(0, 0x3f);
        Ov000_AddBrightPlanes(0, mainPlanes | 0x20);
        script->fadeScreens |= 1;
    }
    script->fadeKind = 0;
    return 1;
}
