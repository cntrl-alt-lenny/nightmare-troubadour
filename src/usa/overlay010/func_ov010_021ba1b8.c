#include "../game/ov010_shared.h"
#include <nitro/mi.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct TextState TextState;

extern u16 data_ov010_021bd66c[];
extern TextState data_02092530;
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *G2S_GetBG3CharPtr(void);
extern char *func_02026904(int index);
extern char *GameText_Get(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_SetSpaceWidth(TextState *text, int width);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov010_021ba1b8(Ov010_021bbeb0 *arg0) {
    int count;
    char *tiles;
    int i;
    int id;
    char *string;

    GXS_LoadBGPltt(data_ov010_021bd66c, 0x20, 0x20);
    MI_CpuClearFast(tiles = (char *)G2S_GetBG3CharPtr() + 0x40, 0x3c00);
    REG_DB_BG3OFS = 0x1c80000;
    count = arg0->unk4c - arg0->unk18;
    if (count > 6) {
        count = 6;
    }
    Text_InitArea(&data_02092530, 0x20, 0xf);
    Text_SetSpaceWidth(&data_02092530, 5);
    for (i = 0; i < count; i++) {
        id = arg0->unk50[arg0->unk18 + i];
        if (id > 0) {
            string = func_02026904(id);
        } else {
            string = GameText_Get(0x1cd);
        }
        Text_Draw(&data_02092530, string, tiles, 0x18, i * 20 + 2, 12);
    }
    Text_SetSpaceWidth(&data_02092530, -1);
    return 1;
}
