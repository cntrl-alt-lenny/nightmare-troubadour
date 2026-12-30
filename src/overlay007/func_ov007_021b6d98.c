#include "game/memory_clear.h"

typedef struct TextState TextState;

typedef struct {
    char pad0[0x18];
    int unk18;
} Struct_ov007_021b6d98;

extern const char data_ov007_021b8e10[];
extern TextState data_02093df0;

extern int G2_GetBG3CharPtr(void);
extern char *GameText_Get(int id);
extern int sprintf(char *dst, const char *fmt, ...);
extern int func_02000d5c(const char *text, int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov007_021b6d98(Struct_ov007_021b6d98 *arg0) {
    char *tiles = (char *)G2_GetBG3CharPtr() + 0x8a0;
    int x;
    char *word;
    char string[0x20];

    MI_CpuClearFast(tiles, 0x800);
    word = GameText_Get(0x30d);
    sprintf(string, data_ov007_021b8e10, word, arg0->unk18);
    x = 220 - func_02000d5c(word, 12);
    if (x < 0) {
        x = 0;
    }
    Text_InitArea(&data_02093df0, 32, 2);
    Text_Draw(&data_02093df0, string, tiles, x, 2, 12);
    return 1;
}
