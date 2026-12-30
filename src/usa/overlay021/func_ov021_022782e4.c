#include "../game/ov021_shared.h"

extern void func_ov021_022783c8(int arg0, int x, int y, int arg3);

void func_ov021_022782e4(void) {
    Ov021SceneState *work = &data_ov021_022792e0;
    int i;

    data_ov021_022792e0.unk68 += (work->unk68 < 0x100 ? 1 : 0) * 8;
    for (i = 0; i < 2; i++) {
        int dir = 1 - i * 2;
        int x = 0x80;
        int y = dir * 64 + 0x60 - work->unk88;
        int time = work->unk68;

        if (time < 0x80) {
            x += dir * (time * 2 - 0x100);
            y -= dir * 32;
        } else if (time < 0x100) {
            y -= dir * (0x20 - (time - 0x80) / 4);
        }
        if (y >= -0x20) {
            func_ov021_022783c8(i, x, y, 2);
        } else {
            y += 0x100;
            if (y < 0xe0) {
                func_ov021_022783c8(i, x, y, 1);
            }
        }
    }
}
