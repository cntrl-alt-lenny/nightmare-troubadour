#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned short u16;

typedef struct TextState TextState;

extern TextState data_020924d0;

extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_022743a8(int text) {
    char *tiles = (char *)G2_GetBG1CharPtr() + 0x1420;

    Text_InitArea(&data_020924d0, 0x20, 2);
    MI_CpuClearFast(tiles, 0x800);
    Text_Draw(&data_020924d0, GameText_Get(text + 0xd2), tiles, 7, 0, 12);
    Text_WriteMap(&data_020924d0, G2_GetBG1ScrPtr() + 0x2c0, 0xa1, 1);
}
