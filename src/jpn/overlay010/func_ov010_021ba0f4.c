#include "../game/ov010_shared.h"
#include <nitro/mi.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct TextState TextState;

extern u16 *G2S_GetBG3ScrPtr(void);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);
extern TextState data_020924d0;

int func_ov010_021ba0f4(Ov010_021bbeb0 *arg0) {
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x61c;
    REG_DB_BG3OFS = 0;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x3c00);
    Text_InitArea(&data_020924d0, 0x20, 0xf);
    Text_WriteMap(&data_020924d0, G2S_GetBG3ScrPtr(), 2, 1);
    return 1;
}
