#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)

extern void *G2_GetBG2ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void GX_LoadBGPltt(void *src, int offset, unsigned int size);
extern u16 data_02060934[];

int func_ov010_021bf118(void) {
    REG_BG2CNT &= ~3;
    REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x404;
    REG_BG2OFS = 0;
    MI_CpuClearFast(G2_GetBG2ScrPtr(), 0x600);

    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    REG_BG3OFS = 0x1fc;
    MI_CpuClearFast(G2_GetBG3ScrPtr(), 0x600);

    GX_LoadBGPltt(data_02060934, 0x20, 0x20);
    GX_LoadBGPltt(data_02060934, 0x40, 0x20);
    return 1;
}
