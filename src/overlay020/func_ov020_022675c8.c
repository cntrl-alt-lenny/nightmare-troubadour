#include "game/save.h"

extern void Touch_GetStartPoint(int *x, int *y);

int func_ov020_022675c8(int unused) {
    int x;
    int y;

    Touch_GetStartPoint(&x, &y);
    if (gSave.unk4_3) {
        return x < 0xd0;
    }
    return x >= 0x30;
}
