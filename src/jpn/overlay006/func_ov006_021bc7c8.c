#include "../game/ov006_shared.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/gx_load.h>
#include "../game/scene2d.h"

typedef unsigned int u32;
typedef unsigned short u16;

extern u16 data_ov006_021bcd70[];
extern u16 data_0205fc08[];

int func_ov006_021bc7c8(Ov006_021c03f4 *self) {
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x614;
    REG_BG3OFS = 0x1f000e0;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x800);
    GX_LoadBGPltt(data_ov006_021bcd70, 0x20, 0x20);
    GX_LoadBGPltt(data_0205fc08, 0x40, 0x20);
    return 1;
}
