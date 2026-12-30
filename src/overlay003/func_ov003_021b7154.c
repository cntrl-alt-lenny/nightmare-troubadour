#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 width;
    u32 height;
    char pad8[0x14];
    u8 delay;
    char pad1d[0x17];
} TextState;

typedef struct {
    char pad0[0x80];
    int unk80, unk84, unk88, unk8c;
    char pad90[4];
    int unk94, unk98;
} UnkStruct;

extern TextState data_02093df0;
extern char data_ov003_021b9a9c[10];
extern const char data_ov003_021b9aa8[];
extern char data_ov003_021b9ab4[9];
extern const char data_ov003_021b9ac0[];

extern u32 Card_GetAttribute(int id);
extern int func_ov003_021b6fb8(UnkStruct *self, int index);
extern int func_ov003_021b7084(UnkStruct *self, int index);
extern unsigned short *G2_GetBG3ScrPtr(void);
extern void *G2_GetBG3CharPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern char *Card_GetAttributeName(int attribute);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int Card_IsMonster(int id);
extern void Text_SetSpacing(TextState *text, int advance, int lineHeight);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern void *__memcpy(void *dst, void *src, unsigned long n);
extern unsigned char *strcat(unsigned char *dst, const unsigned char *src);
extern void func_02001698(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern u32 Card_GetIcon(int id);
extern char *Card_GetIconName(int icon);

int func_ov003_021b7154(UnkStruct *self) {
    u16 *map;
    char *attributeTiles;
    char *tiles;

    func_ov003_021b6fb8(self, Card_GetAttribute(self->unk80));
    map = G2_GetBG3ScrPtr() + 0x2c0;
    map[0] = 0x30c7;
    map[1] = 0x30c8;
    map[32] = 0x30c9;
    map[33] = 0x30ca;

    MI_CpuClearFast(attributeTiles = (char *)G2_GetBG3CharPtr() + 0x1660, 0x280);
    Text_InitArea(&data_02093df0, 10, 2);
    Text_Draw(&data_02093df0, Card_GetAttributeName(Card_GetAttribute(self->unk80)), attributeTiles, 2, 2, 12);
    Text_WriteMap(&data_02093df0, G2_GetBG3ScrPtr() + 0x2c2, 0xb3, 2);

    MI_CpuClearFast(tiles = (char *)G2_GetBG3CharPtr() + 0x1220, 0x440);
    if (Card_IsMonster(self->unk80)) {
        char line[32];
        char defenceText[32];
        int attack, defence;

        Text_InitArea(&data_02093df0, 17, 2);
        Text_SetSpacing(&data_02093df0, 8, 0);
        attack = Card_GetAttackOrUnknown(self->unk80);
        defence = Card_GetDefenceOrUnknown(self->unk80);
        if (attack == 0xffff) {
            __memcpy(line, data_ov003_021b9a9c, sizeof(data_ov003_021b9a9c));
        } else {
            sprintf(line, data_ov003_021b9aa8, attack);
        }
        if (defence == 0xffff) {
            __memcpy(defenceText, data_ov003_021b9ab4, sizeof(data_ov003_021b9ab4));
        } else {
            sprintf(defenceText, data_ov003_021b9ac0, defence);
        }
        strcat((u8 *)line, (u8 *)defenceText);
        func_02001698(&data_02093df0, line, tiles, 0, 2, 12);
        Text_WriteMap(&data_02093df0, G2_GetBG3ScrPtr() + 0x2ce, 0x91, 2);
    } else {
        int icon = Card_GetIcon(self->unk80);

        func_ov003_021b7084(self, icon);
        map = G2_GetBG3ScrPtr() + 0x2ce;
        map[0] = 0x40cb;
        map[1] = 0x40cc;
        map[32] = 0x40cd;
        map[33] = 0x40ce;
        Text_InitArea(&data_02093df0, 15, 2);
        Text_Draw(&data_02093df0, Card_GetIconName(icon), tiles, 2, 2, 12);
        Text_WriteMap(&data_02093df0, G2_GetBG3ScrPtr() + 0x2d0, 0x91, 2);
    }
    return 1;
}
