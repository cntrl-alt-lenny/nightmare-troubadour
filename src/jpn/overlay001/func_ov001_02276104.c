#include "../game/ov001_shared.h"

extern void func_ov001_02276144(void *a, int b, int c, Ov001_02261428 *d, Ov001_02261428_2 *size);

void func_ov001_02276104(int *a, int b, int c) {
    Ov001_02261428 range;

    range.unk0 = range.unk2 = 0;
    range.unk4 = range.unk6 = *a;
    func_ov001_02276144(a, b, c, &range, 0);
}
