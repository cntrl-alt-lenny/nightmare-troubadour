#include "game/memory_clear.h"
#include "game/ov022_shared.h"
#include <nitro/g2.h>

extern TextState data_02093df0;

void func_ov022_02261834(int text) {
    Ov022_02267e44 *scene = &data_ov022_02267e44;
    char *tiles;
    u16 *map;

    if (scene->unk68 == text) {
        return;
    }
    scene->unk68 = text;
    Text_InitArea(&data_02093df0, 32, 3);
    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    map = G2_GetBG1ScrPtr() + 0x280;
    MI_CpuClearFast(tiles, 0xc00);
    if (text != 0) {
        Text_DrawWithOutline(&data_02093df0, GameText_Get(text + 0xdb), tiles, 17, 6, 12);
        Text_WriteMap(&data_02093df0, map, 1, 1);
    }
}
