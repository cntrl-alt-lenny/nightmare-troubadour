#include "game/memory_clear.h"

typedef unsigned int u32;
typedef struct TextState TextState;

extern TextState data_ov018_022604fc;
extern char data_02097575[];
extern char *func_ov018_02260060(int index);
extern void *Layer_GetTiles(int layer);
extern int sprintf(char *dst, const char *fmt, ...);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

void func_ov018_0225fef8(u32 id)
{
    char buffer[0x100];
    char *tiles;
    char *string;
    TextState *text;

    string = func_ov018_02260060(id);
    text = &data_ov018_022604fc;
    MI_CpuClearFast(tiles = (char *)Layer_GetTiles(2) + 0x2a20, 0xfc0);
    if (id == 0) {
        return;
    }
    if (id == 1) {
        sprintf(buffer, string, data_02097575);
        string = buffer;
    }
    Text_Draw(text, string, tiles, 1, 3, 12);
}
