#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;

#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)

extern u16 data_ov006_021bf0a0[];
extern u16 data_02060934[];

extern int G2_GetBG3ScrPtr(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);

int func_ov006_021beaf8(void *self) {
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x614;
    REG_BG3OFS = 0x1f000e0;
    MI_CpuClearFast((void *)G2_GetBG3ScrPtr(), 0x800);
    GX_LoadBGPltt(data_ov006_021bf0a0, 0x20, 0x20);
    GX_LoadBGPltt(data_02060934, 0x40, 0x20);
    return 1;
}
