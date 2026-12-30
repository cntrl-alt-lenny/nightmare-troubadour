#include <nitro/io.h>
#include <nitro/mi.h>
#include "game/gx_dma.h"

typedef unsigned int u32;
typedef void (*IrqCallback)(void *arg);
extern void MI_DmaFill32Async(int channel, void *destination, unsigned int value, unsigned int size, IrqCallback callback, void *arg);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

void G3X_InitTable(void) {
    int i;

    if (gGxDmaChannel != -1) {
        MI_DmaFill32Async(gGxDmaChannel, (void *)0x04000330, 0, 0x10, 0, 0);
        MI_DmaFill32(gGxDmaChannel, REG_FOG_TABLE, 0, 0x60);
    } else {
        MI_CpuClear32((void *)0x04000330, 0x10);
        MI_CpuClear32(REG_FOG_TABLE, 0x60);
    }
    for (i = 0; i < 0x20; i++) {
        *(volatile u32 *)0x040004d0 = 0;
    }
}
