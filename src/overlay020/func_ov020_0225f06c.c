#include "game/memory_clear.h"
#include "game/ov020_dialog.h"

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    int y;
} TextState;

typedef struct {
    int unk0;
    int unk4;
    u32 unk8;
    int unkc;
    char pad10[0xc];
    int unk1c;
    int unk20;
    int unk24;
    int row;
    char pad2c[0x17c];
    int unk1a8;
    char pad1ac[0x14];
    int unk1c0;
    char pad1c4[4];
    int unk1c8;
    char pad1cc[0x14];
    int unk1e0;
    char pad1e4[0x40];
    int unk224;
} Ov020DialogView;

extern TextState data_02093df0;
extern const char data_ov020_0227eae8[];
extern const char data_ov020_0227eaf0[];
extern const char data_ov020_0227eaf8[];

extern void *G2S_GetBG2CharPtr(void);
extern void *G2S_GetBG2ScrPtr(void);
extern int sprintf(char *dst, const char *fmt, ...);
extern void Text_InitArea(TextState *text, int width, int height);
extern void func_02001320(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void func_02001364(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern char *Card_GetTypeName(int type);
extern char *Card_GetAttributeName(int attribute);
extern char *Card_GetName(int id);
extern char *DialogText_Get(int index);
extern int func_ov020_0225f738(Ov020DialogView *dialog, int index);
extern int func_ov020_021b9da4(int index);
extern int func_ov020_02262574(Ov020Dialog *dialog, int index);
extern void func_ov020_0225ed9c(Ov020Dialog *dialog);
extern int func_ov020_021b9e9c(void);
extern int func_ov020_022624c0(Ov020DialogView *dialog, int index);

void func_ov020_0225f06c(Ov020DialogView *dialog, int index) {
    char text[128];
    int tile;
    char *pixels;
    u16 *map;
    u16 (*icon)[32];
    int row;
    int value;

    switch (dialog->unk4) {
    case 12:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MI_CpuClearFast(pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (u16 *)G2S_GetBG2ScrPtr() + (row << 5);
        MI_CpuClearFast(map, (18 - row) << 6);
        sprintf(text, data_ov020_0227eae8, index);
        Text_InitArea(&data_02093df0, 26, 18);
        func_02001320(&data_02093df0, text, pixels, 104, 4, 12);
        Text_WriteMap(&data_02093df0, map + 35, tile, 0);
        icon = (u16 (*)[32])(map + 0x2e);
        icon[0][0] = 0x2281;
        icon[0][1] = 0x2282;
        icon[1][0] = 0x2283;
        icon[1][1] = 0x2284;
        return;
    case 5:
        tile = dialog->row * 26 + 0xa9;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MI_CpuClearFast(pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (u16 *)G2S_GetBG2ScrPtr() + ((row + 4) << 5);
        MI_CpuClearFast(map, (18 - row) << 6);
        sprintf(text, data_ov020_0227eaf0, Card_GetTypeName(index + 1));
        Text_InitArea(&data_02093df0, 26, 2);
        func_02001364(&data_02093df0, text, pixels, 0, 2, 12);
        Text_WriteMap(&data_02093df0, map + 16 - (int)(((u32)(data_02093df0.x + 7) >> 3) + 1) / 2, tile, 0);
        return;
    case 6:
        tile = dialog->row * 26 + 0x39;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MI_CpuClearFast(pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (u16 *)G2S_GetBG2ScrPtr() + ((row + 2) << 5);
        MI_CpuClearFast(map, (18 - row) << 6);
        value = 4 - func_ov020_0225f738(dialog, index) * 3;
        sprintf(text, data_ov020_0227eaf8, value, Card_GetAttributeName(index + 1));
        Text_InitArea(&data_02093df0, 26, 2);
        func_02001364(&data_02093df0, text, pixels, 0, 2, 12);
        Text_WriteMap(&data_02093df0, map + 16 - (int)(((u32)(data_02093df0.x + 7) >> 3) + 1) / 2, tile, 0);
        return;
    case 10:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MI_CpuClearFast(pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (u16 *)G2S_GetBG2ScrPtr() + (row << 5);
        MI_CpuClearFast(map, (18 - row) << 6);
        text[0] = '@';
        text[1] = '1';
        sprintf(text + 2, DialogText_Get((u16)dialog->unk8), index + 1);
        Text_InitArea(&data_02093df0, 26, 2);
        func_02001320(&data_02093df0, text, pixels, 0, 2, 12);
        Text_WriteMap(&data_02093df0, map + 12, tile, 0);
        return;
    case 3:
        tile = dialog->row * 26 + 1;
        pixels = (char *)G2S_GetBG2CharPtr() + (tile << 6);
        MI_CpuClearFast(pixels, (18 - dialog->row) * 0x680);
        row = dialog->row;
        map = (u16 *)G2S_GetBG2ScrPtr() + (row << 5);
        MI_CpuClearFast(map, (18 - row) << 6);
        value = func_ov020_021b9da4(index);
        if (value == 0) {
            return;
        }
        if (dialog->unk4 > 0) {
            int colour = 4 - func_ov020_0225f738(dialog, index) * 3;
            sprintf(text, data_ov020_0227eaf8, colour, DialogText_Get(value));
        } else {
            sprintf(text, data_ov020_0227eaf0, Card_GetName(value));
        }
        Text_InitArea(&data_02093df0, 24, 18);
        func_02001364(&data_02093df0, text, pixels, 0, 5, 12);
        Text_WriteMap(&data_02093df0, map + 68, tile, 0);
        return;
    default:
        if (dialog->unk4 >= 0) {
            return;
        }
        dialog->unkc = func_ov020_02262574((Ov020Dialog *)dialog, index);
        if (dialog->unkc == 0) {
            dialog->unkc = 1;
        }
        dialog->unk1c = index;
        if (index < dialog->unk24) {
            dialog->unk24 = index;
            dialog->unk224 = dialog->unk24;
            func_ov020_0225ed9c((Ov020Dialog *)dialog);
        } else if (index >= dialog->unk24 + 6) {
            dialog->unk24 = index - 5;
            dialog->unk224 = dialog->unk24;
            func_ov020_0225ed9c((Ov020Dialog *)dialog);
        }
        if (func_ov020_021b9e9c() <= 1) {
            return;
        }
        if (func_ov020_022624c0(dialog, dialog->unk1c) > 0) {
            dialog->unk1a8 = 0;
            dialog->unk1c0 = 0;
            dialog->unk1c8 = 1;
            dialog->unk1e0 = 0;
        } else {
            dialog->unk1a8 = 1;
            dialog->unk1c0 = 0;
            dialog->unk1c8 = 0;
            dialog->unk1e0 = 0;
        }
        return;
    case 9:
        return;
    }
}
