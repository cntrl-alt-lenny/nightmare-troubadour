#include "game/memory_clear.h"
#include <nitro/g2.h>

typedef unsigned short u16;
typedef unsigned int u32;

/* The shared text layout changes the loads at offset 0x0c. */
typedef struct {
    char pad0[8];
    int unk8;
    int unkc;
    char pad10[0x18];
} TextState;

typedef struct {
    char pad0[0x20];
    int unk20;
    char pad24[4];
    int unk28;
    int unk2c;
    int unk30;
    TextState unk34;
    char *unk5c;
    char pad60[8];
    int unk68;
} UnkStruct;

extern u16 *G2_GetBG3ScrPtr(void);
extern char *func_02026a88(int index);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov005_021bf9ac(UnkStruct *self, int arg1) {
    char *tiles = (char *)G2_GetBG3CharPtr() + 0x1b20;
    char *string;

    MI_CpuClearFast(tiles, 0x2ac0);
    if (arg1 && *(string = self->unk5c)) {
        Text_InitArea(&self->unk34, 19, 18);
        Text_SetSpaceWidth(&self->unk34, 5);
        Text_Draw(&self->unk34, string, tiles, 2, 0, 12);
        Text_SetSpaceWidth(&self->unk34, -1);
    } else {
        Text_InitArea(&self->unk34, 19, 18);
        Text_SetSpaceWidth(&self->unk34, 5);
        string = func_02026a88(self->unk20);
        Text_Draw(&self->unk34, string, tiles, 2, self->unk34.unkc, 12);
        Text_SetSpaceWidth(&self->unk34, -1);
        self->unk68 = !Text_IsFinished(&self->unk34);
    }
    Text_WriteMap(&self->unk34, G2_GetBG3ScrPtr() + 0x6c, 0xd9, 2);
    return 1;
}
