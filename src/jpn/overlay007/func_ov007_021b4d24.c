#include "../game/ov007_shared.h"
#include <nitro/mi.h>
#include <nitro/gx_load.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

extern u16 data_0205fc08[];
extern TextState data_020924d0;

extern u16 *G2_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov007_021b4d24(Ov007_021b8ecc *arg0) {
    volatile u16 *control = &REG_BG3CNT;

    *control &= ~3;
    *control = (*control & 0x43) | 0x604;
    REG_BG3OFS = 0;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    GX_LoadBGPltt(data_0205fc08, 0x20, 0x20);
    Text_InitArea(&data_020924d0, 32, 2);
    Text_WriteMap(&data_020924d0, G2_GetBG3ScrPtr() + 0x2c0, 5, 1);
    Text_InitArea(&data_020924d0, 32, 2);
    Text_WriteMap(&data_020924d0, G2_GetBG3ScrPtr(), 0x45, 1);
    return 1;
}
