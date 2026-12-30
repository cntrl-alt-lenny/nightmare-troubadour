#include "../game/ov001_shared.h"

extern struct SoundEntry *func_0202d568(int sound, int slot, int value, int flags);

extern u32 func_020064b8(void);

void func_ov001_022767a4(void) {
    Ov001_022631e8 *work = &data_ov001_0227a048;
    int inside = 0;
    int x;
    int y;

    if (data_ov001_0227d048.unke8c != 0) {
        return;
    }
    if (!Touch_IsHeld() && !func_020064b8()) {
        return;
    }
    Touch_GetPoint(&x, &y);
    if (x >= 0 && x < 0x18 && y >= 0x10 && y < 0x80) {
        inside = 1;
    }
    if (inside && (y - 0x10) % 56 > 4) {
        work->unka36c = (y - 0x10) / 56 + 1;
        if (!func_020064b8()) {
            return;
        }
        if (work->unka36c == work->unka370) {
            return;
        }
        work->unka368 = 1;
        work->unkbe84 = 0;
        func_0202d568(0x35, -1, 0, 1);
    } else {
        work->unka36c = 0;
    }
}
