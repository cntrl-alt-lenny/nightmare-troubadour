#include "game/memory_clear.h"

typedef unsigned short u16;
typedef unsigned int u32;

#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_BG2OFS (*(volatile u32 *)0x04001018)
#define REG_DB_BG3OFS (*(volatile u32 *)0x0400101c)

extern void *G2S_GetBG2ScrPtr(void);
extern void *G2S_GetBG3ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *G2S_GetBG2CharPtr(void);
extern u16 data_02060934[];

struct Unk021beb4c;

int func_ov005_021bea54(struct Unk021beb4c *unusedState) {
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x404;
    REG_DB_BG2OFS = 0;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x600);

    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x604;
    REG_DB_BG3OFS = 0;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x600);

    GXS_LoadBGPltt(data_02060934, 0x20, 0x20);
    MI_CpuClearFast((char *)G2S_GetBG2CharPtr() + 0x220, 0x3600);
    return 1;
}
