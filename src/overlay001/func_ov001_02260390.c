#include "game/ov001_shared.h"

extern Ov001_022631e8 data_ov001_022631e8;
extern void func_ov001_02261428(void *a, int b, int c, Ov001_02261428 *d, Ov001_02261428_2 *size);

void func_ov001_02260390(int unused0, int unused1, int value, int x, int y, int width, int digits, int pad) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    Ov001_02261428 range;

    x += width * (digits - 1);
    if (value != 0) {
        while ((value | pad) != 0 && digits-- != 0) {
            range.unk0 = 0;
            range.unk4 = 5;
            range.unk2 = value % 10 * 8;
            range.unk6 = value % 10 * 8 + 8;
            value /= 10;
            func_ov001_02261428(&work->unka348, x, y, &range, 0);
            x -= width;
        }
    } else {
        while (digits-- != 0) {
            range.unk0 = 0;
            range.unk4 = 5;
            range.unk2 = 0;
            range.unk6 = 8;
            func_ov001_02261428(&work->unka348, x, y, &range, 0);
            x -= width;
            if (pad == 0) {
                return;
            }
        }
    }
}
