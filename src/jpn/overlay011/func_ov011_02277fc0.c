#include "../game/ov011_work.h"
#include "../game/ov011_shared.h"

extern u32 func_02006488(void);

void func_ov011_02277fc0(void) {
    Ov011_0226d06c *work = &data_ov011_02281ccc;
    int index;
    int x;
    int y;

    data_ov011_0228dccc.unk9f4_22 = 0;
    data_ov011_0228dccc.unk9f4_25 = 0;
    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006488()) {
        return;
    }
    index = -1;
    Touch_GetPoint(&x, &y);
    if (x >= 0 && x < 0x2d && y >= 0x10 && y < 0xa0) {
        switch (data_ov011_02280f44.unkd40) {
        case 0:
            if ((y - 0x10) % 0x30 > 4) {
                index = (y - 0x10) / 0x30 + 1;
            }
            break;
        case 1: {
            int row = (y - 0x10) / 0x30;

            if (row == 0) {
                index = 2;
            } else if (row == 2) {
                index = 3;
            }
            break;
        }
        case 2:
            if ((y - 0x10) / 0x30 == 0) {
                index = 1;
            } else if (y >= 0x48) {
                index = 5;
            }
            break;
        }
    }
    if (index < 0) {
        return;
    }
    work->unkc9f4_22 = index;
    work->unkc9f4_25 = work->unkc9f4_22;
    if (!Touch_IsPressed()) {
        return;
    }
    work->unkc9f4_16 = work->unkc9f4_22;
    work->unkc9f4_28 = 1;
}
