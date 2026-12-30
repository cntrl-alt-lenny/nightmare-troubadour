#include "../game/scene2d.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern void G2x_SetPlaneBrightness(volatile u16 *reg, s32 planes, s32 brightness);
extern void func_02026d7c(void);
extern void func_02026c0c(void);
extern void func_020061d0(int);
extern void func_020073dc(void);

int func_ov017_02275340(void)
{
    G2x_SetPlaneBrightness(&REG_BLDCNT, 0x3f, -16);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0x3f, -16);
    func_02026d7c();
    func_02026c0c();
    func_020061d0(1);
    func_020061d0(2);
    func_020073dc();
    REG_BG2OFS = 0;
    return 1;
}
