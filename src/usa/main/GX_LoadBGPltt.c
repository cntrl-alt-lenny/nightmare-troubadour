#include "../game/scene2d.h"
#include "../game/gx_dma.h"
#include <nitro/mi.h>

void GX_LoadBGPltt(const void *src, unsigned int offset, unsigned int size) {
    if (gGxDmaChannel != -1 && size > 0x1c) {
        MI_DmaCopy16(gGxDmaChannel, src, (unsigned char *)BG_PALETTE(0) + offset, size);
        return;
    }
    MIi_CpuCopy16(src, (unsigned char *)BG_PALETTE(0) + offset, size);
}
