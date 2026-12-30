#include "../game/ov005_shared.h"
#include <nitro/mi.h>
#include <nitro/g2.h>
#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;

extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void *G2S_GetBG2CharPtr(void);
extern u16 data_0205fc48[];

struct Unk021beb4c;

int func_ov005_021bc960(Ov005_021c0a94 *unusedState) {
    REG_DB_BG2CNT &= ~3;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x404;
    REG_DB_BG2OFS = 0;
    MI_CpuClearFast(G2S_GetBG2ScrPtr(), 0x600);

    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x604;
    REG_DB_BG3OFS = 0;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x600);

    GXS_LoadBGPltt(data_0205fc48, 0x20, 0x20);
    MI_CpuClearFast((char *)G2S_GetBG2CharPtr() + 0x220, 0x3600);
    return 1;
}
