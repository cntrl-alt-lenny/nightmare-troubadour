#include "../game/ov001_shared.h"

extern struct SoundEntry *func_0202d528(int sound, int slot, int value, int flags);

extern u32 func_02006488(void);

void func_ov001_022745b4(void) {
    Ov001_022631e8 *work = &data_ov001_02277e48;
    int inside = 0;
    int x;
    int y;

    if (data_ov001_0227ae48.unke8c != 0) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006488()) {
        return;
    }
    Touch_GetPoint(&x, &y);
    if (x >= 0 && x < 0x18 && y >= 0x10 && y < 0x80) {
        inside = 1;
    }
    if (inside && (y - 0x10) % 56 > 4) {
        work->unka36c = (y - 0x10) / 56 + 1;
        if (!func_02006488()) {
            return;
        }
        if (work->unka36c == work->unka370) {
            return;
        }
        work->unka368 = 1;
        work->unkbe84 = 0;
        func_0202d528(0x35, -1, 0, 1);
    } else {
        work->unka36c = 0;
    }
}
