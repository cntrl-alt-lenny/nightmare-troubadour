#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026d34(void);
extern void func_02026bc4(void);
extern void func_020061a0(int);
extern void func_020073ac(void);

int func_ov017_02273160(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026d34();
    func_02026bc4();
    func_020061a0(1);
    func_020061a0(2);
    func_020073ac();
    REG_BG2OFS = 0;
    return 1;
}
