#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 gGxVramLockId;
extern u32 gGxDmaChannel;
extern void GX_InitGXState(void);
extern int OS_GetLockID(void);
extern void OS_HaltForever(void);
extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);

void func_020435f8(void) {
    volatile u16 *power = (volatile u16 *)0x04000304;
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
    *(volatile u16 *)0x04000004 = 0;
    *(volatile u32 *)0x04000000 = 0;
    if (gGxDmaChannel != -1) {
        MI_DmaFill32(gGxDmaChannel, (void *)0x04000008, 0, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MI_DmaFill32(gGxDmaChannel, (void *)0x04001000, 0, 0x70);
    } else {
        MI_CpuClear32((void *)0x04000008, 0x60);
        *(volatile u16 *)0x0400006c = 0;
        MI_CpuClear32((void *)0x04001000, 0x70);
    }
    *(volatile u16 *)0x04000020 = 0x100;
    *(volatile u16 *)0x04000026 = 0x100;
    *(volatile u16 *)0x04000030 = 0x100;
    *(volatile u16 *)0x04000036 = 0x100;
    *(volatile u16 *)0x04001020 = 0x100;
    *(volatile u16 *)0x04001026 = 0x100;
    *(volatile u16 *)0x04001030 = 0x100;
    *(volatile u16 *)0x04001036 = 0x100;
}
