#include "game/memory_clear.h"

typedef struct TextState TextState;

typedef struct {
    char pad0[0x10];
    int unk10;
    int unk14;
    char pad18[0x14];
    int unk2c[5];
    int unk40[10];
    int unk68[10];
} Struct_ov007_021b6e48;

extern TextState data_02093df0;

extern int G2_GetBG3CharPtr(void);
extern int Script_GetSharedValue(int index);
extern char *Card_GetName(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_Draw(TextState *text, const char *string, char *tiles, int x, int y, int size);

int func_ov007_021b6e48(Struct_ov007_021b6e48 *arg0) {
    char *tiles = (char *)G2_GetBG3CharPtr() + 0xa0;
    int tile;
    int card;
    char *name;

    MI_CpuClearFast(tiles, 0x800);
    tile = arg0->unk10 + arg0->unk14 * 5;
    if (arg0->unk68[tile] != 0 && (Script_GetSharedValue(0) & 1) == 0) {
        card = arg0->unk2c[arg0->unk40[tile]];
    } else {
        card = 0;
    }
    name = Card_GetName(card);
    Text_InitArea(&data_02093df0, 32, 2);
    Text_Draw(&data_02093df0, name, tiles, 2, 2, 12);
    return 1;
}
