#include "game/types.h"

extern void Touch_GetPoint(int *x, int *y);
extern u32 func_02006488(void);

int func_ov015_0227c178(void) {
    int x;
    int y;

    Touch_GetPoint(&x, &y);
    if (func_02006488() != 0 && x > 0xf && x < 0xd7 && y > 0x37 && y < 0xaf) {
        return (y - 0x37) / 20 + 1;
    }
    return 0;
}
