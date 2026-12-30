#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    u32 width, height;
    int x, y;
    char pad10[0x18];
    char *rest;
    char *tiles;
    void *draw;
} TextState;

typedef struct {
    char pad0[0x1c];
    int unk1c;
    char pad20[0x18];
    TextState unk38;
    int unk6c;
} Unk021beeac;

extern char data_ov010_021bfbc0[];
extern void *G2_GetBG3CharPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern char *func_02026a88(int index);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov010_021beeac(Unk021beeac *arg0, int arg1) {
    char *tiles;
    char *string;

    MI_CpuClearFast(tiles = (char *)G2_GetBG3CharPtr() + 0x1b20, 0x2ac0);
    if (arg1 && *(string = arg0->unk38.rest)) {
        Text_InitArea(&arg0->unk38, 0x13, 0x12);
        Text_SetSpaceWidth(&arg0->unk38, 5);
        Text_Draw(&arg0->unk38, string, tiles, 2, 0, 12);
        Text_SetSpaceWidth(&arg0->unk38, -1);
    } else {
        Text_InitArea(&arg0->unk38, 0x13, 0x12);
        Text_SetSpaceWidth(&arg0->unk38, 5);
        Text_Draw(&arg0->unk38, arg0->unk1c > 0 ? func_02026a88(arg0->unk1c) : data_ov010_021bfbc0,
            tiles, 2, arg0->unk38.y, 12);
        Text_SetSpaceWidth(&arg0->unk38, -1);
        arg0->unk6c = Text_IsFinished(&arg0->unk38) == 0;
    }
    Text_WriteMap(&arg0->unk38, (u16 *)((char *)G2_GetBG3ScrPtr() + 0xd8), 0xd9, 2);
    return 1;
}
