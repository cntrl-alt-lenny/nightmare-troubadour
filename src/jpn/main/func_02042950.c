#include <nitro/io.h>
#include "../game/scene2d.h"
#include <nitro/mi.h>
#include "../game/gx_banks.h"
#include "../game/gx_dma.h"

typedef unsigned short u16;
typedef unsigned int u32;
extern void GX_InitGXState(void);
extern int OS_GetLockID(void);
extern void OS_HaltForever(void);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

void func_02042950(void) {
    volatile u16 *power = &REG_POWCNT1;
    int result;

    *power |= 0x8000;
    *power = (*power & ~0x20e) | 0x20e;
    *power |= 1;
    GX_InitGXState();
    while (gGxVramLockId == 0) {
        result = OS_GetLockID();
        if (result == -3) {
            OS_HaltForever();
        }
        gGxVramLockId = result;
    }
    REG_DISPSTAT = 0;
    REG_DISPCNT = 0;
    if (gGxDmaChannel != -1) {
        MI_DmaFill32(gGxDmaChannel, &REG_BG0CNT, 0, 0x60);
        *REG_MASTER_BRIGHT = 0;
        MI_DmaFill32(gGxDmaChannel, &REG_DB_DISPCNT, 0, 0x70);
    } else {
        MI_CpuClear32(&REG_BG0CNT, 0x60);
        *REG_MASTER_BRIGHT = 0;
        MI_CpuClear32(&REG_DB_DISPCNT, 0x70);
    }
    REG_BG2PA = 0x100;
    REG_BG2PD = 0x100;
    REG_BG3PA = 0x100;
    REG_BG3PD = 0x100;
    REG_DB_BG2PA = 0x100;
    REG_DB_BG2PD = 0x100;
    *(volatile u16 *)REG_DB_BG3PA = 0x100;
    REG_DB_BG3PD = 0x100;
}
