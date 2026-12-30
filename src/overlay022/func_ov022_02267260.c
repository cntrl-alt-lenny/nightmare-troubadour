#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
} Struct_02096fa8;

extern TextState data_02093df0;
extern Struct_02096fa8 data_02096fa8;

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
    Text_SetWidthModeForLanguage(data_02096fa8.unk4_0);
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
