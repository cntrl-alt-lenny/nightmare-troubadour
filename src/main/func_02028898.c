#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0xc];
    int unk30;
    char pad34[0x18];
    char *unk4C;
    char pad50[0x8];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;
extern void *Layer_GetTiles(int layer);
extern u16 *Layer_GetMap(int layer);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern TextState data_021ab6c0;
extern const char data_02069d4c[];
extern int Card_IsMonster(int id);
extern u32 Card_GetType(int id);
extern u32 Card_GetKind(int id);
extern char *DialogText_Get(int index);
extern char *Card_GetTypeName(int type);
extern char *Card_GetKindName(int kind);
extern int sprintf(char *dst, const char *fmt, ...);
extern char *func_02027aa4(int id);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

void func_02028898(int nextPage) {
    char *tiles;
    char *string;

    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x19e0, 0x2d20);
    if (nextPage && *(string = gCardText.unk4C)) {
        Text_InitArea(&data_021ab6c0, 19, 19);
        Text_DrawWithOutline(&data_021ab6c0, string, tiles, 2, 1, 12);
    } else {
        Text_InitArea(&data_021ab6c0, 19, 19);
        gCardText.unk30 = 1;
        if (Card_IsMonster(gCardText.unk4)) {
            char buffer[64];
            int type = Card_GetType(gCardText.unk4);
            int kind = Card_GetKind(gCardText.unk4);

            sprintf(buffer, data_02069d4c, DialogText_Get(0x20d), Card_GetTypeName(type),
                    Card_GetKindName(kind), DialogText_Get(0x20e));
            Text_DrawWithOutline(&data_021ab6c0, buffer, tiles, 2, 1, 12);
        }
        Text_DrawWithOutline(&data_021ab6c0, func_02027aa4(gCardText.unk4), tiles, 2, gCardText.unk30, 12);
        gCardText.unk14 = !Text_IsFinished(&data_021ab6c0);
    }
    Text_WriteMap(&data_021ab6c0, Layer_GetMap(gCardText.unk60) + 0x6c, 0xcf, 10);
}
