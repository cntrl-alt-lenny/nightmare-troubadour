#include "../game/ov006_shared.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include "../game/scene2d.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct TextState TextState;

extern const u16 data_ov006_021bcd50[];
extern TextState data_020924d0;

extern void GXS_LoadBGPltt(const void *src, unsigned int offset, unsigned int size);
extern void Text_InitArea(TextState *text, int width, int height);
extern void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette);

int func_ov006_021ba590(Ov006_021bb7dc *unused) {
    REG_DB_BG3CNT &= ~3;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x614;
    REG_DB_BG3OFS = 0x1e80000;
    MI_CpuClearFast(G2S_GetBG3ScrPtr(), 0x4c0);
    GXS_LoadBGPltt(data_ov006_021bcd50, 0x20, 0x20);
    Text_InitArea(&data_020924d0, 29, 19);
    Text_WriteMap(&data_020924d0, G2S_GetBG3ScrPtr(), 5, 1);
    return 1;
}
