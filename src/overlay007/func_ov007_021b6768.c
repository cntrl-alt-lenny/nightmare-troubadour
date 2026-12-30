#include "game/memory_clear.h"

typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    char pad0[4];
    u32 unk4_0 : 3;
    u32 unk4_3 : 1;
} Struct_02096fa8;

extern TextState data_02093df0;
extern int data_ov007_021b8b38[];
extern Struct_02096fa8 data_02096fa8;
extern char *data_ov007_021b89e4[];
extern char *data_ov007_021b8890[];

extern void *G2S_GetBG3CharPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_02000d5c(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov007_021b6768(void *arg0, int row, int line) {
    int place = row % 16;
    char *tiles = (char *)G2S_GetBG3CharPtr() + 0x40;
    int text;
    int x;
    char *string;

    Text_InitArea(&data_02093df0, 30, 32);
    MI_CpuClearFast(tiles + place * 0x780, 0x780);
    if (line < 0) {
        return 1;
    }
    text = data_ov007_021b8b38[line];
    if (text < 0) {
        return 1;
    }
    string = data_02096fa8.unk4_0 == 0 ? data_ov007_021b89e4[text] : data_ov007_021b8890[text];
    x = 120 - func_02000d5c(string, 12) / 2;
    if (x < 1) {
        x = 1;
    }
    Text_DrawWithOutline(&data_02093df0, string, tiles, x, place * 16 + 1, 12);
    return 1;
}
