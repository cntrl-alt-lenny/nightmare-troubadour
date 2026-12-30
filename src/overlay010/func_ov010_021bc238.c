#include "game/memory_clear.h"
#include "game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

typedef struct {
    char pad0[0x14];
    int unk14;
    int unk18;
    char pad1c[0x30];
    int unk4c;
    int unk50[];
} Unk021bc238;

extern u16 data_02060934[];
extern TextState data_02093df0;
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *G2S_GetBG3CharPtr(void);
extern char *func_02026aac(int index);
extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);
extern int func_02000d5c(const char *string, int size);

int func_ov010_021bc238(Unk021bc238 *arg0) {
    char *tiles;
    char *string;
    int offset;
    int width;
    int id;

    GXS_LoadBGPltt(data_02060934, 0x20, 0x20);
    MI_CpuClearFast(tiles = (char *)G2S_GetBG3CharPtr() + 0x40, 0x3c00);
    REG_DB_BG3OFS = 0;
    id = arg0->unk50[arg0->unk18 + arg0->unk14];
    if (id > 0) {
        string = func_02026aac(id);
    } else {
        string = GameText_Get(0x1cd);
    }
    Text_InitArea(&data_02093df0, 0x20, 0xf);
    Text_SetSpaceWidth(&data_02093df0, 5);
    width = func_02000d5c(string, 12);
    if (width > 0xa2) {
        Text_SetSpaceWidth(&data_02093df0, 3);
        offset = -4;
    } else if (width > 0x9e) {
        Text_SetSpaceWidth(&data_02093df0, 4);
        offset = -3;
    } else {
        offset = 0;
    }
    Text_Draw(&data_02093df0, string, tiles, offset + 0x10, 10, 12);
    Text_SetSpaceWidth(&data_02093df0, -1);
    return 1;
}
