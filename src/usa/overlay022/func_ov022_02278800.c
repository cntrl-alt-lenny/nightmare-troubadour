#include <nitro/mi.h>
#include "../game/ov022_shared.h"
#include <nitro/g2.h>

extern TextState data_02092530;

void func_ov022_02278800(int text) {
    Ov022_02267e44 *scene = &data_ov022_0227ed84;
    char *tiles;
    u16 *map;

    if (scene->unk68 == text) {
        return;
    }
    scene->unk68 = text;
    Text_InitArea(&data_02092530, 32, 3);
    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    map = G2_GetBG1ScrPtr() + 0x280;
    MI_CpuClearFast(tiles, 0xc00);
    if (text != 0) {
        Text_DrawWithOutline(&data_02092530, GameText_Get(text + 0xdb), tiles, 17, 6, 12);
        Text_WriteMap(&data_02092530, map, 1, 1);
    }
}
