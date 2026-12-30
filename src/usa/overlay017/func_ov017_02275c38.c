#include "game/types.h"

extern void Touch_GetPoint(int *x, int *y);
extern u32 func_020064b8(void);

int func_ov017_02275c38(void) {
    int x;
    int y;

    Touch_GetPoint(&x, &y);
    if (func_020064b8() != 0 && x > 0xf && x < 0xd7 && y > 0x37 && y < 0xaf) {
        return (y - 0x37) / 20 + 1;
    }
    return 0;
}
