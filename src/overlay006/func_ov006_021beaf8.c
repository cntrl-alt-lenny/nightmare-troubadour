#include "game/ov006_shared.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/gx_load.h>
#include "game/scene2d.h"

typedef unsigned int u32;
typedef unsigned short u16;

extern u16 data_ov006_021bf0a0[];
extern u16 data_02060934[];

int func_ov006_021beaf8(Ov006_021c03f4 *self) {
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x614;
    REG_BG3OFS = 0x1f000e0;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    GX_LoadBGPltt(data_ov006_021bf0a0, 0x20, 0x20);
    GX_LoadBGPltt(data_02060934, 0x40, 0x20);
    return 1;
}
