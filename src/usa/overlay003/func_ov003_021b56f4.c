#include "../game/ov003_shared.h"
#include <nitro/mi.h>
#include "../game/text.h"
#include <nitro/g2.h>

extern TextState data_02092530;
extern void *G2_GetBG2CharPtr(void);
extern char *Card_GetName(int id);
extern void Text_InitArea(TextState *text, int width, int height);
extern int func_02000cf4(const char *string, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *tiles, int x, int y, int size);

int func_ov003_021b56f4(Ov003_021bb224 *self) {
    char *tiles, *name;
    int width, x;
    u16 *map;
    int tile, i, j;

    MI_CpuClearFast(tiles = (char *)G2_GetBG2CharPtr() + 0x220, 0x1000);
    name = Card_GetName(self->unk80);
    Text_InitArea(&data_02092530, 64, 2);
    width = func_02000cf4(name, 12);
    x = (self->unk88 - width) / 2;
    if (x < 1 || width <= 0) {
        x = 1;
    }
    Text_DrawWithOutline(&data_02092530, name, tiles, x, 2, 12);
    map = G2_GetBG2ScrPtr();
    tile = 0x11;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 32; j++) {
            *map++ = tile++ | 0x1000;
        }
        tile += 32;
    }
    self->unk84 = data_02092530.x;
    self->unk8C = 0;
    return 1;
}
