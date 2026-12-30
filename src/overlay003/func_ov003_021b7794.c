#include "game/memory_clear.h"
#include "game/text.h"

typedef struct {
    char pad0[0x80];
    int unk80, unk84, unk88, unk8c;
    char pad90[4];
    int unk94, unk98;
} UnkStruct;

extern TextState data_02093df0;
extern void *G2_GetBG2CharPtr(void);
extern void *G2_GetBG2ScrPtr(void);
extern char *Card_GetName(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_02000d5c(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov003_021b7794(UnkStruct *self) {
    char *tiles, *name;
    int width, x;
    u16 *map;
    int tile, i, j;

    MI_CpuClearFast(tiles = (char *)G2_GetBG2CharPtr() + 0x220, 0x1000);
    name = Card_GetName(self->unk80);
    Text_InitArea(&data_02093df0, 64, 2);
    width = func_02000d5c(name, 12);
    x = (self->unk88 - width) / 2;
    if (x < 1 || width <= 0) {
        x = 1;
    }
    Text_DrawWithOutline(&data_02093df0, name, tiles, x, 2, 12);
    map = G2_GetBG2ScrPtr();
    tile = 0x11;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            *map++ = tile++ | 0x1000;
        }
        tile += 32;
    }
    self->unk84 = data_02093df0.x;
    self->unk8c = 0;
    return 1;
}
