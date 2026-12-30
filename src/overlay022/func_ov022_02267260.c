#include "game/memory_clear.h"
#include "game/save.h"

typedef struct TextState TextState;

extern TextState data_02093df0;

extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetWidthModeForLanguage(int language);
extern void *Vram_GetSubBg1TileBase(void);
extern char *GameText_Get(int id);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern unsigned short *G2S_GetBG1ScrPtr(void);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_02267260(int isShown) {
    char *tiles;
    char *string;

    Text_InitArea(&data_02093df0, 26, 2);
    Text_SetWidthModeForLanguage(gSave.language);
    tiles = (char *)Vram_GetSubBg1TileBase() + 0xc20;
    MI_CpuClearFast(tiles, 0x680);
    if (isShown == 0) {
        return;
    }
    string = GameText_Get(0xee);
    tiles = Vram_GetSubBg1TileBase();
    Text_DrawWithOutline(&data_02093df0, string, tiles + 0xc20, 2, 2, 12);
    Text_WriteMap(&data_02093df0, G2S_GetBG1ScrPtr() + 0x2a0, 0x61, 1);
}
