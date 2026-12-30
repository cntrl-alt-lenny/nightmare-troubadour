#include "game/card_text.h"
#include "game/memory_clear.h"
#include "game/save.h"

typedef struct {
    int halfWidth;
} TextSettings;

extern TextState data_02093df0;
extern TextSettings gTextSettings;
extern char data_02069cf4[9];
extern const char data_02069d00[];
extern char data_02069d08[9];
extern const char data_02069d14[];

extern void *__memcpy(void *dst, void *src, unsigned long n);
extern u32 Card_GetAttribute(int id);
extern void func_02028594(int attribute);
extern void func_02028688(int icon);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern void Text_SetWidthModeForLanguage(int language);
extern u32 Card_GetIcon(int id);

void func_020281dc(void) {
    char atkText[32];
    char defText[32];
    char *tiles;

    {
        int attribute = Card_GetAttribute(gCardText.unk04);
        u16 *icon = Layer_GetMap(gCardText.unk60) + 0x2c0;

        func_02028594(attribute);
        icon[0] = 0xb0c7;
        icon[1] = 0xb0c8;
        icon[32] = 0xb0c9;
        icon[33] = 0xb0ca;
    }
    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x1660, 0x280);
    Text_InitArea(&data_02093df0, 10, 2);
    Text_DrawWithOutline(&data_02093df0, Card_GetAttributeName(Card_GetAttribute(gCardText.unk04)),
        tiles, 2, 2, 12);
    Text_WriteMap(&data_02093df0, Layer_GetMap(gCardText.unk60) + 0x2c2, 0xb3, 10);
    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(gCardText.unk60) + 0x1220, 0x440);
    if (Card_IsMonster(gCardText.unk04) != 0) {
        int halfWidth = gTextSettings.halfWidth;
        int atk = Card_GetAttackOrUnknown(gCardText.unk04);
        int def = Card_GetDefenceOrUnknown(gCardText.unk04);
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
        Text_SetWidthModeForLanguage(gSave.language);
    } else {
        int kind = Card_GetIcon(gCardText.unk04);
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
