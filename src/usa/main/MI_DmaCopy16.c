#include "../game/dma.h"
#include <nitro/mi.h>

typedef unsigned int u32;
extern void MIi_DmaSetParams_wait(u32 dmaNo, u32 src, u32 dest, u32 ctrl);

void MI_DmaCopy16(int channel, const void *src, void *dst, u32 size) {
    u32 *cnt;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(channel, (u32)src, size, 0);
    cnt = (u32 *)REG_DMA0SAD + (channel * 3 + 2);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
    MIi_DmaSetParams_wait(channel, (u32)src, (u32)dst, (size >> 1) | 0x80000000);
    while (*(volatile u32 *)cnt & 0x80000000) {
    }
}
