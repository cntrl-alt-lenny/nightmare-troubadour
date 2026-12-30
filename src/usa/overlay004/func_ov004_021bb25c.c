#include "../game/ov004_shared.h"
#include <nitro/g2.h>
#include <nitro/gx_load.h>
#include "../game/scene2d.h"

extern int func_ov004_021bb0f0(Ov004_021bd310 *self, char *string, int arg);

extern u16 data_0205fc48[];
extern TextState data_02092530;

extern void func_02048508(const void *start, u32 size);

static inline void SetWindow0Inside(int planes, int effect) {
    u32 value = (REG_WININ & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WININ = value;
}

static inline void SetWindowOutside(int planes, int effect) {
    u32 value = (REG_WINOUT & ~0x3f) | planes;

    if (effect) {
        value |= 0x20;
    }
    REG_WINOUT = value;
}

int func_ov004_021bb25c(void *self) {
    u32 windows;
    u32 planes;

    REG_WIN0H = 0x1eea;
    REG_WIN0V = 0x5262;
    SetWindow0Inside(0x1f, 1);
    SetWindowOutside(0x17, 1);
    windows = (REG_DISPCNT & 0xe000) >> 13;
    REG_DISPCNT = (REG_DISPCNT & ~0xe000) | ((windows | 1) << 13);
    REG_BG3OFS = 0x1ae01e0;
    REG_BG3CNT &= ~3;
    REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x604;
    planes = (REG_DISPCNT & 0x1f00) >> 8;
    REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | 8) << 8);
    func_02048508(data_0205fc48, 0x20);
    GX_LoadBGPltt(data_0205fc48, 0x1e0, 0x20);
    Text_InitArea(&data_02092530, 0x20, 2);
    Text_WriteMap(&data_02092530, (u16 *)G2_GetBG3ScrPtr(), 0, 15);
    func_ov004_021bb0f0(self, 0, 1);
    return 1;
}
