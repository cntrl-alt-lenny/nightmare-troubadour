#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 width, height;
    int x, y;
    char pad10[0x18];
    char *unk28;
    char pad2C[8];
} TextState;

typedef struct {
    char pad0[0x80];
    int unk80;
    char pad84[0xc];
    int unk90;
    char pad94[0xc];
    TextState unkA0;
} UnkStruct;

extern const char data_ov003_021b9ac8[];
extern int G2_GetBG3CharPtr(void);
extern int G2_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetKind(int id);
extern char *Card_GetTypeName(int type);
extern char *Card_GetKindName(int kind);
extern char *DialogText_Get(int index);
extern char *func_02027aa4(int id);
extern int sprintf(char *dst, const char *fmt, ...);

int func_ov003_021b7570(UnkStruct *self, int next) {
    char *tiles = (char *)G2_GetBG3CharPtr() + 0x19e0;
    char *rest;

    MI_CpuClearFast(tiles, 0x2ac0);
    if (next && (rest = self->unkA0.unk28, *rest != 0)) {
        Text_InitArea(&self->unkA0, 0x13, 0x12);
        Text_Draw(&self->unkA0, rest, tiles, 2, 0, 12);
    } else {
        Text_InitArea(&self->unkA0, 0x13, 0x12);
        if (Card_IsMonster(self->unk80)) {
            char line[0x44];
            int type = Card_GetType(self->unk80);
            int kind = Card_GetKind(self->unk80);
            char *open = DialogText_Get(0x20d);
            char *typeName = Card_GetTypeName(type);
            char *kindName = Card_GetKindName(kind);

            sprintf(line, data_ov003_021b9ac8, open, typeName, kindName, DialogText_Get(0x20e));
            Text_Draw(&self->unkA0, line, tiles, 2, 0, 12);
        }
        Text_Draw(&self->unkA0, func_02027aa4(self->unk80), tiles, 2, self->unkA0.y, 12);
        self->unk90 = Text_IsFinished(&self->unkA0) == 0;
    }
    Text_WriteMap(&self->unkA0, (u16 *)G2_GetBG3ScrPtr() + 0x6c, 0xcf, 2);
    return 1;
}
