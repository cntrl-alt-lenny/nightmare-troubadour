#include "game/ov005_shared.h"
#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 *G2_GetBG3ScrPtr(void);
extern char *func_02026a88(int index);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov005_021bf9ac(Ov005_021c0ef4 *self, int arg1) {
    char *tiles = (char *)G2_GetBG3CharPtr() + 0x1b20;
    char *string;

    MI_CpuClearFast(tiles, 0x2ac0);
    if (arg1 && *(string = self->text.rest)) {
        Text_InitArea(&self->text, 19, 18);
        Text_SetSpaceWidth(&self->text, 5);
        Text_Draw(&self->text, string, tiles, 2, 0, 12);
        Text_SetSpaceWidth(&self->text, -1);
    } else {
        Text_InitArea(&self->text, 19, 18);
        Text_SetSpaceWidth(&self->text, 5);
        string = func_02026a88(self->unk20);
        Text_Draw(&self->text, string, tiles, 2, self->text.y, 12);
        Text_SetSpaceWidth(&self->text, -1);
        self->unk68 = !Text_IsFinished(&self->text);
    }
    Text_WriteMap(&self->text, G2_GetBG3ScrPtr() + 0x6c, 0xd9, 2);
    return 1;
}
