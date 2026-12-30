#include "../game/save.h"

extern unsigned short *G2S_GetBG1ScrPtr(void);

void func_ov020_02263420(void *arg0, int index) {
    u16 *src;
    u16 *dest;
    int y;
    int x;

    if ((u32)index > 5) {
        src = G2S_GetBG1ScrPtr() + 26 * 32;
    } else {
        src = G2S_GetBG1ScrPtr() + (index / 3 * 2 + 28) * 32 + index % 3 * 10;
    }
    dest = G2S_GetBG1ScrPtr() + 10 * 32 + 14;
    if (gSave.unk4_3) {
        dest -= 6;
    }
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 10; x++) {
            dest[y * 32 + x] = src[y * 32 + x];
        }
    }
}
