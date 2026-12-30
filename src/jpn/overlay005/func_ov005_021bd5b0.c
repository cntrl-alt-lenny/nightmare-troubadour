#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/save.h"
#include "../game/ov005_shared.h"

typedef struct TextState TextState;

extern TextState data_020924d0;
extern char data_ov005_021be480[];
extern char data_ov005_021be484[];
extern char *GameText_Get(int id);
extern int OS_SPrintf(char *dst, const char *format, ...);
extern char *strcat(char *dst, const char *src);
extern int func_02000cf4(const char *string, int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov005_021bd5b0(Ov005_021c0ef4 *self) {
    char string[0x40];
    int x;

    char *tiles = (char *)G2_GetBG3CharPtr() + 0x1220;
    MI_CpuClearFast(tiles, 0x800);
    OS_SPrintf(string, GameText_Get(0x1c3), self->unk24);
    if (self->unk24 >= 100) {
        strcat(string, gSave.language == 0 ? data_ov005_021be480 : data_ov005_021be484);
    }
    x = 0xf8 - func_02000cf4(string, 12);
    if (x < 0) {
        x = 0;
    }
    Text_InitArea(&data_020924d0, 32, 2);
    Text_Draw(&data_020924d0, string, tiles, x, 2, 12);
    Text_WriteMap(&data_020924d0, G2_GetBG3ScrPtr() + 0x2c0, 0x91, 2);
    return 1;
}
