#include "game/memory_clear.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct TextState TextState;

#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)
#define REG_BG3OFS_SUB (*(volatile u32 *)0x0400101c)

extern const u16 data_ov006_021bf080[];
extern TextState data_02093df0;

extern int G2S_GetBG3ScrPtr(void);
extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov006_021bc8c0(void) {
    REG_BG3CNT_SUB &= ~3;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x614;
    REG_BG3OFS_SUB = 0x1e80000;
    MI_CpuClearFast((void *)G2S_GetBG3ScrPtr(), 0x4c0);
    GXS_LoadBGPltt(data_ov006_021bf080, 0x20, 0x20);
    Text_InitArea(&data_02093df0, 29, 19);
    Text_WriteMap(&data_02093df0, (u16 *)G2S_GetBG3ScrPtr(), 5, 1);
    return 1;
}
