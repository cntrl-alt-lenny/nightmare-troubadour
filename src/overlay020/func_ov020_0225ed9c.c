#include "game/memory_clear.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct TextState TextState;
typedef struct Ov020Dialog {
    int unk0;
    int unk4;
    char pad8[0x1c];
    int unk24;
    char pad28[0x2c];
    int unk54;
    int *unk58;
    int unk5c;
    int *unk60;
} Ov020Dialog;

extern TextState data_02093df0;
extern int func_ov020_021b9e2c(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_ov020_02262574(Ov020Dialog *dialog, int index);
extern char *Card_GetName(int id);
extern void func_02001364(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int Text_IsFinished(TextState *text);
extern int Card_IsMonster(int id);
extern void func_ov020_0225f6c4(u8 *dst, int x, int width, u8 *src);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern u32 Card_GetLevel(int id);

void func_ov020_0225ed9c(Ov020Dialog *dialog) {
    int count, i;
    u8 *icon, *icons;
    int cardId;
    u8 *dst, *digits, *base;
    char text[8];

    count = func_ov020_021b9e2c() > 6 ? 6 : func_ov020_021b9e2c();
    Text_InitArea(&data_02093df0, 4, 2);
    i = 0;
    if (count <= 0) return;
    base = (u8 *)0x6600000;
    dst = base + 0xae00;
    icons = base + 0xde00;
    digits = base + 0xdf00;
    do {
        cardId = func_ov020_02262574(dialog, dialog->unk24 + i);
        switch (dialog->unk54) {
        case 0:
        case 1:
        case 5: {
            int length;
            const int *name = (const int *)Card_GetName(cardId);
            MI_CpuClearFast(dst, 0x200);
            *(int *)text = *name;
            for (length = 4; length >= 1; length--) {
                text[length] = 0;
                func_02001364(&data_02093df0, text, (char *)dst, 4, 2, 12);
                if (Text_IsFinished(&data_02093df0)) {
                    break;
                }
            }
            break;
        }
        case 2:
        case 3:
        case 4:
            if (Card_IsMonster(cardId)) {
                int x, value;
                icon = icons + (dialog->unk54 - 2) * 64;
                MI_CpuClearFast(dst, 0x200);
                x = 26;
                value = 0;
                switch (dialog->unk54) {
                case 2:
                    func_ov020_0225f6c4(dst, 0, 8, icon);
                    value = Card_GetAttack(cardId);
                    break;
                case 3:
                    func_ov020_0225f6c4(dst, 0, 8, icon);
                    value = Card_GetDefence(cardId);
                    break;
                case 4:
                    func_ov020_0225f6c4(dst, 6, 8, icon);
                    x = 20;
                    value = Card_GetLevel(cardId);
                    break;
                }
                do {
                    func_ov020_0225f6c4(dst, x, 6, digits + value % 10 * 64);
                    x -= 6;
                    value /= 10;
                } while (value != 0);
            }
            break;
        case 6:
        case 7:
            break;
        }
        dst += 0x200;
        i++;
    } while (i < count);
}
