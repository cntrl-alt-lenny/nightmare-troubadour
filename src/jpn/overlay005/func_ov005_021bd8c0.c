#include "../game/ov005_shared.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/gx_load.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 data_0205fc08[];

int func_ov005_021bd8c0(Ov005_021c0ef4 *unused) {
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x404;
    REG_BG2OFS = 0;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);

    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    REG_BG3OFS = 0x1fc;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x600);

    GX_LoadBGPltt(data_0205fc08, 0x20, 0x20);
    GX_LoadBGPltt(data_0205fc08, 0x40, 0x20);
    return 1;
}
