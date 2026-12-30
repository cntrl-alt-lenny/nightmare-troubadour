#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    int x;
    char padc[0x1c];
    char *rest;
} TextState;

typedef struct {
    int unk0[0x3a];
} DeckCards;

typedef struct {
    u32 unk0;
    int unk4;
    char pad8[0xe0];
} UnkOv022Deck;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct {
    char pad0[0x9c8];
    int unk9c8;
} Unk_0228204c;

typedef struct {
    char pad0[4];
    u32 language : 3;
    u32 unk4_3 : 29;
} Struct_02096fa8;

typedef struct {
    char pad0[0x48];
    int unk48;
    char pad4c[0x38];
    u16 unk84[0x70];
} Ov020Rewards;

typedef union {
    char bytes[3];
    unsigned char codes[3];
} ResultDigit;

extern TextState data_02093df0;
extern Unk_0228204c data_ov020_0228204c;
extern Ov020DuelInfo gOv020_DuelInfo;
extern UnkOv022Deck data_02094d80[2];
extern const char data_ov020_0227eb00[];
extern ResultDigit data_ov020_0227e7b4;
extern Struct_02096fa8 data_02096fa8;

extern int G2S_GetBG2CharPtr(void);
extern int G2S_GetBG2ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_02012118(const DeckCards *deck);
extern char *DialogText_Get(int index);
extern int sprintf(char *dst, const char *fmt, ...);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern int func_ov020_02263db0(int bonus);
extern int Text_IsFinished(TextState *text);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern int func_ov020_02260038(Ov020Rewards *rewards, int kind);
extern void Text_SetWidthModeForLanguage(int language);

int func_ov020_0225fcd0(Ov020Rewards *rewards, int row, int line) {
    int used = 1;
    int palette;
    char *dst;
    ResultDigit digit;
    char text[256];
    int value;

    if (line & 0x8000) {
        line &= 0x7fff;
        row = (row - 1) & 15;
    }
    row &= 15;
    if (line != rewards->unk84[row + 0x60]) {
    rewards->unk84[row + 0x60] = line;
    dst = (char *)G2S_GetBG2CharPtr() + 0x40 + row * 0x680;
    Text_InitArea(&data_02093df0, 26, 2);
    MI_CpuClearFast(dst, 0x680);
    if (line == 0x5c && data_ov020_0228204c.unk9c8 != 0) {
        int rate = func_02012118((const DeckCards *)&data_02094d80[gOv020_DuelInfo.localPlayer]);

        sprintf(text, data_ov020_0227eb00, DialogText_Get(line + 0x258), rewards->unk48, rate);
        Text_DrawWithOutline(&data_02093df0, text, dst, 1, 2, 12);
    } else {
        Text_DrawWithOutline(&data_02093df0, DialogText_Get(line + 0x258), dst, 1, 2, 12);
    }
    palette = 0;
    if (line == 1) {
        palette = 3;
    } else if (line == 2 || line == 0x5c) {
        palette = 4;
    } else if (func_ov020_02263db0(line - 3)) {
        palette = 2;
    }
    if (!Text_IsFinished(&data_02093df0) || (u32)data_02093df0.x >= 182 || line == 1) {
        Text_WriteMap(&data_02093df0, (u16 *)G2S_GetBG2ScrPtr() + row * 64,
                row * 52 + 2, palette);
        row = (row + 1) & 15;
        rewards->unk84[row + 0x60] = line | 0x8000;
        dst = (char *)G2S_GetBG2CharPtr() + 0x40 + row * 0x680;
        MI_CpuClearFast(dst, 0x680);
        if (!Text_IsFinished(&data_02093df0)) {
            Text_DrawWithOutline(&data_02093df0, data_02093df0.rest, dst, 1, 2, 12);
        }
        used++;
    }
    value = func_ov020_02260038(rewards, line);
    if (line == 1 || line == 0x5c || value > 0) {
        int x;

        Text_SetWidthModeForLanguage(0);
        x = 194;
        do {
            digit = data_ov020_0227e7b4;
            digit.bytes[1] += value % 10;
            Text_DrawWithOutline(&data_02093df0, digit.bytes, dst, x, 2, 12);
            value /= 10;
            x -= 10;
        } while (value != 0);
        Text_SetWidthModeForLanguage(data_02096fa8.language);
    }
    Text_WriteMap(&data_02093df0, (u16 *)G2S_GetBG2ScrPtr() + row * 64,
            row * 52 + 2, palette);
    }
    return used;
}
