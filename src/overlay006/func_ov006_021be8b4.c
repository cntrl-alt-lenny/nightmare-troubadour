#include "game/ov006_shared.h"
#include <nitro/mi.h>
#include "game/save.h"
#include <nitro/g2.h>
#include "game/scene2d.h"

extern u16 *G2_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov006_021be8b4(Ov006_021c03f4 *self, int flag) {
    char *tiles;
    char *string;
    int hasText;

    MI_CpuClearFast(tiles = (char *)G2_GetBG3CharPtr() + 0xa0, 0x4100);
    REG_BG3OFS = 0x01f000e0;
    if (flag && (string = self->text.rest, hasText = 0,
                 string && *string && (hasText = 1), hasText)) {
        Text_InitArea(&self->text, 0x1a, 0x14);
        Text_SetSpacing(&self->text, 0, 0x10);
        Text_SetSpaceWidth(&self->text, 4);
        Text_Draw(&self->text, string, tiles, 3, gSave.language == 0 ? 0x1c : 0x20, 12);
        Text_SetSpaceWidth(&self->text, -1);
    } else {
        int width = Text_GetWidthWithSpaces(self->unk4C, 12, 5);
        int x = 0x68 - width / 2;
        int tooWide = x < 0 || width <= 0;

        Text_InitArea(&self->text, 0x1a, 0x14);
        Text_SetSpaceWidth(&self->text, 5);
        if (tooWide) {
            x = 0;
        }
        Text_SetSpacing(&self->text, 0, 12);
        Text_Draw(&self->text, self->unk4C, tiles, x,
            tooWide ? 3 : gSave.language == 0 ? 8 : 9, 12);
        Text_SetSpacing(&self->text, 0, 0x10);
        Text_Draw(&self->text, self->unk50, tiles, 3, gSave.language == 0 ? 0x1c : 0x20, 12);
        Text_SetSpaceWidth(&self->text, -1);
        self->unk10 = Text_IsFinished(&self->text) == 0;
    }
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    Text_WriteMap(&self->text, G2_GetBG3ScrPtr(), 5, 1);
    return 1;
}
