#include <nitro/g3.h>

extern void GX_SendFifo48B(const void *src, void *dst);

void G3_LoadMtx43(const void *matrix) {
    *(volatile int *)0x4000400 = 0x17;
    GX_SendFifo48B(matrix, (void *)0x4000400);
}
