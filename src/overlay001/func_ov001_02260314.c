#include "game/ov001_shared.h"

extern Ov001_022631e8 data_ov001_022631e8;
extern void func_ov001_02261428(void *a, int b, int c, Ov001_02261428 *d, Ov001_02261428_2 *size);

void func_ov001_02260314(int unused, int row, int x, int y, int width) {
    Ov001_022631e8 *work = &data_ov001_022631e8;
    Ov001_02261428 range;
    Ov001_02261428_2 size;

    if (width == 0) {
        return;
    }
    range.unk0 = 8;
    range.unk4 = 16;
    range.unk2 = row * 8;
    range.unk6 = row * 8 + 8;
    size.unk0 = width;
    size.unk2 = 8;
    func_ov001_02261428(&work->unka348, x, y, &range, &size);
}
