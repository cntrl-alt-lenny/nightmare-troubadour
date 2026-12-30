#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void func_020061d0(int);
extern void func_020073dc(void);
extern void VBlank_ClearCallback(void);
extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);

int func_ov015_02275348(void)
{
    func_020061d0(1);
    func_020061d0(2);
    func_020073dc();
    REG_DB_DISPCNT &= ~0xe000;
    VBlank_ClearCallback();
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    return 1;
}
