#include "game/memory_clear.h"

typedef unsigned short u16;
typedef struct TextState TextState;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0xc];
    int unk58;
    int unk5c;
    int unk60;
    char pad64[4];
    int unk68;
} UnkOv022_02267e44;

extern UnkOv022_02267e44 data_ov022_02267e44;
extern TextState data_02093df0;

extern int G2_GetBG1CharPtr(void);
extern void *G2_GetBG1ScrPtr(void);
extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_ov022_02261834(int text) {
    UnkOv022_02267e44 *scene = &data_ov022_02267e44;
    char *tiles;
    u16 *map;

    if (scene->unk68 == text) {
        return;
    }
    scene->unk68 = text;
    Text_InitArea(&data_02093df0, 32, 3);
    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    map = (u16 *)G2_GetBG1ScrPtr() + 0x280;
    MI_CpuClearFast(tiles, 0xc00);
    if (text != 0) {
        Text_DrawWithOutline(&data_02093df0, GameText_Get(text + 0xdb), tiles, 17, 6, 12);
        Text_WriteMap(&data_02093df0, map, 1, 1);
    }
}
