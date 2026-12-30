#include "game/ov006_shared.h"
#include <nitro/mi.h>
#include <nitro/g2.h>
#include "game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 *G2_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern char *GameText_Get(int id);
extern void func_020013a8(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov006_021be79c(Ov006_021c03f4 *self) {
    char *tiles;

    MI_CpuClearFast(tiles = (char *)G2_GetBG3CharPtr() + 0xa0, 0x4100);
    REG_BG3OFS = 0x18801f4;
    Text_InitArea(&self->text, 0x1d, 9);
    Text_SetSpacing(&self->text, 0, 0xc);
    if (self->unk54 != 0) {
        char *string = GameText_Get(0x26a);
        func_020013a8(&self->text, string, tiles, 1, 4, 0xc);
        string = GameText_Get(self->unk54 + 0x302);
        Text_DrawWithOutline(&self->text, string, tiles, 3, 0x19, 0xc);
    }
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    Text_WriteMap(&self->text, G2_GetBG3ScrPtr(), 5, 2);
    return 1;
}
