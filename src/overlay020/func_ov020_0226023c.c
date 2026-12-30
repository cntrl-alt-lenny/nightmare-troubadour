#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState {
    int unk0;
    int unk4;
    int x;
    u32 y;
} TextState;

typedef struct Dialog {
    int unk0;
    int unk4;
    char pad8[0x20];
    int row;
} Dialog;

extern TextState data_02093df0;

extern int G2S_GetBG2CharPtr(void);
extern int G2S_GetBG2ScrPtr(void);
extern char *DialogText_Get(int index);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);
extern void func_02001364(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

/* text is an address, or the number of a text when its upper half is 0. */
void func_ov020_0226023c(Dialog *dialog, char *text) {
    char *tiles = (char *)G2S_GetBG2CharPtr() + 0x40;

    data_02093df0.y = 0;
    if (text) {
        if ((u16)((u32)text >> 16) == 0) {
            text = DialogText_Get((int)text);
        }
        if (dialog->unk4 < 0) {
            Text_InitArea(&data_02093df0, 0x1a, 2);
            MI_CpuClearFast(tiles, 0x680);
            Text_DrawWithOutline(&data_02093df0, text, tiles, 4, 1, 0xc);
            Text_WriteMap(&data_02093df0, (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x46), 2, 0);
        } else {
            Text_InitArea(&data_02093df0, 0x1a, 0x12);
            MI_CpuClearFast(tiles, 0x7500);
            func_02001364(&data_02093df0, text, tiles, 0, 0, 0xc);
            Text_WriteMap(&data_02093df0, (u16 *)((char *)G2S_GetBG2ScrPtr() + 0x46), 1, 0);
        }
    }
    dialog->row = ((data_02093df0.y + 0x14) >> 3) + 1;
}
