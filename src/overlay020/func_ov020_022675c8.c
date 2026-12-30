#include "game/main_shared.h"

typedef unsigned int u32;

extern Main_02096fa8 data_02096fa8;
extern void Touch_GetStartPoint(int *x, int *y);

int func_ov020_022675c8(int unused) {
    int x;
    int y;

    Touch_GetStartPoint(&x, &y);
    if (data_02096fa8.unk4_3) {
        return x < 0xd0;
    }
    return x >= 0x30;
}
