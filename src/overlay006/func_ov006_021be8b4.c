#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x28];
    char *unk28;
    void *tiles;
    char pad30[4];
} TextState;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    char pad0[0x10];
    int unk10;
    char pad14[4];
    TextState unk18;
    char *unk4C;
    char *unk50;
    int unk54;
} UnkStruct;

extern Struct_02096fa8 data_02096fa8;
extern char *G2_GetBG3CharPtr(void);
extern u16 *G2_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_GetWidthWithSpaces(char *string, int size, int spaceWidth);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov006_021be8b4(UnkStruct *self, int flag) {
    char *tiles;
    char *string;
    int hasText;

    MI_CpuClearFast(tiles = G2_GetBG3CharPtr() + 0xa0, 0x4100);
    *(volatile u32 *)0x0400001c = 0x01f000e0;
    if (flag && (string = self->unk18.unk28, hasText = 0,
                 string && *string && (hasText = 1), hasText)) {
        Text_InitArea(&self->unk18, 0x1a, 0x14);
        Text_SetSpacing(&self->unk18, 0, 0x10);
        Text_SetSpaceWidth(&self->unk18, 4);
        Text_Draw(&self->unk18, string, tiles, 3, data_02096fa8.language == 0 ? 0x1c : 0x20, 12);
        Text_SetSpaceWidth(&self->unk18, -1);
    } else {
        int width = Text_GetWidthWithSpaces(self->unk4C, 12, 5);
        int x = 0x68 - width / 2;
        int tooWide = x < 0 || width <= 0;

        Text_InitArea(&self->unk18, 0x1a, 0x14);
        Text_SetSpaceWidth(&self->unk18, 5);
        if (tooWide) {
            x = 0;
        }
        Text_SetSpacing(&self->unk18, 0, 12);
        Text_Draw(&self->unk18, self->unk4C, tiles, x,
            tooWide ? 3 : data_02096fa8.language == 0 ? 8 : 9, 12);
        Text_SetSpacing(&self->unk18, 0, 0x10);
        Text_Draw(&self->unk18, self->unk50, tiles, 3, data_02096fa8.language == 0 ? 0x1c : 0x20, 12);
        Text_SetSpaceWidth(&self->unk18, -1);
        self->unk10 = Text_IsFinished(&self->unk18) == 0;
    }
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    Text_WriteMap(&self->unk18, G2_GetBG3ScrPtr(), 5, 1);
    return 1;
}
