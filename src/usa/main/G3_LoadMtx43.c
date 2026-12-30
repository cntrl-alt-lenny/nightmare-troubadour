#include "../game/dma.h"
#include <nitro/g3.h>

extern void GX_SendFifo48B(const void *src, void *dst);

void G3_LoadMtx43(const void *matrix) {
    REG_GXFIFO = 0x17;
    GX_SendFifo48B(matrix, (void *)GX_FIFO_ADDRESS);
}
