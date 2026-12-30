#include <nitro/g2.h>
#include <nitro/mi.h>

typedef unsigned short u16;

typedef struct TextState TextState;

extern TextState data_020924d0;

extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_02274440(int text) {
    char *tiles = (char *)G2_GetBG1CharPtr() + 0x820;

    Text_InitArea(&data_020924d0, 0x20, 3);
    MI_CpuClearFast(tiles, 0xc00);
    Text_DrawWithOutline(&data_020924d0, GameText_Get(text + 0xd2), tiles, 7, 7, 12);
    Text_WriteMap(&data_020924d0, G2_GetBG1ScrPtr() + 0x20, 0x41, 1);
}
