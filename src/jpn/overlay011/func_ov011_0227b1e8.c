#include "../game/background_load.h"
#include <nitro/mi.h>
#include "../game/ov011_shared.h"
#include "../game/ov000_core.h"
#include "../game/scene2d.h"

struct Mtx22 {
    int m[4];
};

extern void GXS_SetGraphicsMode(unsigned int v);
extern struct Mtx22 data_ov011_02290314;
extern const char data_ov011_02280c28[];
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);
extern void G2x_SetBGyAffine_(volatile unsigned int *reg, const struct Mtx22 *mtx, s32 centerX, s32 centerY, s32 scrollX, s32 scrollY);
extern void *func_02006c8c(const char *name, int align);
extern void func_02028e74(int arg0, int arg1);
extern void func_02028b78(int arg0);

void func_ov011_0227b1e8(void)
{
    GraphicsLoadRequest load;
    volatile u16 *bg3 = &REG_DB_BG3CNT;
    volatile u16 *bg0 = &REG_DB_BG0CNT;
    volatile u16 *bg1 = &REG_DB_BG1CNT;
    volatile u16 *bg2 = &REG_DB_BG2CNT;

    MI_CpuClear32(&data_ov011_02290310, sizeof(data_ov011_02290310));
    GXS_SetGraphicsMode(3);
    *bg3 = (*bg3 & ~3) | 2;
    *bg3 = (*bg3 & 0x43) | 0x684;
    SpriteList_MakeMatrix(0x1000, 0x1000, 0, data_ov011_02290314.m);
    G2x_SetBGyAffine_(REG_DB_BG3PA, &data_ov011_02290314, 64, 64, 12, -32);
    *bg0 = (*bg0 & ~3) | 3;
    *bg0 = (*bg0 & 0x43) | 0x90;
    func_0201b900(&load);
    load.file = func_02006c8c(data_ov011_02280c28, 4);
    load.layer = 5;
    load.x = 0;
    load.map = 0;
    load.y = 0;
    load.extendedSlot = 0;
    load.tileOffset = 0;
    load.paletteOffset = 0;
    load.useExtendedPalette = 1;
    GraphicsLoad_Run(&load);
    func_02006c64(load.file);
    Ov000_ShowPlanes(1, 1);
    *bg1 &= ~3;
    *bg1 = (*bg1 & 0x43) | 0x208;
    *bg2 &= ~3;
    *bg2 = (*bg2 & 0x43) | 0x408;
    func_02028e74(6, 7);
    func_02028b78(1);
}
