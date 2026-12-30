#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct {
    int halfWidth;
} TextSettings;

typedef struct {
    int unk0;
    u32 language : 3;
    u32 unk4_3 : 1;
    u32 unk4_4 : 28;
} Struct_02096fa8;

typedef struct CardText {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    char pad18[0x8];
    int unk20;
    char pad24[0x34];
    int unk58;
    int unk5C;
    int unk60;
} CardText;

extern CardText gCardText;
extern TextState data_02093df0;
extern TextSettings gTextSettings;
extern Struct_02096fa8 data_02096fa8;
extern char data_02069cf4[9];
extern const char data_02069d00[];
extern char data_02069d08[9];
extern const char data_02069d14[];

extern void *__memcpy(void *dst, void *src, unsigned long n);
extern u32 Card_GetAttribute(int id);
extern u16 *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);
extern void func_02028594(int attribute);
extern void func_02028688(int icon);
extern void Text_InitArea(TextState *text, int width, int height);
extern char *Card_GetAttributeName(int attribute);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_SetWidthModeForLanguage(int language);
extern u32 Card_GetIcon(int id);
extern char *Card_GetIconName(int icon);

void func_020281dc(void) {
    char atkText[32];
    char defText[32];
    char *tiles;

    {
        int attribute = Card_GetAttribute(gCardText.unk4);
        u16 *icon = Layer_GetMap(gCardText.unk60) + 0x2c0;

        func_02028594(attribute);
        icon[0] = 0xb0c7;
        icon[1] = 0xb0c8;
        icon[32] = 0xb0c9;
        icon[33] = 0xb0ca;
    }
    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x1660, 0x280);
    Text_InitArea(&data_02093df0, 10, 2);
    Text_DrawWithOutline(&data_02093df0, Card_GetAttributeName(Card_GetAttribute(gCardText.unk4)),
        tiles, 2, 2, 12);
    Text_WriteMap(&data_02093df0, Layer_GetMap(gCardText.unk60) + 0x2c2, 0xb3, 10);
    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x1220, 0x440);
    if (Card_IsMonster(gCardText.unk4) != 0) {
        int halfWidth = gTextSettings.halfWidth;
        int atk = Card_GetAttackOrUnknown(gCardText.unk4);
        int def = Card_GetDefenceOrUnknown(gCardText.unk4);
        u16 *map;

        if (atk == 0xffff) {
            __memcpy(atkText, data_02069cf4, sizeof(data_02069cf4));
        } else {
            sprintf(atkText, data_02069d00, atk);
        }
        if (def == 0xffff) {
            __memcpy(defText, data_02069d08, sizeof(data_02069d08));
        } else {
            sprintf(defText, data_02069d14, def);
        }
        Text_InitArea(&data_02093df0, 17, 2);
        Text_SetSpacing(&data_02093df0, 8, 0);
        gTextSettings.halfWidth = 1;
        Text_DrawWithOutline(&data_02093df0, atkText, tiles, 1, 2, 12);
        Text_DrawWithOutline(&data_02093df0, defText, tiles, 71, 2, 12);
        gTextSettings.halfWidth = halfWidth;
        map = Layer_GetMap(gCardText.unk60);
        Text_WriteMap(&data_02093df0, map + 0x2ce, 0x91, 10);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
    } else {
        int kind = Card_GetIcon(gCardText.unk4);
        u16 *icon = Layer_GetMap(gCardText.unk60) + 0x2ce;

        func_02028688(kind);
        icon[0] = 0xc0cb;
        icon[1] = 0xc0cc;
        icon[32] = 0xc0cd;
        icon[33] = 0xc0ce;
        Text_InitArea(&data_02093df0, 15, 2);
        Text_DrawWithOutline(&data_02093df0, Card_GetIconName(kind), tiles, 2, 2, 12);
        Text_WriteMap(&data_02093df0, Layer_GetMap(gCardText.unk60) + 0x2d0, 0x91, 10);
    }
}
