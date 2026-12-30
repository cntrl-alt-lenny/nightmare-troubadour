#include "../game/ov000_shared.h"

extern void func_ov000_021b5bac(int screen, int planes);
extern void Ov000_AddBrightPlanes(int screen, int planes);

int func_ov000_021c1320(int *args) {
    Ov000State *script = &data_ov000_02272024;
    int mainPlanes;

    script->brightFrom = script->brightTo;
    script->brightTo = args[2];
    script->fadeLeft = 255;
    script->fadeStep = args[3] ? 255 / args[3] : 255;
    script->fadeScreens = 0;
    if (args[1] & 0xff) {
        func_ov000_021b5bac(1, 0x3f);
        Ov000_AddBrightPlanes(1, (args[1] & 0xff) | 0x20);
        script->fadeScreens |= 2;
    }
    mainPlanes = args[1] >> 8;
    if (mainPlanes) {
        func_ov000_021b5bac(0, 0x3f);
        Ov000_AddBrightPlanes(0, mainPlanes | 0x20);
        script->fadeScreens |= 1;
    }
    script->fadeKind = 0;
    return 1;
}
