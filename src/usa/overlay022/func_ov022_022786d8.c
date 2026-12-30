#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/ov022_shared.h"

void func_ov022_022786d8(int arg0, int arg1) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    u16 *screen = G2S_GetBG0ScrPtr() + 0x280;
    int i;

    if (scene->unk80 == arg0 && scene->unk84 == arg1) {
        return;
    }
    if (scene->unk80 != arg0) {
        int page = arg0 == 5 ? 1 : 0;

        if (page == arg1) {
            MIi_CpuCopyFast(scene->unk24a8[arg0], screen, 0x100);
            scene->unk84 = arg1;
        } else {
            for (i = 0; i < 4; i++) {
                Copy32(&scene->unk24a8[arg0][i * 32], &screen[i * 32], 0x38);
            }
        }
    }
    if (scene->unk84 != arg1) {
        int j;

        for (j = 0; j < 4; j++) {
            Copy32(&scene->unk24a8[arg1 * 5][28] + j * 32, &screen[j * 32] + 28, 8);
        }
    }
    scene->unk80 = arg0;
    scene->unk84 = arg1;
}
