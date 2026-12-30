#include "game/memory_clear.h"

typedef unsigned short u16;

typedef struct TextState TextState;

extern TextState data_02093df0;

extern int G2_GetBG1CharPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_0225f590(int text) {
    char *tiles = (char *)G2_GetBG1CharPtr() + 0x1420;

    Text_InitArea(&data_02093df0, 0x20, 2);
    MI_CpuClearFast(tiles, 0x800);
    Text_Draw(&data_02093df0, GameText_Get(text + 0xd2), tiles, 7, 0, 12);
    Text_WriteMap(&data_02093df0, (u16 *)G2_GetBG1ScrPtr() + 0x2c0, 0xa1, 1);
}
