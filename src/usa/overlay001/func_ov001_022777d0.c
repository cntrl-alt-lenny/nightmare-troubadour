#include "../game/ov001_shared.h"

int func_ov001_022777d0(int allowHeld) {
    Ov001_022631e8 *work = &data_ov001_0227a048;
    int x;
    int y;
    int row;

    if (data_ov001_0227d048.unke8c != 0) {
        return 0;
    }
    if (work->unka374 != 1 && work->unka374 != 2) {
        return 0;
    }
    if (Touch_IsPressed() || (allowHeld && Touch_IsHeld())) {
        Touch_GetPoint(&x, &y);
        if (x > 0x20 && x < 0xe0 && y > 0x1f && y < 0x97) {
            row = (y - 0x1f) / 20;
            if (row >= 5) {
                row = 5;
            }
            return row + 1;
        }
    }
    return 0;
}
