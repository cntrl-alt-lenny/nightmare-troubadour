#include "game/ov001_shared.h"
#include "game/scene2d.h"

extern TextState data_ov001_0226ef94;
extern Ov001_022631e8 data_ov001_022631e8;

void func_ov001_02261ab4(void) {
    char *tiles;
    TextState *text = &data_ov001_0226ef94;
    Ov001_022631e8 *work = &data_ov001_022631e8;
    TextState *area;
    int id;

    tiles = (char *)Vram_GetSubBg1TileBase() + 0x20;
    Text_InitArea(text, 0x20, 2);
    id = work->unk0;
    if (id != 0) {
        Text_Draw(text, GameText_Get(id + 0x15e), tiles, 4, 2, 0xc);
        Text_WriteMap(text, G2S_GetBG1ScrPtr(), 1, 0);
    }
    area = &work->unkbe4c;
    Vram_GetSubBg1TileBase();
    Text_InitArea(area, 0x10, 0x14);
    Text_WriteMap(area, G2S_GetBG1ScrPtr() + 0x87, 0x41, 0xf);
}
