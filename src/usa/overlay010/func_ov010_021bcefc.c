#include "../game/ov010_shared.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/gx_load.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 data_0205fc48[];

int func_ov010_021bcefc(Ov010_021bf204 *unused) {
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x404;
    REG_BG2OFS = 0;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);

    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    REG_BG3OFS = 0x1fc;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x600);

    GX_LoadBGPltt(data_0205fc48, 0x20, 0x20);
    GX_LoadBGPltt(data_0205fc48, 0x40, 0x20);
    return 1;
}
